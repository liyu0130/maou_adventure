#ifndef CHARACTER_H       //这是头文件保护（include guard），用来防止同一头文件在同一翻译单元中被多次展开导致重定义错误。
#define CHARACTER_H

#include <string>
#include "structs.h"
using namespace std;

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
    Character(string n, int h, int m, int s, int a, int mg);   //构造函数
    virtual ~Character() = default; //虚析构：为了让派生类的析构函数被调用

    virtual int attack(Character& target);   //攻击计算方式 虚函数：基类Character可调用派生类Player的成员函数
    virtual void defend();        //防御
    virtual void onTurn() = 0;   //纯虚函数：将 Character 变为抽象类，无法直接实例化

    void takeDamage(int damage);  //攻击（受攻击）
    void heal(int amount);   //恢复HP（不超过最大值）
    void restoreMp(int amount); //恢复MP（不超过最大值）
    void healFull();  //回血
    bool isAlive() const;  //活着

    //访问器们
    string getName() const;  //名字访问器
    int getHp() const;
    int getMaxHp() const;
    int getMp() const;
    int getMaxMp() const;
    int getStrength() const;
    int getAgility() const; //敏捷访问器
    int getMagic() const;
    int getLevel() const;

    void addBonus(const StatBonus& bonus);  //增加属性
};

#endif
