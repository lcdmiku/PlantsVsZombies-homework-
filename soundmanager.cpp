#include "soundmanager.h"
#include "gamescene.h"
#include <QThread>

SoundManager::SoundManager(GameScene *gamescene)
    : QObject(nullptr), gamescene(gamescene)
{
    clock.start();
    qputenv("QT_MEDIA_DEBUG", "0");
    qputenv("QT_SOUND_EFFECT_DEBUG", "0");
    // 预加载战斗中高频短音效（QSoundEffect 仅支持 wav）
    initSound("qrc:/res/GameRes/audio/splat3.wav");
    initSound("qrc:/res/GameRes/audio/lawnmower.wav");
    initSound("qrc:/res/GameRes/audio/plant1.wav");
    initSound("qrc:/res/GameRes/audio/points.wav");
    initSound("qrc:/res/GameRes/audio/chompsoft.wav");
    initSound("qrc:/res/GameRes/audio/chomp.wav");
    initSound("qrc:/res/GameRes/audio/seedlift.wav");
    initSound("qrc:/res/GameRes/audio/shovel.wav");
    initSound("qrc:/res/GameRes/audio/shieldhit.wav");
    initSound("qrc:/res/GameRes/audio/shieldhit2.wav");
    initSound("qrc:/res/GameRes/audio/siren.wav");
    initSound("qrc:/res/GameRes/audio/awooga.wav");
    initSound("qrc:/res/GameRes/audio/ignite.wav");
    initSound("qrc:/res/GameRes/audio/ignite2.wav");
    initSound("qrc:/res/GameRes/audio/firepea.wav");
    initSound("qrc:/res/GameRes/audio/polevault.wav");
    // 选卡/按钮 UI 音效同步立即加载，确保开局点第一张卡就零延迟响起
    initSound("qrc:/res/GameRes/audio/tap.wav", true);
    initSound("qrc:/res/GameRes/audio/bleep.wav", true);
    initSound("qrc:/res/GameRes/audio/frozen.wav");
}

SoundManager::~SoundManager()
{
    QMutexLocker locker(&cacheMutex);
    for (auto &soundList : soundEffects) {
        for (QSoundEffect *s : soundList) {
            if (s) {
                s->stop();
                s->deleteLater();
            }
        }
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

void SoundManager::initSound(const QString &soundPath, bool immediate)
{
    if (soundEffects.contains(soundPath)) return;
    QList<QSoundEffect*> cacheList;
    for (int i = 0; i < MAXCACHE; ++i) {
        QSoundEffect *sound = new QSoundEffect();
        sound->setLoopCount(1);
        sound->setVolume(volume);
        cacheList.push_back(sound);
        if (immediate) {
            sound->setSource(QUrl(soundPath));
        } else {
            // 把非 UI 音效的 setSource 放到事件队列，分散加载压力避免进关卡顿
            QMetaObject::invokeMethod(sound, [=]() {
                sound->setSource(QUrl(soundPath));
            }, Qt::QueuedConnection);
        }
    }
    soundEffects[soundPath] = cacheList;
    usingSounds[soundPath] = 0;
}

void SoundManager::cacheSoundPlay(const QString &soundPath)
{
    if (!gamescene || soundPath.isEmpty()) return;

    QMutexLocker locker(&cacheMutex);
    // 节流：战斗高频音效（如豌豆命中）60ms 内只播一次；UI 点击音效不节流，连续快速选卡每次必响
    const bool isUiClick = soundPath.endsWith("tap.wav", Qt::CaseInsensitive)
                           || soundPath.endsWith("bleep.wav", Qt::CaseInsensitive);
    const qint64 now = clock.elapsed();
    if (!isUiClick && lastPlayTime.contains(soundPath) && now - lastPlayTime[soundPath] < MIN_SFX_INTERVAL_MS) {
        return;
    }
    lastPlayTime[soundPath] = now;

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
        // 绝不为 wav 回退到重型的 QMediaPlayer：尚未 Ready 时直接跳过，避免瞬间创建大量音频线程导致崩溃
        if (sound->status() == QSoundEffect::Ready) {
            sound->play();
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
    if (!gamescene || activeMediaPlayers >= MAX_MEDIA_PLAYERS) return;
    activeMediaPlayers++;
    QMediaPlayer *player = new QMediaPlayer(gamescene);
    QAudioOutput *audioOutput = new QAudioOutput(gamescene);
    audioOutput->setVolume(volume);
    player->setAudioOutput(audioOutput);
    player->setSource(soundPath);
    player->play();

    connect(player, &QMediaPlayer::playbackStateChanged, this, [=]() {
        if (player->playbackState() == QMediaPlayer::StoppedState) {
            if (activeMediaPlayers > 0) activeMediaPlayers--;
            player->deleteLater();
            audioOutput->deleteLater();
        }
    });
}
