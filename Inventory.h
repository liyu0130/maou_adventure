#ifndef INVENTORY_H
#define INVENTORY_H

#include <vector>
#include <string>
#include "Item.h"
using namespace std;

class Inventory {  //背包管理器：管理 vector<Item*>，提供增删查用等操作
    /*
    Inventory 不拥有 Item 的所有权，
    所有 Item 对象由 GameWorld 的 itemDB（vector<unique_ptr<Item>>）统一管理，
    Inventory 只持有指向 itemDB 中对象的非拥有指针。
    */
private:
    vector<Item*> items;  //背包中的物品指针列表（非拥有）

public:
    void add(Item* item);            //添加物品到背包
    bool remove(const string& name); //从背包移除指定名称的物品
    Item* find(const string& name) const;  //按名字查找物品
    bool hasItem(const string& name) const;  //检查是否拥有某物品
    void clear() { items.clear(); }  //清空背包
    const vector<Item*>& getItems() const { return items; }  //获取所有物品
    void print() const;  //打印背包内容
    int getCount() const { return (int)items.size(); }  //返回物品数量
};

#endif
