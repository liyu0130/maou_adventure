#ifndef BATTLEMANAGER_H
#define BATTLEMANAGER_H

#include <vector>
#include <memory>
#include "Character.h"
#include "Player.h"
#include "Enemy.h"
#include "Item.h"
#include "Party.h"
using namespace std;

//战斗结果
enum class BattleResult { Ongoing, Victory, Defeat, Escaped };

//敌方队伍：由模板敌人 + 数量构成，BattleManager 内部复制副本
struct EnemyGroup {
    vector<Enemy*> templates;  //非拥有指针，指向 GameWorld 的 enemies
    int count;                 //总敌人数
};

class BattleManager {
private:
    Party& party;                      //己方队伍
    vector<Enemy> battleEnemies;       //本次战斗的敌人副本
    vector<Character*> turnOrder;      //按速度排序的全体出手顺序
    vector<unique_ptr<Item>>& itemDB;
    BattleResult result;
    bool battleOver;

    //辅助
    void sortTurnOrder();
    void showBattleStatus() const;
    bool isBattleOver() const;
    string getEnemyTag(const Enemy& e) const;

    //行动执行
    void playerTurn(Player& player);          //玩家手动操作
    void allyTurn(Character& ally);           //队友AI
    void enemyTurn(Enemy& enemy);             //敌人AI

public:
    BattleManager(Party& p, const EnemyGroup& group,
                  vector<unique_ptr<Item>>& db);
    BattleResult start();
};

#endif
