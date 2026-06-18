#ifndef ITEM_H
#define ITEM_H

#include <string>
#include <vector>
#include <memory>
#include "structs.h"
using namespace std;

class Player;  //前向声明，避免循环依赖

// ==================== Item 基类 ====================
class Item {  //物品基类：所有物品类型的抽象接口
protected:
    string id;
    string name;
    string description;
    int price;  //价格（金币）

public:
    Item(string i, string n, string desc, int p = 0)
        : id(i), name(n), description(desc), price(p) {}
    virtual ~Item() = default;

    virtual string getType() const = 0;  //"consumable" / "equipment"

    string getId() const { return id; }
    string getName() const { return name; }
    string getDescription() const { return description; }
    int getPrice() const { return price; }

    virtual void use(Player& user) {}
    virtual StatBonus getBonus() const { return {0,0,0,0,0}; }
    virtual string getSlot() const { return ""; }
};

// ==================== 消耗品 ====================
class Consumable : public Item {
private:
    int healHp;
    int healMp;

public:
    Consumable(string i, string n, string desc, int hp, int mp, int p)
        : Item(i, n, desc, p), healHp(hp), healMp(mp) {}

    string getType() const override { return "consumable"; }
    void use(Player& user) override;
};

// ==================== 装备 ====================
class Equipment : public Item {
private:
    string slot;
    StatBonus bonus;

public:
    Equipment(string i, string n, string desc, string s, StatBonus b, int p)
        : Item(i, n, desc, p), slot(s), bonus(b) {}

    string getType() const override { return "equipment"; }
    StatBonus getBonus() const override { return bonus; }
    string getSlot() const override { return slot; }
};

// ==================== 工厂函数 ====================
vector<unique_ptr<Item>> loadItemsFromConfig(const string& path);

#endif
