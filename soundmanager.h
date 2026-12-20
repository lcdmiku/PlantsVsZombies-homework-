#ifndef SOUNDMANAGER_H
#define SOUNDMANAGER_H
#include <QObject>
#include<QMap>
#include<QHash>
#include<QMediaPlayer>
#include<QAudioOutput>
#include<QSoundEffect>
#include<QMutex>
class GameScene;
class SoundManager:QObject
{
    Q_OBJECT
    static const int MAXCACHE = 4;
    GameScene* gamescene;
    QMap<QString,QList<QMediaPlayer*>> players;
    QMap<QString,QList<QAudioOutput*>> audios;
    QHash<QString,QList<QSoundEffect*>> soundEffects;
    QHash<QString,int> usingSounds;
    //xian c suo
    QMutex cacheMutex;
    qreal volume = 0.5;//音效音量 0-1

public:
    //设置音效音量 0-1
    void setVolume(qreal v);
    //播放短时音效
    void playSoundEffect(const QString& soundPath);
    void cacheSoundPlay(const QString& soundPath);
    void mediaSoundPlay(const QString& soundPath);
    void disposalPlay(const QString& soundPath);
    void initSound(const QString& soundPath);
    SoundManager(GameScene* gamescene);
    ~SoundManager();
};

#endif // SOUNDMANAGER_H
