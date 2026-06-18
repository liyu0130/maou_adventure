#include "Inventory.h"

void Inventory::add(Item* item) {
    if (item) m_items.push_back(item);
}

bool Inventory::remove(const QString& name) {
    for (int i = 0; i < m_items.size(); i++) {
        if (m_items[i]->getName() == name) {
            m_items.erase(m_items.begin() + i);
            return true;
        }
    }
    return false;
}

Item* Inventory::find(const QString& name) const {
    for (auto* item : m_items)
        if (item->getName() == name) return item;
    return nullptr;
}

bool Inventory::hasItem(const QString& name) const {
    return find(name) != nullptr;
}

QString Inventory::print() const {
    if (m_items.isEmpty()) {
        return QStringLiteral("  空空如也。\n");
    }
    QString result;
    for (int i = 0; i < m_items.size(); i++) {
        auto* item = m_items[i];
        QString tag = (item->getType() == "consumable") ? QStringLiteral("[消耗品]") : QStringLiteral("[装备]");
        result += QString("  %1. %2 %3\n").arg(i + 1).arg(tag).arg(item->getName());
        result += QString("     %1\n").arg(item->getDescription());
    }
    return result;
}
