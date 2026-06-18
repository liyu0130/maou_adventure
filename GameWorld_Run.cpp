// GameWorld_Run.cpp
//   run：游戏主循环（启动界面 + 玩家输入循环）
// 拆分自 GameWorld.cpp（原 635-681 行）

#include "GameWorld.h"
#include <iostream>
using namespace std;

void GameWorld::run() {
    cout << "《逆鳞：魔王再临》\n";
    cout << "\n============================\n";
    cout << "那一日，魔王败了。\n\n";
    cout << "勇者阿尔特留斯的圣剑刺穿了你的胸膛，\n";
    cout << "万魔殿在圣光中崩塌，魔界之门被永久封印。\n";
    cout << "你——曾经令世界颤栗的霸主，\n";
    cout << "被剥离全部力量，打落凡尘，\n";
    cout << "在连低级恶魔都不愿靠近的焦痕荒原中苏醒。\n\n";
    cout << "力量枯竭，旧部四散，荣耀化为灰烬。\n";
    cout << "但你并未消失。\n\n";
    cout << "从破碎王座上起身的那一刻，\n";
    cout << "燃烧在你眼中的不是绝望，而是复仇的火种。\n";
    cout << "你将从零开始，重新集结追随者，\n";
    cout << "探索这片背叛你的土地，\n";
    cout << "做出属于你的抉择——\n\n";
    cout << "是向人类王国燃起战火？\n";
    cout << "是拥抱禁忌的深渊之力，化身真正的灭世之灾？\n";
    cout << "还是在神魔之争的夹缝中，走出第三条路？\n\n";
    cout << "败者的故事，由你亲手书写。\n";
    cout << "============================\n\n";

    cout << "请输入你的魔王之名："; //自命名
    string playerName;
    getline(cin, playerName);
    player = Player(playerName);

    chooseInitialPath();

    currentScene->enter();
    describeScene();

    cout << "\n可用命令：查看、状态、背包、装备 物品名、卸下 武器/防具/饰品、调查、战斗、移动 森林/矿洞/小镇/城堡/荒原、交谈 NPC名、存档 1、读档 1、退出\n";

    string cmd;
    while (true) {
        cout << "\n> ";
        getline(cin, cmd);

        if (cmd == "退出") {
            cout << "魔王的旅途暂时中止。\n";
            break;
        }

        handleCommand(cmd);
    }
}
