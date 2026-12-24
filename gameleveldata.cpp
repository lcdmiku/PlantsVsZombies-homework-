#include "gameleveldata.h"
#include "gamescene.h"
#include <QTimer>
#include"dominator.h"
#include"varydominator.h"

GameLevelData::GameLevelData():
    initialSun(500),
    sunProb(5),
    backgroundImage(":/res/GameRes/images/Background.jpg"),
    backgroundMusic("qrc:/res/GameRes/audio/UraniwaNi.mp3"),//必须是url
    mowerRow({ 1, 1, 1, 1, 1, 1 }),
    zombieRows({ 0, 1, 2, 3, 4 }),
    hasShovel(true),
    maxSelectedCards(8),
    waveNum(7),
    hasBossWave(true),
    bossWaveIndex(6),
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


// 前置第 1 关（1-1）：1 路草坪，仅豌豆射手，高天降阳光，Scary 大人嘴硬心软新手引导
GameLevelData_1_1::GameLevelData_1_1()
{
    dominator = new Dominator_1_1();
    eName = "1";
    cName = QString("1-1 初遇");
    pName = { "Peashooter" };
    initialSun = 150;
    sunProb = 18; // 无向日葵，调高天降阳光概率
    backgroundImage = ":/res/GameRes/images/interface/background1unsodded1.jpg";
    hasShovel = false;
    mowerRow = { 0, 0, 1, 0, 0, 0 }; // 仅中间第 2 行有草坪与小推车
    zombieRows = { 2 };
    // 仅第 2 行可种植，其余 4 行为未铺草坪的泥地
    map = {
        QList<int>(9, 1),
        QList<int>(9, 1),
        QList<int>(9, 0),
        QList<int>(9, 1),
        QList<int>(9, 1)
    };

    waveNum = 4; // 波 0 开场教学 + 波 1/2/3 三波（原版 1-1 节奏：总共 6 只普通僵尸）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 16, 26, 28, 28 };
    waveLimits = { 0, 1, 2, 3 };
    largeWaveFlag = { 3 };
    zombieData = {
        { ZombieType::NormalZombie, 1, { 0, 100, 100, 100 } }
    };
    waveTotWeightInit();

    // 通关掉落向日葵卡牌（原版 1-1 解锁语录）
    rewardPlantImg = ":/res/GameRes/images/SunFlower.png";
    rewardPlantName = QString("向日葵");
    rewardPlantDesc = QString("向日葵是你收集额外阳光必不可少的植物。为什么不多种一些呢？");
    rewardPlantCost = 50;
}

// 前置第 2 关（1-2）：3 路草坪，解锁向日葵，4 波普通僵尸，通关解锁坚果墙
GameLevelData_1_2::GameLevelData_1_2()
{
    dominator = new Dominator_1_2();
    eName = "2";
    cName = QString("1-2 三路扩建");
    pName = { "Peashooter", "SunFlower" };
    initialSun = 100;
    sunProb = 8; // 降低天降阳光，鼓励种植向日葵
    backgroundImage = ":/res/GameRes/images/interface/background1unsodded2.jpg";
    hasShovel = false;
    mowerRow = { 0, 1, 1, 1, 0, 0 }; // 中间 3 行有草坪与小推车
    zombieRows = { 1, 2, 3 };
    map = {
        QList<int>(9, 1),
        QList<int>(9, 0),
        QList<int>(9, 0),
        QList<int>(9, 0),
        QList<int>(9, 1)
    };

    waveNum = 5; // 波 0 开场 + 波 1~4 四波（原版 1-2 节奏：共 13 只普通僵尸，前期慢热方便铺向日葵）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 18, 28, 30, 32, 30 };
    waveLimits = { 0, 1, 2, 4, 6 };
    largeWaveFlag = { 4 };
    zombieData = {
        { ZombieType::NormalZombie, 1, { 0, 100, 100, 100, 100 } }
    };
    waveTotWeightInit();

    // 通关掉落坚果墙卡牌（原版 1-2 解锁语录）
    rewardPlantImg = ":/res/GameRes/images/WallNut.png";
    rewardPlantName = QString("坚果墙");
    rewardPlantDesc = QString("坚果墙拥有足以让你用来保护其他植物的坚硬外壳。");
    rewardPlantCost = 75;
}

// 前置第 3 关（1-3）：3 路草坪，解锁坚果墙与铲子，引入路障僵尸，通关解锁土豆雷
GameLevelData_1_3::GameLevelData_1_3()
{
    dominator = new Dominator_1_3();
    eName = "3";
    cName = QString("1-3 路障来袭");
    pName = { "Peashooter", "SunFlower", "WallNut" };
    initialSun = 100;
    sunProb = 8;
    backgroundImage = ":/res/GameRes/images/interface/background1unsodded2.jpg";
    hasShovel = true; // 首次开放铲子
    mowerRow = { 0, 1, 1, 1, 0, 0 };
    zombieRows = { 1, 2, 3 };
    map = {
        QList<int>(9, 1),
        QList<int>(9, 0),
        QList<int>(9, 0),
        QList<int>(9, 0),
        QList<int>(9, 1)
    };

    waveNum = 5; // 波 1 纯普通热身，波 2 起引入路障僵尸（总强度 21）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 18, 28, 32, 34, 34 };
    waveLimits = { 0, 2, 4, 6, 9 };
    largeWaveFlag = { 4 };
    zombieData = {
        { ZombieType::NormalZombie, 1, { 0, 100, 70, 60, 55 } },
        { ZombieType::ConeZombie,   2, { 0,   0, 30, 40, 45 } }
    };
    waveTotWeightInit();

    // 通关掉落土豆雷卡牌（原版 1-3 解锁语录）
    rewardPlantImg = ":/res/GameRes/images/PotatoMine.png";
    rewardPlantName = QString("土豆雷");
    rewardPlantDesc = QString("土豆雷具有强大的威力，但是他们需要点时间来武装自己。你应把他们种在僵尸前进的路上，当他们一被接触就会发生爆炸。");
    rewardPlantCost = 25;
}

// 前置第 4 关（1-4）：5 路草坪全开，解锁土豆雷，前期低阳光突出 25 阳光土豆雷价值，通关解锁樱桃炸弹
GameLevelData_1_4::GameLevelData_1_4()
{
    dominator = new Dominator_1_4();
    eName = "4";
    cName = QString("1-4 五路开荒");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine" };
    initialSun = 50; // 原版标准开局：前期阳光紧，突出 25 阳光土豆雷稳前期的作用
    sunProb = 7;
    backgroundImage = ":/res/GameRes/images/interface/background1.jpg";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 }; // 5 路全开
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 波 0 开场 + 波 1~5 五波，前期出怪慢给足土豆雷武装与发育时间（总强度 27）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 18, 28, 30, 32, 34, 34 };
    waveLimits = { 0, 2, 3, 5, 7, 10 };
    largeWaveFlag = { 5 };
    zombieData = {
        { ZombieType::NormalZombie, 1, { 0, 80, 65, 60, 55, 50 } },
        { ZombieType::ConeZombie,   2, { 0, 20, 35, 40, 45, 50 } }
    };
    waveTotWeightInit();

    // 通关掉落樱桃炸弹卡牌（原版经典语录）
    rewardPlantImg = ":/res/GameRes/images/CherryBomb.png";
    rewardPlantName = QString("樱桃炸弹");
    rewardPlantDesc = QString("樱桃炸弹能够炸飞一片区域内的所有僵尸。他们的引线很短，所以，把他们种在离僵尸近一些的位置。");
    rewardPlantCost = 200;
}

// 前置第 5 关（1-5）：5 路草坪，解锁樱桃炸弹，引入铁桶僵尸，双大波突出樱桃炸弹清场价值，通关解锁寒冰射手
GameLevelData_1_5::GameLevelData_1_5()
{
    dominator = new Dominator_1_5();
    eName = "5";
    cName = QString("1-5 铁桶狂潮");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb" };
    initialSun = 50;
    sunProb = 7;
    backgroundImage = ":/res/GameRes/images/interface/background1.jpg";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 波 1 仅普通+路障，波 2 起引入铁桶，波 3 / 波 5 双大波（总强度 42）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 18, 28, 32, 36, 34, 36 };
    waveLimits = { 0, 2, 5, 9, 11, 15 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie, 1, { 0, 70, 55, 45, 45, 40 } },
        { ZombieType::ConeZombie,   2, { 0, 30, 30, 35, 35, 35 } },
        { ZombieType::BucketZombie, 3, { 0,  0, 15, 20, 20, 25 } }
    };
    waveTotWeightInit();

    // 通关掉落寒冰射手卡牌（原版经典语录）
    rewardPlantImg = ":/res/GameRes/images/SnowPea.png";
    rewardPlantName = QString("寒冰射手");
    rewardPlantDesc = QString("寒冰射手会发射寒冰豌豆来攻击敌人，并具有减速效果。");
    rewardPlantCost = 175;
}

// 前置第 6 关（1-6）：5 路全开，6 植物齐备，解锁寒冰射手对抗铁栅门与高速橄榄球僵尸，考前最终热身
GameLevelData_1_6::GameLevelData_1_6()
{
    dominator = new Dominator_1_6();
    eName = "6";
    cName = QString("1-6 寒冰突击");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea" };
    initialSun = 50;
    sunProb = 7;
    backgroundImage = ":/res/GameRes/images/interface/background1.jpg";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 波 2 起引入铁栅门僵尸（橄榄球留到 1-7 末波再登场，平滑难度，总强度 51）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 18, 28, 34, 36, 36, 38 };
    waveLimits = { 0, 3, 6, 11, 13, 18 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie, 1, { 0, 65, 45, 35, 35, 30 } },
        { ZombieType::ConeZombie,   2, { 0, 35, 30, 30, 25, 25 } },
        { ZombieType::BucketZombie, 3, { 0,  0, 10, 15, 20, 20 } },
        { ZombieType::ScreenZombie, 3, { 0,  0, 15, 20, 20, 25 } }
    };
    waveTotWeightInit();

    // 通关掉落大嘴花卡牌（原版经典语录）
    rewardPlantImg = ":/res/GameRes/images/Chomper.png";
    rewardPlantName = QString("大嘴花");
    rewardPlantDesc = QString("大嘴花可以一口吞掉一整只僵尸，但是他们消化僵尸的时候很脆弱。");
    rewardPlantCost = 150;
}

// 前置第 7 关（1-7）：5 路全开，解锁大嘴花（7 选 6 选卡策略），大量铁桶/铁门/橄榄球突出大嘴花无视护甲一口吞的价值
GameLevelData_1_7::GameLevelData_1_7()
{
    dominator = new Dominator_1_7();
    eName = "7";
    cName = QString("1-7 大嘴盛宴");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper" };
    initialSun = 50;
    sunProb = 7;
    backgroundImage = ":/res/GameRes/images/interface/background1.jpg";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 铁桶+铁栅门为主，波 4~5 首次引入橄榄球僵尸，大嘴花一口吞（总强度 63）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 18, 28, 34, 38, 38, 40 };
    waveLimits = { 0, 4, 8, 13, 16, 22 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,   1, { 0, 50, 35, 25, 25, 20 } },
        { ZombieType::ConeZombie,     2, { 0, 35, 30, 25, 20, 20 } },
        { ZombieType::BucketZombie,   3, { 0, 15, 20, 25, 25, 25 } },
        { ZombieType::ScreenZombie,   3, { 0,  0, 15, 25, 20, 20 } },
        { ZombieType::FootballZombie, 4, { 0,  0,  0,  0, 10, 15 } }
    };
    waveTotWeightInit();

    // 通关掉落双发射手卡牌（原版经典语录）
    rewardPlantImg = ":/res/GameRes/images/Repeater.png";
    rewardPlantName = QString("双发射手");
    rewardPlantDesc = QString("双发射手可以一次发射两颗豌豆。");
    rewardPlantCost = 200;
}

// 前置第 8 关（1-8）：白天全套 8 植物齐备，解锁双发射手，高密度重甲双大波突出一格双倍火力的爽感
GameLevelData_1_8::GameLevelData_1_8()
{
    dominator = new Dominator_1_8();
    eName = "8";
    cName = QString("1-8 双倍火力");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper", "Repeater" };
    initialSun = 50;
    sunProb = 7;
    backgroundImage = ":/res/GameRes/images/interface/background1.jpg";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 全 5 种常规僵尸双大波收官，自然衔接考核 1（总强度 77）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 18, 30, 34, 38, 38, 40 };
    waveLimits = { 0, 5, 10, 16, 20, 26 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,   1, { 0, 40, 25, 20, 20, 15 } },
        { ZombieType::ConeZombie,     2, { 0, 35, 25, 20, 15, 15 } },
        { ZombieType::BucketZombie,   3, { 0, 15, 20, 25, 25, 25 } },
        { ZombieType::ScreenZombie,   3, { 0, 10, 20, 20, 20, 25 } },
        { ZombieType::FootballZombie, 4, { 0,  0, 10, 15, 20, 20 } }
    };
    waveTotWeightInit();

    // 原版 1-8 通关掉落小喷菇卡牌，引出黑夜草坪章节
    rewardPlantImg = ":/res/GameRes/images/PuffShroom.png";
    rewardPlantName = QString("小喷菇");
    rewardPlantDesc = QString("小喷菇是免费的，但是射程很近。");
    rewardPlantCost = 0;
}

// 黑夜第 1 关（2-1）：黑夜草坪，天上不掉阳光 (sunProb=0)，0 阳光小喷菇免费撑前期，通关解锁阳光菇
GameLevelData_2_1::GameLevelData_2_1()
{
    dominator = new Dominator_2_1();
    eName = "9";
    cName = QString("2-1 暗夜初临");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper", "Repeater", "PuffShroom" };
    initialSun = 50;
    sunProb = 0; // 黑夜核心机制：天上不再掉落阳光！
    backgroundImage = ":/res/GameRes/images/interface/background2.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/Look_up_at_the_Sky.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 5; // 波 0 开场 + 波 1~4 四波（原版 2-1 节奏：普通 + 路障，总强度 24）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 18, 28, 32, 34, 34 };
    waveLimits = { 0, 2, 4, 7, 11 };
    largeWaveFlag = { 4 };
    zombieData = {
        { ZombieType::NormalZombie, 1, { 0, 85, 70, 60, 55 } },
        { ZombieType::ConeZombie,   2, { 0, 15, 30, 40, 45 } }
    };
    waveTotWeightInit();

    // 通关掉落阳光菇卡牌（原版 2-1 经典语录）
    rewardPlantImg = ":/res/GameRes/images/SunShroom.png";
    rewardPlantName = QString("阳光菇");
    rewardPlantDesc = QString("阳光菇开始时只提供少量阳光，稍后即会恢复正常。");
    rewardPlantCost = 25;
}

// 黑夜第 2 关（2-2）：解锁 25 阳光阳光菇，开局直接种两棵快速起经济，对抗路障与铁桶，通关解锁大喷菇
GameLevelData_2_2::GameLevelData_2_2()
{
    dominator = new Dominator_2_2();
    eName = "10";
    cName = QString("2-2 菌光初现");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper", "Repeater", "PuffShroom", "SunShroom" };
    initialSun = 50;
    sunProb = 0; // 黑夜无天降阳光
    backgroundImage = ":/res/GameRes/images/interface/background2.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/Look_up_at_the_Sky.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 波 0 开场 + 波 1~5 五波，波 3 / 波 5 双大波（总强度 42）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 18, 28, 32, 36, 36, 38 };
    waveLimits = { 0, 2, 5, 9, 11, 15 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie, 1, { 0, 70, 55, 45, 45, 40 } },
        { ZombieType::ConeZombie,   2, { 0, 30, 30, 35, 35, 35 } },
        { ZombieType::BucketZombie, 3, { 0,  0, 15, 20, 20, 25 } }
    };
    waveTotWeightInit();

    // 通关掉落大喷菇卡牌（原版 2-2 经典语录）
    rewardPlantImg = ":/res/GameRes/images/FumeShroom.png";
    rewardPlantName = QString("大喷菇");
    rewardPlantDesc = QString("大喷菇喷出的臭气可以穿透铁丝网门。");
    rewardPlantCost = 75;
}

// 黑夜第 3 关（2-3）：解锁大喷菇，大量铁栅门僵尸成群进攻，突出穿透群攻价值，通关解锁胆小菇
GameLevelData_2_3::GameLevelData_2_3()
{
    dominator = new Dominator_2_3();
    eName = "11";
    cName = QString("2-3 毒雾穿透");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper", "Repeater", "PuffShroom", "SunShroom", "FumeShroom" };
    initialSun = 50;
    sunProb = 0; // 黑夜无天降阳光
    backgroundImage = ":/res/GameRes/images/interface/background2.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/Look_up_at_the_Sky.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 波 0 开场 + 波 1~5 五波，波 3 / 波 5 双大波（铁栅门为主力，总强度 57）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 18, 28, 34, 38, 36, 40 };
    waveLimits = { 0, 3, 7, 12, 15, 20 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie, 1, { 0, 55, 35, 25, 25, 20 } },
        { ZombieType::ConeZombie,   2, { 0, 30, 25, 25, 20, 20 } },
        { ZombieType::BucketZombie, 3, { 0,  0, 10, 15, 20, 20 } },
        { ZombieType::ScreenZombie, 3, { 0, 15, 30, 35, 35, 40 } }
    };
    waveTotWeightInit();

    // 通关掉落胆小菇卡牌（原版经典语录，正是 Scary 大人的原型！）
    rewardPlantImg = ":/res/GameRes/images/ScaredyShroom.png";
    rewardPlantName = QString("胆小菇");
    rewardPlantDesc = QString("胆小菇是一名远程射手，敌人接近后会躲起来。");
    rewardPlantCost = 50;
}

// 黑夜第 4 关（2-4）：胆小菇主场（Scary 大人原型！），50 阳光低费高伤远程狙击 + 前排坚果护航，通关解锁寒冰菇
GameLevelData_2_4::GameLevelData_2_4()
{
    dominator = new Dominator_2_4();
    eName = "12";
    cName = QString("2-4 胆小狙击");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper", "Repeater", "PuffShroom", "SunShroom", "FumeShroom", "ScaredyShroom" };
    initialSun = 50;
    sunProb = 0; // 黑夜无天降阳光
    backgroundImage = ":/res/GameRes/images/interface/background2.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/Look_up_at_the_Sky.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 波 0 开场 + 波 1~5 五波，波 3 / 波 5 双大波（总强度 63）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 18, 28, 34, 38, 38, 40 };
    waveLimits = { 0, 4, 8, 13, 16, 22 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,   1, { 0, 45, 30, 25, 20, 15 } },
        { ZombieType::ConeZombie,     2, { 0, 35, 30, 20, 20, 20 } },
        { ZombieType::BucketZombie,   3, { 0, 10, 20, 25, 25, 25 } },
        { ZombieType::ScreenZombie,   3, { 0, 10, 20, 25, 25, 25 } },
        { ZombieType::FootballZombie, 4, { 0,  0,  0,  5, 10, 15 } }
    };
    waveTotWeightInit();

    // 通关掉落寒冰菇卡牌（原版经典语录）
    rewardPlantImg = ":/res/GameRes/images/IceShroom.png";
    rewardPlantName = QString("寒冰菇");
    rewardPlantDesc = QString("寒冰菇可以在短时间内冻结草坪上所有的僵尸。");
    rewardPlantCost = 75;
}

// 黑夜第 5 关（2-5）：解锁寒冰菇，高速橄榄球+重甲双大波突出全屏冻结控场价值，通关解锁毁灭菇
GameLevelData_2_5::GameLevelData_2_5()
{
    dominator = new Dominator_2_5();
    eName = "13";
    cName = QString("2-5 极寒冻结");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper", "Repeater", "PuffShroom", "SunShroom", "FumeShroom", "ScaredyShroom", "IceShroom" };
    initialSun = 50;
    sunProb = 0; // 黑夜无天降阳光
    backgroundImage = ":/res/GameRes/images/interface/background2.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/Look_up_at_the_Sky.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 波 0 开场 + 波 1~5 五波，波 3 / 波 5 双大波（总强度 71）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 18, 28, 34, 38, 38, 40 };
    waveLimits = { 0, 4, 9, 15, 18, 25 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,   1, { 0, 40, 25, 20, 15, 15 } },
        { ZombieType::ConeZombie,     2, { 0, 35, 25, 20, 20, 15 } },
        { ZombieType::BucketZombie,   3, { 0, 15, 20, 20, 20, 25 } },
        { ZombieType::ScreenZombie,   3, { 0, 10, 20, 20, 25, 20 } },
        { ZombieType::FootballZombie, 4, { 0,  0, 10, 20, 20, 25 } }
    };
    waveTotWeightInit();

    // 通关掉落毁灭菇卡牌（原版经典语录）
    rewardPlantImg = ":/res/GameRes/images/DoomShroom.png";
    rewardPlantName = QString("毁灭菇");
    rewardPlantDesc = QString("毁灭菇可以摧毁大范围的僵尸，并留下一个不能种植物的大弹坑。");
    rewardPlantCost = 125;
}

// 黑夜第 6 关（2-6）：黑夜收官核爆战，全 14 种植物齐备，解锁毁灭菇清屏重甲大波，通关掉落黑夜毕业金奖杯
GameLevelData_2_6::GameLevelData_2_6()
{
    dominator = new Dominator_2_6();
    eName = "14";
    cName = QString("2-6 终焉核爆");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper", "Repeater",
              "PuffShroom", "SunShroom", "FumeShroom", "ScaredyShroom", "IceShroom", "DoomShroom" };
    initialSun = 75;
    sunProb = 0; // 黑夜无天降阳光
    backgroundImage = ":/res/GameRes/images/interface/background2.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/Look_up_at_the_Sky.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 波 0 开场 + 波 1~5 五波，波 3 / 波 5 双大波高潮（总强度 88）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 18, 28, 34, 38, 38, 42 };
    waveLimits = { 0, 5, 11, 18, 22, 32 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,   1, { 0, 35, 20, 15, 15, 10 } },
        { ZombieType::ConeZombie,     2, { 0, 30, 20, 20, 15, 15 } },
        { ZombieType::BucketZombie,   3, { 0, 20, 25, 25, 25, 25 } },
        { ZombieType::ScreenZombie,   3, { 0, 15, 20, 20, 20, 25 } },
        { ZombieType::FootballZombie, 4, { 0,  0, 15, 20, 25, 25 } }
    };
    waveTotWeightInit();
    // 黑夜章节圆满收官：通关掉落金奖杯，无缝进入最终 3 个考核 Boss 关
}

GameLevelData_1::GameLevelData_1()
{
    dominator = new Dominator();//必须进行实例化
    eName = "15";
    cName = QString("考核 1");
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
    eName = "16";
    cName = QString("考核 2");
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
    eName = "17";
    cName = QString("考核 3");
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
        return new GameLevelData_1_1();
    if (eName == "2")
        return new GameLevelData_1_2();
    if (eName == "3")
        return new GameLevelData_1_3();
    if (eName == "4")
        return new GameLevelData_1_4();
    if (eName == "5")
        return new GameLevelData_1_5();
    if (eName == "6")
        return new GameLevelData_1_6();
    if (eName == "7")
        return new GameLevelData_1_7();
    if (eName == "8")
        return new GameLevelData_1_8();
    if (eName == "9")
        return new GameLevelData_2_1();
    if (eName == "10")
        return new GameLevelData_2_2();
    if (eName == "11")
        return new GameLevelData_2_3();
    if (eName == "12")
        return new GameLevelData_2_4();
    if (eName == "13")
        return new GameLevelData_2_5();
    if (eName == "14")
        return new GameLevelData_2_6();
    if (eName == "15")
        return new GameLevelData_1();
    if (eName == "16")
        return new GameLevelData_2();
    if (eName == "17")
        return new GameLevelData_3();
    return nullptr;
}
QVector<LevelMeta> GameLevelList()
{
    return {
        { "1",  "1-1 初遇",     ":/res/GameRes/images/interface/level_1_1.png", 0 },
        { "2",  "1-2 三路扩建", ":/res/GameRes/images/interface/level_1_2.png", 0 },
        { "3",  "1-3 路障来袭", ":/res/GameRes/images/interface/level_1_3.png", 0 },
        { "4",  "1-4 五路开荒", ":/res/GameRes/images/interface/level_1_4.png", 0 },
        { "5",  "1-5 铁桶狂潮", ":/res/GameRes/images/interface/level_1_5.png", 0 },
        { "6",  "1-6 寒冰突击", ":/res/GameRes/images/interface/level_1_6.png", 0 },
        { "7",  "1-7 大嘴盛宴", ":/res/GameRes/images/interface/level_1_7.png", 0 },
        { "8",  "1-8 双倍火力", ":/res/GameRes/images/interface/level_1_8.png", 0 },
        { "9",  "2-1 暗夜初临", ":/res/GameRes/images/interface/level_2_1.png", 1 },
        { "10", "2-2 菌光初现", ":/res/GameRes/images/interface/level_2_2.png", 1 },
        { "11", "2-3 毒雾穿透", ":/res/GameRes/images/interface/level_2_3.png", 1 },
        { "12", "2-4 胆小狙击", ":/res/GameRes/images/interface/level_2_4.png", 1 },
        { "13", "2-5 极寒冻结", ":/res/GameRes/images/interface/level_2_5.png", 1 },
        { "14", "2-6 终焉核爆", ":/res/GameRes/images/interface/level_2_6.png", 1 },
        { "15", "考核 1",       ":/res/GameRes/images/interface/baolingqiu.png", 2 },
        { "16", "考核 2",       ":/res/GameRes/images/interface/kaotianchifan.png", 2 },
        { "17", "考核 3",       ":/res/GameRes/images/interface/luanzanggang.png", 2 },
    };
}
int GameLevelCount()
{
    return GameLevelList().size();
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
    if (kDevUnlockAllLevels) {
        // 开发期默认全部关卡已通关解锁
        settings.setValue("unlockedLevel", GameLevelCount());
        settings.setValue("limitLevel", GameLevelCount());
    } else {
        if (!settings.contains("unlockedLevel")) {
            settings.setValue("unlockedLevel", 1);
        }
        settings.setValue("limitLevel", GameLevelCount());
    }
    settings.endGroup();
}

