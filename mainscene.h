#ifndef MAINSCENE_H
#define MAINSCENE_H

#include <QMainWindow>
#include <QGraphicsView>
#include <QStackedWidget>
#include "startwidget.h"
#include "selectlevelwidget.h"
#include "settingsmenu.h"
#include "gamescene.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainScene;
}
QT_END_NAMESPACE

class MainScene : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainScene(QWidget *parent = nullptr);
    ~MainScene();

signals:
    void GamePause();
    void GameContinue();
    void GameOver();

private:
    Ui::MainScene *ui;
    GameScene *scene;
    QGraphicsView *view;
    SettingsMenu *settingsMenu;

    // 栈 UI：开始页 / 选关页 / 游戏页
    QStackedWidget *stackedWidget;
    StartWidget *startWidget;
    SelectLevelWidget *selectLevelWidget;
    QPushButton *menu_btn;
    int currentLevel = 1;

    void settingInit();
    void startLevel(int level);
};

#endif // MAINSCENE_H
