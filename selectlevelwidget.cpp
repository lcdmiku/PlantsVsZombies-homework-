#include "selectlevelwidget.h"
#include "gameleveldata.h"
#include <QPixmap>
#include <QSettings>
#include <QGraphicsDropShadowEffect>
#include <QGraphicsOpacityEffect>

namespace {
const char* kChallengeImg = ":/res/GameRes/images/interface/Challenge.png";
const char* kIconImg = ":/res/GameRes/images/interface/baolingqiu.png";

void addTextShadow(QWidget* w, int blur = 6)
{
    auto *shadow = new QGraphicsDropShadowEffect(w);
    shadow->setOffset(2, 2);
    shadow->setBlurRadius(blur);
    shadow->setColor(QColor(0, 0, 0, 220));
    w->setGraphicsEffect(shadow);
}

const QStringList kChapterNames = {
    "☀ 白天草坪",
    "🌙 黑夜草坪",
    "🔥 进阶草坪",
    "👑 紫卡传奇",
    "🌊 泳池派对",
    "🏆 最终考核"
};

const QStringList kChapterDescs = {
    "第一章 · 前院白天（1-1 ~ 1-8）：逐步解锁全部 8 种经典白天植物",
    "第二章 · 前院黑夜（2-1 ~ 2-6）：无天降阳光，巧用免费与低费蘑菇家族",
    "第三章 · 进阶草坪（3-1 ~ 3-8）：窝瓜、三线、辣椒、火炬等 8 种强力草坪植物",
    "第四章 · 紫卡传奇（4-1 ~ 4-6）：大蒜、双子向日葵、机枪、地刺王、忧郁菇、魅惑菇全收录",
    "第五章 · 泳池派对（5-1 ~ 5-3）：6 路海陆双线，睡莲、水草、海蘑菇迎战鸭子/潜水/海豚僵尸！",
    "终章 · Scary大人正式考核：献祭事件与冰车 Boss 挑战"
};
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

    // 顶部木牌标题（借鉴原版迷你游戏/冒险章节选关）
    QLabel *title = new QLabel("冒险关卡", this);
    title->setStyleSheet("QLabel{color:#ffe14d; font: bold 34px 'Microsoft YaHei';}");
    title->adjustSize();
    title->move((width() - title->width()) / 2, 16);
    addTextShadow(title, 10);

    // 章节切换标签栏（白天 / 黑夜 / 进阶草坪 / 紫卡传奇 / 泳池派对 / 最终考核）
    const int tabW = 128, tabH = 38, tabGap = 10;
    const int totalTabW = kChapterNames.size() * tabW + (kChapterNames.size() - 1) * tabGap;
    const int tabStartX = (width() - totalTabW) / 2;
    for (int ch = 0; ch < kChapterNames.size(); ++ch) {
        QPushButton *tab = new QPushButton(kChapterNames[ch], this);
        tab->setCursor(Qt::PointingHandCursor);
        tab->resize(tabW, tabH);
        tab->move(tabStartX + ch * (tabW + tabGap), 70);
        connect(tab, &QPushButton::clicked, this, [this, ch]() {
            switchChapter(ch);
        });
        tabButtons_.append(tab);
    }

    // 章节简介副标题
    chapterDescLabel = new QLabel(this);
    chapterDescLabel->setAlignment(Qt::AlignCenter);
    chapterDescLabel->setStyleSheet("QLabel{color:#f6e8b8; font: bold 14px 'Microsoft YaHei';}");
    chapterDescLabel->resize(760, 26);
    chapterDescLabel->move((width() - 760) / 2, 116);
    addTextShadow(chapterDescLabel, 6);

    // 左下角返回按钮
    QPushButton *back = new QPushButton("返回主菜单", this);
    back->setCursor(Qt::PointingHandCursor);
    back->setStyleSheet(
        "QPushButton{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #8fd35a,stop:1 #3f8f1f);"
        "color:white;border:2px solid #2d5e12;border-radius:10px;font:bold 15px 'Microsoft YaHei';}"
        "QPushButton:hover{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #a6e872,stop:1 #4fa82a);}"
        "QPushButton:pressed{background:#3a7f1c;}");
    back->resize(120, 40);
    back->move(30, height() - 62);
    connect(back, &QPushButton::clicked, this, &SelectLevelWidget::backRequested);

    // 按章节各自独立排布宽敞的 4 列居中网格（借鉴原版拍立得画框卡片）
    const QSize btnSize = QPixmap(kChallengeImg).size();
    const QVector<LevelMeta> levels = GameLevelList();
    for (int ch = 0; ch < kChapterNames.size(); ++ch) {
        QList<int> chapterIndices;
        for (int i = 0; i < levels.size(); ++i) {
            if (levels[i].chapter == ch) chapterIndices.append(i);
        }
        const int total = chapterIndices.size();
        const int perRow = 4;
        const int gapX = 44, gapY = 44;
        const int rows = qMax(1, (total + perRow - 1) / perRow);
        const int gridH = rows * btnSize.height() + (rows - 1) * gapY;
        const int startY = qMax(160, 155 + (365 - gridH) / 2);

        for (int idx = 0; idx < total; ++idx) {
            const int globalIdx = chapterIndices[idx];
            const int row = idx / perRow;
            const int inRow = qMin(perRow, total - row * perRow);
            const int rowW = inRow * btnSize.width() + (inRow - 1) * gapX;
            const int x = (width() - rowW) / 2 + (idx % perRow) * (btnSize.width() + gapX);
            const int y = startY + row * (btnSize.height() + gapY);
            createLevelSlot(globalIdx + 1, ch, levels[globalIdx].title, levels[globalIdx].iconPath, x, y);
        }
    }

    switchChapter(0);
    refreshLevels();
}

int SelectLevelWidget::unlockedLevel() const
{
    if (kDevUnlockAllLevels) return GameLevelCount();
    QSettings setting("config.ini", QSettings::IniFormat);
    return qMax(1, setting.value("LevelInfo/unlockedLevel", 1).toInt());
}

void SelectLevelWidget::createLevelSlot(int level, int chapter, const QString &title, const QString &iconPath, int x, int y)
{
    QPushButton *btn = new QPushButton(this);
    btn->resize(QPixmap(kChallengeImg).size());
    btn->move(x, y);
    btn->setCursor(Qt::PointingHandCursor);
    btn->setStyleSheet(QString(
        "QPushButton{border-image: url(%1); border:none;}"
        "QPushButton:hover{margin-top:-3px; margin-bottom:3px;}"
        "QPushButton:pressed{margin-top:2px; margin-left:2px;}").arg(kChallengeImg));

    QLabel *iconLabel = new QLabel(btn);
    QPixmap iconPix(iconPath);
    if (iconPix.isNull()) iconPix.load(kIconImg);
    iconPix = iconPix.scaled(82, 60, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    iconLabel->setPixmap(iconPix);
    iconLabel->setAttribute(Qt::WA_TransparentForMouseEvents);
    iconLabel->move((btn->width() - iconPix.width()) / 2, (btn->height() - iconPix.height()) / 10 + 1);

    // 底部关卡标题
    QLabel *nameLabel = new QLabel(title, this);
    nameLabel->setStyleSheet("QLabel{color:#fff6d0; font: bold 15px 'Microsoft YaHei';}");
    nameLabel->adjustSize();
    nameLabel->move(x + (btn->width() - nameLabel->width()) / 2, y + btn->height() - 34);
    nameLabel->setAttribute(Qt::WA_TransparentForMouseEvents);
    addTextShadow(nameLabel);

    // 已通关小金标（借鉴原版迷你游戏通关奖杯角标）
    QLabel *clearedBadge = new QLabel("★", this);
    clearedBadge->setStyleSheet("QLabel{color:#ffd700; font: bold 20px 'Microsoft YaHei'; background:transparent;}");
    clearedBadge->adjustSize();
    clearedBadge->move(x + btn->width() - 26, y + 6);
    clearedBadge->setAttribute(Qt::WA_TransparentForMouseEvents);
    addTextShadow(clearedBadge, 4);

    // 未解锁提示
    QLabel *lockLabel = new QLabel("未解锁", this);
    lockLabel->setStyleSheet("QLabel{color:white; background:rgba(0,0,0,155); border-radius:6px;"
                             "padding:3px 10px; font: bold 14px 'Microsoft YaHei';}");
    lockLabel->adjustSize();
    lockLabel->move(x + (btn->width() - lockLabel->width()) / 2, y + (btn->height() - lockLabel->height()) / 2);
    lockLabel->setAttribute(Qt::WA_TransparentForMouseEvents);

    connect(btn, &QPushButton::clicked, this, [this, level]() {
        emit levelSelected(level);
    });
    slots_.push_back({ level, chapter, btn, nameLabel, lockLabel, clearedBadge });
}

void SelectLevelWidget::switchChapter(int chapter)
{
    currentChapter = chapter;
    if (chapterDescLabel && chapter >= 0 && chapter < kChapterDescs.size()) {
        chapterDescLabel->setText(kChapterDescs[chapter]);
    }
    for (int i = 0; i < tabButtons_.size(); ++i) {
        const bool active = (i == currentChapter);
        if (active) {
            tabButtons_[i]->setStyleSheet(
                "QPushButton{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #f5c242,stop:1 #c47a14);"
                "color:#3a1d00;border:2px solid #5c3306;border-radius:10px;font:bold 15px 'Microsoft YaHei';}");
        } else {
            tabButtons_[i]->setStyleSheet(
                "QPushButton{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #6e5033,stop:1 #3d2a17);"
                "color:#e8d8b0;border:2px solid #26180b;border-radius:10px;font:bold 14px 'Microsoft YaHei';}"
                "QPushButton:hover{background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #856241,stop:1 #4f3720);}");
        }
    }
    refreshLevels();
}

void SelectLevelWidget::refreshLevels()
{
    const int unlocked = unlockedLevel();
    QSettings setting("config.ini", QSettings::IniFormat);
    const int realCleared = setting.value("LevelInfo/unlockedLevel", 1).toInt() - 1;

    for (LevelSlot &s : slots_) {
        const bool visible = (s.chapter == currentChapter);
        const bool open = s.levelNum <= unlocked;
        const bool cleared = (!kDevUnlockAllLevels) && (s.levelNum <= realCleared);

        s.btn->setVisible(visible);
        s.nameLabel->setVisible(visible);
        s.clearedBadge->setVisible(visible && cleared);
        s.lockLabel->setVisible(visible && !open);

        if (!visible) continue;
        s.btn->setEnabled(open);
        s.btn->setCursor(open ? Qt::PointingHandCursor : Qt::ForbiddenCursor);
        if (open) {
            s.btn->setGraphicsEffect(nullptr);
        } else if (!s.btn->graphicsEffect()) {
            auto *fade = new QGraphicsOpacityEffect(s.btn);
            fade->setOpacity(0.45);
            s.btn->setGraphicsEffect(fade);
        }
        s.nameLabel->raise();
        if (cleared) s.clearedBadge->raise();
        if (!open) s.lockLabel->raise();
    }
}
