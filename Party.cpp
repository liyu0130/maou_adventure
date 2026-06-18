#include "Party.h"
#include <iostream>
#include <algorithm>

Party::Party(Character* leader) {
    if (leader) members.push_back(leader);
}

bool Party::addMember(Character* c) {
    if (!c) return false;
    if ((int)members.size() >= MAX_MEMBERS) {
        cout << "队伍已满（最多 " << MAX_MEMBERS << " 人）。\n";
        return false;
    }
    members.push_back(c);
    return true;
}

bool Party::removeMember(const string& name) {
    for (int i = 0; i < (int)members.size(); i++) {
        if (members[i]->getName() == name) {
            members.erase(members.begin() + i);
            return true;
        }
    }
    return false;
}

Character* Party::getLeader() const {
    return members.empty() ? nullptr : members[0];
}

Character* Party::getMember(int index) const {
    if (index < 0 || index >= (int)members.size()) return nullptr;
    return members[index];
}

vector<Character*> Party::getAliveMembers() const {
    vector<Character*> alive;
    for (auto* m : members)
        if (m->isAlive()) alive.push_back(m);
    return alive;
}

int Party::getAliveCount() const {
    return (int)getAliveMembers().size();
}

bool Party::isAllDead() const {
    return getAliveCount() == 0;
}

int Party::getIndex(const string& name) const {
    for (int i = 0; i < (int)members.size(); i++)
        if (members[i]->getName() == name) return i;
    return -1;
}
