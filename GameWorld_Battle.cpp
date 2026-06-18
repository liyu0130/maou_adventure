// GameWorld_Battle.cpp
//   startBattle：进入战斗，调用 BattleManager
// 拆分自 GameWorld.cpp（原 377-418 行）

#include "GameWorld.h"
#include <iostream>
using namespace std;

void GameWorld::startBattle(const string& enemyName) {
    //找到对应敌人模板
    Enemy* templateEnemy = nullptr;
    for (auto& e : enemies) {
        if (e.getName() == enemyName && e.getLocation() == currentScene->getId() && e.isAlive())
            templateEnemy = &e;
    }
    if (!templateEnemy) { cout << "没有找到可战斗的敌人。\n"; return; }

    //首次遇到显示简介
    if (!templateEnemy->hasBeenEncountered()) {
        cout << "\n=== " << templateEnemy->getName() << " ===\n";
        cout << "类型：" << templateEnemy->getEnemyType() << "\n";
        cout << templateEnemy->getDescription() << "\n\n";
        templateEnemy->markEncountered();
    }

    //Boss战前自动存档
    if (templateEnemy->getEnemyType() == "Boss") {
        cout << "检测到强敌，自动存档……\n";
        autoSave();
    }

    //创建 EnemyGroup 和 BattleManager，敌人数 = 己方存活人数
    EnemyGroup group;
    group.templates = { templateEnemy };
    group.count = party.getAliveCount();
    BattleManager bm(party, group, itemDB);

    BattleResult result = bm.start();

    //战斗后将对应敌人标记为已击败
    if (result == BattleResult::Victory) {
        for (auto& e : enemies) {
            if (e.getName() == enemyName && e.getLocation() == currentScene->getId() && e.isAlive()) {
                //通过扣光HP来标记击败
                e.takeDamage(e.getHp());
                break;
            }
        }
    }
}
