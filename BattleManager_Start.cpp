#include "BattleManager.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>
using namespace std;

BattleResult BattleManager::start() {
    cout << "\n=== 战斗开始！己方 " << party.getAliveCount()
         << " 人 vs 敌方 " << (int)battleEnemies.size() << " 个 ===\n";

    while (!battleOver) {
        sortTurnOrder();

        for (auto* unit : turnOrder) {
            if (isBattleOver()) { battleOver = true; break; }
            if (!unit->isAlive()) continue;

            //判断是玩家、队友还是敌人
            Player* p = dynamic_cast<Player*>(unit);
            if (p && p == party.getLeader()) {
                playerTurn(*p);
            } else if (p) {
                //队友中有Player子类——用队友AI
                allyTurn(*p);
            } else {
                //不是Player, 尝试转Enemy
                Enemy* e = dynamic_cast<Enemy*>(unit);
                if (e) enemyTurn(*e);
                else allyTurn(*unit);  //NPC 队友
            }

            if (battleOver) break;
        }
    }

    //失败结算
    if (party.isAllDead()) {
        cout << "\n你的队伍倒下了……但魔王的灵魂并未消散。\n";
        for (auto* m : party.getAliveMembers()) {
            if (m == party.getLeader()) {
                Player* leader = dynamic_cast<Player*>(m);
                if (leader) leader->healFull();
            }
        }
        return BattleResult::Defeat;
    }

    if (result == BattleResult::Escaped) return BattleResult::Escaped;

    //胜利
    int totalExp = 0, totalGold = 0;
    for (const auto& e : battleEnemies) {
        if (!e.isAlive()) { totalExp += e.getExpReward(); totalGold += e.getGoldReward(); }
    }

    cout << "\n=== 战斗胜利！ ===\n";
    //金币给队长
    Player* leader = dynamic_cast<Player*>(party.getLeader());
    if (leader) {
        leader->addGold(totalGold);
        cout << "获得 " << totalGold << " 金币。\n";
        leader->gainExp(totalExp);
    }
    return BattleResult::Victory;
}
