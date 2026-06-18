#include "GameScene.h"
#include <QRandomGenerator>
#include <QStringLiteral>

QVector<Enemy*> GameWorld::getEnemiesInCurrentScene(){QVector<Enemy*> r;QString id=getCurrentSceneId();for(auto& e:m_enemies)if(e.getLocation()==id&&e.isAlive())r.append(&e);return r;}

QString GameWorld::startBattle(int idx){
    auto enemies=getEnemiesInCurrentScene();if(idx<1||idx>enemies.size())return QStringLiteral("无效选择。\n");
    m_currentEnemy=enemies[idx-1];m_inBattle=true;m_playerDefending=m_enemyDefending=false;
    QString r;if(!m_currentEnemy->hasBeenEncountered()){r+="\n=== "+m_currentEnemy->getName()+" ===\n"+QStringLiteral("类型：")+m_currentEnemy->getEnemyType()+"\n"+m_currentEnemy->getDescription()+"\n";m_currentEnemy->markEncountered();}
    if(m_currentEnemy->getEnemyType()==QStringLiteral("Boss")){r+=QStringLiteral("检测到强敌，自动存档……\n");autoSave();}
    r+=QStringLiteral("战斗开始！\n");emit battleStarted(m_currentEnemy->getName());return r;
}
QString GameWorld::battleTurn(int action){
    if(!m_inBattle||!m_currentEnemy||!m_player)return"";QString r;bool escaped=false;
    if(action==1){int dmg=m_player->attack(*m_currentEnemy);r+=QStringLiteral("你造成 %1 点伤害。\n").arg(dmg);}
    else if(action==2){ActionResult ar=m_player->specialAction(*m_currentEnemy);r+=ar.message+"\n";}
    else if(action==3){m_playerDefending=true;r+=m_player->getName()+QStringLiteral(" 进入防御姿态。\n");}
    else if(action==5){if(m_player->getAgility()*3+QRandomGenerator::global()->bounded(20)>m_currentEnemy->getAgility()*2){r+=QStringLiteral("成功逃离！\n");escaped=true;m_inBattle=false;emit battleEnded(false,QStringLiteral("逃跑成功"));}else r+=QStringLiteral("逃跑失败！\n");}
    else r+=QStringLiteral("无效指令。\n");
    if(!m_currentEnemy->isAlive()){r+="\n=== 战斗胜利！击败了 "+m_currentEnemy->getName()+" ===\n";int exp=m_currentEnemy->getExpReward(),gold=m_currentEnemy->getGoldReward();m_player->addGold(gold);r+=QStringLiteral("获得 %1 金币，%2 经验。\n").arg(gold).arg(exp);int oldLv=m_player->getLevel();QString lvMsg=m_player->addExp(exp);if(!lvMsg.isEmpty()){r+=lvMsg;emit levelUp(m_player->getLevel());}m_inBattle=false;emit battleEnded(true,QStringLiteral("战斗胜利"));return r;}
    if(escaped)return r;
    EnemyAI ai=m_currentEnemy->decideAction();
    switch(ai){case EnemyAI::Attack:{int d=m_currentEnemy->attack(*m_player);if(m_playerDefending)d/=2;r+=m_currentEnemy->getName()+QStringLiteral(" 攻击，%1 伤害。\n").arg(d);break;}
    case EnemyAI::Defend:m_enemyDefending=true;r+=m_currentEnemy->getName()+QStringLiteral(" 进入防御。\n");break;
    case EnemyAI::Flee:if(QRandomGenerator::global()->bounded(100)<30){r+=m_currentEnemy->getName()+QStringLiteral(" 逃跑了！\n");m_currentEnemy->takeDamage(m_currentEnemy->getHp());m_inBattle=false;emit battleEnded(true,QStringLiteral("敌人逃跑"));}else r+=m_currentEnemy->getName()+QStringLiteral(" 逃跑失败。\n");break;
    case EnemyAI::Special:{int d=m_currentEnemy->getStrength()*2+m_currentEnemy->getMagic();if(m_playerDefending)d/=2;m_player->takeDamage(d);r+=m_currentEnemy->getName()+QStringLiteral(" 释放特殊技！%1 伤害！\n").arg(d);break;}}
    m_playerDefending=m_enemyDefending=false;
    if(!m_player->isAlive()){r+=QStringLiteral("\n你倒下了，但魔王的灵魂并未消散。\n");m_player->healFull();m_inBattle=false;emit battleEnded(false,QStringLiteral("战斗失败，灵魂未灭"));}
    return r;
}
