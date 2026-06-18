#include "Player.h"
#include <iostream>
#include "PathClasses.h"

Player::Player(string n) : Character(n, 120, 60, 18, 12, 16) {}

void Player::choosePath(unique_ptr<IMaouPath> newPath) {  //选择职业
    path = move(newPath);
    addBonus(path->passiveBonus());
    cout << "你踏上了：" << path->getTitle() << "\n";
}

ActionResult Player::specialAction(Character& target) {  //使用特殊技
    if (!path) {
        return {false, "你尚未选择魔王之道。"};
    }
    return path->execute(*this, target);
}

string Player::getTitle() const {
    return path ? path->getTitle() : "失落魔王";
}

string Player::getPathId() const {
    return path ? path->getId() : "none";
}

void Player::onTurn()  {} //？？？

void Player::gainExp(int amount) {  //获得经验值，自动检测升级
    exp += amount;
    cout << "获得 " << amount << " 点经验值。\n";
    while (exp >= EXP_PER_LEVEL) {
        exp -= EXP_PER_LEVEL;
        level++;
        //升级属性提升
        maxHp += 10; hp += 10;
        maxMp += 5;  mp += 5;
        strength += 2;
        agility += 1;
        magic += 2;
        cout << "\n=== 等级提升！你现在是 " << level << " 级！ ===\n";
        cout << "HP上限+10  MP上限+5  力量+2  敏捷+1  魔力+2\n\n";
    }
}

void Player::showStatus() const {   //状态
    cout << "\n====== 魔王状态 ======\n";
    cout << "姓名：" << name << "\n";
    cout << "称号：" << getTitle() << "\n";
    cout << "等级：" << level << "  经验：" << exp << "/" << EXP_PER_LEVEL << "\n";
    cout << "金币：" << gold << "\n";
    cout << "HP：" << hp << "/" << maxHp << "\n";
    cout << "MP：" << mp << "/" << maxMp << "\n";
    cout << "力量：" << strength << "  敏捷：" << agility << "  魔力：" << magic << "\n";
    cout << "武器：" << (weaponSlot ? weaponSlot->getName() : "无") << "\n";
    cout << "防具：" << (armorSlot ? armorSlot->getName() : "无") << "\n";
    cout << "饰品：" << (accessorySlot ? accessorySlot->getName() : "无") << "\n";
    cout << "======================\n";
}

// ========== 物品系统 ==========

bool Player::useItem(const string& name) {  //使用消耗品
    Item* item = inventory.find(name);
    if (!item) { cout << "背包中没有这个物品。\n"; return false; }
    if (item->getType() != "consumable") {
        cout << "该物品无法使用。\n"; return false;
    }
    item->use(*this);
    inventory.remove(name);
    return true;
}

//辅助函数：根据部位名返回对应的装备槽引用
static Equipment*& getSlotRef(Equipment*& weapon, Equipment*& armor, Equipment*& accessory, const string& slot) {
    if (slot == "武器") return weapon;
    if (slot == "防具") return armor;
    return accessory;
}

bool Player::equipItem(Equipment* eq) {  //装备物品
    if (!eq) return false;
    string slot = eq->getSlot();
    Equipment*& slotRef = getSlotRef(weaponSlot, armorSlot, accessorySlot, slot);

    if (slotRef) {
        addBonus({-slotRef->getBonus().hp, -slotRef->getBonus().mp,
                  -slotRef->getBonus().strength, -slotRef->getBonus().agility,
                  -slotRef->getBonus().magic});
    }

    slotRef = eq;
    addBonus(eq->getBonus());
    return true;
}

bool Player::unequipItem(const string& slot) {  //卸下装备
    Equipment*& slotRef = getSlotRef(weaponSlot, armorSlot, accessorySlot, slot);
    if (!slotRef) { cout << "该部位没有装备。\n"; return false; }

    addBonus({-slotRef->getBonus().hp, -slotRef->getBonus().mp,
              -slotRef->getBonus().strength, -slotRef->getBonus().agility,
              -slotRef->getBonus().magic});
    cout << "卸下了 " << slotRef->getName() << "。\n";
    slotRef = nullptr;
    return true;
}

bool Player::isEquipped(const string& name) const {
    return (weaponSlot && weaponSlot->getName() == name) ||
           (armorSlot && armorSlot->getName() == name) ||
           (accessorySlot && accessorySlot->getName() == name);
}

// ========== JSON序列化 ==========

json Player::toJson() const {
    json j;
    j["name"] = name;
    j["level"] = level;
    j["exp"] = exp;
    j["gold"] = gold;
    j["hp"] = hp;
    j["maxHp"] = maxHp;
    j["mp"] = mp;
    j["maxMp"] = maxMp;
    j["strength"] = strength;
    j["agility"] = agility;
    j["magic"] = magic;
    j["pathId"] = getPathId();

    //背包物品名称列表
    json inv = json::array();
    for (auto* item : inventory.getItems())
        inv.push_back(item->getName());
    j["inventory"] = inv;

    //装备槽
    j["weapon"]  = weaponSlot  ? weaponSlot->getName()  : "";
    j["armor"]   = armorSlot   ? armorSlot->getName()   : "";
    j["accessory"] = accessorySlot ? accessorySlot->getName() : "";
    return j;
}

void Player::fromJson(const json& j, const vector<unique_ptr<Item>>& itemDB) {
    name = j["name"];
    level = j["level"];
    exp = j["exp"];
    gold = j["gold"];
    hp = j["hp"];
    maxHp = j["maxHp"];
    mp = j["mp"];
    maxMp = j["maxMp"];
    strength = j["strength"];
    agility = j["agility"];
    magic = j["magic"];

    //恢复职业
    string pathId = j["pathId"];
    auto newPath = createPathById(pathId);
    if (newPath) {
        path = move(newPath);
        addBonus(path->passiveBonus());
    }

    //恢复背包（从itemDB查找物品ID并加入背包）
    inventory.clear();
    for (const auto& itemId : j["inventory"]) {
        string id = itemId;
        for (auto& item : itemDB) {
            if (item->getName() == id || item->getId() == id) {
                inventory.add(item.get());
                break;
            }
        }
    }

    //恢复装备（先卸下已有的，再装备新的）
    unequipItem("武器");
    unequipItem("防具");
    unequipItem("饰品");

    auto equipFromName = [&](const string& eName, const string& slot) {
        if (eName.empty()) return;
        for (auto& item : itemDB) {
            if (item->getName() == eName) {
                Equipment* eq = dynamic_cast<Equipment*>(item.get());
                if (eq && eq->getSlot() == slot) equipItem(eq);
                break;
            }
        }
    };
    equipFromName(j["weapon"],  "武器");
    equipFromName(j["armor"],   "防具");
    equipFromName(j["accessory"], "饰品");
}
