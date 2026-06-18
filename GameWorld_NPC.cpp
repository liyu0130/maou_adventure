#include "GameScene.h"
#include <QStringLiteral>

// ============ NPC 交谈 ============
QString GameWorld::talkToNPC(const QString& name){
    for(auto& npc:m_npcs){if(npc.getName()==name){
        if(npc.getLocation()==m_currentScene->getId())return npc.talk();
        QString loc;QString lid=npc.getLocation();
        if(lid=="ruins")loc=QStringLiteral("魔界废墟");else if(lid=="forest")loc=QStringLiteral("哀哭森林");
        else if(lid=="mine")loc=QStringLiteral("腐化矿洞");else if(lid=="town")loc=QStringLiteral("边境小镇");
        else if(lid=="castle")loc=QStringLiteral("圣王城堡");else loc=QStringLiteral("未知地点");
        return name+QStringLiteral(" 不在这里。他在")+loc+QStringLiteral("。");}}
    return QStringLiteral("没有找到这个 NPC。");
}
QString GameWorld::chatWithNPC(const QString& name,int topic){
    for(auto& npc:m_npcs){if(npc.getName()==name&&npc.getLocation()==m_currentScene->getId()){
        QString r=name+QStringLiteral("：")+npc.getDialogue(topic-1)+"\n";npc.setAffinity(npc.getAffinity()+20);
        r+=QStringLiteral("（好感度 +20，当前：%1）\n").arg(npc.getAffinity());
        if(name==QStringLiteral("边境佣兵")&&topic==2)m_plotFlags.insert("clue_mercenary");
        if(name==QStringLiteral("赛琳")&&topic==2)m_plotFlags.insert("clue_serin");
        if(name==QStringLiteral("格伦")&&topic==2)m_plotFlags.insert("clue_gullen");
        if(name==QStringLiteral("泽诺斯")&&topic==2){m_plotFlags.insert("clue_zenos_portrait");
            if(npc.getAffinity()>=100&&!m_plotFlags.contains("lilith_portrait_seen")){
                r+=QStringLiteral("\n泽诺斯展开一幅发黄的古画。\n'初代魔王的真容。'\n画上的人和你身边的女仆长得一模一样。\n\n【莉莉丝线】世界在你眼前变得陌生……\n");
                m_plotFlags.insert("lilith_portrait_seen");m_worldState="lilith_true";}}
        if(m_plotFlags.contains("clue_mercenary")&&m_plotFlags.contains("clue_serin")&&m_plotFlags.contains("clue_gullen")){
            if(!m_plotFlags.contains("all_clues_collected")){m_plotFlags.insert("all_clues_collected");
                r+=QStringLiteral("\n【线索提示】所有线索指向同一个方向——真正的敌人不是勇者。\n去城堡找泽诺斯。\n");}}
        // 小镇全部NPC对话后才解锁
        if(m_currentScene->getId()=="town"&&!m_townUnlocked){bool allTalked=true;for(auto& n:m_npcs)if(n.getLocation()=="town"&&n.getAffinity()<=0){allTalked=false;break;}if(allTalked)m_townUnlocked=true;}
        return r;}}
    return name+QStringLiteral("：……");
}
QString GameWorld::gatherInfo(const QString& npcName){
    for(auto& npc:m_npcs){if(npc.getName()==npcName&&npc.getLocation()==m_currentScene->getId()){
        npc.setAffinity(npc.getAffinity()+10);QString r=QStringLiteral("（好感度 +10）\n");
        if(npcName==QStringLiteral("莉莉丝")){if(m_plotFlags.contains("lilith_key_broken"))r+=QStringLiteral("莉莉丝：'钥匙的事，你不好奇吗？'\n");else if(npc.getAffinity()>80)r+=QStringLiteral("莉莉丝：'你和其他魔王不太一样。'\n");else if(m_plotFlags.contains("has_crown"))r+=QStringLiteral("莉莉丝瞥了一眼王冠：'这东西我以前见过。'\n");else r+=QStringLiteral("莉莉丝：'废墟东边好像压着什么东西。'\n");}
        else if(npcName==QStringLiteral("边境佣兵")){if(m_plotFlags.contains("clue_mercenary"))r+=QStringLiteral("边境佣兵：'那药是北境禁药。圣王的人定期取货。'\n");else r+=QStringLiteral("边境佣兵：'北边来了一队商队，运的东西很古怪。'\n");}
        else if(npcName==QStringLiteral("赛琳")){if(m_plotFlags.contains("clue_serin"))r+=QStringLiteral("赛琳：'那个孩子是魔族将军的儿子。'\n");else r+=QStringLiteral("赛琳：'最近来买药的人变多了。'\n");}
        else if(npcName==QStringLiteral("沉默精灵")){if(m_plotFlags.contains("has_relic"))r+=QStringLiteral("沉默精灵：'那圣物是精灵族最后的遗产了。'\n");else r+=QStringLiteral("沉默精灵：'……'\n");}
        else if(npcName==QStringLiteral("沃尔夫")){if(m_plotFlags.contains("lilith_key_broken"))r+=QStringLiteral("沃尔夫：'莉莉丝……我好像在哪里见过她。'\n");else r+=QStringLiteral("沃尔夫：'废墟深处有光。'\n");}
        else if(npcName==QStringLiteral("泽诺斯")){if(m_plotFlags.contains("lilith_portrait_seen"))r+=QStringLiteral("泽诺斯：'书柜下层有初代魔王的书。'\n");else r+=QStringLiteral("泽诺斯：'我在整理一批战前文献。'\n");}
        else if(npcName==QStringLiteral("格伦")){if(m_plotFlags.contains("clue_gullen"))r+=QStringLiteral("格伦：'你也读过那本书？世界平衡一旦打破，崩塌的不仅是魔族。'\n");else r+=QStringLiteral("格伦：'我在读一本古书……里面的内容让人不安。'\n");}
        else r+=npcName+QStringLiteral("：'……就这些了。'\n");
        return r;}}
    return QStringLiteral("该NPC不在这里。");
}
bool GameWorld::isNpcInParty(const QString& n)const{for(auto*m:m_npcPartyMembers)if(m->getName()==n)return true;return false;}
QString GameWorld::inviteToParty(const QString& npcName,bool accept){
    if(isNpcInParty(npcName))return npcName+QStringLiteral(" 已经在队伍中了。\n");
    for(auto& npc:m_npcs){if(npc.getName()==npcName&&npc.getLocation()==m_currentScene->getId()){
        if(!accept)return npcName+QStringLiteral("：'嗯，我随时等你。'\n");
        if(m_npcPartyMembers.size()>=3)return QStringLiteral("队伍已满（最多4人）。\n");
        m_npcPartyMembers.push_back(&npc);return npcName+QStringLiteral(" 加入了队伍！\n");}}
    return QStringLiteral("该NPC不在这里。");
}
QString GameWorld::removePartyMember(const QString& n){
    for(int i=0;i<(int)m_npcPartyMembers.size();i++){if(m_npcPartyMembers[i]->getName()==n){m_npcPartyMembers.erase(m_npcPartyMembers.begin()+i);return n+QStringLiteral(" 离开了队伍。\n");}}
    return n+QStringLiteral(" 不在队伍中。\n");
}
const NPC* GameWorld::getNPC(const QString& name)const{for(auto& n:m_npcs)if(n.getName()==name)return&n;return nullptr;}
QVector<QString> GameWorld::getNPCsInCurrentScene()const{QVector<QString> r;for(auto& n:m_npcs)if(n.getLocation()==getCurrentSceneId())r.append(n.getName());return r;}
// ============ 商店 ============
QString GameWorld::getShopDisplay(const QString& name)const{auto*n=getNPC(name);if(!n||!n->hasShop())return"";QString r=QStringLiteral("\n====== %1 的商店 ======\n").arg(name);for(auto&id:n->getShopItems())for(auto&it:m_itemDB)if(it->getId()==id)r+=QString("  %1  %2 金币\n    %3\n").arg(it->getName()).arg(it->getPrice()).arg(it->getDescription());if(m_player)r+=QStringLiteral("你持有 %1 金币\n").arg(m_player->getGold());return r;}
QString GameWorld::shopWithNPC(const QString& name){auto*n=getNPC(name);if(!n||n->getLocation()!=m_currentScene->getId())return name+QStringLiteral(" 不在这里。");if(!n->hasShop())return name+QStringLiteral("：我这里没什么可卖给你的。");return getShopDisplay(name)+QStringLiteral("1. 购买  2. 出售  9. 离开\n");}
QString GameWorld::buyFromNPC(const QString& npcName,const QString& itemName){auto*n=getNPC(npcName);if(!n||!n->hasShop())return"";if(!m_player)return"";for(auto&id:n->getShopItems())for(auto&it:m_itemDB)if(it->getId()==id&&it->getName()==itemName){if(m_player->getGold()<it->getPrice())return QStringLiteral("金币不够！");m_player->addGold(-it->getPrice());m_player->addItem(it.get());return QStringLiteral("购买了 %1！").arg(itemName);}return QStringLiteral("该商店没有此物品。");}
QString GameWorld::sellToNPC(const QString&,const QString& itemName){if(!m_player)return"";Item*si=m_player->getInventory().find(itemName);if(!si)return QStringLiteral("背包中没有此物品。");int sp=si->getPrice()/2;if(sp<1)sp=1;m_player->getInventory().remove(itemName);m_player->addGold(sp);return QStringLiteral("出售了 %1，获得 %2 金币。").arg(itemName).arg(sp);}
// ============ 背包 ============
QString GameWorld::showInventory()const{if(!m_player)return"";QString r=QStringLiteral("\n====== 背包 ======\n")+m_player->getInventory().print();r+=QStringLiteral("==================\n武器：")+(m_player->getWeapon()?m_player->getWeapon()->getName():QStringLiteral("空"));r+=QStringLiteral("\n防具：")+(m_player->getArmor()?m_player->getArmor()->getName():QStringLiteral("空"));r+=QStringLiteral("\n饰品：")+(m_player->getAccessory()?m_player->getAccessory()->getName():QStringLiteral("空"))+"\n";return r;}
QString GameWorld::useInventoryItem(const QString& n){if(!m_player)return"";if(m_player->useItem(n))return QStringLiteral("使用了 %1。").arg(n);return QStringLiteral("无法使用 %1。").arg(n);}
QString GameWorld::equipItem(const QString& n){if(!m_player)return"";Item*f=m_player->getInventory().find(n);if(!f)return QStringLiteral("背包中没有 %1。").arg(n);if(f->getType()!="equipment")return QStringLiteral("%1 无法装备。").arg(n);if(m_player->isEquipped(n))return QStringLiteral("%1 已装备。").arg(n);Equipment*eq=nullptr;for(auto&it:m_itemDB)if(it->getName()==n)eq=dynamic_cast<Equipment*>(it.get());if(eq){m_player->equipItem(eq);return QStringLiteral("装备了 %1。").arg(n);}return QStringLiteral("装备失败。");}
QString GameWorld::unequipItem(const QString& s){if(!m_player)return"";if(s!=QStringLiteral("武器")&&s!=QStringLiteral("防具")&&s!=QStringLiteral("饰品"))return QStringLiteral("可卸下：武器、防具、饰品");if(m_player->unequipItem(s))return QStringLiteral("已卸下%1。").arg(s);return QStringLiteral("该部位没有装备。");}
