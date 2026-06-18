#include "Scene.h"
#include <iostream>

Scene::Scene(string i, string n, string d) : id(i), name(n), description(d) {}

void Scene::enter() {
    cout << "\n你进入了：" << name << "\n";
}

void Scene::exit() {
    cout << "你离开了：" << name << "\n";
}

string Scene::describe() const {
    return description;
}

string Scene::getHints() const {
    return "调查";  //默认提示
}

string Scene::getId() const { return id; }
string Scene::getName() const { return name; }

//5个场景类实现

// ========== 魔界废墟·焦痕荒原 ==========

RuinsScene::RuinsScene()
    : Scene("ruins", "魔界废墟·焦痕荒原",
            "暗红色天空下，断裂的魔柱刺入焦土。你在废墟中醒来，力量几乎枯竭。") {}

ActionResult RuinsScene::interact(const string& cmd)  {
    if (cmd == "调查") {
        return {true, "你发现一枚破碎王冠。旧日魔王的记忆正在复苏。\n（获得关键物品：破碎王冠）"};
    }
    return {false, "荒原中只有风声回应你。"};
}

// ========== 哀哭森林 ==========

ForestScene::ForestScene()
    : Scene("forest", "哀哭森林",
            "迷雾缠绕古木，荧光蘑菇照亮被诅咒的精灵圣所。") {}

ActionResult ForestScene::interact(const string& cmd)  {
    if (cmd == "调查") {
        return {true, "你救下了被诅咒的精灵圣物，隐藏分支的条件之一已满足。\n（获得关键物品：精灵圣物）"};
    }
    return {false, "树影低语，却没有给出答案。"};
}

// ========== 腐化矿洞 ==========

MineScene::MineScene()
    : Scene("mine", "腐化矿洞",
            "废弃矿坑中传来虫族摩擦岩壁的声音，深处封印着万魔之钥。") {}

ActionResult MineScene::interact(const string& cmd)  {
    if (cmd == "调查") {
        return {true, "你触碰了万魔之钥，深渊之门在梦中向你开启。"};
    }
    if (cmd == "摧毁钥匙" || cmd == "摧毁万魔之钥") {
        return {true, "你用力一握，万魔之钥化为粉末。深渊的力量不会扩散了。"};
    }
    if (cmd == "取走钥匙" || cmd == "取走万魔之钥") {
        return {true, "你将万魔之钥收入怀中。强大的黑暗力量涌入体内。"};
    }
    return {false, "矿洞深处传来不祥的回响。"};
}

// ========== 边境小镇·两界关 ==========

TownScene::TownScene()
    : Scene("town", "边境小镇·两界关",
            "人类、魔族、佣兵和走私者混杂于此。你的选择将决定主线方向。") {}

string TownScene::getHints() const {
    return "与魔族合作 / 屠杀小镇";  //分支选择提示
}

ActionResult TownScene::interact(const string& cmd)  {
    if (cmd == "与魔族合作") {
        return {true, "你选择帮助魔族移民，复仇与新秩序的路线被点亮。"};
    }
    if (cmd == "屠杀小镇") {
        return {true, "你拥抱黑暗，小镇陷入火海。"};
    }
    return {false, "酒馆里所有人都在等待你的表态。"};
}

// ========== 圣王城堡·辉石厅 ==========

CastleScene::CastleScene()
    : Scene("castle", "圣王城堡·辉石厅",
            "白色尖塔高耸入云。勇者与圣王正在等待你的最终答案。") {}

ActionResult CastleScene::interact(const string& cmd)  {
    if (cmd == "调查") {
        return {true, "辉石厅中隐藏着神魔战争的真相：真正的敌人并非勇者。"};
    }
    return {false, "城堡中的圣光压迫着你的魔力。"};
}
