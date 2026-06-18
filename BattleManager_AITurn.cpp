#include "BattleManager.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>
using namespace std;

// ==================== 队友AI ====================

void BattleManager::allyTurn(Character& ally) {
    //收集存活敌人
    vector<Enemy*> targets;
    for (auto& e : battleEnemies) if (e.isAlive()) targets.push_back(&e);
    if (targets.empty()) return;

    Enemy* target = targets[rand() % targets.size()];
    int dmg = ally.attack(*target);
    cout << ally.getName() << " 攻击了 " << target->getName() << "，造成 " << dmg << " 点伤害。\n";
}

// ==================== 敌人回合 ====================

void BattleManager::enemyTurn(Enemy& enemy) {
    EnemyAI action = enemy.decideAction();
    //选取己方存活目标
    auto targets = party.getAliveMembers();
    if (targets.empty()) return;
    Character* target = targets[rand() % targets.size()];

    switch (action) {
    case EnemyAI::Attack: {
        int dmg = enemy.attack(*target);
        cout << enemy.getName() << " 攻击了 " << target->getName() << "，造成 " << dmg << " 点伤害。\n";
        break;
    }
    case EnemyAI::Defend:
        enemy.setDefending(true);
        cout << enemy.getName() << " 进入了防御姿态。\n";
        break;
    case EnemyAI::Flee:
        if (rand() % 100 < 30) {
            cout << enemy.getName() << " 逃跑了！\n";
            enemy.takeDamage(enemy.getHp());
        } else {
            cout << enemy.getName() << " 试图逃跑，但没有成功。\n";
        }
        break;
    case EnemyAI::Special: {
        int dmg = enemy.getStrength() * 2 + enemy.getMagic();
        target->takeDamage(dmg);
        cout << enemy.getName() << " 释放了特殊技！对 " << target->getName()
             << " 造成 " << dmg << " 点伤害！\n";
        break;
    }
    }
}
