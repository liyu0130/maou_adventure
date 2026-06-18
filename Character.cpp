#include "Character.h"
#include <iostream>

Character::Character(string n, int h, int m, int s, int a, int mg)   //构造函数
    : name(n), hp(h), maxHp(h), mp(m), maxMp(m),
      strength(s), agility(a), magic(mg), level(1) {}

int Character::attack(Character& target) {   //攻击计算方式
    int damage = strength + level * 2;
    target.takeDamage(damage);
    return damage;
}

void Character::defend() {        //防御
    cout << name << " 进入防御姿态。\n";
}

void Character::takeDamage(int damage) {  //受攻击
    hp -= damage;
    if (hp < 0) hp = 0;
}

void Character::heal(int amount) {  //恢复HP（不超过最大值）
    hp += amount;
    if (hp > maxHp) hp = maxHp;
}

void Character::restoreMp(int amount) {  //恢复MP（不超过最大值）
    mp += amount;
    if (mp > maxMp) mp = maxMp;
}

void Character::healFull() {  //回血
    hp = maxHp;
    mp = maxMp;
}

bool Character::isAlive() const {  //活着
    return hp > 0;
}

//访问器们
string Character::getName() const {  //名字访问器
    return name;
}
int Character::getHp() const {
    return hp;
}
int Character::getMaxHp() const {
    return maxHp;
}
int Character::getMp() const {
    return mp;
}
int Character::getMaxMp() const {
    return mp;
}
int Character::getStrength() const {
    return strength;
}
int Character::getAgility() const { //敏捷访问器
    return agility;
}
int Character::getMagic() const {
    return magic;
}
int Character::getLevel() const {
    return level;
}

void Character::addBonus(const StatBonus& bonus) {  //增加属性
    maxHp += bonus.hp;
    hp += bonus.hp;
    maxMp += bonus.mp;
    mp += bonus.mp;
    strength += bonus.strength;
    agility += bonus.agility;
    magic += bonus.magic;
}
