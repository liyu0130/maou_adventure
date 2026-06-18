#ifndef NPC_H
#define NPC_H

#include <string>
#include <vector>
#include "Character.h"
using namespace std;

class NPC : public Character {
private:
    string faction;
    int affinity;
    string location;
    vector<string> dialogueTexts;  //3个对话文本（随便聊聊/问问近况/吐槽一下）
    vector<string> shopItems;      //商店物品ID列表（空=非商人）

public:
    NPC(string n, string f, int aff, string loc,
        int hp, int mp, int str, int agi, int mag,
        const vector<string>& dialogs,
        const vector<string>& shop);

    void onTurn();

    string getLocation() const;
    int getAffinity() const { return affinity; }
    void setAffinity(int a) { affinity = a; }
    string getDialogue(int index) const;  //获取第index个对话文本
    bool hasShop() const { return !shopItems.empty(); }
    const vector<string>& getShopItems() const { return shopItems; }

    string talk() const;
    string react(const string& worldState) const;

    static vector<NPC> loadFromConfig(const string& path);
};

#endif
