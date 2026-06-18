#ifndef PARTY_H
#define PARTY_H

#include <vector>
#include <string>
#include "Character.h"
#include "Player.h"
using namespace std;

class Party {  //队伍：存储最多 4 个 Character*，提供增删查等操作
private:
    vector<Character*> members;         //队伍成员（非拥有指针）
    static const int MAX_MEMBERS = 4;   //最大人数

public:
    Party() = default;
    Party(Character* leader);  //用队长构造

    bool addMember(Character* c);            //加入成员，满员返回 false
    bool removeMember(const string& name);   //按名字移除成员
    Character* getLeader() const;            //返回队长（第0个）
    Character* getMember(int index) const;   //按索引获取成员
    vector<Character*> getAliveMembers() const;  //返回所有存活成员
    int getAliveCount() const;               //存活人数
    int getCount() const { return (int)members.size(); }
    bool isAllDead() const;                  //是否全灭
    int getIndex(const string& name) const;  //按名字找索引
};

#endif
