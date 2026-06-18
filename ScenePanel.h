#ifndef SCENEPANEL_H
#define SCENEPANEL_H
#include <QWidget>
#include <QString>
#include <QPixmap>
#include <QPainter>
#include <QFile>
#include <QCoreApplication>

// 场景面板：覆盖 paintEvent 绘制背景图，不受 stylesheet 干扰
class ScenePanel : public QWidget {
    QPixmap m_bg;
public:
    using QWidget::QWidget;
    void setBgPixmap(const QPixmap& p) { m_bg = p; update(); }
protected:
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);
        if (!m_bg.isNull()) p.drawPixmap(rect(), m_bg);
        else p.fillRect(rect(), QColor(16, 24, 40));
    }
};

// 场景ID → 背景图片映射
inline QString getSceneBgPath(const QString& sceneId) {
    QString dir = QCoreApplication::applicationDirPath() + "/picture/scene/";
    if (sceneId == QStringLiteral("ruins"))  return dir + QStringLiteral("ruins.png");
    if (sceneId == QStringLiteral("forest")) return dir + QStringLiteral("forest.png");
    if (sceneId == QStringLiteral("mine"))   return dir + QStringLiteral("mine.png");
    if (sceneId == QStringLiteral("town"))   return dir + QStringLiteral("town.png");
    if (sceneId == QStringLiteral("castle")) return dir + QStringLiteral("castle.png");
    return QString();
}
#endif
