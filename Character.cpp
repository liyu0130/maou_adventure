#include "Character.h"
#include <QRandomGenerator>
#include <QFile>
#include <QTextStream>
#include <QDebug>

Character::Character(const QString& n,int h,int m,int s,int a,int mg):m_name(n),m_hp(h),m_maxHp(h),m_mp(m),m_maxMp(m),m_strength(s),m_agility(a),m_magic(mg),m_level(1){}
int Character::attack(Character& t){int d=m_strength+m_level*2;t.takeDamage(d);return d;}
void Character::defend(){}
void Character::takeDamage(int d){m_hp-=d;if(m_hp<0)m_hp=0;}
void Character::heal(int a){m_hp+=a;if(m_hp>m_maxHp)m_hp=m_maxHp;}
void Character::restoreMp(int a){m_mp+=a;if(m_mp>m_maxMp)m_mp=m_maxMp;}
void Character::healFull(){m_hp=m_maxHp;m_mp=m_maxMp;}
bool Character::isAlive()const{return m_hp>0;}
void Character::addBonus(const StatBonus& b){m_maxHp+=b.hp;m_hp+=b.hp;m_maxMp+=b.mp;m_mp+=b.mp;m_strength+=b.strength;m_agility+=b.agility;m_magic+=b.magic;}

// === NPC ===
NPC::NPC():Character("Unknown",80,20,12,8,8),m_faction("Neutral"),m_affinity(0),m_location("Unknown"){}
NPC::NPC(const QString& n,const QString& f,int a,const QString& l,int h,int m,int s,int ag,int mg,const QVector<QString>& d,const QVector<QString>& sh):Character(n,h,m,s,ag,mg),m_faction(f),m_affinity(a),m_location(l),m_dialogueTexts(d),m_shopItems(sh){}
QString NPC::getDialogue(int i)const{if(i<0||i>=m_dialogueTexts.size())return QStringLiteral("……");return m_dialogueTexts[i];}
QString NPC::talk()const{if(m_affinity>=50)return m_name+QStringLiteral("：魔王大人，我愿再次追随您。");if(m_affinity>=0)return m_name+QStringLiteral("：我会观察你的选择。");return m_name+QStringLiteral("：别靠近我，怪物。");}
QString NPC::react(const QString& w)const{if(w=="revenge")return m_name+QStringLiteral(" 对你的复仇感到敬畏。");if(w=="darkness")return m_name+QStringLiteral(" 因你的黑暗力量而恐惧。");if(w=="redemption")return m_name+QStringLiteral(" 似乎看见了另一种可能。");return m_name+QStringLiteral(" 正谨慎地观察局势。");}
QVector<NPC> NPC::loadFromConfig(const QString& path)
{
    QVector<NPC> result;
    QFile file(path);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "警告：无法打开NPC配置文件" << path << file.errorString();
        return result;
    }

    QTextStream in(&file);
    in.setCodec("UTF-8");  // 强制 UTF-8

    int lineNum = 0;
    while (!in.atEnd()) {
        QString line = in.readLine();
        lineNum++;

        // 跳过空行和注释行
        if (line.isEmpty() || line.startsWith('#')) continue;

        // ★ 清洗不可见字符 ★
        if (line.startsWith(QChar(0xFEFF))) line.remove(0, 1);  // 移除BOM
        line = line.trimmed();  // 去除首尾空格/回车

        QStringList parts = line.split('|');

        // 调试输出
        qDebug() << "NPC行" << lineNum << "字段数：" << parts.size() << "内容：" << line;

        // NPC配置应有13个字段：名字|阵营|好感度|位置|HP|MP|力量|敏捷|魔力|对话1|对话2|对话3|商店物品
        if (parts.size() < 13) {
            qDebug() << "跳过：字段数不足（需要13个，实际" << parts.size() << "个）";
            continue;
        }

        QString name = parts[0].trimmed();
        QString faction = parts[1].trimmed();
        int affinity = parts[2].toInt();
        QString location = parts[3].trimmed();
        int hp = parts[4].toInt();
        int mp = parts[5].toInt();
        int str = parts[6].toInt();
        int agi = parts[7].toInt();
        int mag = parts[8].toInt();
        QVector<QString> dialogs = {
            parts[9].trimmed(),
            parts[10].trimmed(),
            parts[11].trimmed()
        };

        // 商店物品列表（最后一个字段，可能为空）
        QVector<QString> shopItems;
        QString shopStr = parts[12].trimmed();
        if (!shopStr.isEmpty()) {
            for (const QString& item : shopStr.split(',')) {
                QString trimmedItem = item.trimmed();
                if (!trimmedItem.isEmpty())
                    shopItems.append(trimmedItem);
            }
        }

        result.append(NPC(name, faction, affinity, location,
                          hp, mp, str, agi, mag,
                          dialogs, shopItems));
    }

    file.close();
    qDebug() << "已加载" << result.size() << "个NPC配置。";
    return result;
}
// === Path classes ===
ActionResult DestructionPath::execute(Player& u,Character& t){int d=u.getStrength()*3;t.takeDamage(d);u.takeDamage(8);return{true,QStringLiteral("崩界发动！造成 %1 点伤害，但你也被反噬。").arg(d)};}
ActionResult ShadowPath::execute(Player& u,Character& t){int d=u.getAgility()*2+15;t.takeDamage(d);return{true,QStringLiteral("虚空步发动！你绕至敌后，造成 %1 点暴击伤害。").arg(d)};}
ActionResult ContractPath::execute(Player& u,Character& t){int d=u.getMagic()*2+20;t.takeDamage(d);return{true,QStringLiteral("万魔殿开启！恶魔幻影协战，造成 %1 点魔法伤害。").arg(d)};}
ActionResult ChaosPath::execute(Player&,Character& t){int d=QRandomGenerator::global()->bounded(10,81);t.takeDamage(d);return{true,QStringLiteral("灾变骰子落下！混沌造成 %1 点随机伤害。").arg(d)};}
ActionResult FallenKnightPath::execute(Player& u,Character& t){int d=u.getStrength()+u.getMagic()+20;t.takeDamage(d);return{true,QStringLiteral("神圣反叛发动！圣暗双属性造成 %1 点伤害。").arg(d)};}
std::unique_ptr<IMaouPath> createPathById(const QString& id){if(id=="destruction")return std::make_unique<DestructionPath>();if(id=="shadow")return std::make_unique<ShadowPath>();if(id=="contract")return std::make_unique<ContractPath>();if(id=="chaos")return std::make_unique<ChaosPath>();if(id=="fallen")return std::make_unique<FallenKnightPath>();return nullptr;}
