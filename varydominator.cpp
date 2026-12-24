#include "varydominator.h"
#include "gamescene.h"
#include "animate.h"
#include "sunshroom.h"
#include <QTimer>

Dominator_1_1::Dominator_1_1()
    : Dominator(":/res/GameRes/images/scarysan_small.png")
{
}

void Dominator_1_1::waveEvent()
{
    connect(this, &Dominator::waveStart, this, [=](int currwave) {
        stopRandomWalk();
        Animate(this).duration(AnimationType::Move, 800)
            .move(QPointF(coordinate.getX(4), coordinate.getY(1)), false);

        switch (currwave) {
        case 0:
            scheduleSteps({
                {800,  [=](){ setDialog("喂！那边发呆的家伙，别睡了！"); }},
                {2200, [=](){ setDialog("臭僵尸马上就要摸到本小姐的房子了，你先替本小姐守着中间这条草坪！"); }},
                {2600, [=](){ setDialog("……哈？你就只带了一张豌豆射手，连向日葵都没有？真是寒酸得看不下去！"); }},
                {2500, [=](){
                    setDialog("天上掉的阳光记得点——要不要本小姐大发慈悲先赏你一点启动资金？",
                              {"谢谢Scary大人！", "我自己捡就行"}, {101, 102});
                }}
            });
            break;
        case 1:
            showBriefDialog(1200, "把上方卡槽里的豌豆射手拖到中间草坪上就能打僵尸，别丢本小姐的脸！", 3500);
            QTimer::singleShot(5000, this, [=]() { randomWalk(); });
            break;
        case 2:
            scheduleSteps({
                {1500, [=](){ setDialog("哦？居然挡住了第一批……看来不是完全没用嘛。"); }},
                {2500, [=](){
                    setDialog("本小姐手痒想测测你的反应——要不要来点‘加餐’？",
                              {"放马过来！", "先帮我种一棵豌豆"}, {103, 104});
                }}
            });
            break;
        case 3:
            showBriefDialog(1500, "最后一波来啦！扛住这一波，下一关就允许你解锁向日葵，不用这么寒酸了～", 3500);
            QTimer::singleShot(5200, this, [=]() { randomWalk(); });
            break;
        default:
            break;
        }
    });
}

void Dominator_1_1::btnEvent()
{
    GameScene *gamescene = getGameScene();
    if (!gamescene) return;

    connect(this, &Dominator::branchTriggered, this, [=](int id) {
        switch (id) {
        case 101: // 接受启动阳光
            setDialog("哼，算你识相！拿去赶紧种两棵豌豆，别让僵尸靠近房子！");
            giveSunlight(4, 25);
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        case 102: // 拒绝但 Scary 大人嘴硬塞 50
            setDialog("嘴还挺硬嘛……行，那这 50 阳光算本小姐掉地上的，才不是怕你输呢！");
            giveSunlight(2, 25);
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        case 103: // 接受加餐：多刷 1 只普通僵尸 + 送 50 阳光
            setDialog("很有胆量嘛！本小姐给你加一只僵尸热热身，顺便赏你 50 阳光！");
            ZombieGenerate(ZombieType::NormalZombie, 2, 1050);
            giveSunlight(2, 25);
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        case 104: { // 嘴硬帮忙在中路空位免费种一棵豌豆
            setDialog("切，真没出息……只此一次哦，本小姐亲自动手帮你种一棵！");
            bool planted = false;
            for (int c = 0; c < 5 && !planted; ++c) {
                planted = plant(PlantType::PEASHOOTER, 2, c);
            }
            if (!planted) giveSunlight(4, 25);
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        }
        default:
            hideDialog();
            randomWalk();
            break;
        }
    });
}

Dominator_1_2::Dominator_1_2()
    : Dominator(":/res/GameRes/images/scarysan_small.png")
{
}

void Dominator_1_2::waveEvent()
{
    connect(this, &Dominator::waveStart, this, [=](int currwave) {
        if (sunlightTax > 0 && currwave > 0) {
            stealSunlight(sunlightTax);
        }
        stopRandomWalk();
        Animate(this).duration(AnimationType::Move, 800)
            .move(QPointF(coordinate.getX(4), coordinate.getY(1)), false);

        switch (currwave) {
        case 0:
            scheduleSteps({
                {800,  [=](){ setDialog("看你上次勉强守住了，本小姐大发慈悲把草坪扩成了三条！"); }},
                {2400, [=](){ setDialog("向日葵也批准给你用了——赶紧种在最左边产阳光，别总指望天上掉馅饼！"); }},
                {2600, [=](){
                    setDialog("三条路可比一条路累多了，要不要跟本小姐借 100 阳光当启动资金？",
                              {"借 100 阳光！", "不用，我自己种向日葵"}, {201, 202});
                }}
            });
            break;
        case 1:
            showBriefDialog(1200, "记住啦：向日葵种后排产阳光，豌豆射手放前面输出，这叫阵型懂不懂！", 3500);
            QTimer::singleShot(5000, this, [=]() { randomWalk(); });
            break;
        case 2:
            scheduleSteps({
                {1500, [=](){ setDialog(sunlightTax > 0 ? "顺手扣了点利息～三路一起出怪，手忙脚乱了吧？" : "三路一起出怪，手忙脚乱了吧？"); }},
                {2400, [=](){
                    setDialog("看在你这么努力的份上，本小姐给你一次援助机会：",
                              {"帮我种两棵向日葵", "帮我清掉两只僵尸"}, {203, 204});
                }}
            });
            break;
        case 3:
            showBriefDialog(1500, "不错嘛，不过最后一大波僵尸马上要到了，快把三路火力补齐！", 3200);
            QTimer::singleShot(5000, this, [=]() { randomWalk(); });
            break;
        case 4:
            showBriefDialog(1500, "一大波僵尸来啦！扛住这一波，本小姐就把坚果墙也借给你用！", 3500);
            QTimer::singleShot(5200, this, [=]() { randomWalk(); });
            break;
        default:
            break;
        }
    });
}

void Dominator_1_2::btnEvent()
{
    GameScene *gamescene = getGameScene();
    if (!gamescene) return;

    connect(this, &Dominator::branchTriggered, this, [=](int id) {
        switch (id) {
        case 201: // 借 100 阳光，每波收 25 利息
            setDialog("哼，记账上了！拿去 100 阳光，后面每波本小姐要收 25 阳光利息哦～");
            giveSunlight(4, 25);
            sunlightTax = 25;
            QTimer::singleShot(2600, this, [=]() { hideDialog(); randomWalk(); });
            break;
        case 202: // 拒绝借款
            setDialog("哟，还挺有骨气！那本小姐就看看你能种出几棵向日葵～");
            QTimer::singleShot(2400, this, [=]() { hideDialog(); randomWalk(); });
            break;
        case 203: { // 在后排（第 0/1 列，行 1~3）免费种 2 棵向日葵
            setDialog("切，真拿你没办法……本小姐亲自帮你种两棵向日葵，只此一次！");
            int planted = 0;
            for (int c = 0; c < 3 && planted < 2; ++c) {
                for (int r = 1; r <= 3 && planted < 2; ++r) {
                    if (plant(PlantType::SUNLIGHT, r, c)) planted++;
                }
            }
            if (planted < 2) giveSunlight(4 - planted * 2, 25);
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        }
        case 204: { // 清除场上最多 2 只僵尸（若场上暂时没怪则送 75 阳光）
            setDialog("哼，看本小姐出手！臭僵尸给我滚出去！");
            QList<Zombie*> zs = gamescene->getZombies();
            int cleared = 0;
            for (Zombie *z : zs) {
                if (z && !z->IsDead()) {
                    z->beHeated(99999, DieType::Normal);
                    if (++cleared >= 2) break;
                }
            }
            if (cleared == 0) giveSunlight(3, 25);
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        }
        default:
            hideDialog();
            randomWalk();
            break;
        }
    });
}

Dominator_1_3::Dominator_1_3()
    : Dominator(":/res/GameRes/images/scarysan_small.png")
{
}

void Dominator_1_3::waveEvent()
{
    connect(this, &Dominator::waveStart, this, [=](int currwave) {
        stopRandomWalk();
        Animate(this).duration(AnimationType::Move, 800)
            .move(QPointF(coordinate.getX(4), coordinate.getY(1)), false);

        switch (currwave) {
        case 0:
            scheduleSteps({
                {800,  [=](){ setDialog("这次把坚果墙和右上角的铲子都给你配齐了——种歪了记得自己挖掉，别让本小姐强迫症犯了！"); }},
                {2800, [=](){ setDialog("哦对了，待会有戴着橙色路障帽的臭僵尸，脑袋硬得很，拿坚果墙顶在前面挡住它！"); }},
                {3200, [=](){ hideDialog(); randomWalk(); }}
            });
            break;
        case 1:
            showBriefDialog(1200, "路障僵尸血厚得多，单靠一棵豌豆打得慢，前排记得摆坚果墙！", 3500);
            QTimer::singleShot(5000, this, [=]() { randomWalk(); });
            break;
        case 2:
            scheduleSteps({
                {1500, [=](){ setDialog("啧，看你前排摇摇欲坠的，本小姐真替你捏把汗呢～"); }},
                {2400, [=](){
                    setDialog("要不要本小姐亲自帮你摆一排坚果墙？不过要收 25 阳光跑腿费哦！",
                              {"要！付 25 阳光", "不用，我自己摆"}, {301, 302});
                }}
            });
            break;
        case 3:
            showBriefDialog(1500, "表现还行嘛！最后一大波路障僵尸马上要冲过来了，快加固前排！", 3200);
            QTimer::singleShot(5000, this, [=]() { randomWalk(); });
            break;
        case 4:
            showBriefDialog(1500, "一大波僵尸来啦！扛住这一波，本小姐就把超厉害的土豆雷交给你！", 3500);
            QTimer::singleShot(5200, this, [=]() { randomWalk(); });
            break;
        default:
            break;
        }
    });
}

void Dominator_1_3::btnEvent()
{
    GameScene *gamescene = getGameScene();
    if (!gamescene) return;

    connect(this, &Dominator::branchTriggered, this, [=](int id) {
        switch (id) {
        case 301: { // 付 25 阳光，在 1~3 行前排（第 4/5/3 列空位）免费种 3 棵坚果墙
            setDialog("算你大方！本小姐这就亲自给你筑起坚果防线～");
            stealSunlight(25);
            const QList<int> cols = { 4, 5, 3, 6 };
            for (int r = 1; r <= 3; ++r) {
                for (int c : cols) {
                    if (plant(PlantType::WALLNUT, r, c)) break;
                }
            }
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        }
        case 302: // 拒绝但 Scary 大人傲娇送 25 阳光
            setDialog("切，小气鬼！那这 25 阳光本小姐赏你了，待会别哭着求我！");
            giveSunlight(1, 25);
            QTimer::singleShot(2400, this, [=]() { hideDialog(); randomWalk(); });
            break;
        default:
            hideDialog();
            randomWalk();
            break;
        }
    });
}

Dominator_1_4::Dominator_1_4()
    : Dominator(":/res/GameRes/images/scarysan_small.png")
{
}

void Dominator_1_4::waveEvent()
{
    connect(this, &Dominator::waveStart, this, [=](int currwave) {
        stopRandomWalk();
        Animate(this).duration(AnimationType::Move, 800)
            .move(QPointF(coordinate.getX(4), coordinate.getY(1)), false);

        switch (currwave) {
        case 0:
            scheduleSteps({
                {800,  [=](){ setDialog("整个院子五条路全铺好啦！不过开局只给你 50 阳光，别慌——"); }},
                {2400, [=](){ setDialog("这关新解锁的土豆雷只要 25 阳光！前期别急着铺豌豆，提前埋颗土豆雷，连路障都能一炸带走！"); }},
                {3400, [=](){ hideDialog(); randomWalk(); }}
            });
            break;
        case 1:
            showBriefDialog(1200, "记住啦：土豆雷需要几秒钻出地面武装，要提前种在离僵尸远一点的位置，省下阳光多种向日葵！", 3800);
            QTimer::singleShot(5200, this, [=]() { randomWalk(); });
            break;
        case 2:
            scheduleSteps({
                {1500, [=](){
                    setDialog("本小姐在边路放了一只路障僵尸，专门给你练手土豆雷！");
                    ZombieGenerate(ZombieType::ConeZombie, 0, 1080);
                }},
                {2600, [=](){
                    setDialog("五路全开是不是有点照顾不过来？要不要本小姐顺手在上下两路帮你埋两颗土豆雷？",
                              {"要，帮我埋两颗！", "不用，我自己来"}, {401, 402});
                }}
            });
            break;
        case 4:
            showBriefDialog(1500, "五路阵型已经差不多了！最后一大波僵尸马上就到，稳住就能拿樱桃炸弹！", 3200);
            QTimer::singleShot(5000, this, [=]() { randomWalk(); });
            break;
        case 5:
            showBriefDialog(1500, "一大波僵尸来啦！扛住这一波，本小姐就把能炸翻一整片的樱桃炸弹交给你！", 3500);
            QTimer::singleShot(5200, this, [=]() { randomWalk(); });
            break;
        default:
            break;
        }
    });
}

void Dominator_1_4::btnEvent()
{
    GameScene *gamescene = getGameScene();
    if (!gamescene) return;

    connect(this, &Dominator::branchTriggered, this, [=](int id) {
        switch (id) {
        case 401: { // 在上下两条边路（行 0 和行 4）免费埋 2 棵土豆雷
            setDialog("拿去吧～等它们钻出地面就能炸翻路障，本小姐够意思吧！");
            const QList<int> cols = { 3, 4, 2, 5 };
            for (int r : { 0, 4 }) {
                for (int c : cols) {
                    if (plant(PlantType::POTATOMINE, r, c)) break;
                }
            }
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        }
        case 402: // 拒绝则赏 50 阳光种向日葵
            setDialog("哼，这么自信？那这 50 阳光赏你买向日葵去吧！");
            giveSunlight(2, 25);
            QTimer::singleShot(2400, this, [=]() { hideDialog(); randomWalk(); });
            break;
        default:
            hideDialog();
            randomWalk();
            break;
        }
    });
}

Dominator_1_5::Dominator_1_5()
    : Dominator(":/res/GameRes/images/scarysan_small.png")
{
}

void Dominator_1_5::waveEvent()
{
    connect(this, &Dominator::waveStart, this, [=](int currwave) {
        stopRandomWalk();
        Animate(this).duration(AnimationType::Move, 800)
            .move(QPointF(coordinate.getX(4), coordinate.getY(1)), false);

        switch (currwave) {
        case 0:
            scheduleSteps({
                {800,  [=](){ setDialog("这次把压箱底的樱桃炸弹也交给你啦！待会会有戴铁桶的硬骨头僵尸，豌豆打半天都不掉漆～"); }},
                {2800, [=](){ setDialog("看到铁桶僵尸扎堆的时候，直接在他们中间放一颗樱桃炸弹，一秒清场超解压！"); }},
                {3200, [=](){ hideDialog(); randomWalk(); }}
            });
            break;
        case 2:
            stealSunlight(25);
            showBriefDialog(1200, "顺手收 25 阳光‘场地维护费’～铁桶僵尸要上场了，手里记得留点阳光应急！", 3500);
            QTimer::singleShot(5000, this, [=]() { randomWalk(); });
            break;
        case 3:
            scheduleSteps({
                {1500, [=](){ setDialog("第一大波铁桶僵尸来啦！才不是怕你扛不住，只是怕把院子踩脏！"); }},
                {2400, [=](){
                    setDialog("本小姐破例给你一次紧急支援，二选一：",
                              {"给我 200 阳光买樱桃炸弹！", "给全场植物加攻速！"}, {501, 502});
                }}
            });
            break;
        case 5:
            showBriefDialog(1500, "最后一大波来啦！守住这一波，本小姐就把能冻住僵尸的寒冰射手交给你！", 3500);
            QTimer::singleShot(5200, this, [=]() { randomWalk(); });
            break;
        default:
            break;
        }
    });
}

void Dominator_1_5::btnEvent()
{
    GameScene *gamescene = getGameScene();
    if (!gamescene) return;

    connect(this, &Dominator::branchTriggered, this, [=](int id) {
        switch (id) {
        case 501: // 送 200 阳光正好买一颗樱桃炸弹救急
            setDialog("拿去吧！挑铁桶最扎堆的地方放樱桃炸弹，送他们一起上天～");
            giveSunlight(8, 25);
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        case 502: // 全场已有植物攻速提升 30%
            setDialog("火力压制派嘛～哼，本小姐给你的植物全部提速 30%！");
            for (int r = 0; r < 5; ++r) {
                for (int c = 0; c < 9; ++c) {
                    setPlantSpeedRate(1.3, r, c);
                }
            }
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        default:
            hideDialog();
            randomWalk();
            break;
        }
    });
}

Dominator_1_6::Dominator_1_6()
    : Dominator(":/res/GameRes/images/scarysan_small.png")
{
}

void Dominator_1_6::waveEvent()
{
    connect(this, &Dominator::waveStart, this, [=](int currwave) {
        stopRandomWalk();
        Animate(this).duration(AnimationType::Move, 800)
            .move(QPointF(coordinate.getX(4), coordinate.getY(1)), false);

        switch (currwave) {
        case 0:
            scheduleSteps({
                {800,  [=](){ setDialog("六张白天植物卡齐备啦！这次新解锁的寒冰射手能把僵尸冻成慢动作——"); }},
                {2600, [=](){ setDialog("待会有举着厚铁门的铁栅门僵尸和铁桶一起压过来，用寒冰射手拖慢他们再集火输出！"); }},
                {3400, [=](){ hideDialog(); randomWalk(); }}
            });
            break;
        case 2:
            showBriefDialog(1200, "铁栅门僵尸来啦！把寒冰射手放在主力输出路，冰冻减速能多争取一倍输出时间！", 3500);
            QTimer::singleShot(5000, this, [=]() { randomWalk(); });
            break;
        case 3:
            scheduleSteps({
                {1500, [=](){ setDialog("第一大波铁桶+铁门僵尸压过来了！要不要本小姐帮你给他们降降温？"); }},
                {2400, [=](){
                    setDialog("二选一，本小姐大发慈悲：",
                              {"帮我种一棵寒冰射手！", "开启护眼减速模式！"}, {601, 602});
                }}
            });
            break;
        case 5:
            showBriefDialog(1500, "最后一大波来啦！守住这一关，本小姐就把一口吞僵尸的大嘴花交给你～", 3800);
            QTimer::singleShot(5500, this, [=]() { randomWalk(); });
            break;
        default:
            break;
        }
    });
}

void Dominator_1_6::btnEvent()
{
    GameScene *gamescene = getGameScene();
    if (!gamescene) return;

    connect(this, &Dominator::branchTriggered, this, [=](int id) {
        switch (id) {
        case 601: { // 在中路（优先行 2，其次行 1/3）免费种 1 棵寒冰射手
            setDialog("拿去吧！只此一次哦，看本小姐亲手种的寒冰射手多给力！");
            bool planted = false;
            for (int r : { 2, 1, 3, 0, 4 }) {
                for (int c : { 1, 2, 3, 0 }) {
                    if (plant(PlantType::SNOWPEASHOOTER, r, c)) {
                        planted = true;
                        break;
                    }
                }
                if (planted) break;
            }
            if (!planted) giveSunlight(7, 25);
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        }
        case 602: // 开启护眼模式（全场僵尸减速 20%）
            setDialog("真懂本小姐的心思～护眼模式开启，全场僵尸统统减速 20%！");
            ProtectEyes();
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        default:
            hideDialog();
            randomWalk();
            break;
        }
    });
}

Dominator_1_7::Dominator_1_7()
    : Dominator(":/res/GameRes/images/scarysan_small.png")
{
}

void Dominator_1_7::waveEvent()
{
    connect(this, &Dominator::waveStart, this, [=](int currwave) {
        stopRandomWalk();
        Animate(this).duration(AnimationType::Move, 800)
            .move(QPointF(coordinate.getX(4), coordinate.getY(1)), false);

        switch (currwave) {
        case 0:
            scheduleSteps({
                {800,  [=](){ setDialog("大嘴花终于解锁啦！不管铁桶、铁门还是橄榄球，它张嘴就是一口吞！"); }},
                {2600, [=](){ setDialog("不过咀嚼消化的时候很脆弱，记得在它前面摆一棵坚果墙护着，懂不懂？"); }},
                {3200, [=](){ hideDialog(); randomWalk(); }}
            });
            break;
        case 2:
            showBriefDialog(1200, "铁桶和铁栅门扎堆来啦！大嘴花无视护甲一口一个，配坚果墙最稳！", 3500);
            QTimer::singleShot(5000, this, [=]() { randomWalk(); });
            break;
        case 3:
            scheduleSteps({
                {1500, [=](){ setDialog("第一大波重甲僵尸冲过来了！本小姐大发慈悲帮你一把："); }},
                {2400, [=](){
                    setDialog("二选一，别说本小姐小气：",
                              {"帮我摆一对坚果+大嘴花！", "送我 150 阳光自己种大嘴花！"}, {701, 702});
                }}
            });
            break;
        case 5:
            showBriefDialog(1500, "最后一大波冲锋！扛住这关，本小姐就把一格顶两格的双发射手交给你～", 3800);
            QTimer::singleShot(5500, this, [=]() { randomWalk(); });
            break;
        default:
            break;
        }
    });
}

void Dominator_1_7::btnEvent()
{
    GameScene *gamescene = getGameScene();
    if (!gamescene) return;

    connect(this, &Dominator::branchTriggered, this, [=](int id) {
        switch (id) {
        case 701: { // 在中路（或邻近行）摆一对“大嘴花 + 前置坚果墙”经典组合
            setDialog("看好了，大嘴花躲在坚果后面一口一个，这才叫教科书级配合！");
            bool placed = false;
            for (int r : { 2, 1, 3, 0, 4 }) {
                if (plant(PlantType::CHOMPER, r, 3)) {
                    plant(PlantType::WALLNUT, r, 4);
                    placed = true;
                    break;
                }
            }
            if (!placed) giveSunlight(6, 25);
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        }
        case 702: // 送 150 阳光正好买一棵大嘴花
            setDialog("拿去 150 阳光！挑最肉的铁桶或者橄榄球喂给大嘴花吧～");
            giveSunlight(6, 25);
            QTimer::singleShot(2400, this, [=]() { hideDialog(); randomWalk(); });
            break;
        default:
            hideDialog();
            randomWalk();
            break;
        }
    });
}

Dominator_1_8::Dominator_1_8()
    : Dominator(":/res/GameRes/images/scarysan_small.png")
{
}

void Dominator_1_8::waveEvent()
{
    connect(this, &Dominator::waveStart, this, [=](int currwave) {
        stopRandomWalk();
        Animate(this).duration(AnimationType::Move, 800)
            .move(QPointF(coordinate.getX(4), coordinate.getY(1)), false);

        switch (currwave) {
        case 0:
            scheduleSteps({
                {800,  [=](){ setDialog("白天全套 8 种植物终于集齐啦！新解锁的双发射手一格顶两棵豌豆，省格子又凶猛！"); }},
                {2600, [=](){ setDialog("这关重甲僵尸密得离谱，前期发育稳住后，快用双发射手倾泻双倍豌豆雨！"); }},
                {3200, [=](){ hideDialog(); randomWalk(); }}
            });
            break;
        case 2:
            showBriefDialog(1200, "阳光充裕了就把普通豌豆换成双发射手，配寒冰射手减速，火力直接拉满！", 3500);
            QTimer::singleShot(5000, this, [=]() { randomWalk(); });
            break;
        case 3:
            scheduleSteps({
                {1500, [=](){ setDialog("第一大波重甲军团压境！本小姐给你两个强力支援二选一："); }},
                {2400, [=](){
                    setDialog("选哪个？本小姐亲自给你加 Buff：",
                              {"帮我种一棵双发射手！", "全场植物威力 +30%！"}, {801, 802});
                }}
            });
            break;
        case 5:
            showBriefDialog(1500, "白天章节最后一大波！扛住这一波，本小姐就颁给你毕业奖杯，下一关直面考核 Boss！", 3800);
            QTimer::singleShot(5500, this, [=]() { randomWalk(); });
            break;
        default:
            break;
        }
    });
}

void Dominator_1_8::btnEvent()
{
    GameScene *gamescene = getGameScene();
    if (!gamescene) return;

    connect(this, &Dominator::branchTriggered, this, [=](int id) {
        switch (id) {
        case 801: { // 在中路（或邻近行）免费种 1 棵双发射手
            setDialog("拿去吧！看本小姐亲手种的双发射手突突突有多解压～");
            bool planted = false;
            for (int r : { 2, 1, 3, 0, 4 }) {
                for (int c : { 1, 2, 3, 0 }) {
                    if (plant(PlantType::REPEATER, r, c)) {
                        planted = true;
                        break;
                    }
                }
                if (planted) break;
            }
            if (!planted) giveSunlight(8, 25);
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        }
        case 802: // 全场已有植物威力提升 30%
            setDialog("火力全开！本小姐给全场植物伤害提升 30%，把他们全轰飞！");
            for (int r = 0; r < 5; ++r) {
                for (int c = 0; c < 9; ++c) {
                    setPlantPowerRate(1.3, r, c);
                }
            }
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        default:
            hideDialog();
            randomWalk();
            break;
        }
    });
}

Dominator_2_1::Dominator_2_1()
    : Dominator(":/res/GameRes/images/scarysan_small.png")
{
}

void Dominator_2_1::waveEvent()
{
    connect(this, &Dominator::waveStart, this, [=](int currwave) {
        stopRandomWalk();
        Animate(this).duration(AnimationType::Move, 800)
            .move(QPointF(coordinate.getX(4), coordinate.getY(1)), false);

        switch (currwave) {
        case 0:
            scheduleSteps({
                {800,  [=](){ setDialog("天黑啦！晚上天上可不会掉阳光哦，别傻傻等着天上掉馅饼！"); }},
                {2600, [=](){ setDialog("好在 0 阳光的小喷菇不要钱！虽然射程只有三格，但前期用来免费挡僵尸、省阳光种向日葵超好用！"); }},
                {3400, [=](){ hideDialog(); randomWalk(); }}
            });
            break;
        case 1:
            showBriefDialog(1200, "小喷菇射程短，记得种在稍微靠前的位置，后排抓紧种向日葵攒阳光！", 3500);
            QTimer::singleShot(5000, this, [=]() { randomWalk(); });
            break;
        case 2:
            scheduleSteps({
                {1500, [=](){ setDialog("摸黑打僵尸是不是有点缺阳光？本小姐破例给你一点夜间援助："); }},
                {2400, [=](){
                    setDialog("二选一，别说本小姐不管你：",
                              {"帮我摆三棵小喷菇！", "送我 50 阳光种向日葵！"}, {2101, 2102});
                }}
            });
            break;
        case 4:
            showBriefDialog(1500, "黑夜第一关最后一大波！守住这一波，本小姐就把夜晚专属的阳光菇交给你！", 3500);
            QTimer::singleShot(5200, this, [=]() { randomWalk(); });
            break;
        default:
            break;
        }
    });
}

void Dominator_2_1::btnEvent()
{
    GameScene *gamescene = getGameScene();
    if (!gamescene) return;

    connect(this, &Dominator::branchTriggered, this, [=](int id) {
        switch (id) {
        case 2101: { // 在中 3 路前排（第 4/5/3 列）免费种 3 棵小喷菇
            setDialog("拿去吧！免费蘑菇阵摆好啦，省下的阳光赶紧去种向日葵～");
            const QList<int> cols = { 4, 5, 3, 2 };
            for (int r = 1; r <= 3; ++r) {
                for (int c : cols) {
                    if (plant(PlantType::PUFFSHROOM, r, c)) break;
                }
            }
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        }
        case 2102: // 送 50 阳光正好种一棵向日葵
            setDialog("哼，拿去 50 阳光，赶紧把向日葵铺起来！");
            giveSunlight(2, 25);
            QTimer::singleShot(2400, this, [=]() { hideDialog(); randomWalk(); });
            break;
        default:
            hideDialog();
            randomWalk();
            break;
        }
    });
}

Dominator_2_2::Dominator_2_2()
    : Dominator(":/res/GameRes/images/scarysan_small.png")
{
}

void Dominator_2_2::waveEvent()
{
    connect(this, &Dominator::waveStart, this, [=](int currwave) {
        stopRandomWalk();
        Animate(this).duration(AnimationType::Move, 800)
            .move(QPointF(coordinate.getX(4), coordinate.getY(1)), false);

        switch (currwave) {
        case 0:
            scheduleSteps({
                {800,  [=](){ setDialog("黑夜第二关啦！新解锁的阳光菇只要 25 阳光，开局 50 点直接能种两棵！"); }},
                {2600, [=](){ setDialog("刚开始它只产 15 点小阳光，过一会儿长大后就能像向日葵一样产 25 点啦，晚上种它最划算！"); }},
                {3400, [=](){ hideDialog(); randomWalk(); }}
            });
            break;
        case 1:
            showBriefDialog(1200, "前排拿 0 阳光小喷菇白嫖防线，后排狂铺 25 阳光阳光菇，黑夜经济一下就起飞！", 3500);
            QTimer::singleShot(5000, this, [=]() { randomWalk(); });
            break;
        case 3:
            scheduleSteps({
                {1500, [=](){ setDialog("第一大波铁桶僵尸压境啦！本小姐给你两项黑夜特供福利："); }},
                {2400, [=](){
                    setDialog("选哪个？本小姐心情好才帮你的哦～",
                              {"帮我种两棵阳光菇！", "帮我催熟全场阳光菇！"}, {2201, 2202});
                }}
            });
            break;
        case 5:
            showBriefDialog(1500, "最后一大波冲锋！守住这一波，本小姐就把能穿透铁门的大喷菇交给你！", 3500);
            QTimer::singleShot(5200, this, [=]() { randomWalk(); });
            break;
        default:
            break;
        }
    });
}

void Dominator_2_2::btnEvent()
{
    GameScene *gamescene = getGameScene();
    if (!gamescene) return;

    connect(this, &Dominator::branchTriggered, this, [=](int id) {
        switch (id) {
        case 2201: { // 在后排（第 0/1 列）免费种 2 棵阳光菇
            setDialog("拿去吧！两棵阳光菇种好了，晚上再也不愁缺阳光啦～");
            int planted = 0;
            for (int c = 0; c < 3 && planted < 2; ++c) {
                for (int r = 0; r < 5 && planted < 2; ++r) {
                    if (plant(PlantType::SUNSHROOM, r, c)) planted++;
                }
            }
            if (planted < 2) giveSunlight(2, 25);
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        }
        case 2202: { // 催熟场上所有阳光菇立刻长大！
            setDialog("魔法催熟！场上所有小阳光菇统统长大，开始狂产大阳光吧！");
            int grownCnt = 0;
            for (int r = 0; r < 5; ++r) {
                for (int c = 0; c < 9; ++c) {
                    if (PlantArea *area = gamescene->getPlantArea(r, c)) {
                        if (auto *ss = qobject_cast<SunShroom*>(area->getPlant())) {
                            ss->growNow();
                            grownCnt++;
                        }
                    }
                }
            }
            if (grownCnt == 0) giveSunlight(3, 25);
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        }
        default:
            hideDialog();
            randomWalk();
            break;
        }
    });
}

Dominator_2_3::Dominator_2_3()
    : Dominator(":/res/GameRes/images/scarysan_small.png")
{
}

void Dominator_2_3::waveEvent()
{
    connect(this, &Dominator::waveStart, this, [=](int currwave) {
        stopRandomWalk();
        Animate(this).duration(AnimationType::Move, 800)
            .move(QPointF(coordinate.getX(4), coordinate.getY(1)), false);

        switch (currwave) {
        case 0:
            scheduleSteps({
                {800,  [=](){ setDialog("黑夜第三关！新解锁的大喷菇只要 75 阳光，喷出的紫色毒雾能直接穿透整排僵尸！"); }},
                {2600, [=](){ setDialog("待会举着铁门的僵尸会成群涌过来，豌豆打得慢，用大喷菇一喷穿一片超解压！"); }},
                {3400, [=](){ hideDialog(); randomWalk(); }}
            });
            break;
        case 2:
            showBriefDialog(1200, "大喷菇射程足足有四格，摆在坚果墙后面刚好把整排铁门僵尸一起喷翻！", 3500);
            QTimer::singleShot(5000, this, [=]() { randomWalk(); });
            break;
        case 3:
            scheduleSteps({
                {1500, [=](){ setDialog("第一大波铁门军团来了！本小姐破例给你一次夜间支援："); }},
                {2400, [=](){
                    setDialog("二选一，接好啦：",
                              {"帮我种两棵大喷菇！", "全场植物威力 +30%！"}, {2301, 2302});
                }}
            });
            break;
        case 5:
            showBriefDialog(1500, "最后一大波冲锋！扛住这一波，本小姐就把远程射手——胆小菇（本小姐的原型哦～）解锁给你！", 3800);
            QTimer::singleShot(5500, this, [=]() { randomWalk(); });
            break;
        default:
            break;
        }
    });
}

void Dominator_2_3::btnEvent()
{
    GameScene *gamescene = getGameScene();
    if (!gamescene) return;

    connect(this, &Dominator::branchTriggered, this, [=](int id) {
        switch (id) {
        case 2301: { // 在中路/邻近行免费种 2 棵大喷菇
            setDialog("两棵大喷菇就位！看紫色毒雾把铁门僵尸全喷穿吧～");
            int planted = 0;
            for (int r : { 2, 1, 3, 0, 4 }) {
                for (int c : { 3, 4, 2, 5 }) {
                    if (plant(PlantType::FUMESHROOM, r, c)) {
                        planted++;
                        break;
                    }
                }
                if (planted >= 2) break;
            }
            if (planted < 2) giveSunlight(6 - planted * 3, 25);
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        }
        case 2302: // 全场植物威力 +30%
            setDialog("火力升级！全场植物伤害提升 30%，一喷清场！");
            for (int r = 0; r < 5; ++r) {
                for (int c = 0; c < 9; ++c) {
                    setPlantPowerRate(1.3, r, c);
                }
            }
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        default:
            hideDialog();
            randomWalk();
            break;
        }
    });
}

Dominator_2_4::Dominator_2_4()
    : Dominator(":/res/GameRes/images/scarysan_small.png")
{
}

void Dominator_2_4::waveEvent()
{
    connect(this, &Dominator::waveStart, this, [=](int currwave) {
        stopRandomWalk();
        Animate(this).duration(AnimationType::Move, 800)
            .move(QPointF(coordinate.getX(4), coordinate.getY(1)), false);

        switch (currwave) {
        case 0:
            scheduleSteps({
                {800,  [=](){ setDialog("咳咳……终于轮到本小姐的本体——胆小菇登场啦！才、才不是胆小，只是本小姐喜欢在后排优雅地狙击！"); }},
                {2800, [=](){ setDialog("只要 50 阳光、冷却超快、伤害比豌豆还高！记住种在最左边，前面摆坚果挡着，别让臭僵尸靠太近！"); }},
                {3400, [=](){ hideDialog(); randomWalk(); }}
            });
            break;
        case 2:
            showBriefDialog(1200, "僵尸走到两格以内胆小菇就会躲起来哦！前排记得配坚果墙或小喷菇替它挡着！", 3500);
            QTimer::singleShot(5000, this, [=]() { randomWalk(); });
            break;
        case 3:
            scheduleSteps({
                {1500, [=](){ setDialog("第一大波重甲僵尸压过来了！看在本小姐本体的面子上，送你二选一："); }},
                {2400, [=](){
                    setDialog("选哪个？本小姐亲自给你布阵：",
                              {"帮我后排摆三棵胆小菇！", "帮我前排摆三棵坚果护驾！"}, {2401, 2402});
                }}
            });
            break;
        case 5:
            showBriefDialog(1500, "最后一大波冲锋！扛住这一波，本小姐就把能冻结全屏僵尸的寒冰菇交给你！", 3800);
            QTimer::singleShot(5500, this, [=]() { randomWalk(); });
            break;
        default:
            break;
        }
    });
}

void Dominator_2_4::btnEvent()
{
    GameScene *gamescene = getGameScene();
    if (!gamescene) return;

    connect(this, &Dominator::branchTriggered, this, [=](int id) {
        switch (id) {
        case 2401: { // 在后排（第 1/0/2 列）行 1~3 免费种 3 棵胆小菇
            setDialog("三棵胆小菇狙击位就绪！看本小姐的本体大显神威～");
            const QList<int> cols = { 1, 0, 2 };
            for (int r = 1; r <= 3; ++r) {
                for (int c : cols) {
                    if (plant(PlantType::ScaredyShroom, r, c)) break;
                }
            }
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        }
        case 2402: { // 在前排（第 4/5/3 列）行 1~3 免费种 3 棵坚果墙保护胆小菇
            setDialog("三面坚果墙立好了！这下谁也别想靠近吓到胆小菇～");
            const QList<int> cols = { 4, 5, 3, 6 };
            for (int r = 1; r <= 3; ++r) {
                for (int c : cols) {
                    if (plant(PlantType::WALLNUT, r, c)) break;
                }
            }
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        }
        default:
            hideDialog();
            randomWalk();
            break;
        }
    });
}

Dominator_2_5::Dominator_2_5()
    : Dominator(":/res/GameRes/images/scarysan_small.png")
{
}

void Dominator_2_5::waveEvent()
{
    connect(this, &Dominator::waveStart, this, [=](int currwave) {
        stopRandomWalk();
        Animate(this).duration(AnimationType::Move, 800)
            .move(QPointF(coordinate.getX(4), coordinate.getY(1)), false);

        switch (currwave) {
        case 0:
            scheduleSteps({
                {800,  [=](){ setDialog("黑夜第五关！新解锁的寒冰菇只要 75 阳光，种下去瞬间把全场僵尸统统冻成冰雕！"); }},
                {2600, [=](){ setDialog("大波橄榄球僵尸冲锋时放一颗寒冰菇，全屏定身 4 秒再集体减速，趁机把他们全打成筛子！"); }},
                {3400, [=](){ hideDialog(); randomWalk(); }}
            });
            break;
        case 2:
            showBriefDialog(1200, "寒冰菇是一次性全屏控场神器，大波冲锋或者多路同时告急时再放最值！", 3500);
            QTimer::singleShot(5000, this, [=]() { randomWalk(); });
            break;
        case 3:
            scheduleSteps({
                {1500, [=](){ setDialog("第一大波重甲+橄榄球压境啦！本小姐给你寒冰特供支援："); }},
                {2400, [=](){
                    setDialog("选哪个？接好本小姐的魔法：",
                              {"立刻全屏冻结一次！", "送我 150 阳光自由发挥！"}, {2501, 2502});
                }}
            });
            break;
        case 5:
            showBriefDialog(1500, "最后一大波来啦！扛住这一波，本小姐就把最核爆的终极植物——毁灭菇交给你！", 3800);
            QTimer::singleShot(5500, this, [=]() { randomWalk(); });
            break;
        default:
            break;
        }
    });
}

void Dominator_2_5::btnEvent()
{
    GameScene *gamescene = getGameScene();
    if (!gamescene) return;

    connect(this, &Dominator::branchTriggered, this, [=](int id) {
        switch (id) {
        case 2501: { // 立刻免费种一颗寒冰菇触发全屏冻结
            setDialog("极寒降临！全草坪的臭僵尸统统给我冻住不许动！");
            bool planted = false;
            for (int r : { 2, 1, 3, 0, 4 }) {
                for (int c : { 4, 5, 3, 6, 2 }) {
                    if (plant(PlantType::ICESHROOM, r, c)) {
                        planted = true;
                        break;
                    }
                }
                if (planted) break;
            }
            if (!planted) {
                // 满场没空位就直接冻结所有僵尸
                for (Zombie *z : gamescene->getZombies()) {
                    if (z && !z->IsDead()) z->freeze(4000, 10000);
                }
            }
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        }
        case 2502: // 送 150 阳光
            setDialog("拿去 150 阳光，自由发挥吧～");
            giveSunlight(6, 25);
            QTimer::singleShot(2400, this, [=]() { hideDialog(); randomWalk(); });
            break;
        default:
            hideDialog();
            randomWalk();
            break;
        }
    });
}

Dominator_2_6::Dominator_2_6()
    : Dominator(":/res/GameRes/images/scarysan_small.png")
{
}

void Dominator_2_6::waveEvent()
{
    connect(this, &Dominator::waveStart, this, [=](int currwave) {
        stopRandomWalk();
        Animate(this).duration(AnimationType::Move, 800)
            .move(QPointF(coordinate.getX(4), coordinate.getY(1)), false);

        switch (currwave) {
        case 0:
            scheduleSteps({
                {800,  [=](){ setDialog("黑夜章节最终关！全游戏最狂暴的核爆神器——毁灭菇终于解禁啦！"); }},
                {2600, [=](){ setDialog("只要 125 阳光就能把大半个草坪炸成灰，不过原地会留下一个暂时不能种植物的大弹坑，别往自己向日葵堆里放哦！"); }},
                {3600, [=](){ hideDialog(); randomWalk(); }}
            });
            break;
        case 3:
            scheduleSteps({
                {1500, [=](){ setDialog("黑夜第一大波重甲总攻！本小姐给你终章王牌二选一："); }},
                {2400, [=](){
                    setDialog("选哪个？感受一下终极核爆的威力吧：",
                              {"前线空投一颗毁灭菇核爆！", "送我 200 阳光 + 全场加速！"}, {2601, 2602});
                }}
            });
            break;
        case 5:
            showBriefDialog(1500, "黑夜终章最后一大波！扛住这一波，黑夜章节圆满毕业，接下来直面本小姐的最终考核 Boss！", 3800);
            QTimer::singleShot(5500, this, [=]() { randomWalk(); });
            break;
        default:
            break;
        }
    });
}

void Dominator_2_6::btnEvent()
{
    GameScene *gamescene = getGameScene();
    if (!gamescene) return;

    connect(this, &Dominator::branchTriggered, this, [=](int id) {
        switch (id) {
        case 2601: { // 在前线第 5/6/4 列中路空位空投一颗毁灭菇核爆清场
            setDialog("艺术就是爆炸！毁灭菇空投到位，全员卧倒！");
            bool planted = false;
            for (int r : { 2, 1, 3, 0, 4 }) {
                for (int c : { 5, 6, 4, 7, 3 }) {
                    if (plant(PlantType::DOOMSHROOM, r, c)) {
                        planted = true;
                        break;
                    }
                }
                if (planted) break;
            }
            if (!planted) giveSunlight(5, 25);
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        }
        case 2602: // 送 200 阳光 + 全场攻速 +25%
            setDialog("200 阳光加上全场加速 25%！火力倾泻出去吧！");
            giveSunlight(8, 25);
            for (int r = 0; r < 5; ++r) {
                for (int c = 0; c < 9; ++c) {
                    setPlantSpeedRate(1.25, r, c);
                }
            }
            QTimer::singleShot(2500, this, [=]() { hideDialog(); randomWalk(); });
            break;
        default:
            hideDialog();
            randomWalk();
            break;
        }
    });
}

Dominator_2::Dominator_2():Dominator(":/res/GameRes/images/miku.gif")
{

}
Dominator_3::Dominator_3():Dominator(":/res/GameRes/images/xana_small.png")
{

}
