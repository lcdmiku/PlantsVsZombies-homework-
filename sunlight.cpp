#include "sunlight.h"
#include "gamescene.h"
#include <QCursor>

SunLight::SunLight()
    : QGraphicsObject(nullptr), sunlightTroughPos(290, 0), clickable(true)
{
    int gen = QRandomGenerator::global()->bounded(1, 3);
    sunlightValue = gen * 50;
    int side = qRound(50 * (0.5 * gen + 0.5));
    initSharedFrames(QSize(side, side));
}

SunLight::SunLight(int sunlightVal)
    : QGraphicsObject(nullptr), sunlightValue(sunlightVal), sunlightTroughPos(290, 0), clickable(true)
{
    int side = (sunlightVal >= 50) ? 72 : (sunlightVal < 25 ? 46 : 60);
    initSharedFrames(QSize(side, side));
}

void SunLight::initSharedFrames(const QSize &size)
{
    drawSize = size;
    setCursor(Qt::PointingHandCursor);

    timer = new QTimer(this);
    timer->setSingleShot(true);
    connect(timer, &QTimer::timeout, this, &QObject::deleteLater);
    timer->start(20000);

    // 共享全局 Sun.gif 解码帧，不再为每颗阳光单独创建 QMovie(CacheAll)
    frames = GifFrames::get(":/res/GameRes/images/Sun.gif");
    if (frames && frames->frames.size() > 1) {
        frameTimer = new QTimer(this);
        connect(frameTimer, &QTimer::timeout, this, [this]() {
            if (!frames || frames->frames.isEmpty()) return;
            frameIdx = (frameIdx + 1) % frames->frames.size();
            update();
        });
        frameTimer->start(frames->delays[0]);
    }
}

QRectF SunLight::boundingRect() const
{
    return QRectF(0, 0, drawSize.width(), drawSize.height());
}

void SunLight::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);
    if (frames && !frames->frames.isEmpty()) {
        painter->drawPixmap(QRect(0, 0, drawSize.width(), drawSize.height()), frames->frames[frameIdx]);
    }
}

void SunLight::beCollected()
{
    if (isCollected) return; // 防止双击重复触发动画与重复加阳光
    isCollected = true;
    clickable = false;
    if (timer) timer->stop();

    QPropertyAnimation *animation = new QPropertyAnimation(this, "pos", this);
    animation->setDuration(700);
    animation->setStartValue(pos());
    animation->setEndValue(sunlightTroughPos);

    emit sunlightCollected(sunlightValue);
    connect(animation, &QPropertyAnimation::finished, this, &QObject::deleteLater);
    animation->start(QAbstractAnimation::DeleteWhenStopped);

    GameScene *gamescene = dynamic_cast<GameScene*>(this->scene());
    if (gamescene) {
        gamescene->playSoundEffect("qrc:/res/GameRes/audio/points.wav");
    }
}

void SunLight::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    Q_UNUSED(event);
    if (clickable && !isCollected) {
        beCollected();
    }
}

void SunLight::mouseReleaseEvent(QGraphicsSceneMouseEvent *event) { Q_UNUSED(event); }
void SunLight::hoverEnterEvent(QGraphicsSceneHoverEvent *event) { Q_UNUSED(event); }
void SunLight::hoverLeaveEvent(QGraphicsSceneHoverEvent *event) { Q_UNUSED(event); }

SunLight::~SunLight()
{
    disconnect(this);
    if (scene()) scene()->removeItem(this);
}
