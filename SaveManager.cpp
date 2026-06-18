#include "SaveManager.h"
#include <fstream>
#include <iostream>

void SaveManager::save(const string& slot, const json& data) {
    ofstream fout("save_" + slot + ".json");
    if (!fout) {
        cout << "存档失败！\n";
        return;
    }
    fout << data.dump(4);  //缩进4格的JSON
    cout << "已存档到槽位 " << slot << "。\n";
}

json SaveManager::load(const string& slot, bool& success) {
    ifstream fin("save_" + slot + ".json");
    if (!fin) {
        cout << "读档失败：没有找到该槽位。\n";
        success = false;
        return nullptr;
    }
    json data;
    try {
        fin >> data;
        success = true;
        cout << "已读取槽位 " << slot << "。\n";
    } catch (...) {
        cout << "读档失败：存档损坏。\n";
        success = false;
    }
    return data;
}
