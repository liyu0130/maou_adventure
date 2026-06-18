#include "GameScene.h"
#include <QStringLiteral>

Scene::Scene(const QString& id, const QString& name, const QString& desc):m_id(id),m_name(name),m_description(desc){}

RuinsScene::RuinsScene():Scene("ruins",QStringLiteral("魔界废墟·焦痕荒原"),QStringLiteral("暗红色天空下，断裂的魔柱刺入焦土。你在废墟中醒来，力量几乎枯竭。")){}
ActionResult RuinsScene::interact(const QString& cmd){if(cmd==QStringLiteral("调查"))return{true,QStringLiteral("你发现一枚破碎王冠。旧日魔王的记忆正在复苏。\n（获得关键物品：破碎王冠）")};return{false,QStringLiteral("荒原中只有风声回应你。")};}

ForestScene::ForestScene():Scene("forest",QStringLiteral("哀哭森林"),QStringLiteral("迷雾缠绕古木，荧光蘑菇照亮被诅咒的精灵圣所。")){}
ActionResult ForestScene::interact(const QString& cmd){if(cmd==QStringLiteral("调查"))return{true,QStringLiteral("你救下了被诅咒的精灵圣物，隐藏分支的条件之一已满足。\n（获得关键物品：精灵圣物）")};return{false,QStringLiteral("树影低语，却没有给出答案。")};}

MineScene::MineScene():Scene("mine",QStringLiteral("腐化矿洞"),QStringLiteral("废弃矿坑中传来虫族摩擦岩壁的声音，深处封印着万魔之钥。")){}
ActionResult MineScene::interact(const QString& cmd){if(cmd==QStringLiteral("调查"))return{true,QStringLiteral("你触碰了万魔之钥，深渊之门在梦中向你开启。")};if(cmd==QStringLiteral("摧毁钥匙")||cmd==QStringLiteral("摧毁万魔之钥"))return{true,QStringLiteral("你用力一握，万魔之钥化为粉末。深渊的力量不会扩散了。")};if(cmd==QStringLiteral("取走钥匙")||cmd==QStringLiteral("取走万魔之钥"))return{true,QStringLiteral("你将万魔之钥收入怀中。强大的黑暗力量涌入体内。")};return{false,QStringLiteral("矿洞深处传来不祥的回响。")};}

TownScene::TownScene():Scene("town",QStringLiteral("边境小镇·两界关"),QStringLiteral("人类、魔族、佣兵和走私者混杂于此。你的选择将决定主线方向。")){}
ActionResult TownScene::interact(const QString& cmd){if(cmd==QStringLiteral("帮助魔族"))return{true,QStringLiteral("你选择帮助魔族移民，复仇与新秩序的路线被点亮。")};if(cmd==QStringLiteral("屠杀小镇"))return{true,QStringLiteral("你拥抱黑暗，小镇陷入火海。")};return{false,QStringLiteral("酒馆里所有人都在等待你的表态。")};}

CastleScene::CastleScene():Scene("castle",QStringLiteral("圣王城堡·辉石厅"),QStringLiteral("白色尖塔高耸入云。勇者与圣王正在等待你的最终答案。")){}
ActionResult CastleScene::interact(const QString& cmd){if(cmd==QStringLiteral("调查"))return{true,QStringLiteral("辉石厅中隐藏着神魔战争的真相：真正的敌人并非勇者。")};return{false,QStringLiteral("城堡中的圣光压迫着你的魔力。")};}
