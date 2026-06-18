#include <QApplication>
#include <QWidget>
#include <QFontDatabase>
#include "GameWidget.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // 设置应用字体 - 原基础上+5
    QFont font("Microsoft YaHei", 16);
    app.setFont(font);

    GameWidget game;
    game.showMaximized();

    return app.exec();
}
