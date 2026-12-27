#ifndef GAMELEVELDATA_H
#define GAMELEVELDATA_H
#include <QObject>
#include"myobj.h"
#include <QSettings>
#include <QString>
#include <QVariant>
class Dominator;
class GameScene;
//每个ZombieData代表可能出现的僵尸的信息
class ZombieData
{
public:
    enum ZombieType eName;//储存该关卡出现的僵尸种类
    int power;//存储该僵尸的强度
    QList<int> waveWeight;//按顺序存储每波该僵尸出现权重
};

class GameLevelData
{
public:
    GameLevelData();
    virtual ~GameLevelData() {}

    QString eName, cName;//关卡序号及名称

    QList<QString> pName;//可供选择的植物
    int initialSun;//开局初始阳光（默认 500，前置教学关可单独调整）
    int sunProb;//阳光生成可能性，0-100
    QList<int> mowerRow;//各行小推车情况
    QList<int> zombieRows;//允许刷新僵尸的行索引（如 1 路草坪仅 {2}，3 路 {1,2,3}，5 路 {0..4}）
    QString backgroundImage;//背景图片路径
    bool isPool = false;//是否为 6 行泳池关卡（行 0/1 陆地, 行 2/3 水池, 行 4/5 陆地）
    bool hasShovel;//是否有shovel
    int maxSelectedCards;//最大可选择卡片数
    QList<QList<int>> map;//记录地图 0：普通绿地  1：无法种植 2：水池 3：屋顶类需要花盆才能种植的地方 。。。



    int waveNum;//波数
    bool hasBossWave;//是否包含冰车 Boss 波
    int bossWaveIndex;//Boss 波序号（默认 6）
    QList<int> waveDuration;//每一波持续时间/s
    QList<int> largeWaveFlag;//“即将有大批僵尸进攻”（幻听），表示比较大的wave的序号
    QList<int> waveTotWeight;//该波总权重
    void expandToTwoFlagPacing();//将 6 波双旗主力关自动展开为原版 10 波双旗长流程（约 5.5 分钟）
    void waveTotWeightInit();
    QList<int> waveLimits;//存储每波的强度上限
    // QPair<QList<int>, QList<int> > flagToSumNum;
    QMap<int, std::function<void(GameScene *)> > flagToMonitor;//每波到达后所触发的函数

    // 冰车僵尸的难度设置
    int zomboniSummonInterval; // 召唤间隔 (ms)
    int zomboniSelfSummonProb; // 自我召唤概率 (0-100)
    double zomboniHPRate; // 冰车HP倍率
    double zomboniSpeedRate; // 冰车速度倍率

    void setZomboniInterval(int interval);
    void setZomboniProb(int selfProb);
    void setZomboniHPRate(double rate);
    void setZomboniSpeedRate(double rate);

    QList<ZombieData> zombieData;//各类僵尸信息

    //Dominator 实例
    Dominator* dominator;//将dominator实例存在这里，再赋值给gamescene

    QString backgroundMusic;//背景音乐路径
    //通关解锁植物奖励（为空则掉落金奖杯）
    QString rewardPlantImg;
    QString rewardPlantName;
    QString rewardPlantDesc;
    int rewardPlantCost = 0;
    //函数
    //在僵尸池里抽取僵尸
    QList<ZombieType> zombieExtract(int currWave);

    virtual void dominatorAct(GameScene *gameScene);//处理每一波dominator的行动逻辑
    virtual void loadData(GameScene *gameScene);
    virtual void startGame(GameScene *gameScene);
    virtual void endGame(GameScene *gameScene);
};

class GameLevelData_1_1: public GameLevelData
{
public:
    GameLevelData_1_1();
};
class GameLevelData_1_2: public GameLevelData
{
public:
    GameLevelData_1_2();
};
class GameLevelData_1_3: public GameLevelData
{
public:
    GameLevelData_1_3();
};
class GameLevelData_1_4: public GameLevelData
{
public:
    GameLevelData_1_4();
};
class GameLevelData_1_5: public GameLevelData
{
public:
    GameLevelData_1_5();
};
class GameLevelData_1_6: public GameLevelData
{
public:
    GameLevelData_1_6();
};
class GameLevelData_1_7: public GameLevelData
{
public:
    GameLevelData_1_7();
};
class GameLevelData_1_8: public GameLevelData
{
public:
    GameLevelData_1_8();
};
class GameLevelData_2_1: public GameLevelData
{
public:
    GameLevelData_2_1();
};
class GameLevelData_2_2: public GameLevelData
{
public:
    GameLevelData_2_2();
};
class GameLevelData_2_3: public GameLevelData
{
public:
    GameLevelData_2_3();
};
class GameLevelData_2_4: public GameLevelData
{
public:
    GameLevelData_2_4();
};
class GameLevelData_2_5: public GameLevelData
{
public:
    GameLevelData_2_5();
};
class GameLevelData_2_6: public GameLevelData
{
public:
    GameLevelData_2_6();
};
class GameLevelData_3_1: public GameLevelData
{
public:
    GameLevelData_3_1();
};
class GameLevelData_3_2: public GameLevelData
{
public:
    GameLevelData_3_2();
};
class GameLevelData_3_3: public GameLevelData
{
public:
    GameLevelData_3_3();
};
class GameLevelData_3_4: public GameLevelData
{
public:
    GameLevelData_3_4();
};
class GameLevelData_3_5: public GameLevelData
{
public:
    GameLevelData_3_5();
};
class GameLevelData_3_6: public GameLevelData
{
public:
    GameLevelData_3_6();
};
class GameLevelData_3_7: public GameLevelData
{
public:
    GameLevelData_3_7();
};
class GameLevelData_3_8: public GameLevelData
{
public:
    GameLevelData_3_8();
};
class GameLevelData_4_1: public GameLevelData
{
public:
    GameLevelData_4_1();
};
class GameLevelData_4_2: public GameLevelData
{
public:
    GameLevelData_4_2();
};
class GameLevelData_4_3: public GameLevelData
{
public:
    GameLevelData_4_3();
};
class GameLevelData_4_4: public GameLevelData
{
public:
    GameLevelData_4_4();
};
class GameLevelData_4_5: public GameLevelData
{
public:
    GameLevelData_4_5();
};
class GameLevelData_4_6: public GameLevelData
{
public:
    GameLevelData_4_6();
};
class GameLevelData_5_1: public GameLevelData
{
public:
    GameLevelData_5_1();
};
class GameLevelData_5_2: public GameLevelData
{
public:
    GameLevelData_5_2();
};
class GameLevelData_5_3: public GameLevelData
{
public:
    GameLevelData_5_3();
};
class GameLevelData_1: public GameLevelData
{

public:
    GameLevelData_1();
};
class GameLevelData_2: public GameLevelData
{

public:
    GameLevelData_2();
};
class GameLevelData_3: public GameLevelData
{

public:
    GameLevelData_3();
};

// 选关界面展示用的关卡元信息
struct LevelMeta
{
    QString id;       // 传入 GameLevelDataFactory 的关卡 ID
    QString title;    // 选关卡片标题
    QString iconPath; // 选关卡片图标路径 (82x60)
    int chapter = 0;  // 所属章节：0 白天草坪, 1 黑夜草坪, 2 最终考核
};

// 开发阶段开关：设为 true 时所有已实现关卡默认全部解锁，正式发布时设为 false 逐关解锁
constexpr bool kDevUnlockAllLevels = false;

GameLevelData * GameLevelDataFactory(const QString &eName);
QVector<LevelMeta> GameLevelList();
int GameLevelCount();//已实现的关卡数量
void ensureGameConfig(QSettings &settings);//确保 config.ini 包含默认配置


#endif // GAMELEVELDATA_H
