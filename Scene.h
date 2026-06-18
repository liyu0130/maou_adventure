#ifndef SCENE_H
#define SCENE_H

#include <string>
#include "structs.h"
using namespace std;

class Scene {  //场景
protected:
    string id;
    string name;
    string description;

public:
    Scene(string i, string n, string d);
    virtual ~Scene() = default;

    virtual void enter();
    virtual void exit();
    virtual string describe() const;
    virtual string getHints() const;  //返回本场景可用特殊命令提示
    virtual ActionResult interact(const string& cmd) = 0;  //纯虚函数：每个场景根据玩家输入的命令返回不同的结果，形成分支剧情

    string getId() const;
    string getName() const;
};

//5个场景类声明
class RuinsScene : public Scene {
public:
    RuinsScene();
    ActionResult interact(const string& cmd);
};

class ForestScene : public Scene {
public:
    ForestScene();
    ActionResult interact(const string& cmd);
};

class MineScene : public Scene {
public:
    MineScene();
    ActionResult interact(const string& cmd);
};

class TownScene : public Scene {
public:
    TownScene();
    string getHints() const;
    ActionResult interact(const string& cmd);
};

class CastleScene : public Scene {
public:
    CastleScene();
    ActionResult interact(const string& cmd);
};

#endif
