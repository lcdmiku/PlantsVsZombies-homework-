#ifndef SOUNDMANAGER_H
#define SOUNDMANAGER_H

#include <QObject>
#include <QHash>
#include <QList>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QSoundEffect>
#include <QMutex>

class GameScene;

class SoundManager : public QObject
{
    Q_OBJECT
    static const int MAXCACHE = 4;
    GameScene *gamescene;
    QHash<QString, QList<QSoundEffect*>> soundEffects;
    QHash<QString, int> usingSounds;
    QMutex cacheMutex;
    qreal volume = 0.5; // 音效音量 0-1

public:
    explicit SoundManager(GameScene *gamescene);
    ~SoundManager();

    void setVolume(qreal v);
    void playSoundEffect(const QString &soundPath);
    void cacheSoundPlay(const QString &soundPath);
    void mediaSoundPlay(const QString &soundPath);
    void initSound(const QString &soundPath);
};

#endif // SOUNDMANAGER_H
