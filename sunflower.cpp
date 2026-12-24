#include "sunflower.h"

SunFlower::SunFlower(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/SunFlower/SunFlower1.gif", 80),
      sunlightInterval(15000) // 原版风格稳定产出：种下 6s 产第一颗，之后每 15s 稳定产 25 阳光
{
    m_detectTimer = new QTimer(this);
    m_detectTimer->setSingleShot(false);
    SunFlower::plantAction();
    // 种下后 6 秒产出第一颗阳光，随后进入 15 秒固定周期（由 Plant::GamePause/Continue 自动联动暂停）
    QTimer::singleShot(6000, this, [this]() {
        if (isDead) return;
        emit findZombie(nullptr);
        if (m_detectTimer && !m_detectTimer->isActive()) {
            m_detectTimer->start(sunlightInterval);
        }
    });
}

void SunFlower::plantAction()
{
    auto produceOne = [this]() {
        if (isDead || !scene()) return;
        CurrentGif = ":/res/GameRes/images/Plants/SunFlower/SunFlower2.gif";
        ToCurrentGif();
        QTimer::singleShot(1200, this, [this]() {
            if (isDead || !scene()) return;
            const qreal x = QRandomGenerator::global()->generateDouble() * 14.0 - 7.0;
            const qreal y = QRandomGenerator::global()->generateDouble() * 10.0 + 14.0;
            SunLight *sunlight = new SunLight(25);
            sunlight->setPos(mapToScene(QPointF(x, y)));
            emit sunlightProduce(sunlight);
            scene()->addItem(sunlight);
            CurrentGif = ":/res/GameRes/images/Plants/SunFlower/SunFlower1.gif";
            ToCurrentGif();
        });
    };

    connect(this, &Plant::findZombie, this, [produceOne](MyObject*) { produceOne(); });
    connect(m_detectTimer, &QTimer::timeout, this, produceOne);
}

SunFlower::~SunFlower()
{
}
