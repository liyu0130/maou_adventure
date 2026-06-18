// GameWorld_Save.cpp
//   存档序列化 + 自动/手动存档 + 读档
// 拆分自 GameWorld.cpp（原 143-222 行）

#include "GameWorld.h"
#include <iostream>
using namespace std;

//构建存档JSON（包含玩家、NPC好感度、世界状态等全部数据）
json GameWorld::buildSaveJson() const {
    json j;
    j["player"] = player.toJson();
    j["currentScene"] = currentScene->getId();
    j["worldState"] = worldState;

    //NPC好感度
    json npcAff = json::object();
    for (const auto& npc : npcs)
        npcAff[npc.getName()] = npc.getAffinity();
    j["npcAffinities"] = npcAff;

    //已触发剧情
    json plots = json::array();
    for (const auto& p : triggeredPlots)
        plots.push_back(p);
    j["triggeredPlots"] = plots;

    //剧情标记
    json flags = json::array();
    for (const auto& f : plotFlags)
        flags.push_back(f);
    j["plotFlags"] = flags;

    return j;
}

void GameWorld::autoSave() {
    json data = buildSaveJson();
    SaveManager::save("auto", data);
}

void GameWorld::manualSave(const string& slot) {
    json data = buildSaveJson();
    SaveManager::save(slot, data);
}

void GameWorld::loadGame(const string& slot) {
    bool ok;
    json data = SaveManager::load(slot, ok);
    if (!ok) return;
    loadGame(slot, data);
}

void GameWorld::loadGame(const string& slot, const json& data) {
    //恢复玩家
    player.fromJson(data["player"], itemDB);

    //恢复场景
    string sceneId = data["currentScene"];
    if (scenes.count(sceneId)) {
        currentScene = scenes[sceneId].get();
        currentScene->enter();
    }

    //恢复世界状态
    worldState = data["worldState"];

    //恢复NPC好感度
    for (auto& npc : npcs) {
        string name = npc.getName();
        if (data["npcAffinities"].contains(name))
            npc.setAffinity(data["npcAffinities"][name]);
    }

    //恢复已触发剧情
    triggeredPlots.clear();
    for (const auto& p : data["triggeredPlots"])
        triggeredPlots.insert(p);

    //恢复剧情标记
    plotFlags.clear();
    if (data.contains("plotFlags")) {
        for (const auto& f : data["plotFlags"])
            plotFlags.insert(f);
    }

    cout << "读档完成。\n";
}
