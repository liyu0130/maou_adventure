#ifndef SAVEMANAGER_H
#define SAVEMANAGER_H

#include <string>
#include "json.hpp"
using json = nlohmann::json;
using namespace std;

class SaveManager {  //JSON存档管理器
    /*
    所有方法都是 static。
    save() 写入 JSON 文件，load() 读取 JSON 文件。
    数据结构由 GameWorld 构造/解析。
    */
public:
    static void save(const string& slot, const json& data);  //写入 JSON 存档
    static json load(const string& slot, bool& success);     //读取 JSON 存档，成功时 success=true
};

#endif
