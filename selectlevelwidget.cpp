#include "selectlevelwidget.h"
#include "gameleveldata.h"
#include <QPixmap>
#include <QSettings>
#include <QGraphicsDropShadowEffect>
#include <QGraphicsOpacityEffect>

namespace {
const char* kChallengeImg = ":/res/GameRes/images/interface/Challenge.png";
const char* kIconImg = ":/res/GameRes/images/interface/baolingqiu.png";

//给文字加黑色描边感的阴影，在花哨背景上保持可读
void addTextShadow(QWidget* w, int blur = 6){
    auto *shadow = new QGraphicsDropShadowEffect(w);
    shadow->setOffset(2, 2);
    shadow->setBlurRadius(blur);
    shadow->setColor(QColor(0, 0, 0, 220));
    w->setGraphicsEffect(shadow);
}
}

SelectLevelWidget::SelectLevelWidget(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(900, 600);
    setAutoFillBackground(true);

    QPalette palette;
    palette.setBrush(QPalette::Window, QBrush(QPixmap(":/res/GameRes/images/interface/Challenge_Background.jpg")
                                                  .scaled(size(),
                                                          Qt::IgnoreAspectRatio,
                                                          Qt::SmoothTransformation)));
    setPalette(palette);

    //标题
    QLabel *title = new QLabel("选择关卡", this);
    title->setStyleSheet("QLabel{color:#ffe14d; font: bold 40px 'Microsoft YaHei';}");
    title->adjustSize();
    title->move((width() - title->width()) / 2, 40);
    addTextShadow(title, 10);

    //返回按钮
    QPushButton *back = new QPushButton("返回", this);
    back->setCursor(Qt::PointingHandCursor);
    back->setStyleSheet(
        "QPushButton{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #8fd35a,stop:1 #3f8f1f);"
        "color:white;border:2px solid #2d5e12;border-radius:10px;font:bold 16px 'Microsoft YaHei';}"
        "QPushButton:hover{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #a6e872,stop:1 #4fa82a);}"
        "QPushButton:pressed{background:#3a7f1c;}");
    back->resize(100, 40);
    back->move(30, height() - 70);
    connect(back, &QPushButton::clicked, this, &SelectLevelWidget::backRequested);

    //按网格居中排布所有已实现关卡（10 关以内每行 5 个，超过 10 关每行 6 个以避免挤到底部返回按钮）
    const QSize btnSize = QPixmap(kChallengeImg).size();
    const QVector<LevelMeta> levels = GameLevelList();
    const int total = levels.size();
    const int perRow = (total > 10) ? 6 : 5;
    const int gapX = (perRow == 6) ? 22 : 40;
    const int gapY = (total > 10) ? 42 : 50;
    const int rows = (total + perRow - 1) / perRow;
    const int gridH = rows * btnSize.height() + (rows - 1) * gapY;
    const int startY = qMax(130, (height() - gridH) / 2);
    for (int i = 0; i < total; ++i) {
        const int row = i / perRow;
        const int inRow = qMin(perRow, total - row * perRow);//本行个数，用于水平居中
        const int rowW = inRow * btnSize.width() + (inRow - 1) * gapX;
        const int x = (width() - rowW) / 2 + (i % perRow) * (btnSize.width() + gapX);
        const int y = startY + row * (btnSize.height() + gapY);
        createLevelSlot(i + 1, levels[i].title, levels[i].iconPath, x, y);
    }
    refreshLevels();
}

int SelectLevelWidget::unlockedLevel() const
{
    if (kDevUnlockAllLevels) return GameLevelCount();
    QSettings setting("config.ini", QSettings::IniFormat);
    return qMax(1, setting.value("LevelInfo/unlockedLevel", 1).toInt());
}

void SelectLevelWidget::createLevelSlot(int level, const QString &title, const QString &iconPath, int x, int y)
{
    QPushButton *btn = new QPushButton(this);
    btn->resize(QPixmap(kChallengeImg).size());
    btn->move(x, y);
    btn->setCursor(Qt::PointingHandCursor);
    btn->setStyleSheet(QString("QPushButton{border-image: url(%1); border:none;}"
                               "QPushButton:pressed{margin-top: 2px; margin-left: 2px;}").arg(kChallengeImg));

    // 在按钮上放置关卡专属图标（统一缩放到 82x60 适配画框）
    QLabel *iconLabel = new QLabel(btn);
    QPixmap iconPix(iconPath);
    if (iconPix.isNull()) iconPix.load(kIconImg);
    iconPix = iconPix.scaled(82, 60, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    iconLabel->setPixmap(iconPix);
    iconLabel->setAttribute(Qt::WA_TransparentForMouseEvents); // 让点击事件穿透到按钮
    iconLabel->move((btn->width() - iconPix.width()) / 2, (btn->height() - iconPix.height()) / 10 + 1);

    // 关卡名称
    QLabel *nameLabel = new QLabel(title, this);
    nameLabel->setStyleSheet("QLabel{color:#fff6d0; font: bold 16px 'Microsoft YaHei';}");
    nameLabel->adjustSize();
    nameLabel->move(x + (btn->width() - nameLabel->width()) / 2, y + btn->height() - 35);
    nameLabel->setAttribute(Qt::WA_TransparentForMouseEvents);
    addTextShadow(nameLabel);

    // 未解锁提示
    QLabel *lockLabel = new QLabel("未解锁", this);
    lockLabel->setStyleSheet("QLabel{color:white; background:rgba(0,0,0,150); border-radius:6px;"
                             "padding:3px 10px; font: bold 14px 'Microsoft YaHei';}");
    lockLabel->adjustSize();
    lockLabel->move(x + (btn->width() - lockLabel->width()) / 2, y + (btn->height() - lockLabel->height()) / 2);
    lockLabel->setAttribute(Qt::WA_TransparentForMouseEvents);

    connect(btn, &QPushButton::clicked, this, [=](){
        emit levelSelected(level);
    });
    slots_.push_back({btn, nameLabel, lockLabel});
}

void SelectLevelWidget::refreshLevels()
{
    const int unlocked = unlockedLevel();
    for (int i = 0; i < slots_.size(); ++i) {
        const bool open = (i + 1) <= unlocked;
        LevelSlot &s = slots_[i];
        s.btn->setEnabled(open);
        s.btn->setCursor(open ? Qt::PointingHandCursor : Qt::ForbiddenCursor);
        //未解锁关卡半透明显示
        if (open) {
            s.btn->setGraphicsEffect(nullptr);
        } else if (!s.btn->graphicsEffect()) {
            auto *fade = new QGraphicsOpacityEffect(s.btn);
            fade->setOpacity(0.45);
            s.btn->setGraphicsEffect(fade);
        }
        s.lockLabel->setVisible(!open);
        s.lockLabel->raise();
    }
}
