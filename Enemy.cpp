#include "Enemy.h"
#include <iostream>
#include <fstream>
#include <sstream> //C++ 标准库头文件，提供字符串流（string stream）功能

Enemy::Enemy(string n, int h, int m, int s, int a, int mg,
             string t, string loc, string desc, int exp, int gold)
    : Character(n, h, m, s, a, mg),
      enemyType(t), location(loc), description(desc), encountered(false),
      expReward(exp), goldReward(gold), defending(false) {}

void Enemy::onTurn() {}

string Enemy::getEnemyType() const { return enemyType; }
string Enemy::getLocation() const { return location; }
string Enemy::getDescription() const { return description; }
int Enemy::getExpReward() const { return expReward; }
int Enemy::getGoldReward() const { return goldReward; }
bool Enemy::isDefending() const { return defending; }
void Enemy::setDefending(bool d) { defending = d; }
bool Enemy::hasBeenEncountered() const { return encountered; }
void Enemy::markEncountered() { encountered = true; }
EnemyAI Enemy::decideAction() const {
    int roll = rand() % 100;
    if (enemyType == "Boss") {
        if (roll < 60) return EnemyAI::Attack;
        if (roll < 80) return EnemyAI::Defend;
        return EnemyAI::Special;
    } else if (enemyType == "精英") {
        if (roll < 60) return EnemyAI::Attack;
        if (roll < 85) return EnemyAI::Defend;
        return EnemyAI::Flee;
    } else {
        if (roll < 70) return EnemyAI::Attack;
        if (roll < 85) return EnemyAI::Defend;
        return EnemyAI::Flee;
    }
}

vector<Enemy> Enemy::loadFromConfig(const string& path) {
    vector<Enemy> result;
    ifstream fin(path);
    if (!fin) {
        cout << "警告：未找到敌人配置文件 " << path << "，使用空列表。\n";
        return result;
    }

    string line;
    while (getline(fin, line)) {
        //跳过空行和注释
        if (line.empty() || line[0] == '#') continue;

        //解析：名字|HP|MP|力量|敏捷|魔力|类型|场景|简介|EXP|金币
        vector<string> parts;
        stringstream ss(line);
        string part;
        while (getline(ss, part, '|')) {  //解析 enemies.cfg 和 items.cfg 时，用 stringstream 把一行文本按 | 拆开
            parts.push_back(part);
        }

        if (parts.size() < 11) continue;  //格式不正确则跳过

        result.emplace_back(
            parts[0], stoi(parts[1]), stoi(parts[2]),
            stoi(parts[3]), stoi(parts[4]), stoi(parts[5]),
            parts[6], parts[7], parts[8],
            stoi(parts[9]), stoi(parts[10]));
    }

    // cout << "已加载 " << result.size() << " 个敌人配置。\n";
    return result;
}
