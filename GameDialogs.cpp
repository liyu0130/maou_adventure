#include "GameDialogs.h"
#include "GameWidget.h"
#include "GameScene.h"
#include "PathSelectDialog.h"
#include "NPCChatDialog.h"
#include "BattleDialog.h"
#include "jrpg_style.h"
#include <QtCore>
#include <QtWidgets>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QListWidget>
#include <QDialog>
#include <QMessageBox>
#include <QApplication>
#include <QTimer>
#include <QPixmap>
#include <QFile>
#include <QObject>
#include "ScenePanel.h"

void GameDialogHelper::showNameInputDialog(GameWidget* w) {
    QDialog dlg(w); dlg.setWindowTitle(QStringLiteral("《 逆鳞：魔王再临 》")); dlg.setMinimumSize(560,300);
    dlg.setStyleSheet(JRPG_STYLE); auto* lay=new QVBoxLayout(&dlg);
    auto* lbl=new QLabel(QStringLiteral("◆  请输入你的魔王之名  ◆"));
    lbl->setStyleSheet("font-size:28px;color:#e0b060;font-weight:bold;"); lbl->setAlignment(Qt::AlignCenter);
    auto* edt=new QLineEdit(QStringLiteral("阿撒托尔")); edt->setStyleSheet("font-size:26px;");
    auto* ok=new QPushButton(QStringLiteral("▼ 确认 ▼"));
    ok->setStyleSheet("color:#e0b060;font-weight:bold;font-size:28px;min-height:48px;");
    lay->addWidget(lbl); lay->addWidget(edt); lay->addWidget(ok);
    QObject::connect(ok,&QPushButton::clicked,&dlg,&QDialog::accept);
    if(dlg.exec()==QDialog::Accepted){
        QString n=edt->text().trimmed(); if(n.isEmpty()) n=QStringLiteral("阿撒托尔");
        w->m_gameWorld->initGame(n); w->m_gameStarted=true;
        showPathSelectDialog(w);
    }
}

void GameDialogHelper::showPathSelectDialog(GameWidget* w) {
    PathSelectDialog dlg(w);
    if(dlg.exec()==QDialog::Accepted){
        w->m_gameWorld->choosePath(dlg.getSelectedPath());
        Player* p=w->m_gameWorld->getPlayer();
        if(w->m_statusWidget) w->m_statusWidget->setPlayer(p);
        if(p) w->appendLog(QStringLiteral("◆ 你踏上了：")+p->getTitle(),"#e0b060");
        w->appendLog(QStringLiteral(""),"");
        w->appendLog(QStringLiteral("╔══════════════════════════╗"),"#4870b0");
        w->appendLog(QStringLiteral("║  那一日，魔王败了。         ║"));
        w->appendLog(QStringLiteral("║  勇者阿尔特留斯的圣剑    ║"));
        w->appendLog(QStringLiteral("║  刺穿了你的胸膛……          ║"));
        w->appendLog(QStringLiteral("║  从破碎王座上起身，      ║"));
        w->appendLog(QStringLiteral("║  燃烧在你眼中的            ║"));
        w->appendLog(QStringLiteral("║  不是绝望，而是复仇。    ║"));
        w->appendLog(QStringLiteral("╚══════════════════════════╝"),"#4870b0");
        w->appendLog(QStringLiteral(""),"");
        QString pt=w->m_gameWorld->getPlotText(w->m_gameWorld->getCurrentSceneId());
        if(!pt.isEmpty()) w->appendLog(pt,"#f0883e");
        w->appendLog(w->m_gameWorld->describeCurrentScene());
        w->appendLog(QStringLiteral(""),"");
        w->appendLog(QStringLiteral("◆ 点击按钮或输入命令开始冒险。输入 查看 随时看场景状态。"),"#e0b060");
        w->updateLocationDisplay(); GameDialogHelper::updateSceneBackground(w); w->refreshUI();
    }
}

void GameDialogHelper::showInventoryDialog(GameWidget* w) {
    if(!w->m_gameWorld||!w->m_gameWorld->getPlayer()) return;
    QDialog dlg(w); dlg.setWindowTitle(QStringLiteral("🎒 背包")); dlg.setMinimumSize(580,540); dlg.setStyleSheet(JRPG_STYLE);
    auto* lay=new QVBoxLayout(&dlg); auto* title=new QLabel(QStringLiteral("◆ 背包与装备 ◆"));
    title->setStyleSheet("font-size:30px;font-weight:bold;color:#e0b060;"); title->setAlignment(Qt::AlignCenter);
    lay->addWidget(title);
    auto* display=new QTextEdit(); display->setReadOnly(true);
    display->setPlainText(w->m_gameWorld->showInventory()); lay->addWidget(display);
    auto* il=new QHBoxLayout(); auto* ilb=new QLabel(QStringLiteral("物品名："));
    ilb->setStyleSheet("font-size:26px;");
    auto* ie=new QLineEdit(); ie->setPlaceholderText(QStringLiteral("输入物品名…")); ie->setMinimumHeight(42);
    il->addWidget(ilb); il->addWidget(ie); lay->addLayout(il);
    auto* bl=new QHBoxLayout();
    auto*ub=new QPushButton(QStringLiteral("使用")); auto*eb=new QPushButton(QStringLiteral("装备"));
    auto*uw=new QPushButton(QStringLiteral("卸武器")); auto*ua=new QPushButton(QStringLiteral("卸防具"));
    auto*uc=new QPushButton(QStringLiteral("卸饰品")); auto*cb=new QPushButton(QStringLiteral("关闭"));
    ub->setStyleSheet("color:#60d060;font-size:26px;min-height:42px;");
    eb->setStyleSheet("color:#68a0e0;font-size:26px;min-height:42px;");
    uw->setStyleSheet("font-size:25px;min-height:42px;"); ua->setStyleSheet("font-size:25px;min-height:42px;");
    uc->setStyleSheet("font-size:25px;min-height:42px;");
    cb->setStyleSheet("color:#e0b060;font-weight:bold;font-size:26px;min-height:42px;");
    auto* gw = w->m_gameWorld.get();
    QObject::connect(ub,&QPushButton::clicked,[display,ie,gw](){
        QString n=ie->text().trimmed(); if(!n.isEmpty()){
            display->setPlainText(gw->useInventoryItem(n)+"\n\n"+gw->showInventory()); ie->clear();
        }
    });
    QObject::connect(eb,&QPushButton::clicked,[display,ie,gw](){
        QString n=ie->text().trimmed(); if(!n.isEmpty()){
            display->setPlainText(gw->equipItem(n)+"\n\n"+gw->showInventory()); ie->clear();
        }
    });
    QObject::connect(uw,&QPushButton::clicked,[display,gw](){
        display->setPlainText(gw->unequipItem(QStringLiteral("武器"))+"\n\n"+gw->showInventory());
    });
    QObject::connect(ua,&QPushButton::clicked,[display,gw](){
        display->setPlainText(gw->unequipItem(QStringLiteral("防具"))+"\n\n"+gw->showInventory());
    });
    QObject::connect(uc,&QPushButton::clicked,[display,gw](){
        display->setPlainText(gw->unequipItem(QStringLiteral("饰品"))+"\n\n"+gw->showInventory());
    });
    QObject::connect(cb,&QPushButton::clicked,&dlg,&QDialog::accept);
    bl->addWidget(ub); bl->addWidget(eb); lay->addLayout(bl);
    auto*bl2=new QHBoxLayout(); bl2->addWidget(uw); bl2->addWidget(ua); bl2->addWidget(uc); bl2->addWidget(cb);
    lay->addLayout(bl2);
    dlg.exec(); w->refreshUI();
}

void GameDialogHelper::showBattleDialog(GameWidget* w) {
    auto enemies=w->m_gameWorld->getEnemiesInCurrentScene();
    if(enemies.isEmpty()){ w->appendLog(QStringLiteral("当前场景没有可战斗的敌人。")); return; }
    QDialog sel(w); sel.setWindowTitle(QStringLiteral("⚔ 选择敌人 ⚔")); sel.setMinimumSize(580,440); sel.setStyleSheet(JRPG_STYLE);
    auto* lay=new QVBoxLayout(&sel);
    auto* sl=new QLabel(QStringLiteral("◆ 选择要挑战的敌人：")); sl->setStyleSheet("font-size:26px;"); lay->addWidget(sl);
    auto* lst=new QListWidget();
    for(int i=0;i<enemies.size();i++){ auto* e=enemies[i];
        QString tag=(e->getEnemyType()=="Boss")?QStringLiteral("[BOSS]"):(e->getEnemyType()=="精英")?QStringLiteral("[精英]"):QStringLiteral("[小怪]");
        lst->addItem(QString(" %1. %2 %3  HP:%4").arg(i+1).arg(tag).arg(e->getName()).arg(e->getHp()));
    }
    lay->addWidget(lst);
    auto* btn=new QPushButton(QStringLiteral("▶ 开始战斗")); btn->setStyleSheet("color:#e0b060;font-size:26px;min-height:44px;");
    lay->addWidget(btn);
    int* idx=new int(-1);
    QObject::connect(lst,&QListWidget::currentRowChanged,[idx](int r){ *idx=r+1; });
    QObject::connect(btn,&QPushButton::clicked,&sel,&QDialog::accept);
    if(sel.exec()==QDialog::Accepted&&*idx>0){
        w->appendLog(w->m_gameWorld->startBattle(*idx));
        if(w->m_gameWorld->isInBattle()){ BattleDialog b(w->m_gameWorld.get(),w); b.exec(); }
    }
    delete idx;
}

void GameDialogHelper::showEndingAndQuit(GameWidget* w, const QString& ending) {
    QDialog* dlg=new QDialog(w);
    dlg->setWindowTitle(QStringLiteral("游戏结束")); dlg->setMinimumSize(700,500); dlg->setStyleSheet(JRPG_STYLE);
    auto* lay=new QVBoxLayout(dlg);
    auto* lbl=new QLabel(ending); lbl->setStyleSheet("font-size:24px;color:#e0b060;"); lbl->setWordWrap(true);
    lay->addWidget(lbl);
    auto* timer=new QLabel(QStringLiteral("游戏将在 5 秒后自动退出..."));
    timer->setStyleSheet("font-size:22px;color:#f0883e;"); timer->setAlignment(Qt::AlignCenter);
    lay->addWidget(timer);
    dlg->show();
    int* count=new int(5);
    QTimer* t=new QTimer(dlg);
    QObject::connect(t,&QTimer::timeout,[dlg,timer,count,t](){
        (*count)--;
        timer->setText(QStringLiteral("游戏将在 %1 秒后自动退出...").arg(*count));
        if(*count<=0){ t->stop(); dlg->close(); qApp->quit(); delete count; }
    });
    t->start(1000);
}

void GameDialogHelper::applySemiTransparentTextAreas(GameWidget* w) {
    const char* semi = "background-color:rgba(10,18,30,185);font-size:20px;color:#f0883e;padding:6px;border:2px solid #304878;";
    w->m_storyHints->setStyleSheet(semi);
    w->m_descriptionArea->setStyleSheet(
        QStringLiteral("background-color:rgba(10,18,30,185);font-size:26px;font-family:\"Courier New\",\"SimSun\",monospace;"
                       "color:#f0e8d0;border-top:2px solid #304878;border-left:2px solid #304878;"
                       "border-right:2px solid #102030;border-bottom:2px solid #102030;padding:12px;"));
    w->m_logArea->setStyleSheet(
        QStringLiteral("background-color:rgba(10,18,30,185);font-size:26px;font-family:\"Courier New\",\"SimSun\",monospace;"
                       "color:#f0e8d0;border-top:2px solid #304878;border-left:2px solid #304878;"
                       "border-right:2px solid #102030;border-bottom:2px solid #102030;padding:12px;"));
}

void GameDialogHelper::updateSceneBackground(GameWidget* w) {
    ScenePanel* panel = static_cast<ScenePanel*>(w->m_gamePanel);
    if (!panel) return;
    QString sid = w->m_gameWorld ? w->m_gameWorld->getCurrentSceneId() : w->m_currentLocation;
    QString imgPath = getSceneBgPath(sid);
    QSize s = panel->size();
    if (s.isEmpty()) s = QSize(800, 600);
    if (!imgPath.isEmpty() && QFile::exists(imgPath)) {
        QPixmap pix(imgPath);
        if (!pix.isNull()) {
            panel->setBgPixmap(pix.scaled(s, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));
            return;
        }
    }
    panel->setBgPixmap(QPixmap());
}
