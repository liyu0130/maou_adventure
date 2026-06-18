#include "MusicManager.h"
#include <QDebug>
#include <QFile>
#include <QCoreApplication>
#include <QtGlobal>

MusicManager::MusicManager(QObject *parent)
    : QObject(parent)
    , m_bgmVolume(70)
    , m_seVolume(70)
    , m_currentBGM("")
{
    m_bgmPlayer = new QMediaPlayer(this);
    m_sePlayer = new QMediaPlayer(this);

    // 直接设置音量（QMediaPlayer 自带音量控制）
    m_bgmPlayer->setVolume(m_bgmVolume);
    m_sePlayer->setVolume(m_seVolume);

    initMusicMap();
}

MusicManager::~MusicManager()
{
    stopBGM();
}

QString MusicManager::getMusicPath(const QString& filename)
{
    // 优先从可执行文件目录查找
    QString basePath = QCoreApplication::applicationDirPath() + "/";
    
    // 方法1：使用绝对路径（推荐，直接指定文件位置）
    QString fullPath = basePath + filename;
    
    // 检查文件是否存在
    if (QFile::exists(fullPath)) {
        qDebug() << "找到音乐文件:" << fullPath;
        return fullPath;
    }
    
    // 方法2：如果绝对路径找不到，尝试相对路径（备用）
    QString relativePath = QCoreApplication::applicationDirPath() + "/" + filename;
    if (QFile::exists(relativePath)) {
        qDebug() << "使用相对路径:" << relativePath;
        return relativePath;
    }
    
    // 方法3：尝试当前工作目录
    if (QFile::exists(filename)) {
        qDebug() << "使用当前目录:" << filename;
        return filename;
    }
    
    qDebug() << "警告：找不到音乐文件" << filename;
    return fullPath; // 返回默认路径，即使不存在也不会崩溃
}

void MusicManager::initMusicMap()
{
    // ========== BGM 配置 ==========
    // 场景与音乐对应关系（根据您的 1.wav ~ 5.wav）
    // 1.wav - 魔界废墟
    // 2.wav - 哀哭森林  
    // 3.wav - 边境小镇
    // 4.wav - 圣王城堡
    // 5.wav - 腐化矿洞
    
    m_bgmMap["ruins"]   = QUrl::fromLocalFile(getMusicPath("1.wav"));   // 废墟
    m_bgmMap["forest"]  = QUrl::fromLocalFile(getMusicPath("2.wav"));   // 森林
    m_bgmMap["town"]    = QUrl::fromLocalFile(getMusicPath("3.wav"));   // 小镇
    m_bgmMap["castle"]  = QUrl::fromLocalFile(getMusicPath("4.wav"));   // 城堡
    m_bgmMap["mine"]    = QUrl::fromLocalFile(getMusicPath("5.wav"));   // 矿洞
    
    // 可选配置：主题音乐和战斗音乐（可以根据喜好指定）
    m_bgmMap["theme"]   = QUrl::fromLocalFile(getMusicPath("1.wav"));   // 主题曲（用废墟的）
    m_bgmMap["battle"]  = QUrl::fromLocalFile(getMusicPath("2.wav"));   // 战斗曲（用森林的）
    
    // ========== 音效配置 (WAV 接口预留) ==========
    // 当您找到音效文件后，取消注释并修改路径
    // m_seMap["use_item"] = QUrl::fromLocalFile(getMusicPath("use_item.wav"));
    // m_seMap["skill"]    = QUrl::fromLocalFile(getMusicPath("skill.wav"));
    // m_seMap["talk"]     = QUrl::fromLocalFile(getMusicPath("talk.wav"));
    // m_seMap["move"]     = QUrl::fromLocalFile(getMusicPath("move.wav"));
    // m_seMap["click"]    = QUrl::fromLocalFile(getMusicPath("click.wav"));
    // m_seMap["save"]     = QUrl::fromLocalFile(getMusicPath("save.wav"));
    // m_seMap["load"]     = QUrl::fromLocalFile(getMusicPath("load.wav"));
    // m_seMap["status"]   = QUrl::fromLocalFile(getMusicPath("status.wav"));
    // m_seMap["battle_start"] = QUrl::fromLocalFile(getMusicPath("battle_start.wav"));
    // m_seMap["battle_end"]   = QUrl::fromLocalFile(getMusicPath("battle_end.wav"));
    // m_seMap["level_up"]     = QUrl::fromLocalFile(getMusicPath("level_up.wav"));
    // m_seMap["investigate"]  = QUrl::fromLocalFile(getMusicPath("investigate.wav"));
    
    qDebug() << "BGM 配置完成，共加载" << m_bgmMap.size() << "个背景音乐";
}

void MusicManager::playBGM(const QString& name, bool loop)
{
    if (!m_bgmMap.contains(name)) {
        qDebug() << "BGM not found:" << name;
        return;
    }
    
    // 如果已经在播放相同的音乐，不重复播放
    if (m_currentBGM == name && m_bgmPlayer->state() == QMediaPlayer::PlayingState) {
        return;
    }
    
    QUrl url = m_bgmMap[name];
    if (!QFile::exists(url.toLocalFile())) {
        qDebug() << "BGM file does not exist:" << url.toLocalFile();
        return;
    }
    
    m_currentBGM = name;
    m_bgmPlayer->setMedia(url);

    // 断开之前的循环连接
    disconnect(m_bgmPlayer, &QMediaPlayer::mediaStatusChanged, this, nullptr);

    if (loop) {
        // 连接新的循环逻辑
        connect(m_bgmPlayer, &QMediaPlayer::mediaStatusChanged, this,
            [this](QMediaPlayer::MediaStatus status) {
                if (status == QMediaPlayer::EndOfMedia) {
                    m_bgmPlayer->setPosition(0);
                    m_bgmPlayer->play();
                }
            });
    }
    
    m_bgmPlayer->play();
    qDebug() << "播放 BGM:" << name << "->" << url.toLocalFile();
}

void MusicManager::playSE(const QString& name)
{
    if (!m_seMap.contains(name)) {
        qDebug() << "Sound effect not found:" << name;
        return;
    }
    
    QUrl url = m_seMap[name];
    if (!QFile::exists(url.toLocalFile())) {
        qDebug() << "Sound file does not exist:" << url.toLocalFile();
        return;
    }
    
    m_sePlayer->setMedia(url);
    m_sePlayer->play();
    qDebug() << "播放音效:" << name;
}

void MusicManager::stopBGM()
{
    if (m_bgmPlayer) {
        m_bgmPlayer->stop();
    }
    m_currentBGM = "";
}

void MusicManager::pauseBGM()
{
    if (m_bgmPlayer && m_bgmPlayer->state() == QMediaPlayer::PlayingState) {
        m_bgmPlayer->pause();
    }
}

void MusicManager::resumeBGM()
{
    if (m_bgmPlayer && m_bgmPlayer->state() == QMediaPlayer::PausedState) {
        m_bgmPlayer->play();
    }
}

void MusicManager::setBGMVolume(int volume)
{
    m_bgmVolume = qBound(0, volume, 100);
    if (m_bgmPlayer) {
        m_bgmPlayer->setVolume(m_bgmVolume);
    }
}

void MusicManager::setSEVolume(int volume)
{
    m_seVolume = qBound(0, volume, 100);
    if (m_sePlayer) {
        m_sePlayer->setVolume(m_seVolume);
    }
}

void MusicManager::preload(const QString& name, const QString& filePath)
{
    QUrl url = QUrl::fromLocalFile(filePath);
    if (name.startsWith("bgm_")) {
        m_bgmMap[name] = url;
    } else {
        m_seMap[name] = url;
    }
}
