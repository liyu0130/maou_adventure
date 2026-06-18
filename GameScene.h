#ifndef GAMESCENE_H
#define GAMESCENE_H
#include "Character.h"
#include "Enemy.h"
#include "Item.h"
#include <QObject>
#include <QString>
#include <QMap>
#include <QVector>
#include <QSet>
#include <memory>

class Scene{protected:QString m_id,m_name,m_description;public:Scene(const QString& id,const QString& name,const QString& desc);virtual~Scene()=default;virtual void enter(){}virtual void exit(){}virtual QString describe()const{return m_description;}virtual QString getHints()const{return QStringLiteral("调查");}virtual ActionResult interact(const QString& cmd)=0;QString getId()const{return m_id;}QString getName()const{return m_name;}};
class RuinsScene:public Scene{public:RuinsScene();ActionResult interact(const QString& cmd)override;};
class ForestScene:public Scene{public:ForestScene();ActionResult interact(const QString& cmd)override;};
class MineScene:public Scene{public:MineScene();ActionResult interact(const QString& cmd)override;};
class TownScene:public Scene{public:TownScene();QString getHints()const override{return QStringLiteral("帮助魔族 / 屠杀小镇");}ActionResult interact(const QString& cmd)override;};
class CastleScene:public Scene{public:CastleScene();ActionResult interact(const QString& cmd)override;};

class SaveManager{public:static bool save(const QString& slot,const QString& sceneId,const Player& player);static bool load(const QString& slot,QString& sceneId,QString& pathId,int& level,int& exp,int& hp,int& mp,int& gold);};

class GameWorld:public QObject{Q_OBJECT
    QMap<QString,std::shared_ptr<Scene>> m_scenes;Scene* m_currentScene=nullptr;std::unique_ptr<Player> m_player;
    QVector<NPC> m_npcs;QVector<NPC*> m_npcPartyMembers;QVector<Enemy> m_enemies;QVector<std::shared_ptr<Item>> m_itemDB;
    QString m_worldState="neutral";int m_time=0;QSet<QString> m_triggeredPlots,m_plotFlags;bool m_townUnlocked=false;
    bool m_inBattle=false;Enemy* m_currentEnemy=nullptr;bool m_playerDefending=false,m_enemyDefending=false;
public:
    GameWorld();~GameWorld()=default;
    void initGame(const QString& n);void choosePath(int c);
    bool changeScene(const QString& id);QString getCurrentSceneId()const;void advanceTime(){m_time++;}
    int getTime()const{return m_time;}void autoSave();void manualSave(const QString& s);bool loadGame(const QString& s);
    QString describeCurrentScene()const;QString getCurrentSceneName()const;QString getCurrentSceneDescription()const;
    QString getCurrentSceneHints()const;QString listEnemiesInScene()const;
    QString talkToNPC(const QString& n);QString chatWithNPC(const QString& n,int t);QString shopWithNPC(const QString& n);
    QString buyFromNPC(const QString& npc,const QString& item);QString sellToNPC(const QString& npc,const QString& item);
    QString gatherInfo(const QString& n);QString inviteToParty(const QString& n,bool a);QString removePartyMember(const QString& n);bool isNpcInParty(const QString& n)const;QVector<QString> getNPCsInCurrentScene()const;
    const NPC* getNPC(const QString& n)const;QString getShopDisplay(const QString& n)const;
    QVector<Enemy*> getEnemiesInCurrentScene();QString startBattle(int i);QString battleTurn(int a);
    bool isInBattle()const{return m_inBattle;}Enemy* getCurrentEnemy()const{return m_currentEnemy;}QString investigate();
    Player* getPlayer(){return m_player.get();}const Player* getPlayer()const{return m_player.get();}
    void triggerPlot(const QString& id);QString getWorldState()const{return m_worldState;}void setWorldState(const QString& s){m_worldState=s;}
    QString showInventory()const;QString useInventoryItem(const QString& n);QString equipItem(const QString& n);QString unequipItem(const QString& s);
    QString handleSpecialCommand(const QString& c);QString getAvailableCommands()const;QString checkEnding()const;bool canTriggerEnding()const;
    QVector<NPC*> getPartyMembers()const{return m_npcPartyMembers;}
    QString getPlotText(const QString& id)const;QString checkTownUnlock();QString getStoryHints()const;
signals:void battleStarted(const QString& n);void battleEnded(bool v,const QString& m);void sceneChanged(const QString& id);void levelUp(int newLevel);
private:void initScenes();void initNPCs();void loadEnemies();void loadItems();void giveInitialItems();
};
#endif
