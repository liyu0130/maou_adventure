#include "Inventory.h"
#include <iostream>

void Inventory::add(Item* item) {  //添加物品到背包
    if (item) items.push_back(item);
}

bool Inventory::remove(const string& name) {  //从背包移除指定名称的物品
    for (int i = 0; i < (int)items.size(); i++) {
        if (items[i]->getName() == name) {
            items.erase(items.begin() + i);
            return true;
        }
    }
    return false;
}

Item* Inventory::find(const string& name) const {  //按名字查找物品
    for (auto* item : items)
        if (item->getName() == name) return item;
    return nullptr;
}

bool Inventory::hasItem(const string& name) const {  //检查是否拥有某物品
    return find(name) != nullptr;
}

void Inventory::print() const {  //打印背包内容
    if (items.empty()) {
        cout << "  空空如也。\n";
        return;
    }
    for (int i = 0; i < (int)items.size(); i++) {
        auto* item = items[i];
        string tag = (item->getType() == "consumable") ? "[消耗品]" : "[装备]";
        cout << "  " << (i + 1) << ". " << tag << " " << item->getName() << "\n";
        cout << "     " << item->getDescription() << "\n";
    }
}
