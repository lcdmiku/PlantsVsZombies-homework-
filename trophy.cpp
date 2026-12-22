#include "trophy.h"
#include "animate.h"
#include "coordinate.h"
#include <QCursor>
#include <QDebug>
#include <QGraphicsDropShadowEffect>
#include <QGraphicsProxyWidget>
#include <QGraphicsTextItem>
#include <QPainter>
#include <QPushButton>

Trophy::Trophy(QGraphicsObject *parent,
               const QString &plantImg,
               const QString &plantName,
               const QString &plantDesc,
               int plantCost)
    : MyObject(parent, "", Type::Other),
      rewardName(plantName),
      rewardDesc(plantDesc),
      isCardReward(!plantImg.isEmpty()),
      isClicked(false)
{
    if (isCardReward) {
        // 合成原版风格的植物解锁卡牌（Card.png + 植物图 + 费用数字）
        QPixmap cardBg(":/res/GameRes/images/Card.png");
        QPixmap plantPix(plantImg);
        if (!cardBg.isNull()) {
            pixmap = cardBg;
            QPainter p(&pixmap);
            p.setRenderHint(QPainter::SmoothPixmapTransform);
            if (!plantPix.isNull()) {
                p.drawPixmap((cardBg.width() - plantPix.width()) / 2, 24, plantPix);
            }
            p.setFont(QFont("Arial", 20, QFont::Bold));
            p.setPen(Qt::black);
            p.drawText(QRect(0, 104, cardBg.width() - 8, 30), Qt::AlignCenter, QString::number(plantCost));
        }
        setScale(0.68);
        // 柔和金色外发光提示玩家点击拾取
        auto *glow = new QGraphicsDropShadowEffect(this);
        glow->setOffset(0, 0);
        glow->setBlurRadius(22);
        glow->setColor(QColor(255, 230, 80, 230));
        setGraphicsEffect(glow);
    } else {
        if (!pixmap.load(":/res/GameRes/images/interface/trophy.png")) {
            qDebug() << "Failed to load trophy.png";
        }
        setScale(0.5);
    }

    setAcceptHoverEvents(true);
    setFlag(QGraphicsItem::ItemIsSelectable, true);
    setCursor(Qt::PointingHandCursor);
    disconnect(this, &MyObject::GameOver, this, &QGraphicsObject::deleteLater);
}

QRectF Trophy::boundingRect() const
{
    if (!pixmap.isNull()) {
        return QRectF(-pixmap.width() / 2.0, -pixmap.height() / 2.0, pixmap.width(), pixmap.height());
    }
    return QRectF(-50, -50, 100, 100);
}

void Trophy::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);
    if (!pixmap.isNull()) {
        painter->drawPixmap(-pixmap.width() / 2.0, -pixmap.height() / 2.0, pixmap);
    } else {
        painter->setBrush(Qt::yellow);
        painter->drawEllipse(-40, -40, 80, 80);
        painter->setBrush(Qt::NoBrush);
        painter->setPen(Qt::black);
        painter->drawText(QRectF(-40, -40, 80, 80), Qt::AlignCenter, "Trophy");
    }
}

Trophy::~Trophy()
{
}

void Trophy::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (isClicked) return;

    if (event->button() == Qt::LeftButton) {
        playSoundEffect("qrc:/res/GameRes/audio/winmusic.mp3");
        isClicked = true;
        setFlag(QGraphicsItem::ItemIsSelectable, false);
        setAcceptHoverEvents(false);
        setCursor(Qt::ArrowCursor);

        if (isCardReward) {
            // 原版风格：卡牌飞向绿草展示框正中 (y=200) 并放大，随后展开结算页
            setZValue(260);
            Animate(this).duration(AnimationType::Move, 1500).move(QPointF(600, 200), false);
            Animate(this).duration(AnimationType::Scale, 1500).scale(1.12).finish(AnimationType::Scale, [=]() {
                showAwardScreen();
            });
        } else {
            Animate(this).duration(AnimationType::Move, 2000).move(QPointF(Coordinate().getX(4), Coordinate().getY(2)), false);
            Animate(this).duration(AnimationType::Scale, 2000).scale(2.0).finish(AnimationType::Scale, [=]() {
                QTimer::singleShot(2500, this, [=]() {
                    emit victoryAnimationFinished();
                });
            });
        }
    }
    MyObject::mousePressEvent(event);
}

void Trophy::showAwardScreen()
{
    QGraphicsScene *sc = scene();
    if (!sc) {
        emit victoryAnimationFinished();
        return;
    }

    // 原版 AwardScreen_Back.jpg 铺满视口 (150, 0, 900, 600)
    QPixmap awardBg(":/res/GameRes/images/interface/AwardScreen_Back.jpg");
    auto *bgItem = new QGraphicsPixmapItem(
        awardBg.isNull() ? QPixmap(900, 600)
                         : awardBg.scaled(900, 600, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
    bgItem->setPos(150, 0);
    bgItem->setZValue(250);
    sc->addItem(bgItem);

    // 顶部木质横幅区 (y=20..75)：标题“你获得了新植物！”
    auto *title = new QGraphicsSimpleTextItem("你获得了新植物！", bgItem);
    title->setFont(QFont("Microsoft YaHei", 24, QFont::Bold));
    title->setBrush(QColor(255, 224, 96));
    auto *titleShadow = new QGraphicsDropShadowEffect();
    titleShadow->setOffset(2, 2);
    titleShadow->setBlurRadius(6);
    titleShadow->setColor(QColor(0, 0, 0, 230));
    title->setGraphicsEffect(titleShadow);
    title->setPos((900.0 - title->boundingRect().width()) / 2.0,
                  46.0 - title->boundingRect().height() / 2.0);

    // 中部棕色木栏 (y=300..346)：植物名称，垂直居中
    auto *nameItem = new QGraphicsSimpleTextItem(rewardName, bgItem);
    nameItem->setFont(QFont("Microsoft YaHei", 20, QFont::Bold));
    nameItem->setBrush(QColor(255, 232, 110));
    auto *nameShadow = new QGraphicsDropShadowEffect();
    nameShadow->setOffset(1, 2);
    nameShadow->setBlurRadius(4);
    nameShadow->setColor(QColor(0, 0, 0, 220));
    nameItem->setGraphicsEffect(nameShadow);
    nameItem->setPos((900.0 - nameItem->boundingRect().width()) / 2.0,
                     323.0 - nameItem->boundingRect().height() / 2.0);

    // 羊皮纸介绍框实际区域：缩放到 900x600 后为 x=289..608 (宽 319px), y=350..469 (高 119px)
    // 文本区宽度留足左右边距 (280px)，确保任何长度的原版语录都不会超出羊皮纸边框
    auto *descItem = new QGraphicsTextItem(bgItem);
    descItem->setHtml(QString(
        "<div align='center' style='color:#3b2006; font-family:\"Microsoft YaHei\"; "
        "font-size:13px; font-weight:bold; line-height:145%%;'>%1</div>").arg(rewardDesc));
    descItem->setTextWidth(280);
    const qreal descH = descItem->boundingRect().height();
    descItem->setPos(289.0 + (319.0 - 280.0) / 2.0, 410.0 - descH / 2.0);

    // 底部“继续”按钮
    QPushButton *nextBtn = new QPushButton("继续");
    nextBtn->setCursor(Qt::PointingHandCursor);
    nextBtn->setStyleSheet(
        "QPushButton{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #f5c242,stop:1 #c47a14);"
        "color:#3a1d00;border:3px solid #5c3306;border-radius:10px;font:bold 18px 'Microsoft YaHei';}"
        "QPushButton:hover{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #ffd86b,stop:1 #db8e1f);}"
        "QPushButton:pressed{background:#a8640c;color:#fff;}");
    nextBtn->resize(176, 44);
    QGraphicsProxyWidget *proxy = sc->addWidget(nextBtn);
    proxy->setPos(150 + (900 - 176) / 2.0, 512);
    proxy->setZValue(260);

    connect(nextBtn, &QPushButton::clicked, this, [this]() {
        emit victoryAnimationFinished();
    });
}
