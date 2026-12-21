#include "settingsmenu.h"
#include <QPainter>

// 原版墓碑设置菜单样式（搭配 OptionsMenuback32.png 412x483）
static const char* kTombstoneStyle = R"(
QLabel {
    color: #e8e2c8;
    font: bold 15px "Microsoft YaHei";
    background: transparent;
}
QPushButton {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #6f6c78, stop:1 #3e3c46);
    color: #f4efd8;
    border: 2px solid #24222a;
    border-radius: 8px;
    padding: 7px 20px;
    min-width: 190px;
    font: bold 15px "Microsoft YaHei";
}
QPushButton:hover {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #84808f, stop:1 #4f4d59);
    color: #ffffff;
}
QPushButton:pressed {
    background: #33313a;
    padding-top: 9px;
    padding-bottom: 5px;
}
QPushButton#resume {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #8fd35a, stop:1 #3f8f1f);
    color: #ffffff;
    border: 2px solid #234d0e;
    border-radius: 10px;
    padding: 9px 24px;
    min-width: 220px;
    font: bold 17px "Microsoft YaHei";
}
QPushButton#resume:hover {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #a6e872, stop:1 #4fa82a);
}
QPushButton#danger {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #b84b36, stop:1 #7a2617);
    border-color: #4a140b;
}
QPushButton#danger:hover {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #cf5b44, stop:1 #91301e);
}
QSlider::groove:horizontal {
    height: 8px;
    background: #25232b;
    border: 1px solid #16151a;
    border-radius: 4px;
}
QSlider::sub-page:horizontal {
    background: #7ac943;
    border-radius: 4px;
}
QSlider::handle:horizontal {
    background: #f5d442;
    border: 2px solid #785d00;
    width: 18px;
    margin: -6px 0;
    border-radius: 10px;
}
)";

SettingsMenu::SettingsMenu(QWidget *parent)
    : QDialog(parent),
      bgPixmap(":/res/GameRes/images/interface/OptionsMenuback32.png")
{
    setWindowTitle("游戏菜单");
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setFixedSize(bgPixmap.isNull() ? QSize(412, 483) : bgPixmap.size());
    setStyleSheet(kTombstoneStyle);

    layOut = new QVBoxLayout(this);
    // 避开墓碑顶部圆弧与底部石座，将控件精准放在中央石板区
    layOut->setContentsMargins(72, 128, 72, 42);
    layOut->setSpacing(12);

    volumeLayout = new QHBoxLayout();
    volumeLabel = new QLabel("音量 50", this);
    volumeLabel->setMinimumWidth(68);
    volumeSlider = new QSlider(Qt::Horizontal, this);
    volumeSlider->setRange(0, 100);
    volumeSlider->setValue(50);
    connect(volumeSlider, &QSlider::valueChanged, this, [=](int value) {
        volumeLabel->setText(QString("音量 %1").arg(value));
        emit volumeChanged(value);
    });
    volumeLayout->addWidget(volumeLabel);
    volumeLayout->addWidget(volumeSlider);
    layOut->addLayout(volumeLayout);
    layOut->addSpacing(8);

    PauseContinue = new QPushButton("暂停游戏", this);
    PauseContinue->setCursor(Qt::PointingHandCursor);
    connect(PauseContinue, &QPushButton::clicked, this, [=]() {
        setPaused(!paused);
        if (paused) emit GamePause();
        else emit GameContinue();
    });
    layOut->addWidget(PauseContinue, 0, Qt::AlignHCenter);

    Restart = new QPushButton("重新开始", this);
    Restart->setCursor(Qt::PointingHandCursor);
    connect(Restart, &QPushButton::clicked, this, [=]() {
        accept();
        resetPauseState();
        emit restartRequested();
    });
    layOut->addWidget(Restart, 0, Qt::AlignHCenter);

    Back = new QPushButton("返回选关", this);
    Back->setObjectName("danger");
    Back->setCursor(Qt::PointingHandCursor);
    connect(Back, &QPushButton::clicked, this, [=]() {
        accept();
        resetPauseState();
        emit getBack();
    });
    layOut->addWidget(Back, 0, Qt::AlignHCenter);

    layOut->addStretch(1);

    ResumeBtn = new QPushButton("返回游戏", this);
    ResumeBtn->setObjectName("resume");
    ResumeBtn->setCursor(Qt::PointingHandCursor);
    connect(ResumeBtn, &QPushButton::clicked, this, &QDialog::accept);
    layOut->addWidget(ResumeBtn, 0, Qt::AlignHCenter);
}

void SettingsMenu::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    if (!bgPixmap.isNull()) {
        p.drawPixmap(rect(), bgPixmap);
    }
}

void SettingsMenu::setPaused(bool p)
{
    paused = p;
    PauseContinue->setText(paused ? "继续游戏" : "暂停游戏");
}

void SettingsMenu::resetPauseState()
{
    setPaused(false);
}
