#ifndef GAMEWORLD_H
#define GAMEWORLD_H

#include <set>
#include <map>
#include <memory>
#include <vector>
#include <string>
#include "json.hpp"
using json = nlohmann::json;
#include "Scene.h"
#include "Player.h"
#include "NPC.h"
#include "Enemy.h"
#include "Item.h"
#include "BattleManager.h"
#include "SaveManager.h"
using namespace std;

class GameWorld {
private:
    map<string, unique_ptr<Scene>> scenes;
    Scene* currentScene = nullptr;
    Player player;
    Party party;
    vector<NPC> npcs;
    vector<NPC*> npcPartyMembers;  //已入队的NPC
    vector<Enemy> enemies;
    vector<unique_ptr<Item>> itemDB;
    string worldState = "neutral";
    set<string> triggeredPlots;
    set<string> plotFlags;    //剧情标记（收集的情报、关键事件等）
    bool townUnlocked = false;//小镇分支是否解锁

public:
    GameWorld();

    void chooseInitialPath();
    void changeScene(const string& id);
    void autoSave();
    void manualSave(const string& slot);
    void loadGame(const string& slot);
    void loadGame(const string& slot, const json& data);
    void describeScene() const;
    void listEnemiesInScene() const;
    void talkToNPC(const string& name);
    void startBattle(const string& enemyName);
    void handleCommand(const string& cmd);
    // handleCommand 已拆分为两个子函数（避免单文件超 200 行）：
    void handleQuestCommand(const string& cmd);   // 剧情/调查类
    void handleActionCommand(const string& cmd);  // 操作类
    void triggerPlot(const string& sceneId);
    json buildSaveJson() const;
    void run();
};

#endif
