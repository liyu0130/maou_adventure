#ifndef IMAUPATH_H
#define IMAUPATH_H

#include <string>
#include "structs.h"
#include "Character.h"
using namespace std;

class Player;   //前向声明

class IMaouPath {  //选择职业的纯虚接口
    /*
    IMaouPath 是一个纯虚接口，
    它抽象了"魔王之道"的主动技能、被动加成和元信息。
    通过将职业行为与玩家角色解耦，它让职业切换变得容易，
    也让整个游戏的多态体系建立在稳固的抽象之上。
    */
public:
    virtual ~IMaouPath() = default; //虚析构
    virtual ActionResult execute(Player& user, Character& target) = 0;  //特殊技
    virtual StatBonus passiveBonus() const = 0; //加成
    virtual string getTitle() const = 0;
    virtual string getId() const = 0;
};

#endif
