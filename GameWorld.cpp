// GameWorld.cpp - 拆分完成
//   GameWorld::handleCommand 拆分为 2 个子方法：
//     handleQuestCommand  (GameWorld_Command_Quest.cpp)
//     handleActionCommand (GameWorld_Command_Action.cpp)
//   本文件只保留 handleCommand 入口（让方法集中可见）。
//   其余 GameWorld 方法均已拆分到：
//     GameWorld_Construction.cpp     - 构造 + chooseInitialPath
//     GameWorld_ChangeScene.cpp      - changeScene + describeScene + listEnemiesInScene + triggerPlot
//     GameWorld_Save.cpp             - buildSaveJson + autoSave + manualSave + loadGame
//     GameWorld_NPC.cpp              - talkToNPC
//     GameWorld_Battle.cpp           - startBattle
//     GameWorld_Run.cpp              - run (主循环)

#include "GameWorld.h"
#include <iostream>
using namespace std;

void GameWorld::handleCommand(const string& cmd) {
    // 拆分后：先走剧情/调查分支，不匹配再走操作分支
    handleQuestCommand(cmd);
}
