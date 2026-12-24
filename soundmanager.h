#ifndef SOUNDMANAGER_H
#define SOUNDMANAGER_H

#include <QObject>
#include <QHash>
#include <QList>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QSoundEffect>
#include <QMutex>
#include <QElapsedTimer>

class GameScene;

class SoundManager : public QObject
{
    Q_OBJECT
    static const int MAXCACHE = 4;
    static const int MAX_MEDIA_PLAYERS = 4;
    static const qint64 MIN_SFX_INTERVAL_MS = 60; // 同类短音效最小触发间隔，防止密集命中卡死音频线程
    GameScene *gamescene;
    QHash<QString, QList<QSoundEffect*>> soundEffects;
    QHash<QString, int> usingSounds;
    QHash<QString, qint64> lastPlayTime;
    QElapsedTimer clock;
    int activeMediaPlayers = 0;
    QMutex cacheMutex;
    qreal volume = 0.5; // 音效音量 0-1

public:
    explicit SoundManager(GameScene *gamescene);
    ~SoundManager();

    void setVolume(qreal v);
    void playSoundEffect(const QString &soundPath);
    void cacheSoundPlay(const QString &soundPath);
    void mediaSoundPlay(const QString &soundPath);
    void initSound(const QString &soundPath, bool immediate = false);
};

#endif // SOUNDMANAGER_H
