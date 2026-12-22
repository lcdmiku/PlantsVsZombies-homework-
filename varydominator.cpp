#include "varydominator.h"
#include "gamescene.h"
#include "animate.h"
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

Dominator_2::Dominator_2():Dominator(":/res/GameRes/images/miku.gif")
{

}
Dominator_3::Dominator_3():Dominator(":/res/GameRes/images/xana_small.png")
{

}
