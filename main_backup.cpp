#include <windows.h>
#include <iostream>
#include <string>
#include <map>
#include <memory>
#include <vector>
#include <fstream>
#include <random>
#include <set>
#include <sstream>

using namespace std;

// ============================================================
// structs
// ============================================================

struct ActionResult {     //行动结果
    bool success = true;
    string message;
};

struct StatBonus { //属性加成
    int hp = 0;
    int mp = 0;
    int strength = 0;
    int agility = 0;
    int magic = 0;
};

// ============================================================
// Character
// ============================================================

class Character {  //角色
protected:
    string name;
    int hp, maxHp;
    int mp, maxMp;
    int strength;
    int agility;
    int magic;
    int level;

public:
    Character(string n, int h, int m, int s, int a, int mg)   //构造函数
        : name(n), hp(h), maxHp(h), mp(m), maxMp(m),
          strength(s), agility(a), magic(mg), level(1) {}

    virtual ~Character() = default; //虚析构

    virtual int attack(Character& target) {
        int damage = strength + level * 2;
        target.takeDamage(damage);
        return damage;
    }

    virtual void defend() {
        cout << name << " 进入防御姿态。\n";
    }

    virtual void onTurn() = 0;

    void takeDamage(int damage) {
        hp -= damage;
        if (hp < 0) hp = 0;
    }

    void healFull() {
        hp = maxHp;
        mp = maxMp;
    }

    bool isAlive() const { return hp > 0; }

    string getName() const { return name; }
    int getHp() const { return hp; }
    int getMaxHp() const { return maxHp; }
    int getMp() const { return mp; }
    int getMaxMp() const { return maxMp; }
    int getStrength() const { return strength; }
    int getAgility() const { return agility; }
    int getMagic() const { return magic; }
    int getLevel() const { return level; }

    void addBonus(const StatBonus& bonus) {
        maxHp += bonus.hp;
        hp += bonus.hp;
        maxMp += bonus.mp;
        mp += bonus.mp;
        strength += bonus.strength;
        agility += bonus.agility;
        magic += bonus.magic;
    }
};

// ============================================================
// IMaouPath (forward declare Player)
// ============================================================

class Player;

class IMaouPath {  //选择职业的纯虚接口
public:
    virtual ~IMaouPath() = default;
    virtual ActionResult execute(Player& user, Character& target) = 0;
    virtual StatBonus passiveBonus() const = 0;
    virtual string getTitle() const = 0;
    virtual string getId() const = 0;
};

// ============================================================
// Player
// ============================================================

class Player : public Character {
private:
    int exp = 0;
    unique_ptr<IMaouPath> path;

public:
    Player(string n) : Character(n, 120, 60, 18, 12, 16) {}

    void choosePath(unique_ptr<IMaouPath> newPath) {
        path = move(newPath);
        addBonus(path->passiveBonus());
        cout << "你踏上了：" << path->getTitle() << "\n";
    }

    ActionResult specialAction(Character& target) {
        if (!path) return {false, "你尚未选择魔王之道。"};
        return path->execute(*this, target);
    }

    string getTitle() const { return path ? path->getTitle() : "失落魔王"; }
    string getPathId() const { return path ? path->getId() : "none"; }

    void onTurn() {}
    void showStatus() const {
        cout << "\n====== 魔王状态 ======\n";
        cout << "姓名：" << name << "\n";
        cout << "称号：" << getTitle() << "\n";
        cout << "等级：" << level << "\n";
        cout << "HP：" << hp << "/" << maxHp << "\n";
        cout << "MP：" << mp << "/" << maxMp << "\n";
        cout << "力量：" << strength << "\n";
        cout << "敏捷：" << agility << "\n";
        cout << "魔力：" << magic << "\n";
        cout << "======================\n";
    }
};

// ============================================================
// 5个职业类 + 工厂函数
// ============================================================

class DestructionPath : public IMaouPath {
public:
    ActionResult execute(Player& user, Character& target) {
        int damage = user.getStrength() * 3;
        target.takeDamage(damage);
        user.takeDamage(8);
        return {true, "崩界发动！造成 " + to_string(damage) + " 点伤害，但你也被反噬。"};
    }
    StatBonus passiveBonus() const { return {30, 0, 8, 0, 0}; }
    string getTitle() const { return "毁灭之道"; }
    string getId() const { return "destruction"; }
};

class ShadowPath : public IMaouPath {
public:
    ActionResult execute(Player& user, Character& target) {
        int damage = user.getAgility() * 2 + 15;
        target.takeDamage(damage);
        return {true, "虚空步发动！你绕至敌后，造成 " + to_string(damage) + " 点暴击伤害。"};
    }
    StatBonus passiveBonus() const { return {0, 10, 0, 10, 0}; }
    string getTitle() const { return "影之道"; }
    string getId() const { return "shadow"; }
};

class ContractPath : public IMaouPath {
public:
    ActionResult execute(Player& user, Character& target) {
        int damage = user.getMagic() * 2 + 20;
        target.takeDamage(damage);
        return {true, "万魔殿开启！恶魔幻影协战，造成 " + to_string(damage) + " 点魔法伤害。"};
    }
    StatBonus passiveBonus() const { return {0, 25, 0, 0, 10}; }
    string getTitle() const { return "契约之道"; }
    string getId() const { return "contract"; }
};

class ChaosPath : public IMaouPath {
public:
    ActionResult execute(Player&, Character& target) {
        static random_device rd;
        static mt19937 gen(rd());
        uniform_int_distribution<int> dist(10, 80);
        int damage = dist(gen);
        target.takeDamage(damage);
        return {true, "灾变骰子落下！混沌造成 " + to_string(damage) + " 点随机伤害。"};
    }
    StatBonus passiveBonus() const { return {10, 10, 4, 4, 4}; }
    string getTitle() const { return "混沌之道"; }
    string getId() const { return "chaos"; }
};

class FallenKnightPath : public IMaouPath {
public:
    ActionResult execute(Player& user, Character& target) {
        int damage = user.getStrength() + user.getMagic() + 20;
        target.takeDamage(damage);
        return {true, "神圣反叛发动！圣暗双属性造成 " + to_string(damage) + " 点伤害。"};
    }
    StatBonus passiveBonus() const { return {20, 15, 5, 0, 6}; }
    string getTitle() const { return "堕落圣骑士之道"; }
    string getId() const { return "fallen"; }
};

unique_ptr<IMaouPath> createPathById(const string& id) {
    if (id == "destruction") return make_unique<DestructionPath>();
    if (id == "shadow") return make_unique<ShadowPath>();
    if (id == "contract") return make_unique<ContractPath>();
    if (id == "chaos") return make_unique<ChaosPath>();
    if (id == "fallen") return make_unique<FallenKnightPath>();
    return nullptr;
}

// ============================================================
// NPC
// ============================================================

class NPC : public Character {
private:
    string faction;
    int affinity;
    string location;

public:
    NPC(string n, string f, int aff, string loc)
        : Character(n, 80, 20, 12, 8, 8), faction(f), affinity(aff), location(loc) {}

    void onTurn() {}
    string getLocation() const { return location; }

    string talk() const {
        if (affinity >= 50) return name + "：魔王大人，我愿再次追随您。";
        if (affinity >= 0) return name + "：我会观察你的选择。";
        return name + "：别靠近我，怪物。";
    }

    string react(const string& worldState) const {
        if (worldState == "revenge") return name + " 对你的复仇感到敬畏。";
        if (worldState == "darkness") return name + " 因你的黑暗力量而恐惧。";
        if (worldState == "redemption") return name + " 似乎看见了另一种可能。";
        return name + " 正谨慎地观察局势。";
    }
};

// ============================================================
// Scene + 5个场景
// ============================================================

class Scene {
protected:
    string id;
    string name;
    string description;

public:
    Scene(string i, string n, string d) : id(i), name(n), description(d) {}
    virtual ~Scene() = default;

    virtual void enter() { cout << "\n你进入了：" << name << "\n"; }
    virtual void exit() { cout << "你离开了：" << name << "\n"; }
    virtual string describe() const { return description; }
    virtual string getHints() const { return "调查"; }
    virtual ActionResult interact(const string& cmd) = 0;

    string getId() const { return id; }
    string getName() const { return name; }
};

class RuinsScene : public Scene {
public:
    RuinsScene() : Scene("ruins", "魔界废墟·焦痕荒原",
        "暗红色天空下，断裂的魔柱刺入焦土。你在废墟中醒来，力量几乎枯竭。") {}
    ActionResult interact(const string& cmd) {
        if (cmd == "调查") return {true, "你发现一枚破碎王冠。旧日魔王的记忆正在复苏。"};
        return {false, "荒原中只有风声回应你。"};
    }
};

class ForestScene : public Scene {
public:
    ForestScene() : Scene("forest", "哀哭森林",
        "迷雾缠绕古木，荧光蘑菇照亮被诅咒的精灵圣所。") {}
    ActionResult interact(const string& cmd) {
        if (cmd == "调查") return {true, "你救下了被诅咒的精灵圣物，隐藏分支的条件之一已满足。"};
        return {false, "树影低语，却没有给出答案。"};
    }
};

class MineScene : public Scene {
public:
    MineScene() : Scene("mine", "腐化矿洞",
        "废弃矿坑中传来虫族摩擦岩壁的声音，深处封印着万魔之钥。") {}
    ActionResult interact(const string& cmd) {
        if (cmd == "调查") return {true, "你触碰了万魔之钥，深渊之门在梦中向你开启。"};
        return {false, "矿洞深处传来不祥的回响。"};
    }
};

class TownScene : public Scene {
public:
    TownScene() : Scene("town", "边境小镇·两界关",
        "人类、魔族、佣兵和走私者混杂于此。你的选择将决定主线方向。") {}
    string getHints() const { return "帮助魔族 / 屠杀小镇"; }
    ActionResult interact(const string& cmd) {
        if (cmd == "帮助魔族") return {true, "你选择帮助魔族移民，复仇与新秩序的路线被点亮。"};
        if (cmd == "屠杀小镇") return {true, "你拥抱黑暗，小镇陷入火海。"};
        return {false, "酒馆里所有人都在等待你的表态。"};
    }
};

class CastleScene : public Scene {
public:
    CastleScene() : Scene("castle", "圣王城堡·辉石厅",
        "白色尖塔高耸入云。勇者与圣王正在等待你的最终答案。") {}
    ActionResult interact(const string& cmd) {
        if (cmd == "调查") return {true, "辉石厅中隐藏着神魔战争的真相：真正的敌人并非勇者。"};
        return {false, "城堡中的圣光压迫着你的魔力。"};
    }
};

// ============================================================
// SaveManager
// ============================================================

class SaveManager {
public:
    static void save(const string& slot, const string& sceneId, const Player& player) {
        ofstream fout("save_" + slot + ".txt");
        if (!fout) { cout << "存档失败。\n"; return; }
        fout << sceneId << "\n";
        fout << player.getPathId() << "\n";
        cout << "已存档到槽位 " << slot << "。\n";
    }

    static bool load(const string& slot, string& sceneId, string& pathId) {
        ifstream fin("save_" + slot + ".txt");
        if (!fin) { cout << "读档失败：没有找到该槽位。\n"; return false; }
        getline(fin, sceneId);
        getline(fin, pathId);
        cout << "已读取槽位 " << slot << "。\n";
        return true;
    }
};

// ============================================================
// Enemy
// ============================================================

class Enemy : public Character {
private:
    string enemyType;
    string location;
    string description;
    bool encountered;

public:
    Enemy(string n, int h, int m, int s, int a, int mg,
          string t, string loc, string desc)
        : Character(n, h, m, s, a, mg),
          enemyType(t), location(loc), description(desc), encountered(false) {}

    void onTurn() {}

    string getEnemyType() const { return enemyType; }
    string getLocation() const { return location; }
    string getDescription() const { return description; }
    bool hasBeenEncountered() const { return encountered; }
    void markEncountered() { encountered = true; }

    static vector<Enemy> loadFromConfig(const string& path) {
        vector<Enemy> result;
        ifstream fin(path);
        if (!fin) {
            cout << "警告：未找到敌人配置文件 " << path << "，使用空列表。\n";
            return result;
        }
        string line;
        while (getline(fin, line)) {
            if (line.empty() || line[0] == '#') continue;
            vector<string> parts;
            stringstream ss(line);
            string part;
            while (getline(ss, part, '|')) parts.push_back(part);
            if (parts.size() < 9) continue;
            result.emplace_back(parts[0], stoi(parts[1]), stoi(parts[2]),
                stoi(parts[3]), stoi(parts[4]), stoi(parts[5]),
                parts[6], parts[7], parts[8]);
        }
        cout << "已加载 " << result.size() << " 个敌人配置。\n";
        return result;
    }
};

// ============================================================
// GameWorld
// ============================================================

class GameWorld {
private:
    map<string, unique_ptr<Scene>> scenes;
    Scene* currentScene = nullptr;
    Player player;
    vector<NPC> npcs;
    vector<Enemy> enemies;
    string worldState = "neutral";
    int time = 0;
    set<string> triggeredPlots;

public:
    GameWorld() : player("阿撒托尔") {
        scenes["ruins"] = make_unique<RuinsScene>();
        scenes["forest"] = make_unique<ForestScene>();
        scenes["mine"] = make_unique<MineScene>();
        scenes["town"] = make_unique<TownScene>();
        scenes["castle"] = make_unique<CastleScene>();
        currentScene = scenes["ruins"].get();

        npcs.emplace_back("莉莉丝", "魔族", 60, "ruins");
        npcs.emplace_back("边境佣兵", "人类", -20, "town");
        npcs.emplace_back("沉默精灵", "精灵", 10, "forest");

        enemies = Enemy::loadFromConfig("enemies.cfg");
    }

    void chooseInitialPath() {
        cout << "\n====== 选择你的魔王之道 ======\n";
        cout << "基础属性：HP 120 / MP 60 / 力量 18 / 敏捷 12 / 魔力 16\n\n";
        cout << "【1】毁灭之道\n  背景：上古魔王崩界的传承者，以纯粹力量碾压一切。\n";
        cout << "  被动：HP+30  力量+8\n  特殊技：崩界——力量3 单体伤害，自伤 8\n\n";
        cout << "【2】影之道\n  背景：鬼魅般的暗杀者，在阴影中穿行，一击即退。\n";
        cout << "  被动：MP+10  敏捷+10\n  特殊技：虚空步——敏捷2+15 暴击伤害\n\n";
        cout << "【3】契约之道\n  背景：与深渊恶魔签订契约，以魔力驾驭群魔。\n";
        cout << "  被动：MP+25  魔力+10\n  特殊技：万魔殿——魔力2+20 魔法伤害\n\n";
        cout << "【4】混沌之道\n  背景：拥抱混乱的赌徒，每一次攻击都是命运的掷骰。\n";
        cout << "  被动：全属性+4  HP+10  MP+10\n  特殊技：灾变骰子——10~80 随机伤害\n\n";
        cout << "【5】堕落圣骑士之道\n  背景：背弃光明的圣骑士，圣暗双属性融于一身。\n";
        cout << "  被动：HP+20  MP+15  力量+5  魔力+6\n  特殊技：神圣反叛——力量+魔力+20 双属性伤害\n\n";
        cout << "请输入你的选择 (1-5)：";

        int choice;
        cin >> choice;
        cin.ignore();

        if (choice == 1) player.choosePath(make_unique<DestructionPath>());
        else if (choice == 2) player.choosePath(make_unique<ShadowPath>());
        else if (choice == 3) player.choosePath(make_unique<ContractPath>());
        else if (choice == 4) player.choosePath(make_unique<ChaosPath>());
        else if (choice == 5) player.choosePath(make_unique<FallenKnightPath>());
        else {
            cout << "无效选择，默认进入毁灭之道。\n";
            player.choosePath(make_unique<DestructionPath>());
        }
    }

    void changeScene(const string& id) {
        auto it = scenes.find(id);
        if (it == scenes.end()) { cout << "不存在该场景。\n"; return; }
        currentScene->exit();
        currentScene = it->second.get();
        currentScene->enter();
        advanceTime();
        autoSave();
        triggerPlot(id);
    }

    void advanceTime() { time++; }
    void autoSave() { SaveManager::save("auto", currentScene->getId(), player); }
    void manualSave(const string& slot) { SaveManager::save(slot, currentScene->getId(), player); }

    void triggerPlot(const string& sceneId) {
        if (triggeredPlots.count(sceneId)) return;
        triggeredPlots.insert(sceneId);
        if (sceneId == "ruins" && time == 1)
            cout << "\n【剧情】废墟中一块石板发出微光，上面刻着古老的魔王箴言……\n         但你完全看不懂上面写了什么。\n\n";
        else if (sceneId == "forest" && time == 1)
            cout << "\n【剧情】森林深处传来一声叹息，像是被封印了千年的低语。\n         沉默精灵抬头看了一眼，又低下了头。\n\n";
        else if (sceneId == "mine" && time == 1)
            cout << "\n【剧情】矿洞深处，万魔之钥的封印微微颤动。\n         你感到一股熟悉的力量在呼唤你。\n\n";
        else if (sceneId == "town" && worldState == "neutral")
            cout << "\n【剧情】你进入小镇，人们投来复杂的目光。\n         有人在窃窃私语：魔王……回来了。\n\n";
    }

    void loadGame(const string& slot) {
        string sceneId, pathId;
        if (!SaveManager::load(slot, sceneId, pathId)) return;
        auto path = createPathById(pathId);
        if (path) {
            player = Player("阿撒托尔");
            player.choosePath(move(path));
        }
        if (scenes.count(sceneId)) {
            currentScene = scenes[sceneId].get();
            currentScene->enter();
        }
    }

    void describeScene() const {
        cout << "\n[" << currentScene->getName() << "]\n";
        cout << currentScene->describe() << "\n";
        cout << "场景提示：" << currentScene->getHints() << "\n";
        cout << "在此处的角色：";
        bool flag = false;
        for (const auto& npc : npcs) {
            if (npc.getLocation() == currentScene->getId()) {
                cout << npc.getName() << " "; flag = true;
            }
        }
        if (!flag) cout << "无";
        cout << "\n";
        listEnemiesInScene();
    }

    void listEnemiesInScene() const {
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

    void talkToNPC(const string& name) {
        for (auto& npc : npcs) {
            if (npc.getName() == name && npc.getLocation() == currentScene->getId()) {
                cout << npc.talk() << "\n";
                int choice = 0;
                while (choice != 9) {
                    cout << "\n1. 随便聊聊\n2. 问问近况\n3. 吐槽一下\n9. 结束对话\n> ";
                    cin >> choice; cin.ignore();
                    if (choice == 1) {
                        if (name == "莉莉丝") cout << "莉莉丝：今天风挺大的，你感觉到了吗？\n";
                        else if (name == "边境佣兵") cout << "边境佣兵：嗯，你吃了没？\n";
                        else if (name == "沉默精灵") cout << "沉默精灵：……今天天气不错。\n";
                        else cout << name << "：呃…没什么好聊的。\n";
                    } else if (choice == 2) {
                        if (name == "莉莉丝") cout << "莉莉丝：最近在整理废墟里的旧书，好多都发霉了。\n";
                        else if (name == "边境佣兵") cout << "边境佣兵：老样子，接单、跑腿、吃饭、睡觉。\n";
                        else if (name == "沉默精灵") cout << "沉默精灵：还在看树叶。\n";
                        else cout << name << "：就那样吧。\n";
                    } else if (choice == 3) {
                        if (name == "莉莉丝") cout << "莉莉丝：这废墟的灰太大了，打扫起来好累。\n";
                        else if (name == "边境佣兵") cout << "边境佣兵：酒馆的麦酒又涨价了，而且越来越淡。\n";
                        else if (name == "沉默精灵") cout << "沉默精灵：……蚊子有点多。\n";
                        else cout << name << "：唉，日子无聊啊。\n";
                    } else if (choice == 9) cout << "你结束了与 " << name << " 的对话。\n";
                    else cout << "没有这个选项。\n";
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

    static string makeBar(int current, int max, int width) {
        int filled = (current * width) / max;
        if (filled < 0) filled = 0;
        string bar = "[";
        for (int i = 0; i < width; i++) bar += (i < filled) ? '#' : '-';
        bar += "]";
        return bar;
    }

    void battleEnemy(int index) {
        vector<int> aliveIds;
        for (int i = 0; i < (int)enemies.size(); i++)
            if (enemies[i].getLocation() == currentScene->getId() && enemies[i].isAlive())
                aliveIds.push_back(i);
        if (index < 1 || index > (int)aliveIds.size()) { cout << "无效选择。\n"; return; }

        Enemy& enemy = enemies[aliveIds[index - 1]];
        if (!enemy.hasBeenEncountered()) {
            cout << "\n=== " << enemy.getName() << " ===\n类型：" << enemy.getEnemyType() << "\n";
            cout << enemy.getDescription() << "\n\n";
            enemy.markEncountered();
        }
        cout << "战斗开始！\n";

        bool playerDefending = false;
        while (player.isAlive() && enemy.isAlive()) {
            cout << "\n+-------------------------------------------+\n";
            cout << "  " << player.getName() << " [" << player.getTitle() << "]\n";
            cout << "  HP " << makeBar(player.getHp(), player.getMaxHp(), 20)
                 << " " << player.getHp() << "/" << player.getMaxHp() << "\n";
            cout << "  MP " << makeBar(player.getMp(), player.getMaxMp(), 20)
                 << " " << player.getMp() << "/" << player.getMaxMp() << "\n";
            string enemyTag = (enemy.getEnemyType() == "Boss") ? "Boss" :
                              (enemy.getEnemyType() == "精英") ? "精英" : "小怪";
            cout << "  " << enemy.getName() << " [" << enemyTag << "]\n";
            cout << "  HP " << makeBar(enemy.getHp(), enemy.getMaxHp(), 20)
                 << " " << enemy.getHp() << "/" << enemy.getMaxHp() << "\n";
            cout << "+-------------------------------------------+\n";

            cout << "\n行动：\n1. 普通攻击\n2. 特殊技\n3. 防御\n4. 逃跑\n> ";
            int choice; cin >> choice; cin.ignore();
            playerDefending = (choice == 3);
            bool escaped = false;

            if (choice == 1) {
                int damage = player.attack(enemy);
                cout << "你造成 " << damage << " 点伤害。\n";
            } else if (choice == 2) {
                ActionResult result = player.specialAction(enemy);
                cout << result.message << "\n";
            } else if (choice == 3) player.defend();
            else if (choice == 4) {
                if (rand() % 100 < player.getAgility() * 3) { cout << "你成功逃离了战斗。\n"; escaped = true; }
                else cout << "逃跑失败！\n";
            } else cout << "无效指令。\n";

            if (escaped) break;
            if (!enemy.isAlive()) break;

            if (playerDefending) {
                int damage = enemy.attack(player) / 2;
                cout << enemy.getName() << " 攻击，但你防御了，只受到 " << damage << " 点伤害。\n";
            } else {
                int damage = enemy.attack(player);
                cout << enemy.getName() << " 反击，造成 " << damage << " 点伤害。\n";
            }
        }

        if (player.isAlive() && !enemy.isAlive())
            cout << "\n=== 战斗胜利！你击败了 " << enemy.getName() << " ===\n";
        else if (!player.isAlive()) {
            cout << "\n你倒下了，但魔王的灵魂并未消散。\n";
            player.healFull();
        }
    }

    void handleCommand(const string& cmd) {
        if (cmd == "状态") player.showStatus();
        else if (cmd == "查看") describeScene();
        else if (cmd == "调查") cout << currentScene->interact("调查").message << "\n";
        else if (cmd == "战斗") {
            vector<int> aliveIds;
            for (int i = 0; i < (int)enemies.size(); i++)
                if (enemies[i].getLocation() == currentScene->getId() && enemies[i].isAlive())
                    aliveIds.push_back(i);
            if (aliveIds.empty()) cout << "当前场景没有可战斗的敌人。\n";
            else {
                cout << "选择要挑战的敌人：\n";
                for (int j = 0; j < (int)aliveIds.size(); j++) {
                    int idx = aliveIds[j];
                    string tag = (enemies[idx].getEnemyType() == "Boss") ? "[Boss]" :
                                 (enemies[idx].getEnemyType() == "精英") ? "[精英]" : "[小怪]";
                    cout << "  " << (j+1) << ". " << tag << " " << enemies[idx].getName()
                         << " HP:" << enemies[idx].getHp() << "\n";
                }
                cout << "> "; int pick; cin >> pick; cin.ignore(); battleEnemy(pick);
            }
        } else if (cmd.rfind("移动 ", 0) == 0) {
            string target = cmd.substr(7);
            if (target == "荒原") changeScene("ruins");
            else if (target == "森林") changeScene("forest");
            else if (target == "矿洞") changeScene("mine");
            else if (target == "小镇") changeScene("town");
            else if (target == "城堡") changeScene("castle");
            else cout << "未知目的地。\n";
        } else if (cmd.rfind("交谈 ", 0) == 0) talkToNPC(cmd.substr(7));
        else if (cmd.rfind("存档 ", 0) == 0) manualSave(cmd.substr(7));
        else if (cmd.rfind("读档 ", 0) == 0) loadGame(cmd.substr(7));
        else if (cmd == "帮助魔族") { worldState = "revenge"; cout << currentScene->interact(cmd).message << "\n"; }
        else if (cmd == "屠杀小镇") { worldState = "darkness"; cout << currentScene->interact(cmd).message << "\n"; }
        else cout << "未知命令。\n";
    }

    void run() {
        cout << "《逆鳞：魔王再临》\n";
        cout << "\n============================\n";
        cout << "那一日，魔王败了。\n\n";
        cout << "勇者阿尔特留斯的圣剑刺穿了你的胸膛，\n";
        cout << "万魔殿在圣光中崩塌，魔界之门被永久封印。\n";
        cout << "你——曾经令世界颤栗的霸主，\n";
        cout << "被剥离全部力量，打落凡尘，\n";
        cout << "在连低级恶魔都不愿靠近的焦痕荒原中苏醒。\n\n";
        cout << "力量枯竭，旧部四散，荣耀化为灰烬。\n";
        cout << "但你并未消失。\n\n";
        cout << "从破碎王座上起身的那一刻，\n";
        cout << "燃烧在你眼中的不是绝望，而是复仇的火种。\n";
        cout << "你将从零开始，重新集结追随者，\n";
        cout << "探索这片背叛你的土地，\n";
        cout << "做出属于你的抉择——\n\n";
        cout << "是向人类王国燃起战火？\n";
        cout << "是拥抱禁忌的深渊之力，化身真正的灭世之灾？\n";
        cout << "还是在神魔之争的夹缝中，走出第三条路？\n\n";
        cout << "败者的故事，由你亲手书写。\n";
        cout << "============================\n\n";

        cout << "请输入你的魔王之名：";
        string playerName;
        getline(cin, playerName);
        player = Player(playerName);
        chooseInitialPath();
        currentScene->enter();
        describeScene();
        cout << "\n可用命令：查看、状态、调查、战斗、移动 森林/矿洞/小镇/城堡/荒原、交谈 NPC名、存档 1、读档 1、退出\n";
        cout << "提示：输入 查看 可显示当前场景的可用命令。\n";

        string cmd;
        while (true) {
            cout << "\n> ";
            getline(cin, cmd);
            if (cmd == "退出") { cout << "魔王的旅途暂时中止。\n"; break; }
            handleCommand(cmd);
        }
    }
};

// ============================================================
// main
// ============================================================

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    GameWorld game;
    game.run();
    return 0;
}
