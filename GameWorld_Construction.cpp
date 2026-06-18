// GameWorld_Construction.cpp
//   GameWorld 构造 + chooseInitialPath（职业选择）
// 拆分自 GameWorld.cpp (原 1-99 行)

#include "GameWorld.h"
#include "PathClasses.h"
#include <iostream>
#include <cstdlib>
using namespace std;

GameWorld::GameWorld() : player("阿撒托尔"), party(&player) {   //可自己改名
    scenes["ruins"] = make_unique<RuinsScene>();  //make_unique：创建一个新的场景对象，并将其封装在一个 unique_ptr 中，自动管理内存
    scenes["forest"] = make_unique<ForestScene>();
    scenes["mine"] = make_unique<MineScene>();
    scenes["town"] = make_unique<TownScene>();
    scenes["castle"] = make_unique<CastleScene>();

    currentScene = scenes["ruins"].get(); //初始场景

    //从配置文件加载NPC
    npcs = NPC::loadFromConfig("npcs.cfg");

    //从配置文件加载敌人
    enemies = Enemy::loadFromConfig("enemies.cfg");

    //加载物品
    itemDB = loadItemsFromConfig("items.cfg");

    //给玩家初始物品（从 itemDB 取指针加入背包）
    auto giveItem = [&](const string& id) {
        for (auto& item : itemDB)
            if (item->getId() == id) player.addItem(item.get());
    };
    giveItem("锈蚀铁剑");
    giveItem("破旧布甲");
    giveItem("治疗药水");
    giveItem("魔力药水");

    //初始装备武器和防具
    for (auto& item : itemDB) {
        if (item->getId() == "锈蚀铁剑")
            player.equipItem(dynamic_cast<Equipment*>(item.get()));
        if (item->getId() == "破旧布甲")
            player.equipItem(dynamic_cast<Equipment*>(item.get()));
    }


}

void GameWorld::chooseInitialPath() {  //选择职业
    cout << "\n====== 选择你的魔王之道 ======\n";
    cout << "基础属性：HP 120 / MP 60 / 力量 18 / 敏捷 12 / 魔力 16\n\n";

    cout << "【1】毁灭之道\n";
    cout << "  背景：上古魔王崩界的传承者，以纯粹力量碾压一切。\n";
    cout << "  被动：HP+30  力量+8\n";
    cout << "  特殊技：崩界——力量×3 单体伤害，自伤 8\n";
    cout << "\n";

    cout << "【2】影之道\n";
    cout << "  背景：鬼魅般的暗杀者，在阴影中穿行，一击即退。\n";
    cout << "  被动：MP+10  敏捷+10\n";
    cout << "  特殊技：虚空步——敏捷×2+15 暴击伤害\n";
    cout << "\n";

    cout << "【3】契约之道\n";
    cout << "  背景：与深渊恶魔签订契约，以魔力驾驭群魔。\n";
    cout << "  被动：MP+25  魔力+10\n";
    cout << "  特殊技：万魔殿——魔力×2+20 魔法伤害\n";
    cout << "\n";

    cout << "【4】混沌之道\n";
    cout << "  背景：拥抱混乱的赌徒，每一次攻击都是命运的掷骰。\n";
    cout << "  被动：全属性+4  HP+10  MP+10\n";
    cout << "  特殊技：灾变骰子——10~80 随机伤害\n";
    cout << "\n";

    cout << "【5】堕落圣骑士之道\n";
    cout << "  背景：背弃光明的圣骑士，圣暗双属性融于一身。\n";
    cout << "  被动：HP+20  MP+15  力量+5  魔力+6\n";
    cout << "  特殊技：神圣反叛——力量+魔力+20 双属性伤害\n";

    cout << "请输入你的选择 (1-5)：";

    int choice;
    cin >> choice;
    cin.ignore();  // 清除输入缓冲区的换行符，防止影响后续 getline
    /*
    cin.ignore() 是一个常见的好习惯：
    cin >> choice 后会在缓冲区留下一个 \n，
    如果不清理，后续 getline 会直接读到空行。
    加上它就能保证交互流畅。
    */

    if (choice == 1) player.choosePath(make_unique<DestructionPath>());  //make_unique：创建一个新的职业对象，并将其封装在一个 unique_ptr 中，自动管理内存
    else if (choice == 2) player.choosePath(make_unique<ShadowPath>());
    else if (choice == 3) player.choosePath(make_unique<ContractPath>());
    else if (choice == 4) player.choosePath(make_unique<ChaosPath>());
    else if (choice == 5) player.choosePath(make_unique<FallenKnightPath>());
    else {
        cout << "无效选择，默认进入毁灭之道。\n";
        player.choosePath(make_unique<DestructionPath>());
    }
}
