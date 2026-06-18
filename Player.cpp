#include "Character.h"

Player::Player(const QString& name):Character(name,120,60,18,12,16),m_exp(0),m_gold(100),m_path(nullptr){}
void Player::choosePath(std::unique_ptr<IMaouPath> p){m_path=std::move(p);addBonus(m_path->passiveBonus());}
ActionResult Player::specialAction(Character& t){if(!m_path)return{false,QStringLiteral("你尚未选择魔王之道。")};return m_path->execute(*this,t);}
QString Player::getTitle()const{return m_path?m_path->getTitle():QStringLiteral("失落魔王");}
QString Player::getPathId()const{return m_path?m_path->getId():"none";}
QString Player::addExp(int a){int old=m_level;m_exp+=a;QString msg;while(m_exp>=getExpToNext()){m_exp-=getExpToNext();m_level++;m_maxHp+=10;m_maxMp+=5;m_hp=m_maxHp;m_mp=m_maxMp;m_strength+=2;m_agility+=1;m_magic+=2;msg+=QStringLiteral("=== 等级提升！Lv.%1 ===\nHP上限+10 MP上限+5 力量+2 敏捷+1 魔力+2\n\n").arg(m_level);}if(m_level>old&&msg.isEmpty())msg=QStringLiteral("=== 等级提升！Lv.%1 ===\n").arg(m_level);return msg;}

bool Player::useItem(const QString& n){Item* it=m_inventory.find(n);if(!it)return false;if(it->getType()!="consumable")return false;it->use(*this);m_inventory.remove(n);return true;}
static Equipment*& slotRef(Equipment*& w,Equipment*& a,Equipment*& acc,const QString& s){if(s==QStringLiteral("武器"))return w;if(s==QStringLiteral("防具"))return a;return acc;}
bool Player::equipItem(Equipment* eq){if(!eq)return false;QString s=eq->getSlot();Equipment*& sr=slotRef(m_weaponSlot,m_armorSlot,m_accessorySlot,s);if(sr)addBonus({-sr->getBonus().hp,-sr->getBonus().mp,-sr->getBonus().strength,-sr->getBonus().agility,-sr->getBonus().magic});sr=eq;addBonus(eq->getBonus());return true;}
bool Player::unequipItem(const QString& s){Equipment*& sr=slotRef(m_weaponSlot,m_armorSlot,m_accessorySlot,s);if(!sr)return false;addBonus({-sr->getBonus().hp,-sr->getBonus().mp,-sr->getBonus().strength,-sr->getBonus().agility,-sr->getBonus().magic});sr=nullptr;return true;}
bool Player::isEquipped(const QString& n)const{return(m_weaponSlot&&m_weaponSlot->getName()==n)||(m_armorSlot&&m_armorSlot->getName()==n)||(m_accessorySlot&&m_accessorySlot->getName()==n);}
