#ifndef PLAYER_H
#define PLAYER_H

#include <memory>
#include "Character.h"
#include "IMaouPath.h"
#include "Item.h"
#include "Inventory.h"
#include "json.hpp"
using json = nlohmann::json;
using namespace std;

class Player : public Character {  //角色
private:
    int exp = 0;
    int gold = 0;
    static const int EXP_PER_LEVEL = 100;  //每级需要的经验值
    unique_ptr<IMaouPath> path;  //智能指针

    //物品系统
    Inventory inventory;                     //背包
    Equipment* weaponSlot   = nullptr;       //武器槽
    Equipment* armorSlot    = nullptr;       //防具槽
    Equipment* accessorySlot = nullptr;      //饰品槽

public:
    Player(string n);

    void choosePath(unique_ptr<IMaouPath> newPath);  //选择职业
    ActionResult specialAction(Character& target);  //使用特殊技
    string getTitle() const;
    string getPathId() const;

    void onTurn() override;  //？？？
    void showStatus() const;   //状态

    //经验值与等级
    void gainExp(int amount);         //获得经验值，自动检测升级
    int getExp() const { return exp; }
    int getGold() const { return gold; }
    void addGold(int amount) { gold += amount; }

    //JSON序列化
    json toJson() const;  //导出到JSON
    void fromJson(const json& j, const vector<unique_ptr<Item>>& itemDB);  //从JSON恢复

    //物品系统
    Inventory& getInventory() { return inventory; }  //获取背包引用
    void addItem(Item* item) { inventory.add(item); }  //添加物品到背包

    bool useItem(const string& name);          //使用消耗品（从背包找，使用后移除）
    bool equipItem(Equipment* eq);             //装备（自动处理属性加成和同部位替换）
    bool unequipItem(const string& slot);      //卸下装备（扣除属性加成）
    bool isEquipped(const string& name) const; //检查某物品是否已装备

    //装备槽访问器
    Equipment* getWeapon() const { return weaponSlot; }
    Equipment* getArmor() const { return armorSlot; }
    Equipment* getAccessory() const { return accessorySlot; }
};

#endif
