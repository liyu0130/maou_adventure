// GameWorld_Command_Action.cpp
//   handleCommand 子集 2：操作类（战斗/移动/交谈/存档/读档/剧情选择/背包/使用/装备/卸下/未知）
// 拆分自 GameWorld.cpp（原 421-633 行）

#include "GameWorld.h"
#include <iostream>
using namespace std;

// handleCommand 的"操作"分支
void GameWorld::handleActionCommand(const string& cmd) {
    if (cmd == "战斗") {
        //列出当前场景敌人让玩家选择
        vector<int> aliveIds;
        for (int i = 0; i < (int)enemies.size(); i++) {
            if (enemies[i].getLocation() == currentScene->getId() && enemies[i].isAlive())
                aliveIds.push_back(i);
        }
        if (aliveIds.empty()) {
            cout << "当前场景没有可战斗的敌人。\n";
        } else {
            cout << "选择要挑战的敌人：\n";
            for (int j = 0; j < (int)aliveIds.size(); j++) {
                int idx = aliveIds[j];
                string tag = (enemies[idx].getEnemyType() == "Boss") ? "[Boss]" :
                             (enemies[idx].getEnemyType() == "精英") ? "[精英]" : "[小怪]";
                cout << "  " << (j + 1) << ". " << tag << " " << enemies[idx].getName()
                     << " HP:" << enemies[idx].getHp() << "\n";
            }
            cout << "> ";
            int pick;
            cin >> pick;
            cin.ignore();
            if (pick < 1 || pick > (int)aliveIds.size()) {
                cout << "无效选择。\n";
            } else {
                startBattle(enemies[aliveIds[pick - 1]].getName());
            }
        }
    } else if (cmd.rfind("移动 ", 0) == 0) {
        string target = cmd.substr(7);

        if (target == "荒原") changeScene("ruins");
        else if (target == "森林") changeScene("forest");
        else if (target == "矿洞") changeScene("mine");
        else if (target == "小镇") changeScene("town");
        else if (target == "城堡") changeScene("castle");
        else cout << "未知目的地。\n";
    } else if (cmd.rfind("交谈 ", 0) == 0) {
        talkToNPC(cmd.substr(7));
    } else if (cmd.rfind("存档 ", 0) == 0) {
        manualSave(cmd.substr(7));
    } else if (cmd.rfind("读档 ", 0) == 0) {
        loadGame(cmd.substr(7));
    } else if (cmd == "与魔族合作") {
        if (currentScene->getId() != "town") { cout << "只能在边境小镇做出这个选择。\n"; }
        else {
            worldState = "revenge";
            cout << currentScene->interact(cmd).message << "\n";
            cout << "你选择了与魔族合作，走上复仇与新秩序之路。\n";
            autoSave();
        }
    } else if (cmd == "屠杀小镇") {
        if (currentScene->getId() != "town") { cout << "只能在边境小镇做出这个选择。\n"; }
        else {
            worldState = "darkness";
            cout << currentScene->interact(cmd).message << "\n";
            cout << "你选择了黑暗之力，力量涌遍全身！\n";
            player.addBonus({20, 10, 5, 0, 0});
            autoSave();
        }
    } else if (cmd == "背包") {  //查看背包和当前装备
        cout << "\n====== 背包 ======\n";
        player.getInventory().print();
        cout << "==================\n";
        cout << "武器：" << (player.getWeapon() ? player.getWeapon()->getName() : "空") << "\n";
        cout << "防具：" << (player.getArmor() ? player.getArmor()->getName() : "空") << "\n";
        cout << "饰品：" << (player.getAccessory() ? player.getAccessory()->getName() : "空") << "\n";
    } else if (cmd.rfind("使用 ", 0) == 0) {  //使用消耗品
        player.useItem(cmd.substr(7));
    } else if (cmd.rfind("装备 ", 0) == 0) {  //装备物品
        string targetName = cmd.substr(7);
        Item* found = player.getInventory().find(targetName);
        if (!found) cout << "背包中没有这个物品。\n";
        else if (found->getType() != "equipment") cout << "该物品无法装备。\n";
        else {
            if (player.isEquipped(targetName)) {
                cout << "该物品已装备。\n";
            } else {
                //从 itemDB 找对应的 Equipment 指针
                Equipment* eq = nullptr;
                for (auto& item : itemDB)
                    if (item->getName() == targetName)
                        eq = dynamic_cast<Equipment*>(item.get());
                if (eq) player.equipItem(eq);
            }
        }
    } else if (cmd.rfind("卸下 ", 0) == 0) {  //卸下装备
        string type = cmd.substr(7);
        if (type != "武器" && type != "防具" && type != "饰品") {
            cout << "可卸下的部位：武器、防具、饰品\n";
        } else {
            player.unequipItem(type);
        }
    } else {
        cout << "未知命令。\n";
    }
}
