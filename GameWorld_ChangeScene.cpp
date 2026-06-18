// GameWorld_ChangeScene.cpp
//   场景切换 + 场景描述 + 敌人列表 + 剧情触发
// 拆分自 GameWorld.cpp（原 101-286 行）

#include "GameWorld.h"
#include <iostream>
using namespace std;

void GameWorld::changeScene(const string& id) {
    auto it = scenes.find(id); //auto让编译器自动推导变量的类型，你不需要手动写出全名。find 是 std::map（字典）自带的成员函数
    if (it == scenes.end()) {
        cout << "不存在该场景。\n";
        return;
    }

    currentScene->exit(); //调用当前场景的 exit 方法，输出离开场景的提示
    currentScene = it->second.get(); //更新当前场景指针
    currentScene->enter();  //调用新场景的 enter 方法，输出进入场景的提示
    autoSave();
    triggerPlot(id);  //进入场景时触发剧情

    //莉莉丝线：城堡揭示
    if (id == "castle" && worldState == "lilith_true" && !plotFlags.count("lilith_reveal_done")) {
        plotFlags.insert("lilith_reveal_done");
        cout << "\n夜深了，莉莉丝收起扫帚，走到你面前。\n";
        cout << "她的眼神不再温柔。\n";
        cout << "'游戏结束了，阿撒托尔。'\n";
        cout << "'你通过了我的测试。几千年了，你是第一个让我愿意交出钥匙的人。'\n";
        cout << "'我是初代魔王，深渊之主。神魔战争的规则是我定的。'\n";
        cout << "'勇者与魔王的轮回，是我的消遣。'\n";
        cout << "她伸出手：'从今天起，你就是新的深渊之主。'\n";
        cout << "'或者……你拒绝，然后我换个候选人。'\n\n";
        cout << "1. 接受深渊之力      2. 拒绝\n> ";
        int revealChoice;
        cin >> revealChoice; cin.ignore();
        if (revealChoice == 1) {
            cout << "\n莉莉丝微笑，力量涌入你体内。\n";
            player.addBonus({50, 50, 50, 50, 50});
            plotFlags.insert("lilith_accepted");
            cout << "莉莉丝消失，留下一句：'玩得开心。'\n\n";
        } else {
            cout << "\n莉莉丝叹气：'我想也是。你呀，一直是这么温柔的人。'\n";
            cout << "她轻轻一点，城堡的圣光结界崩塌一半。\n";
            cout << "勇者摆脱控制，获得了自由。\n";
            cout << "莉莉丝转身离开，扫帚留在原地。\n\n";
            plotFlags.insert("lilith_refused");
        }
    }
}

void GameWorld::triggerPlot(const string& sceneId) {
    if (triggeredPlots.count(sceneId)) return;
    triggeredPlots.insert(sceneId);

    if (sceneId == "ruins") {
        cout << "\n【剧情】废墟中一块石板发出微光，上面刻着古老的魔王箴言……\n";
        cout << "         但你完全看不懂上面写了什么。\n\n";
    } else if (sceneId == "forest") {
        cout << "\n【剧情】森林深处传来一声叹息，像是被封印了千年的低语。\n";
        cout << "         沉默精灵抬头看了一眼，又低下了头。\n\n";
    } else if (sceneId == "mine") {
        cout << "\n【剧情】矿洞深处，万魔之钥的封印微微颤动。\n";
        cout << "         你感到一股熟悉的力量在呼唤你。\n\n";
    } else if (sceneId == "town" && worldState == "neutral") {
        cout << "\n【剧情】你进入小镇，人们投来的目光。\n";
        cout << "         有人在窃窃私语：魔王……回来了。\n\n";
    }
}

void GameWorld::describeScene() const {
    cout << "\n[" << currentScene->getName() << "]\n";
    cout << currentScene->describe() << "\n";
    cout << "场景提示：" << currentScene->getHints() << "\n";

    //显示当前场景的NPC
    cout << "在此处的角色：";
    bool flag = false;
    for (const auto& npc : npcs) {
        if (npc.getLocation() == currentScene->getId()) {
            cout << npc.getName() << " ";
            flag = true;
        }
    }
    if (!flag) cout << "无";
    cout << "\n";

    //显示当前场景的敌人
    listEnemiesInScene();

    //剧情状态提示
    if (currentScene->getId() == "town" && worldState != "neutral")
        cout << "你已经在这个小镇做出了选择。\n";
    if (currentScene->getId() == "castle" && worldState != "neutral")
        cout << "可用命令：决战——前往辉石厅面对最终命运。\n";
    if (plotFlags.count("has_crown"))
        cout << "你的背包中有一枚破碎王冠。\n";
    if (plotFlags.count("has_relic"))
        cout << "你携带着精灵圣物。\n";
}

void GameWorld::listEnemiesInScene() const {
    int count = 0;
    for (const auto& e : enemies) {
        if (e.getLocation() == currentScene->getId() && e.isAlive()) {
            if (count == 0) cout << "可战斗的敌人：\n";
            count++;
            string tag = (e.getEnemyType() == "Boss") ? "[Boss]" :
                         (e.getEnemyType() == "精英") ? "[精英]" : "[小怪]";
            cout << "  " << count << ". " << tag << " " << e.getName()
                 << "  HP:" << e.getHp() << "\n";
        }
    }
}
