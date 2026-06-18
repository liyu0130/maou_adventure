#include "GameScene.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QCoreApplication>
#include <QStringLiteral>

static QString resolveCfgPath(const QString& fn){
    // 优先从可执行文件目录查找
    QString x = QCoreApplication::applicationDirPath() + "/" + fn;
    if (QFile::exists(x)) return x;
    // 其次从当前工作目录查找
    if (QFile::exists(fn)) return fn;
    return fn;
}

// ===== Save =====
bool SaveManager::save(const QString& s,const QString& id,const Player& p){
    QFile f("save_"+s+".txt");if(!f.open(QIODevice::WriteOnly|QIODevice::Text))return false;QTextStream o(&f);
    o<<id<<"\n"<<p.getPathId()<<"\n"<<p.getLevel()<<"\n"<<p.getExp()<<"\n"<<p.getHp()<<"\n"<<p.getMp()<<"\n"<<p.getGold()<<"\n";f.close();return true;
}
bool SaveManager::load(const QString& s,QString& id,QString& pid,int& lv,int& xp,int& hp,int& mp,int& gd){
    QFile f("save_"+s+".txt");if(!f.open(QIODevice::ReadOnly|QIODevice::Text))return false;QTextStream i(&f);
    id=i.readLine();pid=i.readLine();lv=i.readLine().toInt();xp=i.readLine().toInt();hp=i.readLine().toInt();mp=i.readLine().toInt();gd=i.readLine().toInt();f.close();return true;
}
// ===== GameWorld core =====
GameWorld::GameWorld(){initScenes();loadItems();initNPCs();loadEnemies();}
void GameWorld::initScenes(){m_scenes["ruins"]=std::make_shared<RuinsScene>();m_scenes["forest"]=std::make_shared<ForestScene>();m_scenes["mine"]=std::make_shared<MineScene>();m_scenes["town"]=std::make_shared<TownScene>();m_scenes["castle"]=std::make_shared<CastleScene>();m_currentScene=m_scenes["ruins"].get();}
void GameWorld::loadItems(){m_itemDB=loadItemsFromConfig(resolveCfgPath("items.cfg"));}
void GameWorld::giveInitialItems(){if(!m_player)return;auto g=[&](const QString& id){for(auto& it:m_itemDB)if(it->getId()==id)m_player->addItem(it.get());};g(QStringLiteral("锈蚀铁剑"));g(QStringLiteral("破旧布甲"));g(QStringLiteral("治疗药水"));g(QStringLiteral("魔力药水"));for(auto& it:m_itemDB){if(it->getId()==QStringLiteral("锈蚀铁剑"))m_player->equipItem(dynamic_cast<Equipment*>(it.get()));if(it->getId()==QStringLiteral("破旧布甲"))m_player->equipItem(dynamic_cast<Equipment*>(it.get()));}}
void GameWorld::initNPCs(){m_npcs=NPC::loadFromConfig(resolveCfgPath("npcs.cfg"));}
void GameWorld::loadEnemies(){m_enemies=Enemy::loadFromConfig(resolveCfgPath("enemies.cfg"));}
void GameWorld::initGame(const QString& n){m_player=std::make_unique<Player>(n);auto it=m_scenes.find("ruins");if(it!=m_scenes.end())m_currentScene=it->get();m_time=0;m_worldState="neutral";m_triggeredPlots.clear();m_plotFlags.clear();m_townUnlocked=false;m_npcPartyMembers.clear();giveInitialItems();}
void GameWorld::choosePath(int c){if(!m_player)return;std::unique_ptr<IMaouPath> p;switch(c){case 1:p=std::make_unique<DestructionPath>();break;case 2:p=std::make_unique<ShadowPath>();break;case 3:p=std::make_unique<ContractPath>();break;case 4:p=std::make_unique<ChaosPath>();break;case 5:p=std::make_unique<FallenKnightPath>();break;default:p=std::make_unique<DestructionPath>();}m_player->choosePath(std::move(p));}
bool GameWorld::changeScene(const QString& id){if(!m_scenes.contains(id))return false;if(m_currentScene)m_currentScene->exit();m_currentScene=m_scenes[id].get();m_currentScene->enter();advanceTime();autoSave();triggerPlot(id);if(id=="castle"&&m_worldState=="lilith_true"&&!m_plotFlags.contains("lilith_reveal_done"))m_plotFlags.insert("lilith_reveal_done");emit sceneChanged(id);return true;}
QString GameWorld::getCurrentSceneId()const{return m_currentScene?m_currentScene->getId():"";}
QString GameWorld::getCurrentSceneName()const{return m_currentScene?m_currentScene->getName():QStringLiteral("未知");}
QString GameWorld::getCurrentSceneDescription()const{return m_currentScene?m_currentScene->describe():"";}
QString GameWorld::getCurrentSceneHints()const{return m_currentScene?m_currentScene->getHints():"";}
QString GameWorld::describeCurrentScene()const{if(!m_currentScene)return"";QString r="\n["+m_currentScene->getName()+"]\n"+m_currentScene->describe()+"\n"+QStringLiteral("场景提示：")+m_currentScene->getHints()+"\n";r+=QStringLiteral("在此处的角色：");bool f=false;for(auto& n:m_npcs)if(n.getLocation()==m_currentScene->getId()){r+=n.getName()+" ";f=true;}if(!f)r+=QStringLiteral("无");r+="\n"+listEnemiesInScene();if(m_triggeredPlots.contains(m_currentScene->getId()))r+=getPlotText(m_currentScene->getId());QString sid=m_currentScene->getId();if(sid=="town"){if(m_worldState=="revenge")r+=QStringLiteral("你已选择复仇之路。前往矿洞调查。\n");else if(m_worldState=="darkness")r+=QStringLiteral("你已拥抱黑暗。去矿洞取走钥匙。\n");}if(sid=="mine"){if(m_worldState=="revenge")r+=QStringLiteral("复仇：摧毁万魔之钥防止深渊扩散。\n");else if(m_worldState=="darkness")r+=QStringLiteral("黑暗：取走万魔之钥获得力量。\n");}if(sid=="castle"&&m_worldState!="neutral")r+=QStringLiteral("可用命令：决战。\n");if(m_plotFlags.contains("has_crown"))r+=QStringLiteral("背包中有破碎王冠。\n");if(m_plotFlags.contains("has_relic"))r+=QStringLiteral("携带着精灵圣物。\n");if(sid=="castle"&&m_worldState=="lilith_true"&&m_plotFlags.contains("lilith_reveal_done")&&!m_plotFlags.contains("lilith_reveal_choice"))r+=QStringLiteral("\n莉莉丝：'我是初代魔王，深渊之主。' 输入 接受深渊 或 拒绝深渊。\n");r+=QStringLiteral("\n◆ 可用命令：")+getAvailableCommands()+"\n";return r;}
QString GameWorld::listEnemiesInScene()const{QString r;int c=0;for(auto& e:m_enemies){if(e.getLocation()==m_currentScene->getId()&&e.isAlive()){if(c==0)r+=QStringLiteral("可战斗的敌人：\n");c++;QString t=(e.getEnemyType()=="Boss")?QStringLiteral("[Boss]"):(e.getEnemyType()=="精英")?QStringLiteral("[精英]"):QStringLiteral("[小怪]");r+=QString("  %1. %2 %3  HP:%4\n").arg(c).arg(t).arg(e.getName()).arg(e.getHp());}}return r;}
QString GameWorld::investigate(){if(!m_currentScene)return"";if(m_currentScene->getId()=="mine"&&m_plotFlags.contains("has_crown")&&m_plotFlags.contains("has_relic")){bool lily=false;for(auto*m:m_npcPartyMembers)if(m->getName()==QStringLiteral("莉莉丝"))lily=true;if(lily&&!m_plotFlags.contains("lilith_key_broken")){m_plotFlags.insert("lilith_key_broken");return QStringLiteral("\n万魔之钥发光——莉莉丝碰了一下，钥匙碎了。\n'啊，坏了。没什么，这种东西我有好几个。'\n");}}ActionResult r=m_currentScene->interact(QStringLiteral("调查"));if(r.message.contains(QStringLiteral("破碎王冠")))m_plotFlags.insert("has_crown");if(r.message.contains(QStringLiteral("精灵圣物")))m_plotFlags.insert("has_relic");return QStringLiteral("【调查】")+r.message;}
void GameWorld::autoSave(){if(m_player&&m_currentScene)SaveManager::save("auto",m_currentScene->getId(),*m_player);}
void GameWorld::manualSave(const QString& s){if(m_player&&m_currentScene)SaveManager::save(s,m_currentScene->getId(),*m_player);}
bool GameWorld::loadGame(const QString& s){QString id,pid;int lv,xp,hp,mp,gd;if(!SaveManager::load(s,id,pid,lv,xp,hp,mp,gd))return false;auto p=createPathById(pid);if(p&&m_player){m_player=std::make_unique<Player>(m_player->getName());m_player->choosePath(std::move(p));m_player->setLevel(lv);m_player->setExp(xp);m_player->setHp(hp);m_player->setMp(mp);m_player->setGold(gd);}if(m_scenes.contains(id)){m_currentScene=m_scenes[id].get();m_currentScene->enter();}return true;}
