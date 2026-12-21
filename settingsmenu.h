#ifndef SETTINGSMENU_H
#define SETTINGSMENU_H

#include <QDialog>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSlider>
#include <QLabel>
#include <QPixmap>

class SettingsMenu : public QDialog
{
    Q_OBJECT
    QVBoxLayout *layOut;
    QHBoxLayout *volumeLayout;
    QLabel *volumeLabel;
    QSlider *volumeSlider;
    QPushButton *PauseContinue;
    QPushButton *Restart;
    QPushButton *Back;
    QPushButton *ResumeBtn;
    QPixmap bgPixmap;
    bool paused = false;
    void setPaused(bool p);

protected:
    void paintEvent(QPaintEvent *event) override;

public:
    explicit SettingsMenu(QWidget *parent = nullptr);
    int volume() const { return volumeSlider->value(); }
    void resetPauseState();//新游戏开始时重置为“未暂停”

signals:
    void volumeChanged(int volume);
    void GamePause();
    void GameContinue();
    void restartRequested();
    void getBack();
};

#endif // SETTINGSMENU_H
