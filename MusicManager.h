#ifndef MUSICMANAGER_H
#define MUSICMANAGER_H
//防止同一个头文件被多次包含导致编译错误。
#include <QObject>
#include <QMediaPlayer>
#include <QMap>
#include <QUrl>
#include <QCoreApplication>
#include <QDir>
#include <QString>

class MusicManager : public QObject
{
    Q_OBJECT

public:
    explicit MusicManager(QObject *parent = nullptr);
    ~MusicManager();

    // 播放背景音乐
    void playBGM(const QString& name, bool loop = true);
    
    // 播放音效 (WAV接口)
    void playSE(const QString& name);
    
    // 停止背景音乐
    void stopBGM();
    
    // 暂停/恢复
    void pauseBGM();
    void resumeBGM();
    
    // 音量控制 (0-100)
    void setBGMVolume(int volume);
    void setSEVolume(int volume);
    
    // 获取音量
    int getBGMVolume() const { return m_bgmVolume; }
    int getSEVolume() const { return m_seVolume; }
    
    // 预加载资源
    void preload(const QString& name, const QString& filePath);

private:
    QMediaPlayer* m_bgmPlayer;
    QMediaPlayer* m_sePlayer;

    QMap<QString, QUrl> m_bgmMap;      // BGM映射表
    QMap<QString, QUrl> m_seMap;       // 音效映射表 (WAV)
    
    int m_bgmVolume;
    int m_seVolume;
    QString m_currentBGM;
    
    void initMusicMap();
    QString getMusicPath(const QString& filename);
};

#endif
