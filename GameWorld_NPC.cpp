// GameWorld_NPC.cpp
//   talkToNPC：与 NPC 的完整交互系统
// 拆分自 GameWorld.cpp（原 196-376 行）

#include "GameWorld.h"
#include <iostream>
using namespace std;

void GameWorld::talkToNPC(const string& name) {
    for (auto& npc : npcs) {
        if (npc.getName() == name && npc.getLocation() == currentScene->getId()) {
            cout << npc.talk() << "\n";

            //检查该NPC是否已入队
            bool thisNpcJoined = false;
            for (auto* m : npcPartyMembers)
                if (m->getName() == name) thisNpcJoined = true;

            int choice = 0;
            while (choice != 9) {
                cout << "\n1. 随便聊聊  2. 问问近况  3. 吐槽一下";
                if (npc.hasShop()) cout << "  4. 交易";
                cout << "  5. 打探情报";
                if (npc.getAffinity() >= 60 && !thisNpcJoined) cout << "  6. 邀请入队";
                cout << "\n9. 结束对话\n> ";
                cin >> choice;
                cin.ignore();

                if (choice >= 1 && choice <= 3) {
                    cout << name << "：" << npc.getDialogue(choice - 1) << "\n";

                    npc.setAffinity(npc.getAffinity() + 20);
                    cout << "（好感度 +20，当前：" << npc.getAffinity() << "）\n";

                    //收集情报（选择2才有线索）
                    if (name == "边境佣兵" && choice == 2) plotFlags.insert("clue_mercenary");
                    if (name == "赛琳" && choice == 2) plotFlags.insert("clue_serin");

                    //泽诺斯画像事件
                    if (name == "泽诺斯" && choice == 2) {
                        plotFlags.insert("clue_zenos_portrait");
                        if (npc.getAffinity() >= 100 && !plotFlags.count("lilith_portrait_seen")) {
                            cout << "\n泽诺斯展开一幅发黄的古画，手指微微颤抖。\n";
                            cout << "'这是我花了一辈子找到的东西——初代魔王的真容。'\n";
                            cout << "画上的人和你身边的女仆长得一模一样。\n\n";
                            cout << "【莉莉丝线】世界在你眼前变得陌生……\n";
                            plotFlags.insert("lilith_portrait_seen");
                            worldState = "lilith_true";
                        }
                    }

                    //情报集齐提示（三条线索）
                    if (plotFlags.count("clue_mercenary") && plotFlags.count("clue_serin") && plotFlags.count("clue_zenos_portrait")) {
                        if (!plotFlags.count("all_clues_collected")) {
                            plotFlags.insert("all_clues_collected");
                            cout << "\n【线索提示】所有线索指向同一个方向——真正的敌人不是勇者。\n";
                            cout << "去城堡找泽诺斯，他应该知道全部真相。\n";
                        }
                    }

                } else if (choice == 4 && npc.hasShop()) {
                    //商店（不变）
                    bool inShop = true;
                    while (inShop) {
                        cout << "\n====== " << name << " 的商店 ======\n";
                        for (const auto& id : npc.getShopItems()) {
                            for (const auto& item : itemDB) {
                                if (item->getId() == id) {
                                    cout << "  " << item->getName() << "  " << item->getPrice() << " 金币\n";
                                    cout << "    " << item->getDescription() << "\n";
                                }
                            }
                        }
                        cout << "你持有 " << player.getGold() << " 金币\n";
                        cout << "1. 购买  2. 出售  9. 离开商店\n> ";
                        int shopChoice; cin >> shopChoice; cin.ignore();
                        if (shopChoice == 1) {
                            cout << "输入要购买的物品名：\n> "; string itemName; getline(cin, itemName);
                            bool found = false;
                            for (const auto& id : npc.getShopItems()) {
                                for (const auto& item : itemDB) {
                                    if (item->getId() == id && item->getName() == itemName) {
                                        if (player.getGold() < item->getPrice()) cout << "金币不够！\n";
                                        else { player.addGold(-item->getPrice()); player.addItem(item.get()); cout << "购买了 " << itemName << "。\n"; }
                                        found = true; break;
                                    }
                                }
                                if (found) break;
                            }
                            if (!found) cout << "该商店没有这个物品。\n";
                        } else if (shopChoice == 2) {
                            cout << "输入要出售的物品名：\n> "; string itemName; getline(cin, itemName);
                            Item* sellItem = player.getInventory().find(itemName);
                            if (!sellItem) cout << "背包中没有这个物品。\n";
                            else { int sp = sellItem->getPrice() / 2; if (sp < 1) sp = 1; player.getInventory().remove(itemName); player.addGold(sp); cout << "出售了 " << itemName << "，获得 " << sp << " 金币。\n"; }
                        } else if (shopChoice == 9) inShop = false; else cout << "无效选项。\n";
                    }

                } else if (choice == 5) {
                    //===== 打探情报（NPC特殊信息）=====
                    npc.setAffinity(npc.getAffinity() + 10);
                    if (name == "莉莉丝") {
                        if (plotFlags.count("lilith_key_broken"))
                            cout << "莉莉丝：'钥匙的事，你不好奇我为什么能弄碎它吗？……算了，不急。'\n";
                        else if (npc.getAffinity() > 80)
                            cout << "莉莉丝：'你和其他魔王不太一样。更……有趣。'\n";
                        else if (plotFlags.count("has_crown"))
                            cout << "莉莉丝瞥了一眼王冠：'这东西我以前见过。在……算了，不重要。'\n";
                        else cout << "莉莉丝：'废墟东边那堆石头下面，好像压着什么东西。'\n";
                    } else if (name == "边境佣兵") {
                        if (plotFlags.count("clue_mercenary"))
                            cout << "边境佣兵压低声音：'那药我托人查了，是北境禁药。圣王那边的人定期取货。'\n";
                        else if (worldState != "neutral")
                            cout << "边境佣兵：'小镇变了。但……也许变好也说不定。'\n";
                        else cout << "边境佣兵：'最近北边来了一队商队，运的东西很古怪。'\n";
                    } else if (name == "赛琳") {
                        if (plotFlags.count("clue_serin"))
                            cout << "赛琳：'那个受伤的孩子……是魔族将军的儿子。他父亲战死在万魔殿。'\n";
                        else if (worldState == "redemption")
                            cout << "赛琳微笑：'你选的路不容易。但我会支持你，魔王大人。'\n";
                        else cout << "赛琳：'最近来买药的人变多了。不太平啊。'\n";
                    } else if (name == "沉默精灵") {
                        if (plotFlags.count("has_relic"))
                            cout << "沉默精灵：'那圣物是精灵族最后的遗产了。你拿着……也算有个交代。'\n";
                        else if (npc.getAffinity() > 50)
                            cout << "沉默精灵：'精灵圣物……你拿走了也好。放在这里反而招人惦记。'\n";
                        else cout << "沉默精灵：'……'\n";
                    } else if (name == "沃尔夫") {
                        if (plotFlags.count("lilith_key_broken"))
                            cout << "沃尔夫：'那个叫莉莉丝的女仆……我好像在哪里见过她。很久很久以前。'\n";
                        else if (plotFlags.count("key_destroyed"))
                            cout << "沃尔夫：'钥匙碎了？那东西本来就不是什么好东西。碎了干净。'\n";
                        else cout << "沃尔夫：'巡逻的时候看到废墟深处有光。不知道是什么。'\n";
                    } else if (name == "泽诺斯") {
                        if (plotFlags.count("lilith_portrait_seen"))
                            cout << "泽诺斯：'你……还好吧？我书架下层还有一本关于初代魔王的书。要看随时来拿。'\n";
                        else if (npc.getAffinity() > 60)
                            cout << "泽诺斯：'你知道吗，圣王年轻时是个很有理想的学者。后来……变了。'\n";
                        else cout << "泽诺斯：'我最近在整理一批战前文献。有些内容，不太适合公开。'\n";
                    } else {
                        cout << name << "：'……就这些了。'\n";
                    }

                } else if (choice == 6 && !thisNpcJoined) {
                    cout << "\n你邀请 " << name << " 加入你的队伍。\n";
                    cout << "是否愿意？(1. 是  2. 否)\n> ";
                    int yn; cin >> yn; cin.ignore();
                    if (yn == 1) {
                        if (party.getCount() >= 4) {
                            cout << "队伍已满（最多4人）。\n";
                        } else {
                            npcPartyMembers.push_back(&npc);
                            party.addMember(&npc);
                            thisNpcJoined = true;
                            cout << name << " 加入了队伍！\n";
                        }
                    } else {
                        cout << name << "：'嗯，我随时等你改变主意。'\n";
                    }

                } else if (choice == 9) {
                    cout << "你结束了与 " << name << " 的对话。\n";

                    //小镇解锁
                    if (currentScene->getId() == "town" && !townUnlocked) {
                        townUnlocked = true;
                        cout << "\n【小镇】你已熟悉这里的每一个人。\n";
                        cout << "你可以在小镇做出选择了。输入 与魔族合作 或 屠杀小镇 来改变世界的走向。\n";
                    }
                } else {
                    cout << "没有这个选项。\n";
                }
            }
            return;
        }
    }
    for (const auto& npc : npcs) {
        if (npc.getName() == name) {
            cout << name << " 不在这里。";
            if (npc.getLocation() == "ruins") cout << "他在魔界废墟。\n";
            else if (npc.getLocation() == "forest") cout << "他在哀哭森林。\n";
            else if (npc.getLocation() == "mine") cout << "他在腐化矿洞。\n";
            else if (npc.getLocation() == "town") cout << "他在边境小镇。\n";
            else if (npc.getLocation() == "castle") cout << "他在圣王城堡。\n";
            return;
        }
    }
    cout << "没有找到这个 NPC。\n";
}
