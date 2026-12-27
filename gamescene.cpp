#include "gamescene.h"
#include"animate.h"
#include<QAudioOutput>
#include<QGraphicsProxyWidget>
#include<QTimeLine>
#include<QGraphicsItemAnimation>
#include<QPropertyAnimation>
#include"dominator.h"
#include<QGraphicsView>
#include<QDebug>
#include "zomboni.h"
#include "duckytubezombie.h"
#include "snorkelzombie.h"
#include "dolphinriderzombie.h"


GameScene::GameScene(QObject *parent,GameLevelData* data)
    : QGraphicsScene(parent),settingsMenu(nullptr),levelData(data),
    moment(0),currWave(0),waveMoment(0),
    plantareas(),mowers(),
    plantAreaMap((data && data->isPool) ? 6 : 5, QList<PlantArea*>(9,nullptr)),
    bgPath(data ? data->backgroundImage : QString()),gameBg(nullptr),
    bgMus(new QMediaPlayer(this)),audioOutput(new QAudioOutput(this)),
    dominator(nullptr), flagMeter(nullptr),
    soundManager(new SoundManager(this))
{
    //新开一局前重置全局僵尸计数，防止上一局中途退出残留
    Zombie::zombieNum = 0;
    //检查gameleveldata是否为空,若为空，输出问题并退出
    if(!levelData){
        qDebug()<<"gameleveldata is nullptr,failed to create gamescene";
        deleteLater();
        return;
    }
    //archive（以 this 为父对象，随场景销毁自动释放）
    settings = new QSettings("config.ini",QSettings::IniFormat,this);
    settingInit();
    //相关控件
    shop = new Shop();//商店
    addItem(shop);

    selectPlant = new SelectPlant();//选择板
    addItem(selectPlant);

    shovel = new Shovel;//铲子,在~GameScene中delete
    addItem(shovel);

    gameBg = new QGraphicsPixmapItem(QPixmap(bgPath));//背景，在~GameScene中delete
    addItem(gameBg);

    //改为datalevel存储dominator实例类
    dominator = levelData->dominator;
    addItem(dominator);

    // 进度条
    flagMeter = new FlagMeter(levelData);
    addItem(flagMeter);

    //位置 750，300
    flagMeter->setPos(860, 570);

    //音效
    audioOutput->setVolume(0.5);
    bgMus->setAudioOutput(audioOutput);
    bgMus->setLoops(-1);
    //音量滑块在 menuInit 中连接（构造时 settingsMenu 尚未设置）
    // coo = new Coordinate(0);

    start_proxy = nullptr;
    cardDelete_proxy = nullptr;


    //QTimer
    waveTimer = new QTimer(this);
    waveTimer->start(1000);
    waveTimer->stop();
    //暂停/继续时同步停启波次推进定时器
    connect(this,&GameScene::GamePause,this,[=](){
        if(waveTimer->isActive()){
            waveTimerWasActive = true;
            waveTimer->stop();
        }
    });
    connect(this,&GameScene::GameContinue,this,[=](){
        if(waveTimerWasActive){
            waveTimerWasActive = false;
            waveTimer->start();
        }
    });
    //强制性下一波
    connect(this,&GameScene::nextWave,this,[=](){
        setNextWave();
    });
    connect(waveTimer,&QTimer::timeout,this,[=](){
        moment++;//记录游戏已经进行的时间
        waveMoment++;
        if(flagMeter) flagMeter->updateProgress(moment);
        //当前波结束，开始下一波计时
        if(currWave < levelData->waveNum && waveMoment>=levelData->waveDuration[currWave]){
            setNextWave();
        }

    });
    //处理胜利与失败
    // connect(this,&GameScene::GameSuccess,this,[=](bool isOk){
    //     if(isOk){

    //     }
    // });
}
//处理胜利

//处理进入下一波
void GameScene::setNextWave(){
    waveMoment = 0;
    currWave++;
    emit waveStart(currWave);//发送当前波开始的信号
    // 触发原版波次横幅提示与警报音效
    if (levelData) {
        if (currWave == levelData->waveNum - 1) {
            playSoundEffect("qrc:/res/GameRes/audio/siren.wav");
            showWaveBanner(":/res/GameRes/images/interface/FinalWave.gif", 2600);
        } else if (levelData->largeWaveFlag.contains(currWave)) {
            playSoundEffect("qrc:/res/GameRes/audio/siren.wav");
            showWaveBanner(":/res/GameRes/images/interface/LargeWave.gif", 2400);
        } else if (currWave == 1) {
            playSoundEffect("qrc:/res/GameRes/audio/awooga.wav");
        }
    }
    //当全部结束，标志胜利
    if(currWave>=levelData->waveNum){
        emit GameSuccess(true);
        // showPlayerWon(); // 改为在最后一个僵尸死亡时触发
    }
}

void GameScene::showPrepareBanner(){
    QPixmap sheet(":/res/GameRes/images/interface/PrepareGrowPlants.png");
    if (sheet.isNull()) return;
    const int frameW = sheet.width();
    const int frameH = sheet.height() / 3;
    auto *banner = new QGraphicsPixmapItem(sheet.copy(0, 0, frameW, frameH));
    banner->setZValue(200);
    // 视口可见区域为 x=[150,1050], y=[0,600]，中心 (600, 300)
    banner->setPos(600.0 - frameW / 2.0, 300.0 - frameH / 2.0);
    addItem(banner);

    // 节奏对齐 readysetplant.mp3：“准备”(0.6s) → “安放”(0.6s) → “植物！”(0.9s)
    QTimer::singleShot(600, this, [=]() {
        banner->setPixmap(sheet.copy(0, frameH, frameW, frameH));
    });
    QTimer::singleShot(1200, this, [=]() {
        banner->setPixmap(sheet.copy(0, frameH * 2, frameW, frameH));
    });
    QTimer::singleShot(2100, this, [=]() {
        removeItem(banner);
        delete banner;
    });
}

void GameScene::showWaveBanner(const QString &gifPath, int durationMs){
    auto *banner = new MyObject(nullptr, gifPath, Type::Other);
    banner->setPos(600.0, 300.0);
    banner->setZValue(200);
    addItem(banner);
    QTimer::singleShot(durationMs, banner, &QObject::deleteLater);
}
void GameScene::settingInit(){
    if(settings) ensureGameConfig(*settings);
}
void GameScene::menuInit(){
    if(!settingsMenu) return;
    //音量：应用当前设置，并在变化时同步到背景音乐和音效
    auto applyVolume = [=](int volume){
        audioOutput->setVolume(qreal(volume)/100.0);
        if(soundManager) soundManager->setVolume(qreal(volume)/100.0);
    };
    applyVolume(settingsMenu->volume());
    connect(settingsMenu,&SettingsMenu::volumeChanged,this,applyVolume);
    settingsMenu->resetPauseState();
    connect(settingsMenu,&SettingsMenu::GamePause,this,&GameScene::GamePause);
    connect(settingsMenu,&SettingsMenu::GameContinue,this,&GameScene::GameContinue);
    connect(settingsMenu,&SettingsMenu::getBack,this,[=](){
            emit GameOver();//退出就结束游戏
    });
}
//背景音乐
void GameScene::playBGM(const QString& BgmPath){
    bgMus->blockSignals(true);
    bgMus->stop();
    bgMus->blockSignals(false);
    bgMus->setSource(QUrl(BgmPath));//设置背景音
    bgMus->play();
}

//处理dominator行动逻辑
void GameScene::DominatorAct(){
    if(!dominator)return;
    dominator->setPos(this->sceneRect().center());
    dominator->setZValue(10);

    connect(this,&GameScene::waveStart,dominator,&Dominator::waveStart);//使dominator能感应外界波次
    dominator->initEvent();
}
//选择植物阶段
void GameScene::GamePre(){

    //选择版
    cardAvailable();
    if(selectPlant) selectPlant->setPos(290,100);


    //设置背景
    if(gameBg) {
        gameBg->setPos(-330,0);
        qDebug()<<gameBg->pos()<<gameBg->x()<<gameBg->y();
        gameBg->setZValue(-100);
    }


    //设置开始按键（原版“一起摇滚吧！”木纹风格）
    if(!start_proxy) {
        QPushButton *startBtn = new QPushButton("一起摇滚吧！");
        startBtn->setCursor(Qt::PointingHandCursor);
        startBtn->setStyleSheet(
            "QPushButton{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #f5c242,stop:1 #c47a14);"
            "color:#3a1d00;border:3px solid #5c3306;border-radius:10px;font:bold 16px 'Microsoft YaHei';}"
            "QPushButton:hover{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #ffd86b,stop:1 #db8e1f);}"
            "QPushButton:pressed{background:#a8640c;color:#fff;}");
        startBtn->resize(150, 44);
        start_proxy = addWidget(startBtn);
        start_proxy->setPos(860, 500);
        start_proxy->setZValue(50);

        connect(startBtn,&QPushButton::clicked,this,[=](){
            emit GameContinue();
            if(shop) shop->setPickingMode(false);
            start_proxy->hide();
            cardDelete_proxy->hide();
            waveTimer->start();
            moveBg();
            Animate(selectPlant).duration(AnimationType::Move,1000).move(QPointF(0,-600));

            // 提前 300ms 启动开场语音，抵消 QMediaPlayer 解码启动延迟，使语音与三段字幕精准同步
            QTimer::singleShot(900,this,[=](){
                playSoundEffect("qrc:/res/GameRes/audio/readysetplant.mp3");
            });
            QTimer::singleShot(1200,this,[=](){
                GameStart();
            });

        });
    } else {
        start_proxy->show();
    }

    //设置卡片清空按键
    if(!cardDelete_proxy) {
        QPushButton *cardDeleteBtn = new QPushButton("清空重选");
        cardDeleteBtn->setCursor(Qt::PointingHandCursor);
        cardDeleteBtn->setStyleSheet(
            "QPushButton{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #8b6844,stop:1 #52391f);"
            "color:#ffe9b0;border:2px solid #2e1c0a;border-radius:8px;font:bold 14px 'Microsoft YaHei';}"
            "QPushButton:hover{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #a67f56,stop:1 #694a2a);}"
            "QPushButton:pressed{background:#3d2814;}");
        cardDeleteBtn->resize(150, 38);
        cardDelete_proxy = addWidget(cardDeleteBtn);
        cardDelete_proxy->setPos(860, 448);
        cardDelete_proxy->setZValue(50);

        connect(cardDeleteBtn,&QPushButton::clicked,this,[=](){
            playSoundEffect("qrc:/res/GameRes/audio/bleep.wav");
            if(shop)shop->clearCards();
            selectPlant->reSet();
        });
    } else {
        cardDelete_proxy->show();
    }

    setItemIndexMethod(QGraphicsScene::NoIndex);


    //选卡 / 取消选卡双向联动（点已选卡片可单独取消，不必全部清空）
    if(shop) shop->setPickingMode(true);
    connect(selectPlant,&SelectPlant::cardPress,shop,[=](Card *card){
        if(shop->getCards().size() < 6){
            playSoundEffect("qrc:/res/GameRes/audio/tap.wav");
            shop->addCard(card->getPlantPath());
        } else {
            playSoundEffect("qrc:/res/GameRes/audio/bleep.wav");
            card->setSelectable();//卡槽已满，恢复可选
        }
    });
    connect(shop,&Shop::cardRemoved,selectPlant,[=](const QString &plantPath){
        playSoundEffect("qrc:/res/GameRes/audio/tap.wav");
        selectPlant->restoreCard(plantPath);
    });

    shop->setPos(290, 0);//商店位置
}



//处理阳光生成
void GameScene::sunlightGenerate(int prob){
    connect(waveTimer,&QTimer::timeout,this,[=](){
        if(gameEnded) return;
        int gen = QRandomGenerator::global()->bounded(1,101);
        int x = QRandomGenerator::global()->bounded(240, 960);
        int y = QRandomGenerator::global()->bounded(110, 500);
        if(gen <= prob){
            // 环境天降阳光固定 25 点（与原版一致），不会喧宾夺主盖过向日葵
            SunLight *sunlight = new SunLight(25);
            sunlight->setPos(x,y);
            bool (Shop::*func)(int) = &Shop::sunlightValueShow;
            connect(sunlight,&SunLight::sunlightCollected,shop,func);

            addItem(sunlight);
            connect(this,&GameScene::GameOver,sunlight,&QGraphicsObject::deleteLater);
        }
    });
}
//进行游戏阶段
void GameScene::GameStart(){
    //应用本关初始阳光
    if(shop && levelData) shop->setSun(levelData->initialSun);
    //背景音
    playBGM(levelData->backgroundMusic);
    //dominator
    DominatorAct();
    //shovel
    shovel->setPos(shovel->getStartPos());
    if(!levelData->hasShovel)shovel->hide();//如果关卡没有铲子，将铲子隐藏

    //sunlight generate
    sunlightGenerate(levelData->sunProb);

    //每一波开始后
    connect(this,&GameScene::waveStart,this,[=](int currwave){
        ZombieGenerate(currwave);
        levelData->dominatorAct(this);
    });

    //plantarea
    PlantAreaGenerate();
    //mower
    mowerGenerate();//暂时注释，调试完放回

    //zombie generate
    // ZombieGenerate();
    //第0波开始
    showPrepareBanner();
    emit waveStart(0);
    if(flagMeter) flagMeter->showMeter();

}
void GameScene::move(MyObject* target,QPointF& dest){
        Animate(target).move(dest,false);
}
//种植植物
void GameScene::plant(enum PlantType plantType,int r,int c){
    PlantArea * area = getPlantArea(r,c);
    if(area){
        area->plant(plantType);
    }
    else{
        qDebug()<<"failde to plant";
    }
}
//获得种植地
PlantArea* GameScene::getPlantArea(int r,int c){
    if(r>=0 && c>=0 && r<plantAreaMap.size() && c<plantAreaMap[0].size()){
        return plantAreaMap[r][c];
    }
    return nullptr;
}
//移动背景动画
void GameScene::moveBg(){
    int duration = 1000;
    int hz = 10;
    QTimeLine* timeLine = new QTimeLine(duration); // 动画时长1000ms

    timeLine->setUpdateInterval(hz);
    timeLine->setFrameRange(0, duration/hz); // 帧范围
    timeLine->setEasingCurve(QEasingCurve::Linear);
    timeLine->setLoopCount(1);

    QGraphicsItemAnimation* moveAnim = new QGraphicsItemAnimation();
    moveAnim->setItem(gameBg);
    moveAnim->setTimeLine(timeLine);

    moveAnim->setPosAt(0, gameBg->pos());
    moveAnim->setPosAt(1, QPointF(0,0));

    connect(timeLine, &QTimeLine::finished,this, [=]() {
        timeLine->deleteLater();
        moveAnim->deleteLater();
    });
    timeLine->start();
}
//生成小推车
void GameScene::mowerGenerate(){
    const int rows = rowCount();
    QList<int> MowerRow = levelData->mowerRow;
    for(int i=0; i<rows && i<MowerRow.size(); i++){
        if(MowerRow[i]==1){
            mowerGenerate(i);
        }
    }

}
void GameScene::mowerGenerate(int r){
    if(!mowers.contains(r))
    {
        const QString mowerImg = isWaterRow(r)
            ? ":/res/GameRes/images/interface/PoolCleaner.png"
            : ":/res/GameRes/images/LawnMower.png";
        Mower *mower = new Mower(mowerImg);
        mowers.insert(r,mower);//加入mower
        mower->setPos(QPointF(235.0, rowCenterY(r) - 10.0));
        mower->setZValue(-1);
        addItem(mower);
        connect(this,&GameScene::GameOver,mower,&MyObject::GameOver);
    }
}
//移除小推车
void GameScene::releaseMower(int r){
    if(mowers.contains(r))
    {
        Mower *mower = mowers[r];
        if(mower){
            mower->releaseMower();//使mower开动
        }
        mowers.remove(r);//移除map
    }
}
//生成种植地
void GameScene::PlantAreaGenerate(){
    const int rows = rowCount();
    const int cellH = static_cast<int>(rowHeight());
    const qreal topY = rowTopY();
    for(int i=0; i<rows && i<levelData->map.size(); i++){
        QList<int> MapRow = levelData->map[i];
        for(int j=0; j<9 && j<MapRow.size(); j++){
            enum LandType landType = LandType::None;
            switch (MapRow[j]) {
            case 0:{
                landType = LandType::Nomal;
                break;
            }
            case 1:{
                landType = LandType::DryLand;
                break;
            }
            case 2:{
                landType = LandType::Water;
                break;
            }
            default:
                break;
            }
            PlantArea *area = new PlantArea(i,j,landType,cellH);
            //将实例加入集合
            plantareas.push_back(area);
            plantAreaMap[i][j] = area;//TODO
            //设置位置
            area->setPos(QPointF(255.0 + area->w()*j, topY + cellH*i));
            //连接向日葵生成的阳光
            connect(area,&PlantArea::sunlightProduced,this,[=](SunLight *sunlight){
                //仅仅收集阳光使用bool(int)
                bool (Shop::*func)(int) = &Shop::sunlightValueShow;
                connect(sunlight,&SunLight::sunlightCollected,shop,func);
                connect(this,&GameScene::GameOver,sunlight,&QGraphicsObject::deleteLater);
            });
            //买并种植植物消耗阳光
            connect(area,&PlantArea::needToPlant,this,[=](int cost,enum PlantType plantType){
                //如果阳光足够
                if(shop->sunlightValueShow(-cost,plantType)){
                    area->plant(plantType);
                }
            });
            addItem(area);
            connect(this,&GameScene::GameOver,area,&PlantArea::GameOver);

        }
    }
}
//生成僵尸
void GameScene::ZombieGenerate(){
    //打开配置文件
    settings->beginGroup("MapInfo");
    QVariantList zombieRow = settings->value("zombieRow").toList();
    settings->endGroup();
    //
    int index = QRandomGenerator::global()->bounded(0,zombieRow.size());//随机1到5行
    int row = zombieRow[index].toInt();
    //
    double y = 100 + row*94;//
    int offsetX = QRandomGenerator::global()->bounded(0,100);//避免僵尸同时出现，用距离控制时间
    QPointF start(this->width()+200+offsetX,y);
    // QPointF end(100,y);
    //
    int gen = QRandomGenerator::global()->bounded(0,11);//随机0到4
    Zombie *zombie=nullptr;
    //随机决定僵尸种类
    if(gen<3)
        zombie = new NomalZombie();
    else if(gen<5){
        zombie = new ScreenZombie();
    }
    else if(gen<7){
        zombie = new BucketZombie();
    }
    else if(gen<9){
        zombie = new ConeZombie();
    }
    else if(gen<11){
        zombie = new FootballZombie();
    }
    if(zombie)
    {
        zombie->setPos(start);
        zombie->setZValue(row);
        addItem(zombie);
        //僵尸行走
        Animate(zombie).speed(AnimationType::Move,zombie->getSpeed()).move(QPointF(-1800,0));
        //处理僵尸胜利的情况：当僵尸触发胜利时，标记为关卡失败并结束游戏
        connect(zombie,&Zombie::zombieSuccess,this,&GameScene::showZombieWon);
        connect(this,&GameScene::GameOver,zombie,&MyObject::GameOver);
        connect(this,&GameScene::GamePause,zombie,&MyObject::GamePause);
        
        // 连接僵尸全部死亡信号
        connect(zombie, &Zombie::noZombie, this, [=](QPointF pos){
            // 必须是最后一波、且本波所有预约僵尸都已登场并全部消灭，才触发胜利
            if(!gameEnded && currWave >= levelData->waveNum - 1 && pendingWaveZombies <= 0){
                showPlayerWon(pos);
            }
        });

        // 检查护眼模式
        if(dominator && dominator->isEyeProtectionOn()){
            zombie->setSlow(true);
        }
    }
}
//在指定位置生成僵尸
void GameScene::ZombieGenerate(ZombieType zombieType,int row,int x){
    if(gameEnded) return;
    Zombie *zombie=nullptr;
    switch (zombieType)
    {
    case ZombieType::NormalZombie:
    {
        zombie = new NomalZombie();
        break;
    }
    case ZombieType::ScreenZombie:
    {
        zombie = new ScreenZombie();
        break;
    }

    case ZombieType::BucketZombie:
    {
        zombie = new BucketZombie();
        break;
    }
    case ZombieType::ConeZombie:
    {
        zombie = new ConeZombie();
        break;
    }
    case ZombieType::FootballZombie:
    {
        zombie = new FootballZombie();
        break;
    }
    case ZombieType::DuckyTubeZombie:
    {
        zombie = new DuckyTubeZombie();
        break;
    }
    case ZombieType::SnorkelZombie:
    {
        zombie = new SnorkelZombie();
        break;
    }
    case ZombieType::DolphinRiderZombie:
    {
        zombie = new DolphinRiderZombie();
        break;
    }
    case ZombieType::Zomboni:
    {
        Zomboni* zomboni = new Zomboni();
        // 应用关卡难度设置
        if (levelData) {
            zomboni->setMySummonInterval(levelData->zomboniSummonInterval);
            zomboni->setMySelfSummonProbability(levelData->zomboniSelfSummonProb);
            zomboni->reduceHP(levelData->zomboniHPRate);
            zomboni->reduceSpeed(levelData->zomboniSpeedRate);
        }
        zombie = zomboni;
        break;
    }
    default:
        break;
    }
    if(zombie)
    {
        zombie->setPos(QPointF(x, rowCenterY(row) - 32.0));

        zombie->setZValue(row);
        addItem(zombie);
        activeZombies.append(zombie);
        //僵尸行走
        Animate(zombie).speed(AnimationType::Move,zombie->getSpeed()).move(QPointF(-1800,0));
        //处理僵尸胜利的情况：当僵尸触发胜利时，标记为关卡失败并结束游戏
        connect(zombie,&Zombie::zombieSuccess,this,&GameScene::showZombieWon);
        connect(this,&GameScene::GameOver,zombie,&MyObject::GameOver);//与消亡绑定
        connect(this,&GameScene::GamePause,zombie,&MyObject::GamePause);

        // 连接僵尸全部死亡信号
        connect(zombie, &Zombie::noZombie, this, [=](QPointF pos){
            // 必须是最后一波、且本波所有预约僵尸都已登场并全部消灭，才触发胜利
            if(!gameEnded && currWave >= levelData->waveNum - 1 && pendingWaveZombies <= 0){
                showPlayerWon(pos);
            }
        });

        // 检查护眼模式
        if(dominator && dominator->isEyeProtectionOn()){
            zombie->setSlow(true);
        }
    }
}
//根据当前波数生成僵尸（参考原版 PvZ：洗牌行袋防止单路扎堆 + 均匀节奏分散出场 + 屏外走进草坪）
void GameScene::ZombieGenerate(int currwave){

    if(currwave == 0 || gameEnded)return;
    const QList<int> rows = (levelData && !levelData->zombieRows.isEmpty())
                                ? levelData->zombieRows
                                : QList<int>{0, 1, 2, 3, 4};

    // 洗牌行袋：每轮打乱所有可用行，保证每条草坪轮流分摊僵尸，不会随机把 3 个铁桶全堆在同一路
    QList<int> rowBag;
    auto pickFairRow = [&]() {
        if (rowBag.isEmpty()) {
            rowBag = rows;
            for (int i = rowBag.size() - 1; i > 0; --i) {
                int j = QRandomGenerator::global()->bounded(0, i + 1);
                rowBag.swapItemsAt(i, j);
            }
        }
        return rowBag.takeLast();
    };

    // Boss 波只生成一个冰车僵尸（由 levelData 配置决定是否启用）
    if(levelData && levelData->hasBossWave && currwave == levelData->bossWaveIndex) {
        ZombieGenerate(ZombieType::Zomboni, pickFairRow(), 1080);
        return;
    }

    QList<ZombieType> zombies = levelData->zombieExtract(currwave);
    if (zombies.isEmpty()) return;

    // 轻重交错排列：把普通/路障与铁桶/铁门/橄榄球交替排布，避免重甲僵尸背靠背连出
    QList<ZombieType> light, heavy;
    for (ZombieType zt : zombies) {
        if (zt == ZombieType::NormalZombie || zt == ZombieType::ConeZombie) light.append(zt);
        else heavy.append(zt);
    }
    QList<ZombieType> ordered;
    int li = 0, hi = 0;
    while (li < light.size() || hi < heavy.size()) {
        if (li < light.size()) ordered.append(light[li++]);
        if (hi < heavy.size()) ordered.append(heavy[hi++]);
    }

    const bool isHugeWave = levelData->largeWaveFlag.contains(currwave) || (currwave == levelData->waveNum - 1);
    const int waveMs = (currwave < levelData->waveDuration.size())
                           ? qMax(14, levelData->waveDuration[currwave]) * 1000
                           : 28000;
    const int n = ordered.size();

    for (int i = 0; i < n; ++i)
    {
        const int row = pickFairRow();
        int delayMs = 3000;
        if (isHugeWave) {
            // 大波：先留 3.2s 横幅预警，再以 1.1s~1.8s 间隔分散冲锋（既有压迫感又不至于同一秒全刷）
            const int span = qMax(3000, qMin(waveMs - 8000, n * 1500));
            const int step = (n > 1) ? (span / (n - 1)) : 0;
            const int jitter = QRandomGenerator::global()->bounded(-250, 251);
            delayMs = qMax(3000, 3200 + i * step + jitter);
        } else {
            // 普通波：在 [3s, waveDuration - 5s] 区间内均匀铺开，带轻微抖动
            const int span = qMax(2000, waveMs - 8000);
            const int step = (n > 1) ? (span / (n - 1)) : 0;
            const int jitter = QRandomGenerator::global()->bounded(-500, 501);
            delayMs = qMax(2500, 3000 + i * step + jitter);
        }

        // 从可见视口右边缘外侧 (1065..1100) 走入草坪，给玩家充足视野和反应时间
        const int spawnX = 1065 + QRandomGenerator::global()->bounded(0, 36);
        ZombieType zt = ordered[i];
        // 泳池水路自动分流：水池行只刷水路僵尸，陆地行不刷水路僵尸
        const bool isWaterZt = (zt == ZombieType::DuckyTubeZombie ||
                                zt == ZombieType::SnorkelZombie ||
                                zt == ZombieType::DolphinRiderZombie);
        if (isWaterRow(row)) {
            if (!isWaterZt) {
                zt = ZombieType::DuckyTubeZombie;
            }
        } else if (isWaterZt) {
            zt = ZombieType::NormalZombie;
        }
        pendingWaveZombies++;
        QTimer::singleShot(delayMs, this, [=]() {
            if (pendingWaveZombies > 0) pendingWaveZombies--;
            if (gameEnded) return;
            ZombieGenerate(zt, row, spawnX);
        });
    }
}
//给selectpanel加载卡片
void GameScene::cardAvailable(){
    qDebug() << "into cardAvailable()函数";
    if(selectPlant && levelData)
    {
        // 先清空，防止重复添加，clearCards是删除所有卡片，免得重复创造
        selectPlant->clearCards();
        for (int var = 0; var < levelData->pName.size(); ++var) {
            QString path = ":/res/GameRes/images/" + levelData->pName[var] + ".png";
            selectPlant->addCard(path);
        }
    }
    qDebug() << "out of cardAvailable()函数";
}
//添加元素到gamescene
void GameScene::addItem(QGraphicsItem* item){
    QGraphicsScene::addItem(item);
}
void GameScene::addItem(MyObject* item){
    QGraphicsScene::addItem(item);

    connect(this,&GameScene::GamePause,item,&MyObject::GamePause);
    connect(this,&GameScene::GameContinue,item,&MyObject::GameContinue);
    connect(this,&GameScene::GameOver,item,&MyObject::GameOver);
}
//析构函数
GameScene::~GameScene(){
    Zombie::zombieNum = 0;//退出场景时清空僵尸计数，防止影响下一局
    delete soundManager;
    disconnect();
    delete levelData;//GameScene 拥有 levelData 的所有权（dominator 作为场景图元由场景释放）
    levelData = nullptr;
    // delete shovel; // 场景会自动删除这些 item
    // delete gameBg;
}


void GameScene::showZombieWon(){
    if(gameEnded) return;
    gameEnded = true;
    pendingWaveZombies = 0;
    // 停止波次计时
    if(waveTimer->isActive()) waveTimer->stop();

    // 停止背景音乐
    bgMus->stop();

    // 播放音效
    playSoundEffect("qrc:/res/GameRes/audio/scream.wav");
    playSoundEffect("qrc:/res/GameRes/audio/losemusic.mp3");

    // 定住所有僵尸和植物
    emit GamePause();

    // 获取视图
    QList<QGraphicsView *> views = this->views();
    if (views.isEmpty()) return;
    QGraphicsView* view = views.first();

    // 视口平移动画
    QRectF startRect = view->sceneRect();
    // 向左移动视口 250 像素（即看到左边的内容），相当于背景向右移
    QRectF endRect = startRect.translated(-150, 0);

    QTimeLine* timeLine = new QTimeLine(2000, this);
    timeLine->setFrameRange(0, 100);
    timeLine->setUpdateInterval(20);
    timeLine->setEasingCurve(QEasingCurve::InOutQuad);

    // 显示图片
    QGraphicsPixmapItem* wonItem = new QGraphicsPixmapItem(QPixmap(":/res/GameRes/images/ZombiesWon.png"));
    wonItem->setZValue(100);
    addItem(wonItem);

    // 动画更新
    connect(timeLine, &QTimeLine::valueChanged, this, [=](qreal value){
        // 插值计算当前 sceneRect
        qreal t = value;
        qreal x = startRect.x() * (1-t) + endRect.x() * t;
        qreal y = startRect.y() * (1-t) + endRect.y() * t;
        QRectF currentRect(x, y, startRect.width(), startRect.height());
        view->setSceneRect(currentRect);

        // 更新图片位置，使其始终在视口中心
        int imgW = wonItem->pixmap().width();
        int imgH = wonItem->pixmap().height();
        QPointF center = currentRect.center();
        wonItem->setPos(center.x() - imgW/2, center.y() - imgH/2);
    });

    timeLine->start();

    // 可以在动画结束后 emit GameOver
    connect(timeLine, &QTimeLine::finished, this, [=](){
         timeLine->deleteLater();
         emit GameSuccess(false);
         emit GameOver();
    });
}

void GameScene::showPlayerWon(QPointF pos){
    if(gameEnded) return;
    gameEnded = true;
    pendingWaveZombies = 0;
    // 停止波次计时
    if(waveTimer->isActive()) waveTimer->stop();

    // 停止背景音乐
    bgMus->stop();

    // 播放胜利音乐
    // playSoundEffect("qrc:/res/GameRes/audio/winmusic.mp3");

    // 清除所有僵尸
    emit GamePause();

    // 创建通关掉落物（有奖励植物则掉落新植物卡牌，否则掉落金奖杯）
    Trophy *trophy = levelData
                         ? new Trophy(nullptr,
                                      levelData->rewardPlantImg,
                                      levelData->rewardPlantName,
                                      levelData->rewardPlantDesc,
                                      levelData->rewardPlantCost)
                         : new Trophy();
    addItem(trophy);

    // 限制在可见草坪范围内，避免最后一只僵尸死在边缘导致卡牌点不到
    QPointF dropPos(qBound(260.0, pos.x(), 940.0), qBound(140.0, pos.y(), 480.0));
    trophy->setPos(dropPos);
    trophy->setZValue(150); // 确保在所有草坪与 HUD 上方

    connect(trophy, &Trophy::victoryAnimationFinished, this, &GameScene::GameOver);

    //记录setting，又解锁新关卡（不超过实际实现的关卡数）
    settings->beginGroup("LevelInfo");
    int currUnlock = settings->value("unlockedLevel", 1).toInt();
    int limit = qMin(settings->value("limitLevel", GameLevelCount()).toInt(), GameLevelCount());
    if(currUnlock<limit
        && levelData->eName == QString::number(currUnlock))settings->setValue("unlockedLevel",currUnlock+1);
    settings->endGroup();





}



//得到僵尸（直接从轻量列表读取并惰性清理已死/销毁/已魅惑项，不再遍历整个场景）
QList<Zombie*> GameScene::getZombies(){
    QList<Zombie*> res;
    for (int i = activeZombies.size() - 1; i >= 0; --i) {
        Zombie *z = activeZombies[i].data();
        if (!z || z->IsDead() || z->isHypnotized()) {
            activeZombies.removeAt(i);
        } else {
            res.push_back(z);
        }
    }
    return res;
}
QList<Zombie*> GameScene::getZombiesRow(int r){
    QList<Zombie*> res;
    for (int i = activeZombies.size() - 1; i >= 0; --i) {
        Zombie *z = activeZombies[i].data();
        if (!z || z->IsDead() || z->isHypnotized()) {
            activeZombies.removeAt(i);
        } else if (rowAtY(z->y()) == r) {
            res.push_back(z);
        }
    }
    return res;
}
bool GameScene::hasZombieInRange(qreal myX, qreal myY, qreal rangeX, qreal rowTol){
    for (int i = activeZombies.size() - 1; i >= 0; --i) {
        Zombie *z = activeZombies[i].data();
        if (!z || z->IsDead() || z->isHypnotized()) {
            activeZombies.removeAt(i);
            continue;
        }
        if (z->isSubmerged()) continue;
        const qreal dx = z->x() - myX;
        if (dx >= -20.0 && dx <= rangeX && qAbs(z->y() - myY) <= rowTol) {
            return true;
        }
    }
    return false;
}
Zombie* GameScene::findHitZombie(const QPointF &bulletPos, qreal hitX, qreal hitY){
    Zombie *closest = nullptr;
    qreal bestDx = 1e9;
    for (int i = activeZombies.size() - 1; i >= 0; --i) {
        Zombie *z = activeZombies[i].data();
        if (!z || z->IsDead() || z->isHypnotized()) {
            activeZombies.removeAt(i);
            continue;
        }
        if (z->isSubmerged()) continue;
        const qreal dx = qAbs(z->x() - bulletPos.x());
        if (dx <= hitX && qAbs(z->y() - bulletPos.y()) <= hitY && dx < bestDx) {
            bestDx = dx;
            closest = z;
        }
    }
    return closest;
}
void GameScene::registerTorchwood(Plant *tw){
    if (tw) activeTorchwoods.push_back(QPointer<Plant>(tw));
}
Plant* GameScene::findTorchwoodAt(const QPointF &bulletPos, qreal hitX, qreal hitY){
    for (int i = activeTorchwoods.size() - 1; i >= 0; --i) {
        Plant *tw = activeTorchwoods[i].data();
        if (!tw || tw->IsDead()) {
            activeTorchwoods.removeAt(i);
            continue;
        }
        const QPointF p = tw->scenePos();
        if (qAbs(p.x() - bulletPos.x()) <= hitX && qAbs(p.y() - bulletPos.y()) <= hitY) {
            return tw;
        }
    }
    return nullptr;
}
int GameScene::checkScaredyRow(qreal myX, qreal myY){
    int flag = 0; // 0: 无僵尸, 1: 远处有僵尸可射击, 2: 近处有僵尸躲起来
    for (int i = activeZombies.size() - 1; i >= 0; --i) {
        Zombie *z = activeZombies[i].data();
        if (!z || z->IsDead() || z->isHypnotized()) {
            activeZombies.removeAt(i);
            continue;
        }
        const qreal dx = z->x() - myX;
        if (dx >= -20.0 && dx <= 720.0 && qAbs(z->y() - myY) <= 55.0) {
            if (qAbs(dx) > 220.0 && flag != 2) {
                flag = 1;
            } else {
                flag = 2;
            }
        }
    }
    return flag;
}


//播放短时音效,use cache
void GameScene::playSoundEffect(const QString& soundPath){
    if(soundManager){
        soundManager->playSoundEffect(soundPath);
    }
}
