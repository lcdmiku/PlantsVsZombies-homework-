#include "settingsmenu.h"

//游戏风格的木纹面板 + 绿色按钮
static const char* kMenuStyle = R"(
QDialog {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #6b4a2b, stop:1 #3d2a17);
    border: 3px solid #2a1a0c;
    border-radius: 12px;
}
QLabel#title {
    color: #ffe680;
    font: bold 22px "Microsoft YaHei";
}
QLabel {
    color: #f5e6b0;
    font: bold 15px "Microsoft YaHei";
}
QPushButton {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #8fd35a, stop:1 #3f8f1f);
    color: white;
    border: 2px solid #2d5e12;
    border-radius: 10px;
    padding: 8px 24px;
    min-width: 160px;
    font: bold 16px "Microsoft YaHei";
}
QPushButton:hover {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #a6e872, stop:1 #4fa82a);
}
QPushButton:pressed {
    padding-top: 10px;
    padding-bottom: 6px;
    background: #3a7f1c;
}
QPushButton#danger {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #e2704f, stop:1 #a8331b);
    border-color: #6e1f0f;
}
QPushButton#danger:hover {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #f08a6a, stop:1 #c0412a);
}
QSlider::groove:horizontal {
    height: 8px;
    background: #2a1a0c;
    border-radius: 4px;
}
QSlider::sub-page:horizontal {
    background: #7ac943;
    border-radius: 4px;
}
QSlider::handle:horizontal {
    background: #f5d442;
    border: 2px solid #8a6d00;
    width: 18px;
    margin: -7px 0;
    border-radius: 11px;
}
)";

SettingsMenu::SettingsMenu(QWidget *parent)
    :QDialog(parent)
{
    setWindowTitle("游戏菜单");
    setStyleSheet(kMenuStyle);
    setFixedWidth(320);

    layOut = new QVBoxLayout(this);
    layOut->setContentsMargins(28, 20, 28, 24);
    layOut->setSpacing(14);

    QLabel *title = new QLabel("游戏菜单", this);
    title->setObjectName("title");
    title->setAlignment(Qt::AlignCenter);
    layOut->addWidget(title);

    //volume
    volumeLayout = new QHBoxLayout();
    volumeLabel = new QLabel("音量 50",this);
    volumeLabel->setMinimumWidth(70);
    volumeSlider = new QSlider(Qt::Horizontal,this);
    volumeSlider->setRange(0,100);
    volumeSlider->setValue(50);
    connect(volumeSlider,&QSlider::valueChanged,this,[=](int value){
        volumeLabel->setText(QString("音量 %1").arg(value));
        emit volumeChanged(value);
    });

    volumeLayout->addWidget(volumeLabel);
    volumeLayout->addWidget(volumeSlider);
    layOut->addLayout(volumeLayout);

    //pause and continue
    PauseContinue = new QPushButton("暂停游戏",this);
    PauseContinue->setCursor(Qt::PointingHandCursor);
    connect(PauseContinue,&QPushButton::clicked,this,[=](){
        setPaused(!paused);
        if(paused) emit GamePause();
        else emit GameContinue();
    });
    layOut->addWidget(PauseContinue, 0, Qt::AlignHCenter);

    //返回选关
    Back = new QPushButton("返回选关",this);
    Back->setObjectName("danger");
    Back->setCursor(Qt::PointingHandCursor);
    connect(Back,&QPushButton::clicked,this,[=](){
        accept();//先关闭菜单，再通知场景退出
        resetPauseState();
        emit getBack();
    });
    layOut->addWidget(Back, 0, Qt::AlignHCenter);
}

void SettingsMenu::setPaused(bool p){
    paused = p;
    PauseContinue->setText(paused ? "继续游戏" : "暂停游戏");
}

void SettingsMenu::resetPauseState(){
    setPaused(false);
}
