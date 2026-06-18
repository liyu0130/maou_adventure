#include "StatusWidget.h"
#include "GameScene.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QFrame>
#include <QMessageBox>

static const char* STATUS_STYLE = R"(
QWidget{background-color:#101828;color:#f0e8d0;font-family:"Courier New","SimSun",monospace;font-size:26px;}
QLabel{color:#f0e8d0;background:transparent;}
QProgressBar{border-top:2px solid #102030;border-left:2px solid #102030;border-right:2px solid #304878;border-bottom:2px solid #304878;border-radius:0px;text-align:center;background-color:#080c18;font-size:23px;color:#f0e8d0;min-height:32px;}
QProgressBar::chunk{background-color:#389838;}
QPushButton{background-color:#182840;border-top:2px solid #4870b0;border-left:2px solid #4870b0;border-right:2px solid #182848;border-bottom:2px solid #182848;border-radius:0px;padding:6px 14px;color:#e0b060;font-size:22px;font-weight:bold;min-height:36px;}
QPushButton:hover{background-color:#284878;}
)";

StatusWidget::StatusWidget(Player* player, GameWorld* world, QWidget* parent):QWidget(parent),m_player(player),m_world(world){initUI();setWindowFlags(Qt::Dialog);setWindowTitle(QStringLiteral("◆ 魔王状态 ◆"));}

void StatusWidget::initUI(){
    setMinimumSize(580,800);setStyleSheet(STATUS_STYLE);auto* lay=new QVBoxLayout(this);lay->setSpacing(8);
    m_titleLabel=new QLabel(QStringLiteral("◆ 魔王状态 ◆"));m_titleLabel->setStyleSheet("font-size:32px;font-weight:bold;color:#e0b060;");m_titleLabel->setAlignment(Qt::AlignCenter);lay->addWidget(m_titleLabel);
    auto* line1=new QFrame();line1->setFrameShape(QFrame::HLine);line1->setStyleSheet("background-color:#304878;max-height:2px;");lay->addWidget(line1);
    auto* form=new QFormLayout();form->setSpacing(5);
    m_nameLabel=new QLabel(QStringLiteral("阿撒托尔"));m_nameLabel->setStyleSheet("font-weight:bold;font-size:26px;");
    m_titleTextLabel=new QLabel(QStringLiteral("失落魔王"));m_titleTextLabel->setStyleSheet("color:#e0b060;font-size:26px;");
    m_levelLabel=new QLabel("Lv.1");m_levelLabel->setStyleSheet("color:#68a0e0;font-size:25px;");
    m_expLabel=new QLabel("EXP: 0 / 100");m_goldLabel=new QLabel(QStringLiteral("金币：100"));m_goldLabel->setStyleSheet("color:#e0b060;font-size:25px;");
    form->addRow(QStringLiteral("姓名："),m_nameLabel);form->addRow(QStringLiteral("称号："),m_titleTextLabel);
    form->addRow(QStringLiteral("等级："),m_levelLabel);form->addRow(QStringLiteral("经验："),m_expLabel);
    form->addRow(QStringLiteral("金币："),m_goldLabel);lay->addLayout(form);
    auto* hpLay=new QHBoxLayout();auto*hl=new QLabel("HP");hl->setFixedWidth(50);hl->setStyleSheet("color:#60d060;font-weight:bold;font-size:25px;");
    m_hpBar=new QProgressBar();m_hpBar->setRange(0,150);m_hpBar->setValue(150);m_hpBar->setMinimumHeight(32);m_hpValue=new QLabel("150/150");m_hpValue->setStyleSheet("font-size:24px;");hpLay->addWidget(hl);hpLay->addWidget(m_hpBar);hpLay->addWidget(m_hpValue);lay->addLayout(hpLay);
    auto* mpLay=new QHBoxLayout();auto*ml=new QLabel("MP");ml->setFixedWidth(50);ml->setStyleSheet("color:#6090e0;font-weight:bold;font-size:25px;");
    m_mpBar=new QProgressBar();m_mpBar->setRange(0,60);m_mpBar->setValue(60);m_mpBar->setMinimumHeight(32);m_mpValue=new QLabel("60/60");m_mpValue->setStyleSheet("font-size:24px;");mpLay->addWidget(ml);mpLay->addWidget(m_mpBar);mpLay->addWidget(m_mpValue);lay->addLayout(mpLay);
    m_statsLabel=new QLabel(QStringLiteral("力量：18\n敏捷：12\n魔力：16"));m_statsLabel->setStyleSheet("font-size:24px;");lay->addWidget(m_statsLabel);
    auto* lineP=new QFrame();lineP->setFrameShape(QFrame::HLine);lineP->setStyleSheet("background-color:#304878;max-height:2px;");lay->addWidget(lineP);
    m_partyTitle=new QLabel(QStringLiteral("◆ 队伍（0/4） ◆"));m_partyTitle->setStyleSheet("font-size:26px;font-weight:bold;color:#68a0e0;");m_partyTitle->setAlignment(Qt::AlignCenter);lay->addWidget(m_partyTitle);
    m_partyList=new QLabel();m_partyList->setStyleSheet("font-size:22px;color:#c0d0f0;background-color:#0c1420;padding:6px;border:2px solid #304878;");m_partyList->setWordWrap(true);m_partyList->setMinimumHeight(30);lay->addWidget(m_partyList);
    auto* line2=new QFrame();line2->setFrameShape(QFrame::HLine);line2->setStyleSheet("background-color:#304878;max-height:2px;");lay->addWidget(line2);
    m_skillTitleLabel=new QLabel(QStringLiteral("◆ 职业技能 ◆"));m_skillTitleLabel->setStyleSheet("font-size:26px;font-weight:bold;color:#e0b060;");m_skillTitleLabel->setAlignment(Qt::AlignCenter);lay->addWidget(m_skillTitleLabel);
    m_skillNameLabel=new QLabel(QStringLiteral("尚未选择职业"));m_skillNameLabel->setStyleSheet("font-size:25px;font-weight:bold;color:#f0883e;");lay->addWidget(m_skillNameLabel);
    m_passiveLabel=new QLabel();m_passiveLabel->setStyleSheet("font-size:23px;color:#68a0e0;");m_passiveLabel->setWordWrap(true);lay->addWidget(m_passiveLabel);
    m_skillDescLabel=new QLabel();m_skillDescLabel->setStyleSheet("font-size:23px;background-color:#0c1420;padding:8px;border:2px solid #304878;");m_skillDescLabel->setWordWrap(true);lay->addWidget(m_skillDescLabel);
    lay->addStretch();m_closeBtn=new QPushButton(QStringLiteral("▼ 关闭 ▼"));connect(m_closeBtn,&QPushButton::clicked,this,&StatusWidget::onCloseClicked);lay->addWidget(m_closeBtn,0,Qt::AlignCenter);
}
void StatusWidget::showFullStatus(){updateStatus();show();raise();activateWindow();}
void StatusWidget::updateStatus(){
    if(!m_player){m_hpBar->setMaximum(150);m_hpBar->setValue(150);m_hpValue->setText("150/150");m_mpBar->setMaximum(60);m_mpBar->setValue(60);m_mpValue->setText("60/60");m_statsLabel->setText(QStringLiteral("力量：18\n敏捷：12\n魔力：16"));m_skillNameLabel->setText(QStringLiteral("尚未选择职业"));m_passiveLabel->clear();m_skillDescLabel->clear();m_partyList->clear();return;}
    m_nameLabel->setText(m_player->getName());m_titleTextLabel->setText(m_player->getTitle());m_levelLabel->setText(QString("Lv.%1").arg(m_player->getLevel()));m_expLabel->setText(QString("EXP:%1/%2").arg(m_player->getExp()).arg(m_player->getExpToNext()));m_goldLabel->setText(QStringLiteral("金币：%1").arg(m_player->getGold()));m_hpBar->setMaximum(m_player->getMaxHp());m_hpBar->setValue(m_player->getHp());m_hpValue->setText(QString("%1/%2").arg(m_player->getHp()).arg(m_player->getMaxHp()));m_mpBar->setMaximum(m_player->getMaxMp());m_mpBar->setValue(m_player->getMp());m_mpValue->setText(QString("%1/%2").arg(m_player->getMp()).arg(m_player->getMaxMp()));m_statsLabel->setText(QStringLiteral("力量：%1\n敏捷：%2\n魔力：%3").arg(m_player->getStrength()).arg(m_player->getAgility()).arg(m_player->getMagic()));QString pid=m_player->getPathId();if(pid=="destruction"){m_skillNameLabel->setText(QStringLiteral("【毁灭之道】崩界"));m_passiveLabel->setText(QStringLiteral("被动：HP+30 力量+8"));m_skillDescLabel->setText(QStringLiteral("特技「崩界」：力量×3 单体伤害，自伤8HP。"));}else if(pid=="shadow"){m_skillNameLabel->setText(QStringLiteral("【影之道】虚空步"));m_passiveLabel->setText(QStringLiteral("被动：MP+10 敏捷+10"));m_skillDescLabel->setText(QStringLiteral("特技「虚空步」：敏捷×2+15 暴击伤害。"));}else if(pid=="contract"){m_skillNameLabel->setText(QStringLiteral("【契约之道】万魔殿"));m_passiveLabel->setText(QStringLiteral("被动：MP+25 魔力+10"));m_skillDescLabel->setText(QStringLiteral("特技「万魔殿」：魔力×2+20 魔法伤害。"));}else if(pid=="chaos"){m_skillNameLabel->setText(QStringLiteral("【混沌之道】灾变骰子"));m_passiveLabel->setText(QStringLiteral("被动：全属性+4 HP+10 MP+10"));m_skillDescLabel->setText(QStringLiteral("特技「灾变骰子」：10~80 随机伤害。"));}else if(pid=="fallen"){m_skillNameLabel->setText(QStringLiteral("【堕落圣骑士之道】神圣反叛"));m_passiveLabel->setText(QStringLiteral("被动：HP+20 MP+15 力量+5 魔力+6"));m_skillDescLabel->setText(QStringLiteral("特技「神圣反叛」：力量+魔力+20 双属性伤害。"));}else{m_skillNameLabel->setText(QStringLiteral("尚未选择职业"));m_passiveLabel->clear();m_skillDescLabel->clear();}
    // 队友
    int cnt=0;QString pt;if(m_world){auto pty=m_world->getPartyMembers();cnt=pty.size();for(int i=0;i<cnt;i++){pt+=QString("  %1. %2  HP:%3/%4").arg(i+1).arg(pty[i]->getName()).arg(pty[i]->getHp()).arg(pty[i]->getMaxHp());}}
    int remain=4-cnt-1;if(remain<0)remain=0;
    m_partyTitle->setText(QStringLiteral("◆ 队伍（%1/4） 还可招募 %2 人 ◆").arg(cnt+1).arg(remain));
    if(pt.isEmpty())pt=QStringLiteral("  暂无队友。在NPC对话中邀请好感度≥60的角色入队。");
    pt+=QStringLiteral("\n\n◆ 退队：在下方点击对应按钮");
    m_partyList->setText(pt);
    // 退队按钮 — 删除旧的再建新的
    auto* vlay=static_cast<QVBoxLayout*>(layout());
    QList<QPushButton*> oldKicks;for(int i=0;i<vlay->count();i++){auto*w=vlay->itemAt(i)->widget();if(w&&w->objectName().startsWith("kick_"))oldKicks.append(static_cast<QPushButton*>(w));}for(auto*k:oldKicks){vlay->removeWidget(k);delete k;}
    if(m_world){auto pty=m_world->getPartyMembers();for(int i=0;i<pty.size();i++){auto*kb=new QPushButton(QStringLiteral("踢出 %1").arg(pty[i]->getName()));kb->setObjectName(QString("kick_%1").arg(i));kb->setStyleSheet("color:#f07060;font-size:20px;min-height:30px;");QString n=pty[i]->getName();connect(kb,&QPushButton::clicked,[this,n](){if(m_world&&QMessageBox::question(this,QStringLiteral("确认"),QStringLiteral("让 %1 离开队伍？").arg(n))==QMessageBox::Yes){m_world->removePartyMember(n);updateStatus();}});vlay->insertWidget(vlay->count()-1,kb);}}
}
void StatusWidget::onCloseClicked(){close();}
