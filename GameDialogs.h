#ifndef GAMEDIALOGS_H
#define GAMEDIALOGS_H
#include <QString>
class GameWidget;

// 辅助类：实现 GameWidget 中的各类对话框与场景背景
// 声明为 GameWidget 的友元以访问其私有成员
QString getSceneBgPath(const QString& sceneId);
class GameDialogHelper {
public:
    static void showNameInputDialog(GameWidget* w);
    static void showPathSelectDialog(GameWidget* w);
    static void showInventoryDialog(GameWidget* w);
    static void showBattleDialog(GameWidget* w);
    static void showEndingAndQuit(GameWidget* w, const QString& ending);
    static void applySemiTransparentTextAreas(GameWidget* w);
    static void updateSceneBackground(GameWidget* w);
};
#endif
