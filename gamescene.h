#ifndef GAMESCENE_H
#define GAMESCENE_H

#include <QGraphicsScene>
#include <QRandomGenerator>
#include "shop.h"
#include"sunlight.h"
#include"plantarea.h"
#include"nomalzombie.h"
#include"screenzombie.h"
#include"conezombie.h"
#include"footballzombie.h"
#include"bucketzombie.h"
#include"mower.h"
#include"selectplant.h"
#include"startwidget.h"
#include"settingsmenu.h"
#include"shovel.h"
#include <QtMultimedia/QMediaPlayer>
#include <QtMultimedia/QSoundEffect>
#include"myobj.h"
#include"plant.h"
#include"zombie.h"
#include"trophy.h"
#include<QSettings>
#include"settingsmenu.h"
#include"gameleveldata.h"
#include "flagmeter.h"

#include<QGraphicsSceneMouseEvent>
#include "coordinate.h"
#include"soundmanager.h"

class Dominator;

class GameScene : public QGraphicsScene
{
    Q_OBJECT
    //dominator
    Dominator* dominator;
    //外部控件，不跟随gamescene生命周期
    SettingsMenu *settingsMenu;
    //

    FlagMeter* flagMeter;

    //archive
    QSettings *settings;
    //相关控件
    Shop *shop;//商店
    SelectPlant *selectPlant;//选择板
    Shovel * shovel;//铲子
    //各类物品集合
    QList<PlantArea*> plantareas;
    QMap<int,Mower*> mowers;
    //依靠行将控件分组
    QList<QList<PlantArea*>> plantAreaMap;//位置存储各个种植地
    // 存活僵尸与火炬树桩轻量列表，替代高频 collidingItems() 全场景 O(N^2) 扫描
    QList<QPointer<Zombie>> activeZombies;
    QList<QPointer<Plant>> activeTorchwoods;

    //音效
    QMediaPlayer *bgMus;//背景音播放器
    QAudioOutput *audioOutput;
    SoundManager* soundManager;

    //背景
    QString bgPath;
    QGraphicsPixmapItem *gameBg;
    //QTimer 控制游戏时间
    QTimer *waveTimer;
    bool waveTimerWasActive = false;//记录暂停前 waveTimer 是否在运行
    bool gameEnded = false;         //胜利或失败后锁定，禁止继续刷僵尸/刷阳光
    int pendingWaveZombies = 0;     //当前波已预约但尚未登场的僵尸数量
    int currWave;//记录已经是第几波

    //wave
    int waveMoment;//记录当前波已经进行的时间
    int moment;//记录游戏已经进行的时间

    void moveBg();/*
    Coordinate* coo;*/

    // 代理控件
    QGraphicsProxyWidget *start_proxy;
    QGraphicsProxyWidget *cardDelete_proxy;

public:
    explicit GameScene(QObject *parent = nullptr,GameLevelData* data = new GameLevelData_1());
    ~GameScene();
    void PlantAreaGenerate();

    GameLevelData* levelData;

    void cardAvailable();
    void menuInit();
    void settingInit();
    void GameStart();
    void GamePre();
    void playBGM(const QString& BgmPath);
    //函数
    void addItem(MyObject* item);
    void addItem(QGraphicsItem* item);

    void setMenu(SettingsMenu *menu){
        this->settingsMenu = menu;
        menuInit();
    }

    //得到种植地
    PlantArea* getPlantArea(int r,int c);
    // 动态行列布局（兼容 5 行草坪与 6 行泳池）
    int rowCount() const { return (levelData && levelData->isPool) ? 6 : 5; }
    qreal rowHeight() const { return (levelData && levelData->isPool) ? 84.0 : 94.0; }
    qreal rowTopY() const { return (levelData && levelData->isPool) ? 86.0 : 90.0; }
    qreal rowCenterY(int r) const { return rowTopY() + rowHeight() * (r + 0.5); }
    int rowAtY(qreal y) const { return qBound(0, static_cast<int>((y - rowTopY()) / rowHeight()), rowCount() - 1); }
    bool isWaterRow(int r) const {
        return levelData && levelData->isPool && r >= 0 && r < levelData->map.size()
               && !levelData->map[r].isEmpty() && levelData->map[r][0] == 2;
    }
    //得到僵尸集合
    QList<Zombie*> getZombies();
    QList<Zombie*> getZombiesRow(int r);
    // 高性能僵尸检索（供射手索敌与子弹命中，避免 O(N^2) collidingItems）
    bool hasZombieInRange(qreal myX, qreal myY, qreal rangeX = 720.0, qreal rowTol = 55.0);
    Zombie* findHitZombie(const QPointF &bulletPos, qreal hitX = 36.0, qreal hitY = 55.0);
    int checkScaredyRow(qreal myX, qreal myY);
    void registerTorchwood(Plant *tw);
    Plant* findTorchwoodAt(const QPointF &bulletPos, qreal hitX = 28.0, qreal hitY = 50.0);
    //得到商店
    Shop* getShop(){return shop;}
    //得到铲子
    Shovel* getShovel(){return shovel;}
    //得到dominator
    Dominator* getDominator(){return dominator;}
    //得到游戏已经进行的时间
    //得到小推车的Map引用
    QMap<int,Mower*>& getMowers(){return mowers;}
    int getMoment(){return moment;}
    //得到当前wave
    int getCurrWave(){return currWave;}

    //植物与僵尸的生成
    void ZombieGenerate();
    void ZombieGenerate(ZombieType zombieType,int row,int x);
    void ZombieGenerate(int currwave);//根据当前波数生成僵尸
    void plant(enum PlantType plantType,int r,int c);//种植植物
    void move(MyObject* target,QPointF& dest);//移动物体
    void DominatorAct();//处理dominator行动逻辑
    //处理阳光生成
    void sunlightGenerate(int prob=20);//每秒生成阳光的可能性 prob%,0-100
    //处理小推车生成
    void mowerGenerate();
    void mowerGenerate(int r);
    void releaseMower(int r);

    // void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    //处理进入下一波
    void setNextWave();
    //原版过场横幅（准备安放植物 / 大波僵尸 / 最后一波）
    void showPrepareBanner();
    void showWaveBanner(const QString &gifPath, int durationMs = 2400);
    //处理僵尸胜利
    void showZombieWon();
    //处理玩家胜利
    void showPlayerWon(QPointF pos = QPointF(600, 300));
    void showPlayerWon();
    //处理音频缓存
    //播放短时音效
    void playSoundEffect(const QString& soundPath);

    //场景元素过滤
    template<typename T>
    QList<T*> filterGameScene(std::function<bool(T*)> functor){
        QList<QGraphicsItem*> allItems = this->items();
        QList<QGraphicsItem*> filtered;
        std::copy_if(allItems.begin(), allItems.end(), std::back_inserter(filtered),
                         [functor](QGraphicsItem *item) {
                            T *customItem = dynamic_cast<T*>(item);
                            return customItem && customItem->isActive() && functor(customItem);
                        });
        QList<T*> res;
        foreach (QGraphicsItem* ptr, filtered) {
            T* obj = dynamic_cast<T*>(ptr);
            if(obj)res.push_back(obj);
        }
        return res;

    }


signals:
    void GameOver();
    void GamePause();
    void GameContinue();
    void GameSuccess(bool isOk);//胜利或者不胜利都记录在内
    void waveStart(int currWave);
    void nextWave();//强制性下一波

    
};



#endif // GAMESCENE_H
