#include "PathSelectDialog.h"
#include "jrpg_style.h"
#include <QVBoxLayout>
#include <QStringLiteral>

PathSelectDialog::PathSelectDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle(QStringLiteral("■ 选择魔王之道 ■"));
    setMinimumSize(780, 620); setStyleSheet(JRPG_STYLE);
    auto* lay = new QVBoxLayout(this); lay->setSpacing(16);

    auto* title = new QLabel(QStringLiteral("◆ 选 择 你 的 魔 王 之 道 ◆"));
    title->setStyleSheet("font-size:32px;font-weight:bold;color:#e0b060;font-family:'Courier New','SimSun',monospace;");
    title->setAlignment(Qt::AlignCenter); lay->addWidget(title);

    auto* sep = new QLabel(QStringLiteral("━━━━━━━━━━━━━━━━━━━━━━━━━━"));
    sep->setStyleSheet("color:#4870b0;font-size:25px;"); sep->setAlignment(Qt::AlignCenter); lay->addWidget(sep);

    auto* base = new QLabel(QStringLiteral("基础属性：HP 120 / MP 60 / 力量 18 / 敏捷 12 / 魔力 16"));
    base->setStyleSheet("font-size:25px;"); base->setAlignment(Qt::AlignCenter); lay->addWidget(base);

    m_pathCombo = new QComboBox();
    m_pathCombo->addItems({QStringLiteral("【1】毁灭之道 - HP+30 力量+8"),QStringLiteral("【2】影之道 - MP+10 敏捷+10"),
        QStringLiteral("【3】契约之道 - MP+25 魔力+10"),QStringLiteral("【4】混沌之道 - 全属性+4 HP+10 MP+10"),
        QStringLiteral("【5】堕落圣骑士之道 - HP+20 MP+15 力量+5 魔力+6")});
    lay->addWidget(m_pathCombo);

    m_pathInfo = new QLabel(); m_pathInfo->setWordWrap(true); m_pathInfo->setMinimumHeight(200);
    m_pathInfo->setStyleSheet("font-size:25px;background-color:#0c1420;padding:16px;border:2px solid #304878;");
    lay->addWidget(m_pathInfo);
    connect(m_pathCombo,QOverload<int>::of(&QComboBox::currentIndexChanged),this,&PathSelectDialog::onPathSelected);
    onPathSelected(0);

    m_confirmBtn=new QPushButton(QStringLiteral("▼ 确认选择 ▼"));
    m_confirmBtn->setStyleSheet("color:#e0b060;font-weight:bold;font-size:28px;min-height:48px;");
    connect(m_confirmBtn,&QPushButton::clicked,this,&QDialog::accept);
    lay->addWidget(m_confirmBtn);
}
void PathSelectDialog::onPathSelected(int index){
    m_selectedPath=index+1;
    QStringList infos={QStringLiteral("【毁灭之道】\n背景：上古魔王崩界的传承者，以纯粹力量碾压一切。\n被动：HP+30  力量+8\n特殊技：崩界——力量×3 单体伤害，自伤 8"),
        QStringLiteral("【影之道】\n背景：鬼魅般的暗杀者，在阴影中穿行，一击即退。\n被动：MP+10  敏捷+10\n特殊技：虚空步——敏捷×2+15 暴击伤害"),
        QStringLiteral("【契约之道】\n背景：与深渊恶魔签订契约，以魔力驾驭群魔。\n被动：MP+25  魔力+10\n特殊技：万魔殿——魔力×2+20 魔法伤害"),
        QStringLiteral("【混沌之道】\n背景：拥抱混乱的赌徒，每一次攻击都是命运的掷骰。\n被动：全属性+4  HP+10  MP+10\n特殊技：灾变骰子——10~80 随机伤害"),
        QStringLiteral("【堕落圣骑士之道】\n背景：背弃光明的圣骑士，圣暗双属性融于一身。\n被动：HP+20  MP+15  力量+5  魔力+6\n特殊技：神圣反叛——力量+魔力+20 双属性伤害")};
    m_pathInfo->setText(infos.value(index));
}
