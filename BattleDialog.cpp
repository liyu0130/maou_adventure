#include "BattleDialog.h"
#include "GameScene.h"
#include "jrpg_style.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QStringLiteral>
#include <QPixmap>
#include <QFile>
#include <QGraphicsOpacityEffect>
#include <QCoreApplication>
#include <QDir>

// 暗红/暗蓝样式
#define BAR_RED "QProgressBar{border:2px solid #602020;background:#200808;font-size:18px;text-align:center;color:#f0e8d0;}QProgressBar::chunk{background:#d03030;}"
#define BAR_BLUE "QProgressBar{border:2px solid #202060;background:#080820;font-size:18px;text-align:center;color:#f0e8d0;}QProgressBar::chunk{background:#3060d0;}"

// 怪物名称 → 图片文件名映射
static QString getMonsterImagePath(const QString& enemyName) {
    QString dir = QCoreApplication::applicationDirPath() + "/picture/monster/";
    if (enemyName == QStringLiteral("焦痕史莱姆"))       return dir + QStringLiteral("Slime.png");
    if (enemyName == QStringLiteral("废墟魔像"))         return dir + QStringLiteral("Golem.png");
    if (enemyName == QStringLiteral("腐蚀树精"))         return dir + QStringLiteral("shujing.png");
    if (enemyName == QStringLiteral("精灵怨灵"))         return dir + QStringLiteral("Ghost.png");
    if (enemyName == QStringLiteral("森林古龙"))         return dir + QStringLiteral("dragon.png");
    if (enemyName == QStringLiteral("矿洞蜘蛛"))         return dir + QStringLiteral("spider.png");
    if (enemyName == QStringLiteral("封印守卫"))         return dir + QStringLiteral("Mine Guard.png");
    if (enemyName == QStringLiteral("圣殿骑士"))         return dir + QStringLiteral("Knight.png");
    if (enemyName == QStringLiteral("阿尔特留斯幻影"))   return dir + QStringLiteral("Warrior Phantom.png");
    return QString();
}

BattleDialog::BattleDialog(GameWorld* world, QWidget* parent) : QDialog(parent), m_world(world) {
    setWindowTitle(QStringLiteral("⚔ 战斗 ⚔"));setMinimumSize(720,580);setStyleSheet(JRPG_STYLE);
    auto* lay = new QVBoxLayout(this); lay->setSpacing(6);

    // 玩家HP
    auto* plrLay = new QHBoxLayout();
    auto* plrLbl = new QLabel(QStringLiteral("▶ 你")); plrLbl->setStyleSheet("color:#e0b060;font-weight:bold;font-size:26px;");
    auto* hpL = new QLabel("HP"); hpL->setStyleSheet("color:#f05050;font-weight:bold;font-size:22px;");
    m_hpBar = new QProgressBar(); m_hpBar->setMinimumHeight(28); m_hpBar->setStyleSheet(BAR_RED);
    m_hpVal = new QLabel(); m_hpVal->setStyleSheet("font-size:20px;color:#f0e8d0;");
    auto* mpL = new QLabel("MP"); mpL->setStyleSheet("color:#5080f0;font-weight:bold;font-size:22px;");
    m_mpBar = new QProgressBar(); m_mpBar->setMinimumHeight(28); m_mpBar->setStyleSheet(BAR_BLUE);
    m_mpVal = new QLabel(); m_mpVal->setStyleSheet("font-size:20px;color:#f0e8d0;");
    plrLay->addWidget(plrLbl); plrLay->addWidget(hpL); plrLay->addWidget(m_hpBar); plrLay->addWidget(m_hpVal);
    plrLay->addWidget(mpL); plrLay->addWidget(m_mpBar); plrLay->addWidget(m_mpVal); lay->addLayout(plrLay);

    // 怪物图片
    m_enemyImage = new QLabel();
    m_enemyImage->setAlignment(Qt::AlignCenter);
    m_enemyImage->setFixedHeight(180);
    m_enemyImage->setStyleSheet("background:transparent;");
    lay->addWidget(m_enemyImage);

    // 敌人HP
    auto* eneLay = new QHBoxLayout();
    m_enemyName = new QLabel(); m_enemyName->setStyleSheet("color:#f0883e;font-weight:bold;font-size:26px;");
    auto* ehL = new QLabel("HP"); ehL->setStyleSheet("color:#f05050;font-weight:bold;font-size:22px;");
    m_enemyHpBar = new QProgressBar(); m_enemyHpBar->setMinimumHeight(28); m_enemyHpBar->setStyleSheet(BAR_RED);
    m_enemyHpVal = new QLabel(); m_enemyHpVal->setStyleSheet("font-size:20px;color:#f0e8d0;");
    eneLay->addWidget(m_enemyName); eneLay->addWidget(ehL); eneLay->addWidget(m_enemyHpBar); eneLay->addWidget(m_enemyHpVal); lay->addLayout(eneLay);

    // 战斗日志
    m_logArea = new QTextEdit(); m_logArea->setReadOnly(true);
    m_logArea->setStyleSheet("font-size:24px;font-family:'Courier New','SimSun',monospace;background-color:#0c1420;");
    lay->addWidget(m_logArea);

    // 按钮
    auto* btns1 = new QHBoxLayout(); auto* btns2 = new QHBoxLayout();
    m_attackBtn=new QPushButton(QStringLiteral("▶ 攻击"));m_specialBtn=new QPushButton(QStringLiteral("★ 特技"));
    m_defendBtn=new QPushButton(QStringLiteral("🛡 防御"));
    for(auto*b:{m_attackBtn,m_specialBtn,m_defendBtn})b->setMinimumHeight(44);
    connect(m_attackBtn,&QPushButton::clicked,this,&BattleDialog::onAttack);
    connect(m_specialBtn,&QPushButton::clicked,this,&BattleDialog::onSpecial);
    connect(m_defendBtn,&QPushButton::clicked,this,&BattleDialog::onDefend);
    btns1->addWidget(m_attackBtn);btns1->addWidget(m_specialBtn);btns1->addWidget(m_defendBtn);lay->addLayout(btns1);
    m_itemBtn=new QPushButton(QStringLiteral("🎒 物品"));m_escapeBtn=new QPushButton(QStringLiteral("⇥ 逃跑"));
    m_itemBtn->setMinimumHeight(44);m_escapeBtn->setMinimumHeight(44);
    connect(m_itemBtn,&QPushButton::clicked,this,&BattleDialog::onItem);
    connect(m_escapeBtn,&QPushButton::clicked,this,&BattleDialog::onEscape);
    btns2->addWidget(m_itemBtn);btns2->addWidget(m_escapeBtn);lay->addLayout(btns2);

    m_logArea->setPlainText(QStringLiteral("战斗开始！\n"));
    updateBars();
}
void BattleDialog::updateBars(){
    if(!m_world)return;
    Player* p=m_world->getPlayer();
    if(p){m_hpBar->setMaximum(p->getMaxHp());m_hpBar->setValue(p->getHp());m_hpVal->setText(QString("%1/%2").arg(p->getHp()).arg(p->getMaxHp()));
        m_mpBar->setMaximum(p->getMaxMp());m_mpBar->setValue(p->getMp());m_mpVal->setText(QString("%1/%2").arg(p->getMp()).arg(p->getMaxMp()));}
    Enemy* e=m_world->getCurrentEnemy();
    if(e&&e->isAlive()){m_enemyName->setText(QStringLiteral("▶ %1").arg(e->getName()));m_enemyHpBar->setMaximum(e->getMaxHp());m_enemyHpBar->setValue(e->getHp());m_enemyHpVal->setText(QString("%1/%2").arg(e->getHp()).arg(e->getMaxHp()));
        // 加载怪物图片
        QString imgPath = getMonsterImagePath(e->getName());
        if(!imgPath.isEmpty() && QFile::exists(imgPath)){
            QPixmap pix(imgPath);
            if(!pix.isNull()){
                pix = pix.scaledToHeight(180, Qt::SmoothTransformation);
                m_enemyImage->setPixmap(pix);
                m_enemyImage->setVisible(true);
            } else m_enemyImage->setVisible(false);
        } else m_enemyImage->setVisible(false);
    }
    if(!m_world->isInBattle()){m_attackBtn->setEnabled(false);m_specialBtn->setEnabled(false);m_defendBtn->setEnabled(false);m_itemBtn->setEnabled(false);m_escapeBtn->setEnabled(false);}
}
void BattleDialog::onAttack(){if(m_world){m_logArea->append(m_world->battleTurn(1));updateBars();}}
void BattleDialog::onSpecial(){if(m_world){m_logArea->append(m_world->battleTurn(2));updateBars();}}
void BattleDialog::onDefend(){if(m_world){m_logArea->append(m_world->battleTurn(3));updateBars();}}
void BattleDialog::onEscape(){if(m_world){m_logArea->append(m_world->battleTurn(5));updateBars();}}
void BattleDialog::onItem(){
    if(!m_world||!m_world->getPlayer())return;
    bool ok;QString n=QInputDialog::getText(this,QStringLiteral("使用物品"),
        m_world->getPlayer()->getInventory().print()+QStringLiteral("\n输入要使用的物品名："),
        QLineEdit::Normal,"",&ok);
    if(ok&&!n.isEmpty()){m_logArea->append(m_world->useInventoryItem(n));updateBars();}
}
