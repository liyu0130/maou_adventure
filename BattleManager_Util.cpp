#include "BattleManager.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>
using namespace std;

// 文件级工具：HP/MP 血条 ASCII 渲染
static string makeBar(int current, int max, int width) {
    int filled = (current * width) / max;
    if (filled < 0) filled = 0;
    string bar = "[";
    for (int i = 0; i < width; i++) bar += (i < filled) ? '#' : '-';
    bar += "]";
    return bar;
}

BattleManager::BattleManager(Party& p, const EnemyGroup& group,
                             vector<unique_ptr<Item>>& db)
    : party(p), itemDB(db), result(BattleResult::Ongoing), battleOver(false) {

    //从模板创建敌人副本
    for (int i = 0; i < group.count; i++) {
        const Enemy* src = group.templates[i % group.templates.size()];
        battleEnemies.emplace_back(
            src->getName(), src->getHp(), src->getMp(),
            src->getStrength(), src->getAgility(), src->getMagic(),
            src->getEnemyType(), src->getLocation(), src->getDescription(),
            src->getExpReward(), src->getGoldReward());
    }
}

void BattleManager::sortTurnOrder() {
    turnOrder.clear();
    //加入己方所有存活成员
    auto aliveMembers = party.getAliveMembers();
    for (auto* m : aliveMembers) turnOrder.push_back(m);
    //加入所有存活敌人
    for (auto& e : battleEnemies)
        if (e.isAlive()) turnOrder.push_back(&e);
    //按敏捷降序排序
    sort(turnOrder.begin(), turnOrder.end(), [](Character* a, Character* b) {
        return a->getAgility() > b->getAgility();
    });
}

string BattleManager::getEnemyTag(const Enemy& e) const {
    if (e.getEnemyType() == "Boss") return "Boss";
    if (e.getEnemyType() == "精英") return "精英";
    return "小怪";
}

void BattleManager::showBattleStatus() const {
    cout << "\n+-------------------------------------------+\n";

    //己方状态
    auto aliveMembers = party.getAliveMembers();
    for (auto* m : aliveMembers) {
        if (m == party.getLeader())
            cout << "  " << m->getName() << " Lv." << m->getLevel() << " [玩家]\n";
        else
            cout << "  " << m->getName() << " [队友]\n";
        cout << "  HP " << makeBar(m->getHp(), m->getMaxHp(), 20)
             << " " << m->getHp() << "/" << m->getMaxHp() << "\n";
        cout << "  MP " << makeBar(m->getMp(), m->getMaxMp(), 18)
             << " " << m->getMp() << "/" << m->getMaxMp() << "\n";
    }

    //敌方状态
    for (const auto& e : battleEnemies) {
        if (e.isAlive()) {
            cout << "  " << e.getName() << " [" << getEnemyTag(e) << "]"
                 << " HP:" << e.getHp() << "/" << e.getMaxHp() << "\n";
        }
    }
    cout << "+-------------------------------------------+\n";
}

bool BattleManager::isBattleOver() const {
    if (party.isAllDead()) return true;
    for (const auto& e : battleEnemies)
        if (e.isAlive()) return false;
    return true;
}
