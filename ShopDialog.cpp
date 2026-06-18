#include "ShopDialog.h"
#include "GameScene.h"
#include "jrpg_style.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QStringLiteral>

ShopDialog::ShopDialog(GameWorld* world, const QString& npcName, QWidget* parent)
    : QDialog(parent), m_world(world), m_npcName(npcName) {
    setWindowTitle(QStringLiteral("■ ") + npcName + QStringLiteral(" 的商店 ■"));
    setMinimumSize(680, 500); setStyleSheet(JRPG_STYLE);
    auto* lay = new QVBoxLayout(this); lay->setSpacing(12);

    auto* title = new QLabel(QStringLiteral("◆ ") + npcName + QStringLiteral(" 的商店 ◆"));
    title->setStyleSheet("font-size:30px;font-weight:bold;color:#e0b060;");
    title->setAlignment(Qt::AlignCenter); lay->addWidget(title);

    m_displayArea = new QTextEdit(); m_displayArea->setReadOnly(true);
    m_displayArea->setMinimumHeight(260); lay->addWidget(m_displayArea);

    auto* inputLay = new QHBoxLayout();
    auto* lbl = new QLabel(QStringLiteral("购买物品名："));
    lbl->setStyleSheet("font-size:26px;color:#e0b060;");
    m_inputEdit = new QLineEdit(); m_inputEdit->setMinimumHeight(42);
    m_inputEdit->setPlaceholderText(QStringLiteral("输入要购买的物品名…"));
    inputLay->addWidget(lbl); inputLay->addWidget(m_inputEdit); lay->addLayout(inputLay);

    auto* btnLay = new QHBoxLayout();
    auto*b1=new QPushButton(QStringLiteral("🛒 购买")); auto*b3=new QPushButton(QStringLiteral("离开商店"));
    b1->setStyleSheet("color:#60d060;font-size:26px;min-height:42px;");
    b3->setStyleSheet("color:#e0b060;font-weight:bold;font-size:26px;min-height:42px;");
    connect(b1,&QPushButton::clicked,this,&ShopDialog::onBuy);
    connect(b3,&QPushButton::clicked,this,&ShopDialog::onLeave);
    btnLay->addWidget(b1); btnLay->addStretch(); btnLay->addWidget(b3); lay->addLayout(btnLay);
    refreshDisplay();
}
void ShopDialog::refreshDisplay(){
    if(m_world) m_displayArea->setPlainText(m_world->getShopDisplay(m_npcName));
}
void ShopDialog::onBuy(){
    QString n=m_inputEdit->text().trimmed();
    if(n.isEmpty()){m_displayArea->setPlainText(QStringLiteral("请输入要购买的物品名。\n\n")+(m_world?m_world->getShopDisplay(m_npcName):""));return;}
    if(m_world){m_displayArea->setPlainText(m_world->buyFromNPC(m_npcName,n)+"\n\n"+m_world->getShopDisplay(m_npcName));}
    m_inputEdit->clear();
}
void ShopDialog::onLeave(){accept();}
