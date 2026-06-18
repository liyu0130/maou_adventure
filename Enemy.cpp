#include "Enemy.h"
#include <QDebug>
#include <QRandomGenerator>

Enemy::Enemy()
    : Character("", 0, 0, 0, 0, 0)
    , m_enemyType(QStringLiteral("小怪"))
    , m_location("")
    , m_description("")
    , m_encountered(false)
    , m_expReward(0)
    , m_goldReward(0)
    , m_defending(false)
{
}

Enemy::Enemy(const QString& name, int hp, int mp, int strength, int agility, int magic,
             const QString& type, const QString& location, const QString& description,
             int expReward, int goldReward)
    : Character(name, hp, mp, strength, agility, magic)
    , m_enemyType(type)
    , m_location(location)
    , m_description(description)
    , m_encountered(false)
    , m_expReward(expReward)
    , m_goldReward(goldReward)
    , m_defending(false)
{
}

EnemyAI Enemy::decideAction() const
{
    int roll = QRandomGenerator::global()->bounded(100);
    if (m_enemyType == QStringLiteral("Boss")) {
        if (roll < 60) return EnemyAI::Attack;
        if (roll < 80) return EnemyAI::Defend;
        return EnemyAI::Special;
    } else if (m_enemyType == QStringLiteral("精英")) {
        if (roll < 60) return EnemyAI::Attack;
        if (roll < 85) return EnemyAI::Defend;
        return EnemyAI::Flee;
    } else {
        if (roll < 70) return EnemyAI::Attack;
        if (roll < 85) return EnemyAI::Defend;
        return EnemyAI::Flee;
    }
}

QVector<Enemy> Enemy::loadFromConfig(const QString& path)
{
    QVector<Enemy> result;
    QFile file(path);

    // 只打开一次，检查状态
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "警告：无法打开敌人配置文件" << path << file.errorString();
        return result;
    }

    // 强制使用 UTF-8 编码（避免系统自动检测出错）
    QTextStream in(&file);
    in.setCodec("UTF-8");

    int lineNum = 0;
    while (!in.atEnd()) {
        QString line = in.readLine();
        lineNum++;

        // 跳过空行和注释行
        if (line.isEmpty() || line.startsWith('#')) continue;

        // ★★★★★ 清洗不可见字符 ★★★★★
        // 1. 移除 BOM（字节顺序标记）
        if (line.startsWith(QChar(0xFEFF)))
            line.remove(0, 1);
        // 2. 去除首尾空白字符（包括回车、制表符等）
        line = line.trimmed();

        // 按 '|' 分割
        QStringList parts = line.split('|');

        // 调试输出：查看每一行分割后的字段数
        qDebug() << "行" << lineNum << "字段数：" << parts.size() << "内容：" << line;

        // 格式要求：名字|HP|MP|力量|敏捷|魔力|类型|场景|简介|EXP奖励|金币奖励 （共11个字段）
        if (parts.size() < 11) {
            qDebug() << "跳过：字段数不足（需要11个，实际" << parts.size() << "个）";
            continue;
        }

        // 安全构造 Enemy（确保各部分字段都能正确转换）
        QString name = parts[0].trimmed();
        int hp = parts[1].toInt();
        int mp = parts[2].toInt();
        int str = parts[3].toInt();
        int agi = parts[4].toInt();
        int mag = parts[5].toInt();
        QString type = parts[6].trimmed();
        QString location = parts[7].trimmed();
        QString desc = parts[8].trimmed();
        int exp = parts[9].toInt();
        int gold = parts[10].toInt();

        result.append(Enemy(name, hp, mp, str, agi, mag, type, location, desc, exp, gold));
    }

    file.close();
    qDebug() << "已加载" << result.size() << "个敌人配置。";
    return result;
}
