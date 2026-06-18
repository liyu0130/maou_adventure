#include "GameWidget.h"
#include "ScenePanel.h"
#include "GameDialogs.h"
#include "PathSelectDialog.h"
#include "NPCChatDialog.h"
#include "BattleDialog.h"
#include "jrpg_style.h"
#include <QKeyEvent>
#include <QScrollBar>
#include <QMessageBox>
#include <QApplication>
#include <QPixmap>
#include <QFile>
#include <QResizeEvent>
#include <QPainter>

GameWidget::GameWidget(QWidget* p):QWidget(p),m_refreshTimer(nullptr),m_musicManager(nullptr),m_day(1),m_hour(8),m_minute(0){
    initGameData();initUI();
    m_refreshTimer=new QTimer(this);connect(m_refreshTimer,&QTimer::timeout,this,&GameWidget::refreshUI);m_refreshTimer->start(100);
    m_musicManager=new MusicManager(this);if(m_musicManager)m_musicManager->playBGM("theme");
    refreshUI();GameDialogHelper::updateSceneBackground(this);GameDialogHelper::showNameInputDialog(this);
}
GameWidget::~GameWidget(){if(m_refreshTimer)m_refreshTimer->stop();}
void GameWidget::showNPCChatDialog(const QString& n){NPCChatDialog dlg(m_gameWorld.get(),n,this);dlg.exec();refreshUI();}

void GameWidget::initGameData(){
    m_gameWorld=std::make_unique<GameWorld>();m_statusWidget=std::make_unique<StatusWidget>(nullptr,m_gameWorld.get());m_currentLocation="ruins";
    connect(m_gameWorld.get(),&GameWorld::battleStarted,this,&GameWidget::onBattleStarted);
    connect(m_gameWorld.get(),&GameWorld::battleEnded,this,&GameWidget::onBattleEnded);
    connect(m_gameWorld.get(),&GameWorld::sceneChanged,this,&GameWidget::onSceneChanged);
    connect(m_gameWorld.get(),&GameWorld::levelUp,this,&GameWidget::onLevelUp);
}
void GameWidget::initUI(){
    setWindowTitle(QStringLiteral("逆鳞：魔王再临 - Dragon's Reversal"));resize(1360,980);setMinimumSize(1020,760);setStyleSheet(JRPG_STYLE);
    m_centralWidget=new QWidget(this);m_mainLayout=new QGridLayout(m_centralWidget);m_mainLayout->setSpacing(12);
    // 状态面板
    m_statusPanel=new QWidget();m_statusPanel->setMinimumWidth(240);m_statusLayout=new QVBoxLayout(m_statusPanel);m_statusLayout->setSpacing(10);
    m_titleLabel=new QLabel(QStringLiteral("◆ 魔王状态 ◆"));m_titleLabel->setStyleSheet("font-size:30px;font-weight:bold;color:#e0b060;");m_titleLabel->setAlignment(Qt::AlignCenter);m_statusLayout->addWidget(m_titleLabel);
    auto*div=new QLabel(QStringLiteral("━━━━━━━━━━━━━━"));div->setStyleSheet("color:#304878;font-size:25px;");div->setAlignment(Qt::AlignCenter);m_statusLayout->addWidget(div);
    m_nameLabel=new QLabel(QStringLiteral("姓名：阿撒托尔"));m_nameLabel->setStyleSheet("font-size:26px;font-weight:bold;");m_statusLayout->addWidget(m_nameLabel);
    m_titleTextLabel=new QLabel(QStringLiteral("称号：失落魔王"));m_titleTextLabel->setStyleSheet("font-size:25px;");m_statusLayout->addWidget(m_titleTextLabel);
    m_levelLabel=new QLabel(QStringLiteral("等级：1"));m_levelLabel->setStyleSheet("color:#68a0e0;font-size:25px;");m_statusLayout->addWidget(m_levelLabel);
    m_expLabel=new QLabel(QStringLiteral("EXP: 0 / 100"));m_expLabel->setStyleSheet("font-size:24px;");m_statusLayout->addWidget(m_expLabel);
    m_goldLabel=new QLabel(QStringLiteral("金币：100"));m_goldLabel->setStyleSheet("color:#e0b060;font-size:25px;font-weight:bold;");m_statusLayout->addWidget(m_goldLabel);
    auto* hpL=new QHBoxLayout();auto* hl=new QLabel("HP");hl->setFixedWidth(50);hl->setStyleSheet("color:#60d060;font-weight:bold;font-size:25px;");
    m_hpBar=new QProgressBar();m_hpBar->setRange(0,120);m_hpBar->setValue(120);m_hpBar->setMinimumHeight(32);m_hpValue=new QLabel("120/120");m_hpValue->setStyleSheet("font-size:24px;");
    hpL->addWidget(hl);hpL->addWidget(m_hpBar);hpL->addWidget(m_hpValue);m_statusLayout->addLayout(hpL);
    auto* mpL=new QHBoxLayout();auto* ml=new QLabel("MP");ml->setFixedWidth(50);ml->setStyleSheet("color:#6090e0;font-weight:bold;font-size:25px;");
    m_mpBar=new QProgressBar();m_mpBar->setRange(0,60);m_mpBar->setValue(60);m_mpBar->setMinimumHeight(32);m_mpValue=new QLabel("60/60");m_mpValue->setStyleSheet("font-size:24px;");
    mpL->addWidget(ml);mpL->addWidget(m_mpBar);mpL->addWidget(m_mpValue);m_statusLayout->addLayout(mpL);
    m_statsLabel=new QLabel(QStringLiteral("力量：18\n敏捷：12\n魔力：16"));m_statsLabel->setStyleSheet("font-size:24px;");m_statusLayout->addWidget(m_statsLabel);m_statusLayout->addStretch();
    m_mainLayout->addWidget(m_statusPanel,0,0,2,1);

    // 游戏主面板
    m_gamePanel = new ScenePanel();
    m_gameLayout = new QVBoxLayout(m_gamePanel); m_gameLayout->setSpacing(10);
    m_locationTitle = new QLabel(QStringLiteral("◆ 魔界废墟·焦痕荒原 ◆"));
    m_locationTitle->setStyleSheet("font-size:32px;font-weight:bold;color:#e0b060;background-color:rgba(16,24,40,170);padding:4px 12px;");
    m_gameLayout->addWidget(m_locationTitle);
    m_timeLabel = new QLabel(QStringLiteral("第1天  清晨"));
    m_timeLabel->setStyleSheet("color:#6890c0;font-size:26px;background-color:rgba(16,24,40,170);padding:2px 10px;");
    m_gameLayout->addWidget(m_timeLabel);
    m_descriptionArea = new QTextEdit(); m_descriptionArea->setReadOnly(true); m_descriptionArea->setMaximumHeight(120);
    m_descriptionArea->setPlainText(QStringLiteral("暗红色天空下，断裂的魔柱刺入焦土。你在废墟中醒来，力量几乎枯竭。"));
    m_gameLayout->addWidget(m_descriptionArea);
    m_storyHints = new QTextEdit(); m_storyHints->setReadOnly(true);
    m_storyHints->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    m_storyHints->setMinimumHeight(80); m_gameLayout->addWidget(m_storyHints);
    m_logArea = new QTextEdit(); m_logArea->setReadOnly(true);
    m_logArea->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding); m_gameLayout->addWidget(m_logArea);
    m_mainLayout->addWidget(m_gamePanel, 0, 1, 2, 2);
    GameDialogHelper::applySemiTransparentTextAreas(this);

    // 控制面板
    m_controlPanel=new QWidget();m_controlPanel->setMinimumWidth(190);m_controlLayout=new QVBoxLayout(m_controlPanel);m_controlLayout->setSpacing(10);
    m_moveBtn=new QPushButton(QStringLiteral("▶ 移　动"));m_talkBtn=new QPushButton(QStringLiteral("▶ 交　谈"));m_investigateBtn=new QPushButton(QStringLiteral("🔍 调　查"));
    m_battleBtn=new QPushButton(QStringLiteral("⚔ 战　斗"));m_useItemBtn=new QPushButton(QStringLiteral("🎒 背　包"));m_skillBtn=new QPushButton(QStringLiteral("★ 技能/状态"));
    m_saveBtn=new QPushButton(QStringLiteral("💾 存　档"));m_loadBtn=new QPushButton(QStringLiteral("📂 读　档"));
    m_settingsBtn=new QPushButton(QStringLiteral("⚙ 设　置"));m_menuBtn=new QPushButton(QStringLiteral("🏠 菜　单"));
    QList<QPushButton*> btns={m_moveBtn,m_talkBtn,m_investigateBtn,m_battleBtn,m_useItemBtn,m_skillBtn,m_saveBtn,m_loadBtn,m_settingsBtn,m_menuBtn};
    for(auto*b:btns){b->setMinimumHeight(46);b->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);m_controlLayout->addWidget(b);}
    connect(m_moveBtn,&QPushButton::clicked,this,&GameWidget::onMoveClicked);
    connect(m_talkBtn,&QPushButton::clicked,this,&GameWidget::onTalkClicked);
    connect(m_investigateBtn,&QPushButton::clicked,this,&GameWidget::onInvestigateClicked);
    connect(m_battleBtn,&QPushButton::clicked,this,&GameWidget::onBattleClicked);
    connect(m_useItemBtn,&QPushButton::clicked,this,&GameWidget::onUseItemClicked);
    connect(m_skillBtn,&QPushButton::clicked,this,&GameWidget::onSkillClicked);
    connect(m_saveBtn,&QPushButton::clicked,this,&GameWidget::onSaveClicked);
    connect(m_loadBtn,&QPushButton::clicked,this,&GameWidget::onLoadClicked);
    connect(m_settingsBtn,&QPushButton::clicked,this,&GameWidget::onSettingsClicked);
    connect(m_menuBtn,&QPushButton::clicked,this,&GameWidget::onGameMenuClicked);
    m_controlLayout->addStretch();m_mainLayout->addWidget(m_controlPanel,0,3,2,1);
    // 快捷面板
    m_quickPanel=new QWidget();m_quickLayout=new QHBoxLayout(m_quickPanel);m_quickLayout->setSpacing(10);
    m_locationList=new QListWidget();m_locationList->addItems({QStringLiteral("魔界废墟"),QStringLiteral("哀哭森林"),QStringLiteral("腐化矿洞"),QStringLiteral("边境小镇"),QStringLiteral("圣王城堡")});m_locationList->setMaximumHeight(100);
    m_npcList=new QListWidget();m_npcList->setMaximumHeight(100);
    connect(m_locationList,&QListWidget::itemClicked,[this](QListWidgetItem* it){onLocationSelected(it->text());});
    connect(m_npcList,&QListWidget::itemClicked,[this](QListWidgetItem* it){onNPCSelected(it->text());});
    auto*ll=new QLabel(QStringLiteral("◆ 地点："));ll->setStyleSheet("color:#e0b060;font-size:26px;");
    auto*nl=new QLabel(QStringLiteral("◆ NPC："));nl->setStyleSheet("color:#e0b060;font-size:26px;");
    m_quickLayout->addWidget(ll);m_quickLayout->addWidget(m_locationList);m_quickLayout->addWidget(nl);m_quickLayout->addWidget(m_npcList);
    m_mainLayout->addWidget(m_quickPanel,2,0,1,4);
    // 命令面板
    auto* cmdP=new QWidget();auto* cmdL=new QHBoxLayout(cmdP);cmdL->setSpacing(8);
    auto*cl=new QLabel(QStringLiteral("▶ 命令："));cl->setStyleSheet("color:#e0b060;font-size:26px;font-weight:bold;");
    m_commandInput=new QLineEdit();m_commandInput->setMinimumHeight(42);m_commandInput->setPlaceholderText(QStringLiteral("输入命令…"));
    m_commandBtn=new QPushButton(QStringLiteral("执行"));m_commandBtn->setStyleSheet("color:#e0b060;font-size:26px;min-height:42px;min-width:80px;");
    connect(m_commandBtn,&QPushButton::clicked,this,&GameWidget::onCommandEntered);
    connect(m_commandInput,&QLineEdit::returnPressed,this,&GameWidget::onCommandEntered);
    cmdL->addWidget(cl);cmdL->addWidget(m_commandInput);cmdL->addWidget(m_commandBtn);m_mainLayout->addWidget(cmdP,3,0,1,4);
    // 布局比例
    m_mainLayout->setColumnStretch(0,2);m_mainLayout->setColumnStretch(1,5);m_mainLayout->setColumnStretch(2,2);m_mainLayout->setColumnStretch(3,0);
    m_mainLayout->setRowStretch(0,1);m_mainLayout->setRowStretch(1,1);m_mainLayout->setRowStretch(2,0);m_mainLayout->setRowStretch(3,0);
    m_centralWidget->setLayout(m_mainLayout);auto*ol=new QVBoxLayout(this);ol->setContentsMargins(0,0,0,0);ol->addWidget(m_centralWidget);
    appendLog(QStringLiteral("◆ 《逆鳞：魔王再临》 ◆"),"#e0b060");appendLog(QStringLiteral("欢迎回来，魔王大人。"));
}
// 按钮槽
void GameWidget::keyPressEvent(QKeyEvent*e){
    if(e->key()==Qt::Key_Return||e->key()==Qt::Key_Enter){if(m_npcList->currentItem())onNPCSelected(m_npcList->currentItem()->text());else QWidget::keyPressEvent(e);return;}
    if(m_commandInput&&m_commandInput->hasFocus()){QWidget::keyPressEvent(e);return;}
    switch(e->key()){case Qt::Key_I:onUseItemClicked();break;case Qt::Key_K:onSkillClicked();break;case Qt::Key_L:onSaveClicked();break;case Qt::Key_Q:onGameMenuClicked();break;case Qt::Key_B:onBattleClicked();break;default:QWidget::keyPressEvent(e);}}
void GameWidget::resizeEvent(QResizeEvent* event){QWidget::resizeEvent(event);GameDialogHelper::updateSceneBackground(this);}
void GameWidget::onMoveClicked(){appendLog(QStringLiteral("◆ 请从下方列表选择要移动的地点。"));}
void GameWidget::onTalkClicked(){appendLog(QStringLiteral("◆ 请从下方列表选择要交谈的NPC。"));}
void GameWidget::onInvestigateClicked(){appendLog(m_gameWorld->investigate());refreshUI();}
void GameWidget::onBattleClicked(){GameDialogHelper::showBattleDialog(this);}
void GameWidget::onUseItemClicked(){GameDialogHelper::showInventoryDialog(this);}
void GameWidget::onSkillClicked(){if(m_statusWidget){m_statusWidget->setPlayer(m_gameWorld->getPlayer());m_statusWidget->showFullStatus();}}
void GameWidget::onSaveClicked(){m_gameWorld->manualSave("1");appendLog(QStringLiteral("◆ 已存档到槽位 1。"));}
void GameWidget::onLoadClicked(){if(m_gameWorld->loadGame("1")){appendLog(QStringLiteral("◆ 已读取槽位 1。"));refreshUI();}else appendLog(QStringLiteral("◆ 读档失败。"));}
void GameWidget::onLevelUp(int lv){QMessageBox::information(this,QStringLiteral("等级提升！"),QStringLiteral("═══════════════\n  ★ 等级提升！ ★\n  你现在是 Lv.%1\n  HP上限+10  MP上限+5\n  力量+2  敏捷+1  魔力+2\n═══════════════").arg(lv));}
void GameWidget::onSettingsClicked(){appendLog(QStringLiteral("【设置】\n  音量:70%\n  音效:开启\n  BGM:开启"));}
void GameWidget::onGameMenuClicked(){
    QString ending=m_gameWorld->checkEnding();
    if(m_gameWorld->canTriggerEnding()&&!ending.contains(QStringLiteral("还没准备好"))){
        if(QMessageBox::question(this,QStringLiteral("最终决战"),ending+QStringLiteral("\n\n是否进入结局？"),QMessageBox::Yes|QMessageBox::No)==QMessageBox::Yes){
            QString r=m_gameWorld->handleSpecialCommand(QStringLiteral("决战"));appendLog(r,"#e0b060");GameDialogHelper::showEndingAndQuit(this,r);
        }return;}
    QString info=m_gameWorld->showInventory()+QStringLiteral("\n")+m_gameWorld->describeCurrentScene()+QStringLiteral("\n\n是否返回主菜单？");
    if(QMessageBox::question(this,QStringLiteral("游戏菜单"),info,QMessageBox::Yes|QMessageBox::No)==QMessageBox::Yes)close();
}
void GameWidget::onCommandEntered(){
    QString cmd=m_commandInput->text().trimmed();if(cmd.isEmpty())return;m_commandInput->clear();
    QString r=m_gameWorld->handleSpecialCommand(cmd);
    if(!r.isEmpty()&&r!=QStringLiteral("未知命令。")){
        appendLog(r,"#e0b060");refreshUI();
        if(cmd==QStringLiteral("决战")&&r.contains(QStringLiteral("════")))GameDialogHelper::showEndingAndQuit(this,r);
        return;}
    if(cmd==QStringLiteral("调查"))onInvestigateClicked();else if(cmd==QStringLiteral("战斗"))onBattleClicked();
    else if(cmd==QStringLiteral("背包"))onUseItemClicked();else if(cmd==QStringLiteral("状态"))onSkillClicked();
    else if(cmd.startsWith(QStringLiteral("交谈 ")))onNPCSelected(cmd.mid(3));
    else if(cmd.startsWith(QStringLiteral("使用 "))){appendLog(m_gameWorld->useInventoryItem(cmd.mid(3)));refreshUI();}
    else if(cmd.startsWith(QStringLiteral("装备 "))){appendLog(m_gameWorld->equipItem(cmd.mid(3)));refreshUI();}
    else if(cmd==QStringLiteral("查看")){appendLog(m_gameWorld->describeCurrentScene());appendLog(QStringLiteral("\n◆ 可用命令：\n")+m_gameWorld->getAvailableCommands(),"#e0b060");}
    else appendLog(QStringLiteral("未知命令。输入 查看 获取可用命令列表。"),"#f0883e");
}
void GameWidget::onLocationSelected(const QString& loc){
    QMap<QString,QString> m={{"魔界废墟","ruins"},{"哀哭森林","forest"},{"腐化矿洞","mine"},{"边境小镇","town"},{"圣王城堡","castle"}};
    if(!m.contains(loc))return;m_currentLocation=m[loc];advanceTime();
    QString sid=m[loc];if(m_gameWorld->changeScene(sid)){m_locationTitle->setText(QStringLiteral("◆ ")+m_gameWorld->getCurrentSceneName()+QStringLiteral(" ◆"));
    m_descriptionArea->setPlainText(m_gameWorld->getCurrentSceneDescription());appendLog(QStringLiteral("你进入了：")+m_gameWorld->getCurrentSceneName());
    QString pt=m_gameWorld->getPlotText(sid);if(!pt.isEmpty())appendLog(pt,"#f0883e");
    appendLog(m_gameWorld->describeCurrentScene());if(m_musicManager)m_musicManager->playBGM(m[loc],true);updateLocationDisplay();GameDialogHelper::updateSceneBackground(this);refreshUI();}
}
void GameWidget::onNPCSelected(const QString& name){
    appendLog(m_gameWorld->talkToNPC(name));auto npcs=m_gameWorld->getNPCsInCurrentScene();
    if(npcs.contains(name)){showNPCChatDialog(name);updateLocationDisplay();QString um=m_gameWorld->checkTownUnlock();
    if(!um.isEmpty()){appendLog(um,"#e0b060");appendLog(QStringLiteral("◆ 可用命令：")+m_gameWorld->getAvailableCommands(),"#e0b060");}}
}
void GameWidget::advanceTime(){m_minute+=15;if(m_minute>=60){m_minute=0;m_hour++;if(m_hour>=24){m_hour=0;m_day++;}}
    QString ts;if(m_hour>=6&&m_hour<12)ts=QStringLiteral("清晨");else if(m_hour>=12&&m_hour<18)ts=QStringLiteral("下午");else if(m_hour>=18&&m_hour<22)ts=QStringLiteral("黄昏");else ts=QStringLiteral("夜晚");
    m_timeLabel->setText(QStringLiteral("第%1天  %2  %3:%4").arg(m_day).arg(ts).arg(m_hour,2,10,QChar('0')).arg(m_minute,2,10,QChar('0')));}
void GameWidget::refreshUI(){updateStatusDisplay();updateButtons();updateCommandHint();if(m_storyHints)m_storyHints->setPlainText(m_gameWorld->getStoryHints());}
void GameWidget::updateCommandHint(){if(!m_gameWorld||!m_commandInput)return;QStringList sl;for(auto&l:m_gameWorld->getAvailableCommands().split('\n')){if(l.trimmed().startsWith(QStringLiteral("◆")))sl.append(l.trimmed());}
    m_commandInput->setPlaceholderText(sl.isEmpty()?QStringLiteral("输入命令…（调查 / 战斗 / 查看 等）"):QStringLiteral("输入命令… ")+sl.join("  "));}
void GameWidget::updateStatusDisplay(){Player* p=m_gameWorld->getPlayer();if(!p)return;
    m_nameLabel->setText(QStringLiteral("姓名：")+p->getName());m_titleTextLabel->setText(QStringLiteral("称号：")+p->getTitle());m_levelLabel->setText(QStringLiteral("等级：%1").arg(p->getLevel()));
    m_expLabel->setText(QString("EXP:%1/%2").arg(p->getExp()).arg(p->getExpToNext()));m_goldLabel->setText(QStringLiteral("金币：%1").arg(p->getGold()));
    m_hpBar->setMaximum(p->getMaxHp());m_hpBar->setValue(p->getHp());m_hpValue->setText(QString("%1/%2").arg(p->getHp()).arg(p->getMaxHp()));
    m_mpBar->setMaximum(p->getMaxMp());m_mpBar->setValue(p->getMp());m_mpValue->setText(QString("%1/%2").arg(p->getMp()).arg(p->getMaxMp()));
    m_statsLabel->setText(QStringLiteral("力量：%1\n敏捷：%2\n魔力：%3").arg(p->getStrength()).arg(p->getAgility()).arg(p->getMagic()));}
void GameWidget::updateLocationDisplay(){m_locationTitle->setText(QStringLiteral("◆ ")+m_gameWorld->getCurrentSceneName()+QStringLiteral(" ◆"));
    m_descriptionArea->setPlainText(m_gameWorld->getCurrentSceneDescription());m_npcList->clear();for(auto&n:m_gameWorld->getNPCsInCurrentScene())m_npcList->addItem(n);}
void GameWidget::updateButtons(){bool c=m_gameWorld->isInBattle();m_moveBtn->setEnabled(!c);m_talkBtn->setEnabled(!c);m_investigateBtn->setEnabled(!c);m_battleBtn->setEnabled(!c);}
void GameWidget::appendLog(const QString& t,const QString& c){QString txt=t.toHtmlEscaped();txt.replace("\n","<br>");m_logArea->append(QString("<font color='%1'>%2</font>").arg(c).arg(txt));if(auto*b=m_logArea->verticalScrollBar())b->setValue(b->maximum());}
void GameWidget::onBattleStarted(const QString& n){appendLog(QStringLiteral("⚔ 与 ")+n+QStringLiteral(" 的战斗开始！"),"#f0883e");}
void GameWidget::onBattleEnded(bool v,const QString& m){appendLog(v?QStringLiteral("★ 胜利！"):QStringLiteral("† ")+m,v?"#60d060":"#f85149");}
void GameWidget::onSceneChanged(const QString& id){m_currentLocation=id;if(m_musicManager)m_musicManager->playBGM(id,true);GameDialogHelper::updateSceneBackground(this);}


