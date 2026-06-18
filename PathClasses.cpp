#include "PathClasses.h"
#include <random>

//5个职业类实现

// ========== 毁灭之道 ==========
/*
DestructionPath 是 "毁灭之道" 的具体实现类，继承自纯虚接口 IMaouPath。
它封装了毁灭系魔王的主动技能、被动加成和元信息，并通过虚函数重写实现运行期多态。
*/

ActionResult DestructionPath::execute(Player& user, Character& target)  {
    int damage = user.getStrength() * 3;
    target.takeDamage(damage);
    user.takeDamage(8);
    return {true, "崩界发动！造成 " + to_string(damage) + " 点伤害，但你也被反噬。"};
}

StatBonus DestructionPath::passiveBonus() const  {
    return {30, 0, 8, 0, 0};
}

string DestructionPath::getTitle() const  {
    return "毁灭之道";
}

string DestructionPath::getId() const  {
    return "destruction";
}

// ========== 影之道 ==========

ActionResult ShadowPath::execute(Player& user, Character& target)  {
    int damage = user.getAgility() * 2 + 15;
    target.takeDamage(damage);
    return {true, "虚空步发动！你绕至敌后，造成 " + to_string(damage) + " 点暴击伤害。"};
}

StatBonus ShadowPath::passiveBonus() const  {
    return {0, 10, 0, 10, 0};
}

string ShadowPath::getTitle() const  {
    return "影之道";
}

string ShadowPath::getId() const  {
    return "shadow";
}

// ========== 契约之道 ==========

ActionResult ContractPath::execute(Player& user, Character& target)  {
    int damage = user.getMagic() * 2 + 20;
    target.takeDamage(damage);
    return {true, "万魔殿开启！恶魔幻影协战，造成 " + to_string(damage) + " 点魔法伤害。"};
}

StatBonus ContractPath::passiveBonus() const  {
    return {0, 25, 0, 0, 10};
}

string ContractPath::getTitle() const  {
    return "契约之道";
}

string ContractPath::getId() const  {
    return "contract";
}

// ========== 混沌之道 ==========

ActionResult ChaosPath::execute(Player&, Character& target)  {
    static random_device rd;
    static mt19937 gen(rd());
    uniform_int_distribution<int> dist(10, 80);  //随机数：10 到 80 之间的随机整数

    int damage = dist(gen);  //得到随机数
    target.takeDamage(damage);
    return {true, "灾变骰子落下！混沌造成 " + to_string(damage) + " 点随机伤害。"};
}

StatBonus ChaosPath::passiveBonus() const  {
    return {10, 10, 4, 4, 4};
}

string ChaosPath::getTitle() const  {
    return "混沌之道";
}

string ChaosPath::getId() const  {
    return "chaos";
}

// ========== 堕落圣骑士 ==========

ActionResult FallenKnightPath::execute(Player& user, Character& target)  {
    int damage = user.getStrength() + user.getMagic() + 20;
    target.takeDamage(damage);
    return {true, "神圣反叛发动！圣暗双属性造成 " + to_string(damage) + " 点伤害。"};
}

StatBonus FallenKnightPath::passiveBonus() const  {
    return {20, 15, 5, 0, 6};
}

string FallenKnightPath::getTitle() const  {
    return "堕落圣骑士之道";
}

string FallenKnightPath::getId() const  {
    return "fallen";
}

// ========== 工厂函数 ==========

unique_ptr<IMaouPath> createPathById(const string& id) {
    /*
    createPathById 是一个工厂函数，
    它根据职业 ID 字符串动态创建对应的"魔王之道"对象，
    并以 unique_ptr<IMaouPath> 的形式返回，
    用于支持存档读档和动态职业切换。
    */
    if (id == "destruction") return make_unique<DestructionPath>();
    if (id == "shadow") return make_unique<ShadowPath>();
    if (id == "contract") return make_unique<ContractPath>();
    if (id == "chaos") return make_unique<ChaosPath>();
    if (id == "fallen") return make_unique<FallenKnightPath>();
    return nullptr;
}
