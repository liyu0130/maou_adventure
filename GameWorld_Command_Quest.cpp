// GameWorld_Command_Quest.cpp
//   handleCommand 子集 1：剧情/调查类（状态、查看、调查、钥匙、决战、谈判）
// 拆分自 GameWorld.cpp（原 421-633 行）

#include "GameWorld.h"
#include <iostream>
using namespace std;

// handleCommand 的"剧情/调查"分支
void GameWorld::handleQuestCommand(const string& cmd) {
    if (cmd == "状态") {
        player.showStatus();
        //显示队友状态
        if (!npcPartyMembers.empty()) {
            cout << "\n====== 队友状态 ======\n";
            for (auto* m : npcPartyMembers) {
                cout << m->getName() << "  HP:" << m->getHp() << "/" << m->getMaxHp()
                     << "  MP:" << m->getMp() << "/" << m->getMaxMp() << "\n";
            }
            cout << "======================\n";
        }
    } else if (cmd == "查看") {
        describeScene();
    } else if (cmd == "调查") {
        //矿洞特殊事件：莉莉丝碎钥匙
        if (currentScene->getId() == "mine" && plotFlags.count("has_crown") && plotFlags.count("has_relic")) {
            bool lilyInParty = false;
            for (auto* m : npcPartyMembers)
                if (m->getName() == "莉莉丝") lilyInParty = true;
            if (lilyInParty && !plotFlags.count("lilith_key_broken")) {
                cout << "\n万魔之钥突然发光，你正要伸手去拿——\n";
                cout << "莉莉丝先一步走上前，轻轻碰了一下钥匙。\n";
                cout << "钥匙碎了。\n";
                cout << "莉莉丝看着碎片，语气平淡：'啊，坏了。没什么，这种东西我有好几个。'\n";
                cout << "她转头看你，眼中有一瞬间的陌生。\n\n";
                plotFlags.insert("lilith_key_broken");
            } else {
                ActionResult r = currentScene->interact("调查");
                cout << r.message << "\n";
            }
        } else {
            ActionResult result = currentScene->interact("调查");
            cout << result.message << "\n";
            if (result.message.find("破碎王冠") != string::npos) plotFlags.insert("has_crown");
            if (result.message.find("精灵圣物") != string::npos) plotFlags.insert("has_relic");
        }
    } else if (cmd == "摧毁钥匙" && currentScene->getId() == "mine") {
        ActionResult r = currentScene->interact("摧毁万魔之钥");
        cout << r.message << "\n";
        plotFlags.insert("key_destroyed");
    } else if (cmd == "取走钥匙" && currentScene->getId() == "mine") {
        ActionResult r = currentScene->interact("取走万魔之钥");
        cout << r.message << "\n";
        plotFlags.insert("key_taken");
        player.addBonus({15, 10, 0, 0, 10}); //黑暗力量加成
    } else if (cmd == "决战" && currentScene->getId() == "castle") {
        //莉莉丝线结局（优先判定）
        if (worldState == "lilith_true" && plotFlags.count("lilith_accepted")) {
            cout << "\n你踏入辉石厅，深渊之力在你体内涌动。\n";
            cout << "轻轻抬手，勇者的剑停在了半空中。\n";
            cout << "\n==============================\n";
            cout << "结局 D1：继承者\n";
            cout << "你成为新一代深渊之主，世界在你脚下。\n";
            cout << "莉莉丝的身影偶尔出现在遥远的夜色中，\n";
            cout << "像是在看一场有趣的戏。\n";
            cout << "==============================\n\n";
            exit(0);
        } else if (worldState == "lilith_true" && plotFlags.count("lilith_refused")) {
            cout << "\n你踏入辉石厅，身后是崩塌的圣光结界。\n";
            cout << "勇者站在你身旁——他终于摆脱了控制。\n";
            cout << "你们并肩作战，击败了圣王。\n";
            cout << "\n==============================\n";
            cout << "结局 D2：温柔拒绝\n";
            cout << "你击败了圣王，勇者成为你的盟友。\n";
            cout << "人类和魔族开始了真正的和平。\n";
            cout << "莉莉丝的扫帚留在废墟里，再也没人来打扫了。\n";
            cout << "==============================\n\n";
            exit(0);
        } else if (worldState == "revenge") {
            cout << "\n你踏入辉石厅，勇者阿尔特留斯拔剑相向。\n";
            cout << "圣光与黑暗交织——最终，你的剑穿透了他的胸膛。\n";
            cout << "你收剑，看向圣王枯槁的面容。\n";
            cout << "\n==============================\n";
            cout << "结局：秩序之王\n";
            cout << "你击败了勇者，但放过了圣王。\n";
            cout << "人魔共存的新纪元由此开端。\n";
            cout << "你在新王座上对莉莉丝说：'以后不许再扫灰了。'\n";
            cout << "==============================\n\n";
            exit(0);
        } else if (worldState == "darkness") {
            cout << "\n你踏入辉石厅，万魔之钥的力量撕裂了整个城堡。\n";
            cout << "勇者与圣王在你面前不堪一击。\n";
            cout << "\n==============================\n";
            cout << "结局：灭世魔神\n";
            cout << "勇者倒下，城堡化为灰烬。\n";
            cout << "世界在你的阴影下战栗。\n";
            cout << "你站在废墟上，忽然觉得有点无聊。\n";
            cout << "==============================\n\n";
            exit(0);
        } else if (worldState == "redemption") {
            cout << "\n你踏入辉石厅，勇者站在你身旁。\n";
            cout << "圣王的面具在你们面前碎裂。\n";
            cout << "真相大白于天下——所有人都明白了谁才是真正的敌人。\n";
            cout << "\n==============================\n";
            cout << "结局：光明堕落\n";
            cout << "你和勇者同时将剑指向圣王。\n";
            cout << "世界不再有神魔之分。\n";
            cout << "你对勇者说：'走吧，去喝一杯。'\n";
            cout << "==============================\n\n";
            exit(0);
        } else {
            cout << "你还没准备好。也许你需要先在世界上做出选择。\n";
        }
    } else if (cmd == "谈判" && currentScene->getId() == "castle") {
        if (plotFlags.count("all_clues_collected")) {
            cout << "\n你走进辉石厅，勇者的声音直接传入你的脑海：\n";
            cout << "'你似乎变了，阿撒托尔。或许我们可以谈谈。'\n";
            cout << "他告诉你：圣王用药物控制了他，\n";
            cout << "圣王为了复活魔族妻子而要屠杀魔族获得晶核。\n";
            cout << "真正的敌人不是勇者，是圣王。\n\n";
            cout << "勇者收起剑，站到了你这边。\n";
            worldState = "redemption";
            autoSave();
        } else {
            cout << "你还没集齐所有线索。继续探索吧。\n";
        }
    } else {
        //不在剧情分支的命令，调用操作分支
        handleActionCommand(cmd);
    }
}
