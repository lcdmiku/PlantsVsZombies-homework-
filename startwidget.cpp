#include "startwidget.h"
#include <QEvent>
#include <QIcon>
#include <QLabel>
#include <QGraphicsDropShadowEffect>

StartWidget::StartWidget(QWidget *parent)
    : QWidget(parent)
{
    setAutoFillBackground(true);
    setFixedSize(900, 600);
    QPalette palette;
    palette.setBrush(QPalette::Window, QBrush(QPixmap(":/res/GameRes/images/mainMenu.png")
                                                  .scaled(size(),
                                                          Qt::IgnoreAspectRatio,
                                                          Qt::SmoothTransformation)));
    setPalette(palette);

    // 左上角原版木质欢迎牌
    QPixmap signPix(":/res/GameRes/images/interface/SelectorWoodSign1.png");
    if (!signPix.isNull()) {
        QLabel *signBg = new QLabel(this);
        signBg->setPixmap(signPix);
        signBg->resize(signPix.size());
        signBg->move(20, 0);

        QLabel *signText = new QLabel("Scary大人指导版", signBg);
        signText->setStyleSheet("QLabel{color:#fff0b3; font: bold 20px 'Microsoft YaHei'; background:transparent;}");
        signText->adjustSize();
        signText->move((signBg->width() - signText->width()) / 2, 92);
        auto *shadow = new QGraphicsDropShadowEffect(signText);
        shadow->setOffset(2, 2);
        shadow->setBlurRadius(6);
        shadow->setColor(QColor(0, 0, 0, 220));
        signText->setGraphicsEffect(shadow);
    }

    // 冒险模式按钮：上半部分正常态，下半部分悬停/按下高亮态
    start_btn = new QPushButton(this);
    QPixmap btnPix(":/res/GameRes/images/interface/SelectorAdventureButton.png");
    int w = btnPix.width();
    int h = btnPix.height() / 2;
    normalPix = btnPix.copy(0, 0, w, h);
    hoverPix = btnPix.copy(0, h, w, h);

    start_btn->resize(w, h);
    start_btn->move(470, 75);
    start_btn->setIcon(QIcon(normalPix));
    start_btn->setIconSize(QSize(w, h));
    start_btn->setStyleSheet("QPushButton{border:none; background:transparent;}");
    start_btn->setCursor(Qt::PointingHandCursor);
    start_btn->installEventFilter(this);

    connect(start_btn, &QPushButton::clicked, this, &StartWidget::startGame);
}

bool StartWidget::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == start_btn) {
        if (event->type() == QEvent::Enter || event->type() == QEvent::MouseButtonPress) {
            start_btn->setIcon(QIcon(hoverPix));
        } else if (event->type() == QEvent::Leave || event->type() == QEvent::MouseButtonRelease) {
            start_btn->setIcon(QIcon(start_btn->underMouse() ? hoverPix : normalPix));
        }
    }
    return QWidget::eventFilter(watched, event);
}
