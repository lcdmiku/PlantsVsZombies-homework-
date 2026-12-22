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
        QPushButton *btn;
        QLabel *nameLabel;
        QLabel *lockLabel;
    };
    QList<LevelSlot> slots_;
public:
    explicit SelectLevelWidget(QWidget *parent = nullptr);
    //根据存档刷新各关卡解锁状态（通关后调用）
    void refreshLevels();
signals:
    void levelSelected(int num); //发送选择关卡信号
    void backRequested();        //返回开始界面

private:
    void createLevelSlot(int level, const QString &title, const QString &iconPath, int x, int y);
    int unlockedLevel() const;
};

#endif // SELECTLEVELWIDGET_H
