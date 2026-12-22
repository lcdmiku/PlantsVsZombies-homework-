#include "soundmanager.h"
#include "gamescene.h"
#include <QThread>

SoundManager::SoundManager(GameScene *gamescene)
    : QObject(nullptr), gamescene(gamescene)
{
    qputenv("QT_MEDIA_DEBUG", "0");
    qputenv("QT_SOUND_EFFECT_DEBUG", "0");
    // 预加载战斗中高频短音效（QSoundEffect 仅支持 wav）
    initSound("qrc:/res/GameRes/audio/lawnmower.wav");
    initSound("qrc:/res/GameRes/audio/plant1.wav");
    initSound("qrc:/res/GameRes/audio/points.wav");
    initSound("qrc:/res/GameRes/audio/chompsoft.wav");
    initSound("qrc:/res/GameRes/audio/seedlift.wav");
    initSound("qrc:/res/GameRes/audio/shovel.wav");
    initSound("qrc:/res/GameRes/audio/shieldhit.wav");
    initSound("qrc:/res/GameRes/audio/shieldhit2.wav");
    initSound("qrc:/res/GameRes/audio/siren.wav");
    initSound("qrc:/res/GameRes/audio/awooga.wav");
    initSound("qrc:/res/GameRes/audio/ignite.wav");
    initSound("qrc:/res/GameRes/audio/ignite2.wav");
    initSound("qrc:/res/GameRes/audio/tap.wav");
    initSound("qrc:/res/GameRes/audio/bleep.wav");
    initSound("qrc:/res/GameRes/audio/frozen.wav");
}

SoundManager::~SoundManager()
{
    QMutexLocker locker(&cacheMutex);
    for (auto &soundList : soundEffects) {
        qDeleteAll(soundList);
        soundList.clear();
    }
    soundEffects.clear();
}

void SoundManager::playSoundEffect(const QString &soundPath)
{
    // wav 走预加载缓存池（低延迟、不反复创建播放器），其余格式（如 mp3）用 QMediaPlayer
    if (soundPath.endsWith(".wav", Qt::CaseInsensitive)) {
        cacheSoundPlay(soundPath);
    } else {
        mediaSoundPlay(soundPath);
    }
}

void SoundManager::setVolume(qreal v)
{
    volume = qBound<qreal>(0.0, v, 1.0);
    QMutexLocker locker(&cacheMutex);
    for (auto &soundList : soundEffects) {
        for (QSoundEffect *s : soundList) {
            s->setVolume(volume);
        }
    }
}

void SoundManager::initSound(const QString &soundPath)
{
    if (soundEffects.contains(soundPath)) return;
    QList<QSoundEffect*> cacheList;
    for (int i = 0; i < MAXCACHE; ++i) {
        QSoundEffect *sound = new QSoundEffect();
        sound->setLoopCount(1);
        sound->setVolume(volume);
        cacheList.push_back(sound);
        // 把 setSource 放到事件队列，分散加载压力避免卡顿
        QMetaObject::invokeMethod(sound, [=]() {
            sound->setSource(QUrl(soundPath));
        }, Qt::QueuedConnection);
    }
    soundEffects[soundPath] = cacheList;
    usingSounds[soundPath] = 0;
}

void SoundManager::cacheSoundPlay(const QString &soundPath)
{
    if (!gamescene || soundPath.isEmpty()) return;

    QMutexLocker locker(&cacheMutex);
    if (!soundEffects.contains(soundPath)) {
        initSound(soundPath);
    }
    QList<QSoundEffect*> &cache = soundEffects[soundPath];
    int currentIdx = usingSounds[soundPath] % MAXCACHE;
    QSoundEffect *sound = cache[currentIdx];
    usingSounds[soundPath] = (usingSounds[soundPath] + 1) % MAXCACHE;
    locker.unlock();

    auto safePlay = [=]() {
        if (!sound) return;
        if (sound->status() == QSoundEffect::Ready) {
            sound->play();
        } else {
            // 首次尚未加载完成时退回媒体播放，保证不丢声音
            mediaSoundPlay(soundPath);
        }
    };
    if (QThread::currentThread() != this->thread()) {
        QMetaObject::invokeMethod(sound, safePlay, Qt::QueuedConnection);
    } else {
        safePlay();
    }
}

void SoundManager::mediaSoundPlay(const QString &soundPath)
{
    QMediaPlayer *player = new QMediaPlayer(gamescene);
    QAudioOutput *audioOutput = new QAudioOutput(gamescene);
    audioOutput->setVolume(volume);
    player->setAudioOutput(audioOutput);
    player->setSource(soundPath);
    player->play();

    connect(player, &QMediaPlayer::playbackStateChanged, player, [=]() {
        if (player->playbackState() == QMediaPlayer::StoppedState) {
            player->deleteLater();
            audioOutput->deleteLater();
        }
    });
}
