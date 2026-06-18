#ifndef INVENTORY_H
#define INVENTORY_H

#include <QVector>
#include <QString>
#include "Item.h"

class Inventory {
private:
    QVector<Item*> m_items;  // 背包中的物品指针列表（非拥有）

public:
    void add(Item* item);
    bool remove(const QString& name);
    Item* find(const QString& name) const;
    bool hasItem(const QString& name) const;
    void clear() { m_items.clear(); }
    const QVector<Item*>& getItems() const { return m_items; }
    int getCount() const { return m_items.size(); }
    QString print() const;  // 返回背包内容的字符串
};

#endif // INVENTORY_H
