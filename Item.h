#ifndef ITEM_H
#define ITEM_H

#include <QString>
#include <QVector>
#include <memory>

// 属性加成结构 (独立定义避免循环依赖)
struct StatBonus {
    int hp = 0;
    int mp = 0;
    int strength = 0;
    int agility = 0;
    int magic = 0;
};

class Player;  // 前向声明

// ==================== Item 基类 ====================
class Item {
protected:
    QString m_id;
    QString m_name;
    QString m_description;
    int m_price;  // 价格（金币）

public:
    Item(const QString& id, const QString& name, const QString& desc, int price = 0)
        : m_id(id), m_name(name), m_description(desc), m_price(price) {}
    virtual ~Item() = default;

    virtual QString getType() const = 0;  // "consumable" / "equipment"

    QString getId() const { return m_id; }
    QString getName() const { return m_name; }
    QString getDescription() const { return m_description; }
    int getPrice() const { return m_price; }

    virtual void use(Player& user) {}
    virtual StatBonus getBonus() const { return {0,0,0,0,0}; }
    virtual QString getSlot() const { return ""; }
};

// ==================== 消耗品 ====================
class Consumable : public Item {
private:
    int m_healHp;
    int m_healMp;

public:
    Consumable(const QString& id, const QString& name, const QString& desc,
               int healHp, int healMp, int price)
        : Item(id, name, desc, price), m_healHp(healHp), m_healMp(healMp) {}

    QString getType() const override { return QStringLiteral("consumable"); }
    void use(Player& user) override;
};

// ==================== 装备 ====================
class Equipment : public Item {
private:
    QString m_slot;
    StatBonus m_bonus;

public:
    Equipment(const QString& id, const QString& name, const QString& desc,
              const QString& slot, const StatBonus& bonus, int price)
        : Item(id, name, desc, price), m_slot(slot), m_bonus(bonus) {}

    QString getType() const override { return QStringLiteral("equipment"); }
    StatBonus getBonus() const override { return m_bonus; }
    QString getSlot() const override { return m_slot; }
};

// ==================== 工厂函数 ====================
QVector<std::shared_ptr<Item>> loadItemsFromConfig(const QString& path);

#endif // ITEM_H
