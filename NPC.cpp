#include "NPC.h"
#include <iostream>
#include <fstream>
#include <sstream>

NPC::NPC(string n, string f, int aff, string loc,
         int hp, int mp, int str, int agi, int mag,
         const vector<string>& dialogs,
         const vector<string>& shop)
    : Character(n, hp, mp, str, agi, mag),
      faction(f), affinity(aff), location(loc),
      dialogueTexts(dialogs), shopItems(shop) {}

void NPC::onTurn() {}

string NPC::getLocation() const { return location; }

string NPC::getDialogue(int index) const {
    if (index < 0 || index >= (int)dialogueTexts.size())
        return "……";
    return dialogueTexts[index];
}

string NPC::talk() const {
    if (affinity >= 50) return name + "：魔王大人，我愿再次追随您。";
    if (affinity >= 0)  return name + "：我会观察你的选择。";
    return name + "：别靠近我，怪物。";
}

string NPC::react(const string& worldState) const {
    if (worldState == "revenge")    return name + " 对你的复仇感到敬畏。";
    if (worldState == "darkness")   return name + " 因你的黑暗力量而恐惧。";
    if (worldState == "redemption") return name + " 似乎看见了另一种可能。";
    return name + " 正谨慎地观察局势。";
}

vector<NPC> NPC::loadFromConfig(const string& path) {
    vector<NPC> result;
    ifstream fin(path);
    if (!fin) {
        cout << "警告：未找到NPC配置文件 " << path << "。\n";
        return result;
    }

    string line;
    while (getline(fin, line)) {
        //去掉Windows换行符\r
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue;

        vector<string> parts;
        stringstream ss(line);
        string part;
        while (getline(ss, part, '|')) parts.push_back(part);

        //需要至少12个字段（可以没有商店物品）
        if (parts.size() < 12) continue;

        string name = parts[0];
        string faction = parts[1];
        int aff = stoi(parts[2]);
        string loc = parts[3];
        int hp = stoi(parts[4]);
        int mp = stoi(parts[5]);
        int str = stoi(parts[6]);
        int agi = stoi(parts[7]);
        int mag = stoi(parts[8]);
        vector<string> dialogs = { parts[9], parts[10], parts[11] };

        //商店物品（有第13个字段且非空才解析）
        vector<string> shopItems;
        if (parts.size() >= 13 && !parts[12].empty()) {
            stringstream ss2(parts[12]);
            string item;
            while (getline(ss2, item, ',')) {
                if (!item.empty()) shopItems.push_back(item);
            }
        }

        result.emplace_back(name, faction, aff, loc,
                           hp, mp, str, agi, mag,
                           dialogs, shopItems);
    }

    return result;
}
