#ifndef CHARACTER_H
#define CHARACTER_H

#include <QString>
#include <QRandomGenerator>
#include <memory>
#include <QVector>
#include "Inventory.h"

// 行动结果结构
struct ActionResult {
    bool success = true;
    QString message;
};

// StatBonus 定义在 Item.h 中（避免循环依赖）

class Character{public:Character(const QString& n,int h,int m,int s,int a,int mg);virtual~Character()=default;virtual int attack(Character& t);virtual void defend();virtual void onTurn()=0;void takeDamage(int d);void heal(int a);void restoreMp(int a);void healFull();bool isAlive()const;void addBonus(const StatBonus& b);QString getName()const{return m_name;}int getHp()const{return m_hp;}int getMaxHp()const{return m_maxHp;}int getMp()const{return m_mp;}int getMaxMp()const{return m_maxMp;}int getStrength()const{return m_strength;}int getAgility()const{return m_agility;}int getMagic()const{return m_magic;}int getLevel()const{return m_level;}void setHp(int h){m_hp=qBound(0,h,m_maxHp);}void setMp(int m){m_mp=qBound(0,m,m_maxMp);}void setLevel(int l){m_level=l;}void setName(const QString& n){m_name=n;}protected:QString m_name;int m_hp,m_maxHp,m_mp,m_maxMp,m_strength,m_agility,m_magic,m_level;};

class Player;class IMaouPath{public:virtual~IMaouPath()=default;virtual ActionResult execute(Player& u,Character& t)=0;virtual StatBonus passiveBonus()const=0;virtual QString getTitle()const=0;virtual QString getId()const=0;};

class Player:public Character{int m_exp=0,m_gold=100;std::unique_ptr<IMaouPath> m_path;Inventory m_inventory;Equipment *m_weaponSlot=nullptr,*m_armorSlot=nullptr,*m_accessorySlot=nullptr;
public:Player(const QString& n);void choosePath(std::unique_ptr<IMaouPath> p);ActionResult specialAction(Character& t);QString getTitle()const;QString getPathId()const;
    int getExp()const{return m_exp;}int getExpToNext()const{return m_level*100;}int getGold()const{return m_gold;}void setGold(int g){m_gold=g;}void addGold(int g){m_gold+=g;if(m_gold<0)m_gold=0;}
    QString addExp(int a);void onTurn()override{}void setExp(int e){m_exp=e;}
    Inventory& getInventory(){return m_inventory;}void addItem(Item* it){m_inventory.add(it);}
    bool useItem(const QString& n);bool equipItem(Equipment* eq);bool unequipItem(const QString& s);bool isEquipped(const QString& n)const;
    Equipment* getWeapon()const{return m_weaponSlot;}Equipment* getArmor()const{return m_armorSlot;}Equipment* getAccessory()const{return m_accessorySlot;}};

// ============================================================
// NPC - 非玩家角色 (完整系统)
// ============================================================
class NPC : public Character {
private:
    QString m_faction;
    int m_affinity;
    QString m_location;
    QVector<QString> m_dialogueTexts;  // 3个对话文本
    QVector<QString> m_shopItems;      // 商店物品ID列表

public:
    NPC();
    NPC(const QString& name, const QString& faction, int affinity,
        const QString& location, int hp, int mp, int str, int agi, int mag,
        const QVector<QString>& dialogs = {},
        const QVector<QString>& shop = {});

    void onTurn()override{}QString getLocation()const{return m_location;}QString getFaction()const{return m_faction;}
    int getAffinity() const { return m_affinity; }
    void setAffinity(int a) { m_affinity = a; }
    QString getDialogue(int index) const;
    bool hasShop() const { return !m_shopItems.isEmpty(); }
    const QVector<QString>& getShopItems() const { return m_shopItems; }

    QString talk() const;
    QString react(const QString& worldState) const;

    static QVector<NPC> loadFromConfig(const QString& path);
};

// ============================================================
// 5个职业类
// ============================================================

class DestructionPath:public IMaouPath{public:ActionResult execute(Player& u,Character& t)override;StatBonus passiveBonus()const override{return{30,0,8,0,0};}QString getTitle()const override{return QStringLiteral("毁灭之道");}QString getId()const override{return"destruction";}};
class ShadowPath:public IMaouPath{public:ActionResult execute(Player& u,Character& t)override;StatBonus passiveBonus()const override{return{0,10,0,10,0};}QString getTitle()const override{return QStringLiteral("影之道");}QString getId()const override{return"shadow";}};
class ContractPath:public IMaouPath{public:ActionResult execute(Player& u,Character& t)override;StatBonus passiveBonus()const override{return{0,25,0,0,10};}QString getTitle()const override{return QStringLiteral("契约之道");}QString getId()const override{return"contract";}};
class ChaosPath:public IMaouPath{public:ActionResult execute(Player& u,Character& t)override;StatBonus passiveBonus()const override{return{10,10,4,4,4};}QString getTitle()const override{return QStringLiteral("混沌之道");}QString getId()const override{return"chaos";}};
class FallenKnightPath:public IMaouPath{public:ActionResult execute(Player& u,Character& t)override;StatBonus passiveBonus()const override{return{20,15,5,0,6};}QString getTitle()const override{return QStringLiteral("堕落圣骑士之道");}QString getId()const override{return"fallen";}};

// 工厂函数
std::unique_ptr<IMaouPath> createPathById(const QString& id);

#endif // CHARACTER_H
