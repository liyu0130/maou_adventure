#ifndef ENEMY_H
#define ENEMY_H

#include "Character.h"
#include <QVector>
#include <QFile>
#include <QIODevice>
#include <QTextStream>

// 敌人行为模式
enum class EnemyAI {
    Attack,   // 普通攻击
    Defend,   // 防御
    Flee,     // 逃跑
    Special   // 特殊技（仅Boss使用）
};

class Enemy : public Character
{
public:
    Enemy();
    Enemy(const QString& name, int hp, int mp, int strength, int agility, int magic,
          const QString& type, const QString& location, const QString& description,
          int expReward = 0, int goldReward = 0);

    void onTurn() override {}

    static QVector<Enemy> loadFromConfig(const QString& path);

    // AI决策
    EnemyAI decideAction() const;

    // Getter
    QString getEnemyType() const { return m_enemyType; }
    QString getLocation() const { return m_location; }
    QString getDescription() const { return m_description; }
    int getExpReward() const { return m_expReward; }
    int getGoldReward() const { return m_goldReward; }
    bool hasBeenEncountered() const { return m_encountered; }
    bool isDefending() const { return m_defending; }

    // Setter
    void markEncountered() { m_encountered = true; }
    void setDefending(bool d) { m_defending = d; }

private:
    QString m_enemyType;
    QString m_location;
    QString m_description;
    bool m_encountered;
    int m_expReward;
    int m_goldReward;
    bool m_defending;
};

#endif // ENEMY_H
