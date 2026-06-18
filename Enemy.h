#ifndef ENEMY_H
#define ENEMY_H

#include <string>
#include <vector>
#include "Character.h"
using namespace std;

//敌人行为模式
enum class EnemyAI {
    Attack,   //普通攻击
    Defend,   //防御
    Flee,     //逃跑
    Special   //特殊技（仅Boss使用）
};

class Enemy : public Character {
private:
    string enemyType;    // 普通 / 精英 / Boss
    string location;     // 所在场景ID
    string description;  // 初次遇到时的简介
    bool encountered;    // 是否已遇到过（用于显示简介）
    int expReward;       //击败后获得的经验值
    int goldReward;      //击败后获得的金币
    bool defending;      //当前回合是否在防御

public:
    Enemy(string n, int h, int m, int s, int a, int mg,
          string t, string loc, string desc, int exp, int gold);

    void onTurn() override;

    //AI决策：根据敌人类型和随机数选择行为
    EnemyAI decideAction() const;

    //访问器
    string getEnemyType() const;
    string getLocation() const;
    string getDescription() const;
    int getExpReward() const;
    int getGoldReward() const;
    bool isDefending() const;
    void setDefending(bool d);

    bool hasBeenEncountered() const;
    void markEncountered();

    //从配置文件加载敌人列表
    static vector<Enemy> loadFromConfig(const string& path);
};

#endif
