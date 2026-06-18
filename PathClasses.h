#ifndef PATHCLASSES_H
#define PATHCLASSES_H

#include <memory>
#include "IMaouPath.h"
#include "Player.h"
using namespace std;

//5个职业类声明
class DestructionPath : public IMaouPath {
public:
    ActionResult execute(Player& user, Character& target);
    StatBonus passiveBonus() const;
    string getTitle() const;
    string getId() const;
};

class ShadowPath : public IMaouPath {
public:
    ActionResult execute(Player& user, Character& target);
    StatBonus passiveBonus() const;
    string getTitle() const;
    string getId() const;
};

class ContractPath : public IMaouPath {
public:
    ActionResult execute(Player& user, Character& target);
    StatBonus passiveBonus() const;
    string getTitle() const;
    string getId() const;
};

class ChaosPath : public IMaouPath {
public:
    ActionResult execute(Player& user, Character& target);
    StatBonus passiveBonus() const;
    string getTitle() const;
    string getId() const;
};

class FallenKnightPath : public IMaouPath {
public:
    ActionResult execute(Player& user, Character& target);
    StatBonus passiveBonus() const;
    string getTitle() const;
    string getId() const;
};

//工厂函数：根据职业ID创建对应职业对象
unique_ptr<IMaouPath> createPathById(const string& id);

#endif
