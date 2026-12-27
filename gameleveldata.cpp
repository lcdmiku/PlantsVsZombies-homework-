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
void GameLevelData::expandToTwoFlagPacing(){
    // 原版 2 面旗 10 波节奏（波 0 开场发育 + 波 1~9 共 9 波，波 5 / 波 9 双大波，总时长约 5 分 26 秒）
    // 让玩家有充足的中盘时间构建出完整心仪阵容，再在最终大波中火力全开清屏
    const QList<int> srcLimits = waveLimits;
    if (srcLimits.size() != 6) return;

    const int w1 = srcLimits[1];
    const int w2 = srcLimits[2];
    const int w3 = srcLimits[3];
    const int w4 = srcLimits[4];
    const int w5 = srcLimits[5];

    // 10 波映射自原 6 波模板的权重索引：0->0, 1->1, 2->1, 3->2, 4->2, 5->3(大波1), 6->4, 7->4, 8->4, 9->5(大波2)
    static const int kSrcIdx[10] = { 0, 1, 1, 2, 2, 3, 4, 4, 4, 5 };

    waveNum = 10;
    waveDuration = { 20, 28, 30, 32, 32, 38, 34, 34, 36, 42 };
    waveLimits = {
        0,
        qMax(1, w1 - 1),
        w1,
        w2,
        w2 + 1,
        w3,
        qMax(w2, w4 - 2),
        w4,
        w4 + 2,
        w5 + 3
    };
    largeWaveFlag = { 5, 9 };
    waveTotWeight = QList<int>(waveNum, 0);

    for (ZombieData &zd : zombieData) {
        if (zd.waveWeight.size() == 6) {
            QList<int> expanded;
            expanded.reserve(10);
            for (int i = 0; i < 10; ++i) {
                expanded.append(zd.waveWeight[kSrcIdx[i]]);
            }
            zd.waveWeight = expanded;
        }
    }
}

void GameLevelData::waveTotWeightInit(){
    // 1-6 及之后的全部双旗主力冒险关（非考核 Boss 关）自动展开为原版 10 波双旗长流程
    if (!hasBossWave && waveNum == 6 && largeWaveFlag == QList<int>({3, 5}) && eName.toInt() >= 6) {
        expandToTwoFlagPacing();
    }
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
    initialSun = 75;
    sunProb = 10;
    backgroundImage = ":/res/GameRes/images/interface/background1.jpg";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 原版 1-6 节奏：波 1 仅普通+路障安心发育，波 2 起引入铁栅门/铁桶（总强度 34）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 38, 38, 40 };
    waveLimits = { 0, 2, 4, 7, 9, 12 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie, 1, { 0, 75, 55, 45, 40, 35 } },
        { ZombieType::ConeZombie,   2, { 0, 25, 30, 30, 30, 30 } },
        { ZombieType::BucketZombie, 3, { 0,  0,  5, 10, 15, 15 } },
        { ZombieType::ScreenZombie, 3, { 0,  0, 10, 15, 15, 20 } }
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
    initialSun = 75;
    sunProb = 10;
    backgroundImage = ":/res/GameRes/images/interface/background1.jpg";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 波 1 仅普通+路障发育，波 4~5 少量橄榄球给大嘴花一口吞（总强度 39）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 38, 38, 40 };
    waveLimits = { 0, 2, 5, 8, 10, 14 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,   1, { 0, 70, 50, 40, 35, 30 } },
        { ZombieType::ConeZombie,     2, { 0, 30, 30, 25, 25, 25 } },
        { ZombieType::BucketZombie,   3, { 0,  0, 10, 20, 20, 20 } },
        { ZombieType::ScreenZombie,   3, { 0,  0, 10, 15, 15, 15 } },
        { ZombieType::FootballZombie, 4, { 0,  0,  0,  0,  5, 10 } }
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
    initialSun = 100;
    sunProb = 11;
    backgroundImage = ":/res/GameRes/images/interface/background1.jpg";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 白天收官双大波，前期平稳发育，中后期展示双发射手火力（总强度 45）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 38, 38, 42 };
    waveLimits = { 0, 3, 5, 9, 12, 16 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,   1, { 0, 65, 45, 35, 30, 25 } },
        { ZombieType::ConeZombie,     2, { 0, 35, 30, 25, 25, 25 } },
        { ZombieType::BucketZombie,   3, { 0,  0, 15, 20, 20, 20 } },
        { ZombieType::ScreenZombie,   3, { 0,  0, 10, 15, 15, 15 } },
        { ZombieType::FootballZombie, 4, { 0,  0,  0,  5, 10, 15 } }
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
    initialSun = 75;
    sunProb = 0; // 黑夜核心机制：天上不再掉落阳光！
    backgroundImage = ":/res/GameRes/images/interface/background2.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/Look_up_at_the_Sky.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 5; // 原版 2-1 节奏：新章节回调，普通 + 路障（总强度 18）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 30, 32, 34, 36 };
    waveLimits = { 0, 2, 3, 5, 8 };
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
    initialSun = 75;
    sunProb = 0; // 黑夜无天降阳光
    backgroundImage = ":/res/GameRes/images/interface/background2.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/Look_up_at_the_Sky.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 波 1 仅普通+路障，波 2 起零星铁桶（总强度 31）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 36, 36, 38 };
    waveLimits = { 0, 2, 4, 6, 8, 11 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie, 1, { 0, 75, 60, 50, 45, 40 } },
        { ZombieType::ConeZombie,   2, { 0, 25, 30, 35, 35, 35 } },
        { ZombieType::BucketZombie, 3, { 0,  0, 10, 15, 20, 25 } }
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
    initialSun = 100;
    sunProb = 0; // 黑夜无天降阳光
    backgroundImage = ":/res/GameRes/images/interface/background2.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/Look_up_at_the_Sky.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 波 1 无铁门安心发育，波 2 起上铁栅门给大喷菇穿透（总强度 35）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 38, 38, 40 };
    waveLimits = { 0, 2, 4, 7, 9, 13 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie, 1, { 0, 70, 45, 35, 30, 25 } },
        { ZombieType::ConeZombie,   2, { 0, 30, 25, 25, 20, 20 } },
        { ZombieType::BucketZombie, 3, { 0,  0,  5, 10, 15, 15 } },
        { ZombieType::ScreenZombie, 3, { 0,  0, 25, 30, 35, 40 } }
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
    initialSun = 100;
    sunProb = 0; // 黑夜无天降阳光
    backgroundImage = ":/res/GameRes/images/interface/background2.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/Look_up_at_the_Sky.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 波 1 仅普通+路障，中后期平滑递增（总强度 39）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 38, 38, 40 };
    waveLimits = { 0, 2, 5, 8, 10, 14 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,   1, { 0, 70, 45, 35, 30, 25 } },
        { ZombieType::ConeZombie,     2, { 0, 30, 30, 25, 25, 25 } },
        { ZombieType::BucketZombie,   3, { 0,  0, 15, 20, 20, 20 } },
        { ZombieType::ScreenZombie,   3, { 0,  0, 10, 15, 20, 20 } },
        { ZombieType::FootballZombie, 4, { 0,  0,  0,  5,  5, 10 } }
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
    initialSun = 100;
    sunProb = 0; // 黑夜无天降阳光
    backgroundImage = ":/res/GameRes/images/interface/background2.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/Look_up_at_the_Sky.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 波 1 仅普通+路障，大波配寒冰菇控场（总强度 43）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 38, 38, 40 };
    waveLimits = { 0, 3, 5, 9, 11, 15 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,   1, { 0, 65, 45, 35, 30, 25 } },
        { ZombieType::ConeZombie,     2, { 0, 35, 30, 25, 25, 20 } },
        { ZombieType::BucketZombie,   3, { 0,  0, 15, 20, 20, 20 } },
        { ZombieType::ScreenZombie,   3, { 0,  0, 10, 15, 15, 20 } },
        { ZombieType::FootballZombie, 4, { 0,  0,  0,  5, 10, 15 } }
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
    initialSun = 125;
    sunProb = 0; // 黑夜无天降阳光
    backgroundImage = ":/res/GameRes/images/interface/background2.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/Look_up_at_the_Sky.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 黑夜收官核爆战：前期平稳，大波爽快清屏（总强度 50）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 38, 38, 42 };
    waveLimits = { 0, 3, 6, 10, 13, 18 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,   1, { 0, 65, 40, 30, 25, 20 } },
        { ZombieType::ConeZombie,     2, { 0, 35, 30, 25, 20, 20 } },
        { ZombieType::BucketZombie,   3, { 0,  0, 15, 20, 25, 25 } },
        { ZombieType::ScreenZombie,   3, { 0,  0, 10, 15, 15, 20 } },
        { ZombieType::FootballZombie, 4, { 0,  0,  5, 10, 15, 15 } }
    };
    waveTotWeightInit();

    // 通关掉落窝瓜卡牌（原版经典语录），衔接第三章进阶草坪 3-1
    rewardPlantImg = ":/res/GameRes/images/Squash.png";
    rewardPlantName = QString("窝瓜");
    rewardPlantDesc = QString("窝瓜会压扁第一个接近它的僵尸。");
    rewardPlantCost = 50;
}

// 进阶草坪第 1 关（3-1）：50 阳光窝瓜秒杀重甲实战，通关解锁三线射手
GameLevelData_3_1::GameLevelData_3_1()
{
    dominator = new Dominator_3_1();
    eName = "15";
    cName = QString("3-1 窝瓜重击");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper", "Repeater",
              "PuffShroom", "SunShroom", "FumeShroom", "ScaredyShroom", "IceShroom", "DoomShroom", "Squash" };
    initialSun = 100;
    sunProb = 12;
    backgroundImage = ":/res/GameRes/images/interface/background1.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/UraniwaNi.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 第三章开篇回调：波 1 安心种向日葵，波 2 起零星铁桶/橄榄球给窝瓜砸（总强度 39）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 38, 38, 42 };
    waveLimits = { 0, 2, 5, 8, 10, 14 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,   1, { 0, 70, 45, 35, 30, 25 } },
        { ZombieType::ConeZombie,     2, { 0, 30, 25, 25, 25, 20 } },
        { ZombieType::BucketZombie,   3, { 0,  0, 15, 20, 20, 25 } },
        { ZombieType::ScreenZombie,   3, { 0,  0,  5, 10, 10, 15 } },
        { ZombieType::FootballZombie, 4, { 0,  0, 10, 10, 15, 15 } }
    };
    waveTotWeightInit();

    // 通关掉落三线射手卡牌（原版经典语录）
    rewardPlantImg = ":/res/GameRes/images/Threepeater.png";
    rewardPlantName = QString("三线射手");
    rewardPlantDesc = QString("三线射手可以在三条线上同时射出豌豆。");
    rewardPlantCost = 325;
}

// 进阶草坪第 2 关（3-2）：三线射手多路火力覆盖实战，通关解锁火爆辣椒
GameLevelData_3_2::GameLevelData_3_2()
{
    dominator = new Dominator_3_2();
    eName = "16";
    cName = QString("3-2 三线齐发");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper", "Repeater",
              "PuffShroom", "SunShroom", "FumeShroom", "ScaredyShroom", "IceShroom", "DoomShroom", "Squash", "Threepeater" };
    initialSun = 125;
    sunProb = 14;
    backgroundImage = ":/res/GameRes/images/interface/background1.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/UraniwaNi.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 前期从容攒钱买三线射手，中后期多路齐压（总强度 42）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 38, 38, 42 };
    waveLimits = { 0, 2, 5, 9, 11, 15 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,   1, { 0, 65, 45, 35, 30, 25 } },
        { ZombieType::ConeZombie,     2, { 0, 35, 30, 25, 25, 20 } },
        { ZombieType::BucketZombie,   3, { 0,  0, 15, 20, 20, 25 } },
        { ZombieType::ScreenZombie,   3, { 0,  0, 10, 15, 15, 15 } },
        { ZombieType::FootballZombie, 4, { 0,  0,  0,  5, 10, 15 } }
    };
    waveTotWeightInit();

    // 通关掉落火爆辣椒卡牌（原版经典语录）
    rewardPlantImg = ":/res/GameRes/images/Jalapeno.png";
    rewardPlantName = QString("火爆辣椒");
    rewardPlantDesc = QString("火爆辣椒能够摧毁一整条线上的僵尸。");
    rewardPlantCost = 125;
}

// 进阶草坪第 3 关（3-3）：火爆辣椒整行焚烧救场实战，通关解锁火炬树桩
GameLevelData_3_3::GameLevelData_3_3()
{
    dominator = new Dominator_3_3();
    eName = "17";
    cName = QString("3-3 烈焰清行");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper", "Repeater",
              "PuffShroom", "SunShroom", "FumeShroom", "ScaredyShroom", "IceShroom", "DoomShroom", "Squash", "Threepeater", "Jalapeno" };
    initialSun = 125;
    sunProb = 13;
    backgroundImage = ":/res/GameRes/images/interface/background1.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/UraniwaNi.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 波 1 平稳起步，大波留给火爆辣椒清行（总强度 47）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 38, 38, 42 };
    waveLimits = { 0, 3, 6, 10, 12, 16 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,   1, { 0, 65, 40, 30, 25, 20 } },
        { ZombieType::ConeZombie,     2, { 0, 35, 30, 25, 25, 20 } },
        { ZombieType::BucketZombie,   3, { 0,  0, 15, 20, 20, 25 } },
        { ZombieType::ScreenZombie,   3, { 0,  0, 10, 15, 15, 20 } },
        { ZombieType::FootballZombie, 4, { 0,  0,  5, 10, 15, 15 } }
    };
    waveTotWeightInit();

    // 通关掉落火炬树桩卡牌（原版经典语录）
    rewardPlantImg = ":/res/GameRes/images/Torchwood.png";
    rewardPlantName = QString("火炬树桩");
    rewardPlantDesc = QString("穿过火炬树桩的豌豆将变成火球，造成两倍伤害。");
    rewardPlantCost = 175;
}

// 进阶草坪第 4 关（3-4）：火炬树桩 + 豌豆/双发/三线火球组合实战，通关解锁地刺
GameLevelData_3_4::GameLevelData_3_4()
{
    dominator = new Dominator_3_4();
    eName = "18";
    cName = QString("3-4 烈火豌豆");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper", "Repeater",
              "PuffShroom", "SunShroom", "FumeShroom", "ScaredyShroom", "IceShroom", "DoomShroom", "Squash",
              "Threepeater", "Jalapeno", "Torchwood" };
    initialSun = 125;
    sunProb = 13;
    backgroundImage = ":/res/GameRes/images/interface/background1.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/UraniwaNi.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 波 1 平稳发育，中后期尽享火球溅射（总强度 49）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 38, 38, 42 };
    waveLimits = { 0, 3, 6, 10, 13, 17 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,   1, { 0, 65, 40, 30, 25, 20 } },
        { ZombieType::ConeZombie,     2, { 0, 35, 30, 25, 20, 20 } },
        { ZombieType::BucketZombie,   3, { 0,  0, 15, 20, 25, 25 } },
        { ZombieType::ScreenZombie,   3, { 0,  0, 10, 15, 15, 15 } },
        { ZombieType::FootballZombie, 4, { 0,  0,  5, 10, 15, 20 } }
    };
    waveTotWeightInit();

    // 通关掉落地刺卡牌（原版经典语录）
    rewardPlantImg = ":/res/GameRes/images/Spikeweed.png";
    rewardPlantName = QString("地刺");
    rewardPlantDesc = QString("地刺可以扎破轮胎，并对踩到它的僵尸造成伤害。");
    rewardPlantCost = 100;
}

// 进阶草坪第 5 关（3-5）：地刺 + 坚果荆棘陷阱实战，通关解锁高坚果
GameLevelData_3_5::GameLevelData_3_5()
{
    dominator = new Dominator_3_5();
    eName = "19";
    cName = QString("3-5 荆棘陷阱");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper", "Repeater",
              "PuffShroom", "SunShroom", "FumeShroom", "ScaredyShroom", "IceShroom", "DoomShroom", "Squash",
              "Threepeater", "Jalapeno", "Torchwood", "Spikeweed" };
    initialSun = 125;
    sunProb = 13;
    backgroundImage = ":/res/GameRes/images/interface/background1.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/UraniwaNi.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 波 1 平稳发育，中后期铁门与铁桶给地刺扎脚（总强度 51）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 38, 38, 42 };
    waveLimits = { 0, 3, 6, 11, 13, 18 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,   1, { 0, 65, 40, 30, 25, 20 } },
        { ZombieType::ConeZombie,     2, { 0, 35, 25, 20, 20, 15 } },
        { ZombieType::BucketZombie,   3, { 0,  0, 15, 20, 20, 25 } },
        { ZombieType::ScreenZombie,   3, { 0,  0, 15, 20, 20, 25 } },
        { ZombieType::FootballZombie, 4, { 0,  0,  5, 10, 15, 15 } }
    };
    waveTotWeightInit();

    // 通关掉落高坚果卡牌（原版经典语录）
    rewardPlantImg = ":/res/GameRes/images/TallNut.png";
    rewardPlantName = QString("高坚果");
    rewardPlantDesc = QString("高坚果是重型壁垒植物，而且不会被跳过。");
    rewardPlantCost = 125;
}

// 进阶草坪第 6 关（3-6）：高坚果铜墙铁壁抗橄榄球冲锋实战，通关解锁杨桃
GameLevelData_3_6::GameLevelData_3_6()
{
    dominator = new Dominator_3_6();
    eName = "20";
    cName = QString("3-6 铜墙铁壁");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper", "Repeater",
              "PuffShroom", "SunShroom", "FumeShroom", "ScaredyShroom", "IceShroom", "DoomShroom", "Squash",
              "Threepeater", "Jalapeno", "Torchwood", "Spikeweed", "TallNut" };
    initialSun = 125;
    sunProb = 13;
    backgroundImage = ":/res/GameRes/images/interface/background1.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/UraniwaNi.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 波 1 仅普通+路障，中后期铁桶与橄榄球考验高坚果壁垒（总强度 54）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 38, 38, 42 };
    waveLimits = { 0, 3, 7, 11, 14, 19 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,   1, { 0, 65, 35, 25, 20, 20 } },
        { ZombieType::ConeZombie,     2, { 0, 35, 25, 20, 20, 15 } },
        { ZombieType::BucketZombie,   3, { 0,  0, 15, 20, 25, 25 } },
        { ZombieType::ScreenZombie,   3, { 0,  0, 10, 15, 15, 15 } },
        { ZombieType::FootballZombie, 4, { 0,  0, 15, 20, 20, 25 } }
    };
    waveTotWeightInit();

    // 通关掉落杨桃卡牌（原版经典语录）
    rewardPlantImg = ":/res/GameRes/images/Starfruit.png";
    rewardPlantName = QString("杨桃");
    rewardPlantDesc = QString("杨桃可以向五个方向发射小星星。");
    rewardPlantCost = 125;
}

// 进阶草坪第 7 关（3-7）：杨桃五方向交叉弹幕实战，通关解锁裂荚射手
GameLevelData_3_7::GameLevelData_3_7()
{
    dominator = new Dominator_3_7();
    eName = "21";
    cName = QString("3-7 五星弹幕");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper", "Repeater",
              "PuffShroom", "SunShroom", "FumeShroom", "ScaredyShroom", "IceShroom", "DoomShroom", "Squash",
              "Threepeater", "Jalapeno", "Torchwood", "Spikeweed", "TallNut", "Starfruit" };
    initialSun = 125;
    sunProb = 14;
    backgroundImage = ":/res/GameRes/images/interface/background1.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/UraniwaNi.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 波 1 平稳发育，中后期尽情布杨桃星星阵（总强度 57）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 38, 38, 42 };
    waveLimits = { 0, 3, 7, 12, 15, 20 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,   1, { 0, 65, 35, 25, 20, 20 } },
        { ZombieType::ConeZombie,     2, { 0, 35, 25, 25, 20, 15 } },
        { ZombieType::BucketZombie,   3, { 0,  0, 15, 20, 25, 25 } },
        { ZombieType::ScreenZombie,   3, { 0,  0, 15, 15, 15, 20 } },
        { ZombieType::FootballZombie, 4, { 0,  0, 10, 15, 20, 20 } }
    };
    waveTotWeightInit();

    // 通关掉落裂荚射手卡牌（原版经典语录）
    rewardPlantImg = ":/res/GameRes/images/SplitPea.png";
    rewardPlantName = QString("裂荚射手");
    rewardPlantDesc = QString("裂荚射手可以向前后两个方向发射豌豆。");
    rewardPlantCost = 125;
}

// 进阶草坪第 8 关（3-8）：全 22 种植物终极草坪总决战，通关掉落金奖杯直通最终考核
GameLevelData_3_8::GameLevelData_3_8()
{
    dominator = new Dominator_3_8();
    eName = "22";
    cName = QString("3-8 终极草坪");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper", "Repeater",
              "PuffShroom", "SunShroom", "FumeShroom", "ScaredyShroom", "IceShroom", "DoomShroom", "Squash",
              "Threepeater", "Jalapeno", "Torchwood", "Spikeweed", "TallNut", "Starfruit", "SplitPea" };
    initialSun = 150;
    sunProb = 14;
    backgroundImage = ":/res/GameRes/images/interface/background1.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/UraniwaNi.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 第三章收官战：波 1 平稳发育，双大波爽快决战（总强度 63）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 38, 38, 44 };
    waveLimits = { 0, 4, 8, 13, 16, 22 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,   1, { 0, 60, 35, 25, 20, 15 } },
        { ZombieType::ConeZombie,     2, { 0, 40, 25, 20, 20, 15 } },
        { ZombieType::BucketZombie,   3, { 0,  0, 15, 20, 25, 25 } },
        { ZombieType::ScreenZombie,   3, { 0,  0, 15, 15, 15, 20 } },
        { ZombieType::FootballZombie, 4, { 0,  0, 10, 20, 20, 25 } }
    };
    waveTotWeightInit();

    // 通关掉落大蒜卡牌（原版经典语录），衔接第四章紫卡传奇 4-1
    rewardPlantImg = ":/res/GameRes/images/Garlic.png";
    rewardPlantName = QString("大蒜");
    rewardPlantDesc = QString("大蒜可以让僵尸改变前进的路线。");
    rewardPlantCost = 50;
}

// 紫卡传奇第 1 关（4-1）：大蒜改道聚怪战术实战，通关解锁双子向日葵
GameLevelData_4_1::GameLevelData_4_1()
{
    dominator = new Dominator_4_1();
    eName = "23";
    cName = QString("4-1 蒜香改道");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper", "Repeater",
              "PuffShroom", "SunShroom", "FumeShroom", "ScaredyShroom", "IceShroom", "DoomShroom", "Squash",
              "Threepeater", "Jalapeno", "Torchwood", "Spikeweed", "TallNut", "Starfruit", "SplitPea", "Garlic" };
    initialSun = 150;
    sunProb = 14;
    backgroundImage = ":/res/GameRes/images/interface/background1.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/UraniwaNi.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 第四章回调起步，从容布局大蒜改道阵（总强度 49）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 38, 38, 42 };
    waveLimits = { 0, 3, 6, 10, 13, 17 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,   1, { 0, 65, 40, 30, 25, 20 } },
        { ZombieType::ConeZombie,     2, { 0, 35, 30, 25, 20, 20 } },
        { ZombieType::BucketZombie,   3, { 0,  0, 15, 20, 25, 25 } },
        { ZombieType::ScreenZombie,   3, { 0,  0, 10, 15, 15, 15 } },
        { ZombieType::FootballZombie, 4, { 0,  0,  5, 10, 15, 20 } }
    };
    waveTotWeightInit();

    // 通关掉落双子向日葵卡牌（原版经典语录）
    rewardPlantImg = ":/res/GameRes/images/TwinSunflower.png";
    rewardPlantName = QString("双子向日葵");
    rewardPlantDesc = QString("双子向日葵产生的阳光量是普通向日葵的两倍。");
    rewardPlantCost = 150;
}

// 紫卡传奇第 2 关（4-2）：双子向日葵经济爆发实战，通关解锁机枪射手
GameLevelData_4_2::GameLevelData_4_2()
{
    dominator = new Dominator_4_2();
    eName = "24";
    cName = QString("4-2 双倍日照");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper", "Repeater",
              "PuffShroom", "SunShroom", "FumeShroom", "ScaredyShroom", "IceShroom", "DoomShroom", "Squash",
              "Threepeater", "Jalapeno", "Torchwood", "Spikeweed", "TallNut", "Starfruit", "SplitPea", "Garlic",
              "TwinSunflower" };
    initialSun = 175;
    sunProb = 13;
    backgroundImage = ":/res/GameRes/images/interface/background1.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/UraniwaNi.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 波 1 平稳起双子向日葵，中后期经济起飞（总强度 52）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 38, 38, 42 };
    waveLimits = { 0, 3, 6, 11, 14, 18 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,   1, { 0, 65, 35, 25, 20, 20 } },
        { ZombieType::ConeZombie,     2, { 0, 35, 30, 25, 20, 15 } },
        { ZombieType::BucketZombie,   3, { 0,  0, 15, 20, 25, 25 } },
        { ZombieType::ScreenZombie,   3, { 0,  0, 10, 15, 15, 20 } },
        { ZombieType::FootballZombie, 4, { 0,  0, 10, 15, 20, 20 } }
    };
    waveTotWeightInit();

    // 通关掉落机枪射手卡牌（原版经典语录）
    rewardPlantImg = ":/res/GameRes/images/GatlingPea.png";
    rewardPlantName = QString("机枪射手");
    rewardPlantDesc = QString("机枪射手一次可以发射四颗豌豆。");
    rewardPlantCost = 250;
}

// 紫卡传奇第 3 关（4-3）：机枪射手四连发 + 火炬树桩火力压制实战，通关解锁地刺王
GameLevelData_4_3::GameLevelData_4_3()
{
    dominator = new Dominator_4_3();
    eName = "25";
    cName = QString("4-3 机枪扫射");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper", "Repeater",
              "PuffShroom", "SunShroom", "FumeShroom", "ScaredyShroom", "IceShroom", "DoomShroom", "Squash",
              "Threepeater", "Jalapeno", "Torchwood", "Spikeweed", "TallNut", "Starfruit", "SplitPea", "Garlic",
              "TwinSunflower", "GatlingPea" };
    initialSun = 175;
    sunProb = 13;
    backgroundImage = ":/res/GameRes/images/interface/background1.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/UraniwaNi.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 波 1 仅普通+路障，中后期四连火球爽扫重甲（总强度 57）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 38, 38, 42 };
    waveLimits = { 0, 3, 7, 12, 15, 20 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,   1, { 0, 60, 35, 25, 20, 15 } },
        { ZombieType::ConeZombie,     2, { 0, 40, 25, 20, 20, 15 } },
        { ZombieType::BucketZombie,   3, { 0,  0, 20, 25, 25, 25 } },
        { ZombieType::ScreenZombie,   3, { 0,  0, 10, 15, 15, 20 } },
        { ZombieType::FootballZombie, 4, { 0,  0, 10, 15, 20, 25 } }
    };
    waveTotWeightInit();

    // 通关掉落地刺王卡牌（原版经典语录）
    rewardPlantImg = ":/res/GameRes/images/Spikerock.png";
    rewardPlantName = QString("地刺王");
    rewardPlantDesc = QString("地刺王可以扎破多个轮胎，并对踩到它的僵尸造成极大伤害。");
    rewardPlantCost = 125;
}

// 紫卡传奇第 4 关（4-4）：地刺王钢铁荆棘防线实战，通关解锁忧郁菇
GameLevelData_4_4::GameLevelData_4_4()
{
    dominator = new Dominator_4_4();
    eName = "26";
    cName = QString("4-4 钢铁荆棘");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper", "Repeater",
              "PuffShroom", "SunShroom", "FumeShroom", "ScaredyShroom", "IceShroom", "DoomShroom", "Squash",
              "Threepeater", "Jalapeno", "Torchwood", "Spikeweed", "TallNut", "Starfruit", "SplitPea", "Garlic",
              "TwinSunflower", "GatlingPea", "Spikerock" };
    initialSun = 175;
    sunProb = 13;
    backgroundImage = ":/res/GameRes/images/interface/background1.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/UraniwaNi.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 波 1 平稳发育，中后期铁门+橄榄球走钢铁荆棘（总强度 61）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 38, 38, 42 };
    waveLimits = { 0, 4, 7, 13, 16, 21 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,   1, { 0, 60, 35, 20, 20, 15 } },
        { ZombieType::ConeZombie,     2, { 0, 40, 25, 20, 15, 15 } },
        { ZombieType::BucketZombie,   3, { 0,  0, 15, 20, 25, 25 } },
        { ZombieType::ScreenZombie,   3, { 0,  0, 15, 25, 20, 25 } },
        { ZombieType::FootballZombie, 4, { 0,  0, 10, 15, 20, 20 } }
    };
    waveTotWeightInit();

    // 通关掉落忧郁菇卡牌（原版经典语录）
    rewardPlantImg = ":/res/GameRes/images/GloomShroom.png";
    rewardPlantName = QString("忧郁菇");
    rewardPlantDesc = QString("忧郁菇可以向周围释放大量烟雾。");
    rewardPlantCost = 150;
}

// 紫卡传奇第 5 关（4-5）：暗夜忧郁菇 + 大蒜「蒜曾阵」实战，通关解锁魅惑菇
GameLevelData_4_5::GameLevelData_4_5()
{
    dominator = new Dominator_4_5();
    eName = "27";
    cName = QString("4-5 八方毒雾");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper", "Repeater",
              "PuffShroom", "SunShroom", "FumeShroom", "ScaredyShroom", "IceShroom", "DoomShroom", "Squash",
              "Threepeater", "Jalapeno", "Torchwood", "Spikeweed", "TallNut", "Starfruit", "SplitPea", "Garlic",
              "TwinSunflower", "GatlingPea", "Spikerock", "GloomShroom" };
    initialSun = 200;
    sunProb = 0; // 黑夜草坪无天降阳光，适合双子向日葵/阳光菇 + 蒜曾阵
    backgroundImage = ":/res/GameRes/images/interface/background2.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/Look_up_at_the_Sky.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 波 1 平稳发育，中后期尽情体验蒜曾阵清屏（总强度 64）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 38, 38, 42 };
    waveLimits = { 0, 4, 8, 13, 17, 22 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,   1, { 0, 60, 35, 20, 15, 15 } },
        { ZombieType::ConeZombie,     2, { 0, 40, 25, 20, 15, 15 } },
        { ZombieType::BucketZombie,   3, { 0,  0, 15, 20, 25, 25 } },
        { ZombieType::ScreenZombie,   3, { 0,  0, 15, 25, 25, 25 } },
        { ZombieType::FootballZombie, 4, { 0,  0, 10, 15, 20, 20 } }
    };
    waveTotWeightInit();

    // 通关掉落魅惑菇卡牌（原版经典语录）
    rewardPlantImg = ":/res/GameRes/images/HypnoShroom.png";
    rewardPlantName = QString("魅惑菇");
    rewardPlantDesc = QString("魅惑菇能让僵尸为你作战。");
    rewardPlantCost = 75;
}

// 紫卡传奇第 6 关（4-6）：全 28 种零地形植物暗夜总决战，魅惑菇策反重甲，通关掉落金奖杯直通最终考核
GameLevelData_4_6::GameLevelData_4_6()
{
    dominator = new Dominator_4_6();
    eName = "28";
    cName = QString("4-6 阵前倒戈");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper", "Repeater",
              "PuffShroom", "SunShroom", "FumeShroom", "ScaredyShroom", "IceShroom", "DoomShroom", "Squash",
              "Threepeater", "Jalapeno", "Torchwood", "Spikeweed", "TallNut", "Starfruit", "SplitPea", "Garlic",
              "TwinSunflower", "GatlingPea", "Spikerock", "GloomShroom", "HypnoShroom" };
    initialSun = 200;
    sunProb = 0; // 黑夜草坪收官战
    backgroundImage = ":/res/GameRes/images/interface/background2.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/Look_up_at_the_Sky.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 0 };
    zombieRows = { 0, 1, 2, 3, 4 };
    map = QList<QList<int>>(5, QList<int>(9, 0));

    waveNum = 6; // 第四章压轴战：波 1 平稳发育，中后期橄榄球+铁桶任由魅惑策反（总强度 68）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 38, 38, 44 };
    waveLimits = { 0, 4, 8, 14, 18, 24 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,   1, { 0, 60, 30, 20, 15, 15 } },
        { ZombieType::ConeZombie,     2, { 0, 40, 25, 20, 15, 15 } },
        { ZombieType::BucketZombie,   3, { 0,  0, 15, 20, 25, 25 } },
        { ZombieType::ScreenZombie,   3, { 0,  0, 10, 15, 15, 15 } },
        { ZombieType::FootballZombie, 4, { 0,  0, 20, 25, 30, 30 } }
    };
    waveTotWeightInit();

    // 通关掉落睡莲卡牌（原版经典语录），衔接第五章泳池派对 5-1
    rewardPlantImg = ":/res/GameRes/images/LilyPad.png";
    rewardPlantName = QString("睡莲");
    rewardPlantDesc = QString("睡莲可以让你在它上面种植非水生植物。");
    rewardPlantCost = 25;
}

// 泳池派对第 1 关（5-1）：6 路海陆泳池首战，睡莲承载 + 鸭子救生圈僵尸登场，通关解锁缠绕水草
GameLevelData_5_1::GameLevelData_5_1()
{
    dominator = new Dominator_5_1();
    eName = "29";
    cName = QString("5-1 碧波初遇");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper", "Repeater",
              "PuffShroom", "SunShroom", "FumeShroom", "ScaredyShroom", "IceShroom", "DoomShroom", "Squash",
              "Threepeater", "Jalapeno", "Torchwood", "Spikeweed", "TallNut", "Starfruit", "SplitPea", "Garlic",
              "TwinSunflower", "GatlingPea", "Spikerock", "GloomShroom", "HypnoShroom", "LilyPad" };
    initialSun = 150;
    sunProb = 14;
    isPool = true;
    backgroundImage = ":/res/GameRes/images/interface/background3.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/UraniwaNi.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 1 };
    zombieRows = { 0, 1, 2, 3, 4, 5 };
    map = {
        QList<int>(9, 0), // 行 0：草坪
        QList<int>(9, 0), // 行 1：草坪
        QList<int>(9, 2), // 行 2：水池
        QList<int>(9, 2), // 行 3：水池
        QList<int>(9, 0), // 行 4：草坪
        QList<int>(9, 0)  // 行 5：草坪
    };

    waveNum = 6; // 泳池开篇回调：波 1 仅普通+鸭子+路障安心铺睡莲，中后期海陆并进（总强度 47）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 38, 38, 42 };
    waveLimits = { 0, 3, 6, 10, 12, 16 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,    1, { 0, 45, 30, 25, 20, 20 } },
        { ZombieType::DuckyTubeZombie, 1, { 0, 30, 25, 25, 25, 20 } },
        { ZombieType::ConeZombie,      2, { 0, 25, 25, 20, 20, 20 } },
        { ZombieType::BucketZombie,    3, { 0,  0, 10, 15, 20, 20 } },
        { ZombieType::ScreenZombie,    3, { 0,  0, 10, 15, 15, 20 } }
    };
    waveTotWeightInit();

    // 通关掉落缠绕水草卡牌（原版经典语录）
    rewardPlantImg = ":/res/GameRes/images/TangleKlep.png";
    rewardPlantName = QString("缠绕水草");
    rewardPlantDesc = QString("缠绕水草是一种水生植物，能把靠近它的第一个僵尸拉入水底。");
    rewardPlantCost = 25;
}

// 泳池派对第 2 关（5-2）：缠绕水草伏击 + 潜水僵尸潜行首秀，通关解锁海蘑菇
GameLevelData_5_2::GameLevelData_5_2()
{
    dominator = new Dominator_5_2();
    eName = "30";
    cName = QString("5-2 水草伏击");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper", "Repeater",
              "PuffShroom", "SunShroom", "FumeShroom", "ScaredyShroom", "IceShroom", "DoomShroom", "Squash",
              "Threepeater", "Jalapeno", "Torchwood", "Spikeweed", "TallNut", "Starfruit", "SplitPea", "Garlic",
              "TwinSunflower", "GatlingPea", "Spikerock", "GloomShroom", "HypnoShroom", "LilyPad", "TangleKlep" };
    initialSun = 150;
    sunProb = 14;
    isPool = true;
    backgroundImage = ":/res/GameRes/images/interface/background3.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/UraniwaNi.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 1 };
    zombieRows = { 0, 1, 2, 3, 4, 5 };
    map = {
        QList<int>(9, 0),
        QList<int>(9, 0),
        QList<int>(9, 2),
        QList<int>(9, 2),
        QList<int>(9, 0),
        QList<int>(9, 0)
    };

    waveNum = 6; // 波 1 仅普通+鸭子+路障发育，波 2 起引入潜水僵尸（总强度 52）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 38, 38, 42 };
    waveLimits = { 0, 3, 6, 11, 14, 18 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,    1, { 0, 45, 25, 20, 15, 15 } },
        { ZombieType::DuckyTubeZombie, 1, { 0, 30, 20, 15, 15, 15 } },
        { ZombieType::SnorkelZombie,   2, { 0,  0, 20, 25, 25, 25 } },
        { ZombieType::ConeZombie,      2, { 0, 25, 20, 15, 15, 15 } },
        { ZombieType::BucketZombie,    3, { 0,  0, 10, 15, 20, 20 } },
        { ZombieType::FootballZombie,  4, { 0,  0,  5, 10, 10, 10 } }
    };
    waveTotWeightInit();

    // 通关掉落海蘑菇卡牌（原版经典语录）
    rewardPlantImg = ":/res/GameRes/images/SeaShroom.png";
    rewardPlantName = QString("海蘑菇");
    rewardPlantDesc = QString("海蘑菇是水生植物，能够发射短程孢子。");
    rewardPlantCost = 0;
}

// 泳池派对第 3 关（5-3）：暗夜 6 路泳池终极总决战，海蘑菇 + 海豚骑士登场，通关掉落金奖杯直通最终考核
GameLevelData_5_3::GameLevelData_5_3()
{
    dominator = new Dominator_5_3();
    eName = "31";
    cName = QString("5-3 暗夜泳池");
    pName = { "Peashooter", "SunFlower", "WallNut", "PotatoMine", "CherryBomb", "SnowPea", "Chomper", "Repeater",
              "PuffShroom", "SunShroom", "FumeShroom", "ScaredyShroom", "IceShroom", "DoomShroom", "Squash",
              "Threepeater", "Jalapeno", "Torchwood", "Spikeweed", "TallNut", "Starfruit", "SplitPea", "Garlic",
              "TwinSunflower", "GatlingPea", "Spikerock", "GloomShroom", "HypnoShroom", "LilyPad", "TangleKlep",
              "SeaShroom" };
    initialSun = 200;
    sunProb = 0; // 黑夜泳池无天降阳光，海蘑菇与小喷菇免费撑起前期
    isPool = true;
    backgroundImage = ":/res/GameRes/images/interface/background4.jpg";
    backgroundMusic = "qrc:/res/GameRes/audio/Look_up_at_the_Sky.mp3";
    hasShovel = true;
    mowerRow = { 1, 1, 1, 1, 1, 1 };
    zombieRows = { 0, 1, 2, 3, 4, 5 };
    map = {
        QList<int>(9, 0),
        QList<int>(9, 0),
        QList<int>(9, 2),
        QList<int>(9, 2),
        QList<int>(9, 0),
        QList<int>(9, 0)
    };

    waveNum = 6; // 泳池终章：波 1 平稳发育，波 2 起潜水+海豚+重甲齐出（总强度 63）
    hasBossWave = false;
    waveTotWeight = QList<int>(waveNum, 0);
    waveDuration = { 20, 32, 34, 38, 38, 44 };
    waveLimits = { 0, 4, 8, 13, 16, 22 };
    largeWaveFlag = { 3, 5 };
    zombieData = {
        { ZombieType::NormalZombie,       1, { 0, 45, 25, 15, 15, 15 } },
        { ZombieType::DuckyTubeZombie,    1, { 0, 30, 15, 15, 15, 10 } },
        { ZombieType::ConeZombie,         2, { 0, 25, 15, 15, 10, 10 } },
        { ZombieType::SnorkelZombie,      2, { 0,  0, 15, 15, 15, 15 } },
        { ZombieType::DolphinRiderZombie, 3, { 0,  0, 15, 20, 20, 20 } },
        { ZombieType::BucketZombie,       3, { 0,  0, 10, 10, 15, 15 } },
        { ZombieType::FootballZombie,     4, { 0,  0,  5, 10, 10, 15 } }
    };
    waveTotWeightInit();
    // 泳池派对圆满收官：通关掉落金奖杯，无缝进入最终 3 个考核 Boss 关
}

GameLevelData_1::GameLevelData_1()
{
    dominator = new Dominator();//必须进行实例化
    eName = "32";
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
    eName = "33";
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
    eName = "34";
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
        return new GameLevelData_3_1();
    if (eName == "16")
        return new GameLevelData_3_2();
    if (eName == "17")
        return new GameLevelData_3_3();
    if (eName == "18")
        return new GameLevelData_3_4();
    if (eName == "19")
        return new GameLevelData_3_5();
    if (eName == "20")
        return new GameLevelData_3_6();
    if (eName == "21")
        return new GameLevelData_3_7();
    if (eName == "22")
        return new GameLevelData_3_8();
    if (eName == "23")
        return new GameLevelData_4_1();
    if (eName == "24")
        return new GameLevelData_4_2();
    if (eName == "25")
        return new GameLevelData_4_3();
    if (eName == "26")
        return new GameLevelData_4_4();
    if (eName == "27")
        return new GameLevelData_4_5();
    if (eName == "28")
        return new GameLevelData_4_6();
    if (eName == "29")
        return new GameLevelData_5_1();
    if (eName == "30")
        return new GameLevelData_5_2();
    if (eName == "31")
        return new GameLevelData_5_3();
    if (eName == "32")
        return new GameLevelData_1();
    if (eName == "33")
        return new GameLevelData_2();
    if (eName == "34")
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
        { "15", "3-1 窝瓜重击", ":/res/GameRes/images/interface/level_3_1.png", 2 },
        { "16", "3-2 三线齐发", ":/res/GameRes/images/interface/level_3_2.png", 2 },
        { "17", "3-3 烈焰清行", ":/res/GameRes/images/interface/level_3_3.png", 2 },
        { "18", "3-4 烈火豌豆", ":/res/GameRes/images/interface/level_3_4.png", 2 },
        { "19", "3-5 荆棘陷阱", ":/res/GameRes/images/interface/level_3_5.png", 2 },
        { "20", "3-6 铜墙铁壁", ":/res/GameRes/images/interface/level_3_6.png", 2 },
        { "21", "3-7 五星弹幕", ":/res/GameRes/images/interface/level_3_7.png", 2 },
        { "22", "3-8 终极草坪", ":/res/GameRes/images/interface/level_3_8.png", 2 },
        { "23", "4-1 蒜香改道", ":/res/GameRes/images/interface/level_4_1.png", 3 },
        { "24", "4-2 双倍日照", ":/res/GameRes/images/interface/level_4_2.png", 3 },
        { "25", "4-3 机枪扫射", ":/res/GameRes/images/interface/level_4_3.png", 3 },
        { "26", "4-4 钢铁荆棘", ":/res/GameRes/images/interface/level_4_4.png", 3 },
        { "27", "4-5 八方毒雾", ":/res/GameRes/images/interface/level_4_5.png", 3 },
        { "28", "4-6 阵前倒戈", ":/res/GameRes/images/interface/level_4_6.png", 3 },
        { "29", "5-1 碧波初遇", ":/res/GameRes/images/interface/level_5_1.png", 4 },
        { "30", "5-2 水草伏击", ":/res/GameRes/images/interface/level_5_2.png", 4 },
        { "31", "5-3 暗夜泳池", ":/res/GameRes/images/interface/level_5_3.png", 4 },
        { "32", "考核 1",       ":/res/GameRes/images/interface/baolingqiu.png", 5 },
        { "33", "考核 2",       ":/res/GameRes/images/interface/kaotianchifan.png", 5 },
        { "34", "考核 3",       ":/res/GameRes/images/interface/luanzanggang.png", 5 },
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

