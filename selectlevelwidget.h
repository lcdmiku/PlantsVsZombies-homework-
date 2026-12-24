#ifndef SELECTLEVELWIDGET_H
#define SELECTLEVELWIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QList>

class SelectLevelWidget : public QWidget
{
    Q_OBJECT
    struct LevelSlot {
        int levelNum;
        int chapter;
        QPushButton *btn;
        QLabel *nameLabel;
        QLabel *lockLabel;
        QLabel *clearedBadge;
    };
    QList<LevelSlot> slots_;
    QList<QPushButton*> tabButtons_;
    QLabel *chapterDescLabel = nullptr;
    int currentChapter = 0;

public:
    explicit SelectLevelWidget(QWidget *parent = nullptr);
    void refreshLevels();

signals:
    void levelSelected(int num);
    void backRequested();

private:
    void switchChapter(int chapter);
    void createLevelSlot(int level, int chapter, const QString &title, const QString &iconPath, int x, int y);
    int unlockedLevel() const;
};

#endif // SELECTLEVELWIDGET_H
