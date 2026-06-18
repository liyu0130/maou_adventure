#include "BattleManager.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>
using namespace std;

// ==================== 玩家回合 ====================

void BattleManager::playerTurn(Player& player) {
    bool turnDone = false;
    while (!turnDone && !battleOver) {
        showBattleStatus();
        cout << "\n[" << player.getName() << "] 的行动：\n";
        cout << "1. 普通攻击\n2. 特殊技\n3. 防御\n4. 使用物品\n5. 逃跑\n> ";

        int choice;
        cin >> choice; cin.ignore();

        if (choice == 1 || choice == 2) {
            //选目标
            vector<int> targets;
            for (int i = 0; i < (int)battleEnemies.size(); i++)
                if (battleEnemies[i].isAlive()) targets.push_back(i);
            if (targets.empty()) { battleOver = true; return; }

            cout << "选择目标：\n";
            for (int j = 0; j < (int)targets.size(); j++) {
                int idx = targets[j];
                cout << "  " << (j + 1) << ". " << battleEnemies[idx].getName()
                     << " [" << getEnemyTag(battleEnemies[idx]) << "]\n";
            }
            cout << "> ";
            int t; cin >> t; cin.ignore();
            if (t < 1 || t > (int)targets.size()) { cout << "无效目标。\n"; continue; }

            Enemy& target = battleEnemies[targets[t - 1]];
            if (choice == 1) {
                int dmg = player.attack(target);
                cout << player.getName() << " 造成 " << dmg << " 点伤害！\n";
            } else {
                ActionResult ar = player.specialAction(target);
                cout << ar.message << "\n";
            }
            turnDone = true;

        } else if (choice == 3) {
            player.defend(); turnDone = true;

        } else if (choice == 4) {
            cout << "\n====== 背包 ======\n";
            Player* p = dynamic_cast<Player*>(&player);
            if (!p) { cout << "无法使用物品。\n"; continue; }
            p->getInventory().print();
            cout << "输入物品名（或 取消）：\n> ";
            string name; getline(cin, name);
            if (name == "取消" || name.empty()) continue;
            p->useItem(name);
            turnDone = true;

        } else if (choice == 5) {
            //逃跑：敏捷 * 3 + 随机(0~20) > 敌人均敏捷 * 2
            int escapeChance = player.getAgility() * 3 + (rand() % 20);
            int avgAgi = 0, alive = 0;
            for (auto& e : battleEnemies) if (e.isAlive()) { avgAgi += e.getAgility(); alive++; }
            if (alive > 0) avgAgi /= alive;

            if (escapeChance > avgAgi * 2) {
                cout << "你成功逃离了战斗！\n";
                result = BattleResult::Escaped; battleOver = true; return;
            } else { cout << "逃跑失败！\n"; turnDone = true; }
        } else {
            cout << "无效指令。\n";
        }
    }
}
