#include "Item.h"
#include "Character.h"  // 需要完整的Player定义
#include <QFile>
#include <QTextStream>
#include <QDebug>

void Consumable::use(Player& user) {
    if (m_healHp > 0) {
        user.heal(m_healHp);
        qDebug() << "使用了" << m_name << "，恢复了" << m_healHp << "点HP。";
    }
    if (m_healMp > 0) {
        user.restoreMp(m_healMp);
        qDebug() << "使用了" << m_name << "，恢复了" << m_healMp << "点MP。";
    }
}

QVector<std::shared_ptr<Item>> loadItemsFromConfig(const QString& path)
{
    QVector<std::shared_ptr<Item>> result;
    QFile file(path);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "警告：无法打开物品配置文件" << path << file.errorString();
        return result;
    }

    QTextStream in(&file);
    in.setCodec("UTF-8");  // 强制 UTF-8

    int lineNum = 0;
    while (!in.atEnd()) {
        QString line = in.readLine();
        lineNum++;

        // 跳过空行和注释行
        if (line.isEmpty() || line.startsWith('#')) continue;

        // ★ 清洗不可见字符 ★
        if (line.startsWith(QChar(0xFEFF))) line.remove(0, 1);
        line = line.trimmed();

        QStringList parts = line.split('|');

        // 调试输出
        qDebug() << "物品行" << lineNum << "字段数：" << parts.size() << "内容：" << line;

        // 最少需要 4 个字段（id, type, name, desc）
        if (parts.size() < 4) {
            qDebug() << "跳过：字段数不足（至少需要4个）";
            continue;
        }

        QString id = parts[0].trimmed();
        QString type = parts[1].trimmed();
        QString name = parts[2].trimmed();
        QString desc = parts[3].trimmed();

        if (type == "consumable" && parts.size() >= 7) {
            int healHp = parts[4].toInt();
            int healMp = parts[5].toInt();
            int price = parts[6].toInt();
            result.push_back(std::make_shared<Consumable>(id, name, desc, healHp, healMp, price));

        } else if (type == "equipment" && parts.size() >= 11) {
            QString slot = parts[4].trimmed();
            StatBonus bonus;
            bonus.hp = parts[5].toInt();
            bonus.mp = parts[6].toInt();
            bonus.strength = parts[7].toInt();
            bonus.agility = parts[8].toInt();
            bonus.magic = parts[9].toInt();
            int price = parts[10].toInt();
            result.push_back(std::make_shared<Equipment>(id, name, desc, slot, bonus, price));

        } else {
            qDebug() << "跳过：未知类型或字段数不匹配 (type=" << type << ", fields=" << parts.size() << ")";
        }
    }

    file.close();
    qDebug() << "已加载" << result.size() << "个物品。";
    return result;
}
