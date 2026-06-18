#include "Item.h"
#include "Player.h"
#include <iostream>
#include <fstream>
#include <sstream>

void Consumable::use(Player& user) {
    if (healHp > 0) {
        user.heal(healHp);
        cout << "使用了 " << name << "，恢复了 " << healHp << " 点HP。\n";
    }
    if (healMp > 0) {
        user.restoreMp(healMp);
        cout << "使用了 " << name << "，恢复了 " << healMp << " 点MP。\n";
    }
}

vector<unique_ptr<Item>> loadItemsFromConfig(const string& path) {
    vector<unique_ptr<Item>> result;
    ifstream fin(path);
    if (!fin) {
        cout << "警告：未找到物品配置文件 " << path << "。\n";
        return result;
    }

    string line;
    while (getline(fin, line)) {
        if (line.empty() || line[0] == '#') continue;

        vector<string> parts;
        stringstream ss(line);
        string part;
        while (getline(ss, part, '|')) parts.push_back(part);
        if (parts.size() < 4) continue;

        string id = parts[0];
        string type = parts[1];
        string name = parts[2];
        string desc = parts[3];

        if (type == "consumable" && parts.size() >= 7) {
            int hp = stoi(parts[4]);
            int mp = stoi(parts[5]);
            int p = stoi(parts[6]);
            result.push_back(make_unique<Consumable>(id, name, desc, hp, mp, p));

        } else if (type == "equipment" && parts.size() >= 11) {
            string slot = parts[4];
            StatBonus b;
            b.hp = stoi(parts[5]);
            b.mp = stoi(parts[6]);
            b.strength = stoi(parts[7]);
            b.agility = stoi(parts[8]);
            b.magic = stoi(parts[9]);
            int p = stoi(parts[10]);
            result.push_back(make_unique<Equipment>(id, name, desc, slot, b, p));
        }
    }
    // cout << "已加载 " << result.size() << " 个物品。\n";
    return result;
}
