#ifndef STRUCTS_H
#define STRUCTS_H

#include <string>
using namespace std;

struct ActionResult {     //行动结果（改）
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

#endif
