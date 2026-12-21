#include "gameleveldata.h"
#include "gamescene.h"
#include <QTimer>
#include"dominator.h"
#include"varydominator.h"

GameLevelData::GameLevelData():
    sunProb(5),
    backgroundImage(":/res/GameRes/images/Background.jpg"),
    backgroundMusic("qrc:/res/GameRes/audio/UraniwaNi.mp3"),//必须是url
    mowerRow({ 1, 1, 1, 1, 1, 1 }),
    hasShovel(true),
    maxSelectedCards(8),
    waveNum(7),
    waveTotWeight(waveNum,0),

    waveDuration({25,60,60,60,60,60,60}),
    waveLimits({10,10,18,30,45,55,10}),

    map(5,QList<int>(9,0)),
    zomboniSummonInterval(10000), // 默认10秒
    zomboniSelfSummonProb(2),      // 默认0%
    zomboniHPRate(1.0), // 默认100%
    zomboniSpeedRate(1.0), // 默认100%
    dominator(nullptr)
{

}
//在僵尸池里抽取僵尸
QList<ZombieType> GameLevelData::zombieExtract(int currWave){
    QList<ZombieType> res;//结果容器
    if(currWave >= waveTotWeight.size() || currWave >= waveLimits.size()){
        qDebug()<<"currWave >= waveTotWeight.size()";
        return res;
    }
    int totWei = waveTotWeight[currWave];
    int powerLimit = waveLimits[currWave];
    int currPower = 0;
    int Wei = 0;
    QList<int> rank(zombieData.size(),0);//rank[i]是前i+1个僵尸权重和，方便后边抽取判定

    for(int i=0;i<zombieData.size();i++){
        Wei += zombieData[i].waveWeight[currWave];
        rank[i] = Wei;
    }
    if(totWei <= 0 || powerLimit <= 0){
        return res;//该波没有可抽取的僵尸
    }
    //最大抽取次数，防止无法凑满 powerLimit 时陷入死循环
    const int maxAttempts = 10000;
    int attempts = 0;
    while (currPower < powerLimit && attempts++ < maxAttempts) {
        int gen = QRandomGenerator::global()->bounded(0,totWei);
        for(int i=0;i<zombieData.size();i++){
            //rank 为前缀和，第一个满足 rank[i] > gen 的即为本次抽中的僵尸（其权重必不为零）
            if(rank[i] > gen) {
                if(zombieData[i].power + currPower <= powerLimit){
                    res.push_back(zombieData[i].eName);
                    currPower += zombieData[i].power;
                }
                break;//每次只抽取一个，超过powerlimit则重新抽取
            }
        }
    }
    if(currPower != powerLimit){
        qDebug()<<"zombieExtract: failed to reach powerLimit"<<powerLimit<<"in wave"<<currWave<<", got"<<currPower;
    }
    return res;
}
void GameLevelData::waveTotWeightInit(){
    if(waveTotWeight.size() != waveNum){
        qDebug()<<"GameLevelData::waveTotWeightInit:waveTotWeight.size() != waveNum";
        return;
    }
    for (int var = 0; var < waveNum; ++var) {
        int totWei = 0;
        for(const auto& data : zombieData){
            totWei += data.waveWeight[var];
        }
        waveTotWeight[var] = totWei;
    }
}
//处理每一波dominator的行动逻辑（具体逻辑已迁入 Dominator 类）
void GameLevelData::dominatorAct(GameScene *gameScene){
    Q_UNUSED(gameScene);
}

void  GameLevelData::loadData(GameScene *gameScene)
{

}

void GameLevelData::startGame(GameScene *gameScene)
{

}



void GameLevelData::endGame(GameScene *gameScene)
{

}
//此接口预留来设置冰车僵尸难度(时间间隔，生成自身的概率)
void GameLevelData::setZomboniInterval(int interval)
{
    zomboniSummonInterval = interval;
}

void GameLevelData::setZomboniProb(int selfProb)
{
    zomboniSelfSummonProb = selfProb;
}

void GameLevelData::setZomboniHPRate(double rate)
{
    zomboniHPRate = rate;
}

void GameLevelData::setZomboniSpeedRate(double rate)
{
    zomboniSpeedRate = rate;
}


GameLevelData_1::GameLevelData_1()
{
    dominator = new Dominator();//必须进行实例化
    eName = "1";
    cName = QString("Level 1-1");
    pName = { "Peashooter", "SnowPea", "SunFlower","WallNut","CherryBomb" ,"PotatoMine"};


//注意：每波必须要有强度为1的僵尸否则可能因为永远无法使总强度为limitPower而引发无限循环

    zombieData = { { ZombieType::NormalZombie,  1,{10,70,50,40,30,25,10} }, { ZombieType::FootballZombie, 4,{0,0,0,0,10,15,0} },
                  { ZombieType::ScreenZombie, 3,{0,0,0,10,15,15,0} },
                  { ZombieType::ConeZombie, 2, {0,30,30,30,25,25,0} }, { ZombieType::BucketZombie, 3, {0,0,20,20,20,20,0} } };


    largeWaveFlag = { 2,6 };

    waveTotWeightInit();//初始化每波总权重

}
GameLevelData_2::GameLevelData_2()
{
    dominator = new Dominator_2();//必须进行实例化
    eName = "2";
    cName = QString("Level 2-2");
    pName = { "Peashooter", "SnowPea", "SunFlower","WallNut","CherryBomb" ,"PotatoMine","ScaredyShroom"};


    //注意：每波必须要有强度为1的僵尸否则可能因为永远无法使总强度为limitPower而引发无限循环

    zombieData = { { ZombieType::NormalZombie,  1,{10,70,50,40,30,25,10} }, { ZombieType::FootballZombie, 4,{0,0,0,0,10,15,0} },
                  { ZombieType::ScreenZombie, 3,{0,0,0,10,15,15,0} },
                  { ZombieType::ConeZombie, 2, {0,30,30,30,25,25,0} }, { ZombieType::BucketZombie, 3, {0,0,20,20,20,20,0} } };


    largeWaveFlag = { 2,6 };

    waveTotWeightInit();//初始化每波总权重

}
GameLevelData_3::GameLevelData_3()
{
    dominator = new Dominator_3();//必须进行实例化
    eName = "3";
    cName = QString("Level 3-3");
    pName = { "Peashooter", "SnowPea", "SunFlower","WallNut","CherryBomb" ,"PotatoMine","ScaredyShroom"};


    //注意：每波必须要有强度为1的僵尸否则可能因为永远无法使总强度为limitPower而引发无限循环

    zombieData = { { ZombieType::NormalZombie,  1,{10,70,50,40,30,25,10} }, { ZombieType::FootballZombie, 4,{0,0,0,0,10,15,0} },
                  { ZombieType::ScreenZombie, 3,{0,0,0,10,15,15,0} },
                  { ZombieType::ConeZombie, 2, {0,30,30,30,25,25,0} }, { ZombieType::BucketZombie, 3, {0,0,20,20,20,20,0} } };


    largeWaveFlag = { 2,6 };

    waveTotWeightInit();//初始化每波总权重

}
GameLevelData *GameLevelDataFactory(const QString &eName)
{
    if (eName == "1")
        return new GameLevelData_1();
    if(eName == "2")
        return new GameLevelData_2();
    if(eName == "3")
        return new GameLevelData_3();
    return nullptr;
}
int GameLevelCount()
{
    return 3;//与 GameLevelDataFactory 中的关卡保持一致
}
void ensureGameConfig(QSettings &settings)
{
    settings.beginGroup("MapInfo");
    const bool needInitMap = settings.childKeys().isEmpty();
    settings.endGroup();
    if (needInitMap) {
        QVariantList defaultRow;
        for (int k = 0; k < 9; ++k) defaultRow << 0;
        settings.beginGroup("MapInfo");
        for (int i = 0; i < 5; ++i) {
            settings.setValue(QString("row%1").arg(i), defaultRow);
        }
        QVariantList mowerRow;
        QVariantList zombieRow;
        for (int i = 0; i < 5; ++i) {
            mowerRow << 1;
            zombieRow << i;
        }
        settings.setValue("MowerRow", mowerRow);
        settings.setValue("zombieRow", zombieRow);
        settings.setValue("MowerPower", 99999);
        settings.endGroup();
        settings.sync();
    }

    settings.beginGroup("LevelInfo");
    if (settings.childKeys().isEmpty()) {
        settings.setValue("unlockedLevel", 1);
        settings.setValue("limitLevel", GameLevelCount());
    }
    settings.endGroup();
}

