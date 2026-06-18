#include "NPCChatDialog.h"
#include "ShopDialog.h"
#include "GameScene.h"
#include "jrpg_style.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QStringLiteral>
#include <QPixmap>
#include <QFile>
#include <QCoreApplication>

// NPC名称 → 图片文件名映射
static QString getNPCImagePath(const QString& npcName) {
    QString dir = QCoreApplication::applicationDirPath() + "/picture/npc/";
    if (npcName == QStringLiteral("莉莉丝"))     return dir + QStringLiteral("lilis.png");
    if (npcName == QStringLiteral("边境佣兵"))   return dir + QStringLiteral("soldier.png");
    if (npcName == QStringLiteral("沉默精灵"))   return dir + QStringLiteral("elf.png");
    if (npcName == QStringLiteral("沃尔夫"))     return dir + QStringLiteral("wolf.png");
    if (npcName == QStringLiteral("赛琳"))       return dir + QStringLiteral("seling.png");
    if (npcName == QStringLiteral("格伦"))       return dir + QStringLiteral("green.png");
    if (npcName == QStringLiteral("泽诺斯"))     return dir + QStringLiteral("zenos.png");
    return QString();
}

NPCChatDialog::NPCChatDialog(GameWorld* world, const QString& npcName, QWidget* parent)
    : QDialog(parent), m_world(world), m_npcName(npcName) {
    setWindowTitle(QStringLiteral("■ ") + npcName + QStringLiteral(" ■"));
    setMinimumSize(700, 600); setStyleSheet(JRPG_STYLE);
    auto* lay = new QVBoxLayout(this); lay->setSpacing(12);

    auto* title = new QLabel(QStringLiteral("◆ ") + npcName + QStringLiteral(" ◆"));
    title->setStyleSheet("font-size:30px;font-weight:bold;color:#e0b060;");
    title->setAlignment(Qt::AlignCenter); lay->addWidget(title);

    // NPC图片
    m_npcImage = new QLabel();
    m_npcImage->setAlignment(Qt::AlignCenter);
    m_npcImage->setFixedHeight(200);
    m_npcImage->setStyleSheet("background:transparent;");
    QString imgPath = getNPCImagePath(npcName);
    if(!imgPath.isEmpty() && QFile::exists(imgPath)){
        QPixmap pix(imgPath);
        if(!pix.isNull()){
            pix = pix.scaledToHeight(200, Qt::SmoothTransformation);
            m_npcImage->setPixmap(pix);
        }
    }
    lay->addWidget(m_npcImage);

    m_chatArea = new QTextEdit(); m_chatArea->setReadOnly(true);
    m_chatArea->setPlainText(m_world->talkToNPC(npcName)); lay->addWidget(m_chatArea);

    auto* btns1 = new QHBoxLayout();
    auto*b1=new QPushButton(QStringLiteral("随便聊聊")); auto*b2=new QPushButton(QStringLiteral("问问近况"));
    auto*b3=new QPushButton(QStringLiteral("吐槽一下"));
    for(auto*b:{b1,b2,b3})b->setMinimumHeight(44);
    connect(b1,&QPushButton::clicked,this,&NPCChatDialog::onChat1);
    connect(b2,&QPushButton::clicked,this,&NPCChatDialog::onChat2);
    connect(b3,&QPushButton::clicked,this,&NPCChatDialog::onChat3);
    btns1->addWidget(b1);btns1->addWidget(b2);btns1->addWidget(b3);lay->addLayout(btns1);

    auto* btns2 = new QHBoxLayout();
    m_shopBtn=new QPushButton(QStringLiteral("🛒 交易"));m_infoBtn=new QPushButton(QStringLiteral("📜 情报"));
    m_inviteBtn=new QPushButton(QStringLiteral("🤝 邀请入队"));auto*b9=new QPushButton(QStringLiteral("结束对话"));
    m_shopBtn->setStyleSheet("color:#60d060;font-size:26px;min-height:42px;");
    m_infoBtn->setStyleSheet("color:#f0883e;font-size:26px;min-height:42px;");
    m_inviteBtn->setStyleSheet("color:#68a0e0;font-size:26px;min-height:42px;");
    b9->setStyleSheet("color:#e0b060;font-weight:bold;font-size:26px;min-height:42px;");
    connect(m_shopBtn,&QPushButton::clicked,this,&NPCChatDialog::onShop);
    connect(m_infoBtn,&QPushButton::clicked,this,&NPCChatDialog::onInfo);
    connect(m_inviteBtn,&QPushButton::clicked,this,&NPCChatDialog::onInvite);
    connect(b9,&QPushButton::clicked,this,&NPCChatDialog::onEndChat);
    btns2->addWidget(m_shopBtn);btns2->addWidget(m_infoBtn);btns2->addWidget(m_inviteBtn);btns2->addWidget(b9);
    lay->addLayout(btns2);refreshButtons();
}
void NPCChatDialog::refreshButtons(){
    const NPC* npc = m_world ? m_world->getNPC(m_npcName) : nullptr;
    m_shopBtn->setVisible(npc && npc->hasShop());
    m_inviteBtn->setVisible(npc && npc->getAffinity() >= 60 && !m_world->isNpcInParty(m_npcName));
}
void NPCChatDialog::onChat1(){m_chatArea->append(m_world->chatWithNPC(m_npcName,1));refreshButtons();}
void NPCChatDialog::onChat2(){m_chatArea->append(m_world->chatWithNPC(m_npcName,2));refreshButtons();}
void NPCChatDialog::onChat3(){m_chatArea->append(m_world->chatWithNPC(m_npcName,3));refreshButtons();}
void NPCChatDialog::onShop(){ShopDialog shop(m_world,m_npcName,this);shop.exec();refreshButtons();}
void NPCChatDialog::onInfo(){m_chatArea->append(m_world->gatherInfo(m_npcName));refreshButtons();}
void NPCChatDialog::onInvite(){
    m_chatArea->append(QStringLiteral("\n你邀请 %1 加入你的队伍。").arg(m_npcName));
    int ret = QMessageBox::question(this, QStringLiteral("邀请入队"),
        QStringLiteral("是否邀请 %1 加入队伍？").arg(m_npcName), QMessageBox::Yes|QMessageBox::No);
    m_chatArea->append(m_world->inviteToParty(m_npcName,ret==QMessageBox::Yes));refreshButtons();
}
void NPCChatDialog::onEndChat(){
    m_chatArea->append(QStringLiteral("你结束了与 ")+m_npcName+QStringLiteral(" 的对话。"));accept();
}
