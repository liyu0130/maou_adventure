#include "GameScene.h"
#include <QStringLiteral>

void GameWorld::triggerPlot(const QString& id){if(m_triggeredPlots.contains(id))return;m_triggeredPlots.insert(id);}
QString GameWorld::getPlotText(const QString& id)const{
    if(id=="ruins")return QStringLiteral(
        "\n════════════════════════════════════\n"
        "【序幕·焦痕荒原】\n"
        "废墟中一块石板发出微光，上面刻着古老的魔王箴言。\n"
        "那文字早已斑驳，但你认得——那是你自己的手笔。\n"
        "「力量并非一切，选择才是。」\n"
        "你完全忘记了曾经写下过这样的话。\n"
        "远处，一个身影正在打扫残垣断壁。\n"
        "════════════════════════════════════\n");
    if(id=="forest")return QStringLiteral(
        "\n════════════════════════════════════\n"
        "【哀哭森林·精灵圣所】\n"
        "迷雾中飘荡着千年不散的哀歌。被诅咒的精灵们\n"
        "化作虚影，在你踏入圣所的那一刻全部沉默了。\n"
        "一颗半透明的圣物悬浮在枯死的古树中央——\n"
        "那是精灵族最后的遗产，等待着一个配得上它的人。\n"
        "沉默精灵站在树下，没有阻拦你。\n"
        "════════════════════════════════════\n");
    if(id=="mine")return QStringLiteral(
        "\n════════════════════════════════════\n"
        "【腐化矿洞·深渊封印】\n"
        "虫族的摩擦声从四面八方传来，矿壁上刻满镇魔符文。\n"
        "在洞穴最深处，一把漆黑的钥匙悬浮于半空——\n"
        "万魔之钥，封印着足以毁灭世界的深渊之力。\n"
        "它似乎在……呼唤你。\n"
        "════════════════════════════════════\n");
    if(id=="town"&&m_worldState=="neutral")return QStringLiteral(
        "\n════════════════════════════════════\n"
        "【边境小镇·两界关】\n"
        "这座小镇是人与魔共存的最后边界。酒馆、药铺、\n"
        "武器摊——人类、魔族移民、佣兵和走私者混杂于此。\n"
        "所有人都在看着你。他们认出了你，却不敢靠近。\n"
        "有人在窃窃私语：「魔王……回来了。」\n"
        "════════════════════════════════════\n");
    if(id=="castle"&&m_worldState=="neutral")return QStringLiteral(
        "\n════════════════════════════════════\n"
        "【圣王城堡·辉石厅】\n"
        "白色尖塔刺破云霄，圣光洗涤着每一块石板。\n"
        "勇者阿尔特留斯站在辉石厅中央，眼神空洞。\n"
        "圣王高坐于王座之上，面纱之后的目光像在看一件物品。\n"
        "这座城堡中隐藏着神魔战争的真相——\n"
        "但你需要先找到所有线索。\n"
        "════════════════════════════════════\n");
    return"";
}
QString GameWorld::checkTownUnlock(){
    if(m_currentScene&&m_currentScene->getId()=="town"&&m_townUnlocked&&m_worldState=="neutral")return QStringLiteral(
        "\n◆━━━━━━━━━━━━━━━━━━━━━━━━◆\n"
        "【小镇·抉择时刻】\n"
        "你已与小镇中每一个人交谈。他们各有各的故事，\n"
        "各有各的痛苦。现在你必须做出选择——\n\n"
        "  输入「帮助魔族」——与魔族移民并肩，\n"
        "      走上复仇与新秩序之路。\n"
        "  输入「屠杀小镇」——拥抱黑暗力量，\n"
        "      让深渊之火焚尽一切。\n\n"
        "这个选择将决定世界的命运。\n"
        "◆━━━━━━━━━━━━━━━━━━━━━━━━◆\n");return"";
}
QString GameWorld::getAvailableCommands()const{
    if(!m_currentScene)return"";QString c=QStringLiteral(
        "移动 / 交谈 / 调查 / 战斗 / 背包 / 状态 / 查看\n"
        "存档 / 读档 / 交谈 NPC名 / 使用 物品名 / 装备 物品名");QString id=m_currentScene->getId();
    if(id=="mine"&&!m_plotFlags.contains("key_destroyed")&&!m_plotFlags.contains("key_taken"))
        c+=QStringLiteral("\n  ◆ 摧毁钥匙 / 取走钥匙");
    if(id=="town"&&m_townUnlocked&&m_worldState=="neutral")
        c+=QStringLiteral("\n  ◆ 帮助魔族 / 屠杀小镇");
    if(id=="castle"){if(m_worldState!="neutral")c+=QStringLiteral("\n  ◆ 决战");
        if(m_plotFlags.contains("all_clues_collected")&&m_worldState=="revenge"&&m_plotFlags.contains("key_destroyed"))c+=QStringLiteral("\n  ◆ 谈判");
        if(m_worldState=="lilith_true"&&m_plotFlags.contains("lilith_reveal_done")&&!m_plotFlags.contains("lilith_reveal_choice"))c+=QStringLiteral("\n  ◆ 接受深渊 / 拒绝深渊");}
    return c;
}
// ============ 动态剧情提示面板 ============
QString GameWorld::getStoryHints()const{
    QString h;bool hasCrown=m_plotFlags.contains("has_crown"),hasRelic=m_plotFlags.contains("has_relic");
    bool townDone=m_worldState!="neutral",keyDone=m_plotFlags.contains("key_destroyed")||m_plotFlags.contains("key_taken");
    bool lilithIn=false,silenceIn=false,zenosIn=false,gullenIn=false;
    for(auto*m:m_npcPartyMembers){if(m->getName()==QStringLiteral("莉莉丝"))lilithIn=true;if(m->getName()==QStringLiteral("沉默精灵"))silenceIn=true;if(m->getName()==QStringLiteral("泽诺斯"))zenosIn=true;if(m->getName()==QStringLiteral("格伦"))gullenIn=true;}
    const NPC *nL=getNPC(QStringLiteral("莉莉丝")),*nS=getNPC(QStringLiteral("沉默精灵")),*nZ=getNPC(QStringLiteral("泽诺斯"));
    bool lilith100=nL&&nL->getAffinity()>=100,silence100=nS&&nS->getAffinity()>=100,zenos100=nZ&&nZ->getAffinity()>=100;
    bool cluesDone=m_plotFlags.contains("all_clues_collected");
    h+=QStringLiteral("═══ 关键物品 ═══\n");
    h+=hasCrown?QStringLiteral("◆ 破碎王冠 [已获得]\n"):QStringLiteral("◇ 破碎王冠 → 去废墟调查\n");
    h+=hasRelic?QStringLiteral("◆ 精灵圣物 [已获得]\n"):QStringLiteral("◇ 精灵圣物 → 去森林调查\n");
    if(!townDone){h+=m_townUnlocked?QStringLiteral("◆ 小镇抉择 [可执行]\n"):QStringLiteral("◇ 小镇抉择 → 与小镇全部NPC对话\n");}
    h+=QStringLiteral("═══ 当前路线 ═══\n");
    if(m_worldState=="neutral")h+=QStringLiteral("→ 尚未选择路线。去小镇与所有人交谈后做出抉择。\n");
    else if(m_worldState=="revenge"){
        h+=QStringLiteral("→ 复仇线：击败勇者，建立新秩序\n");h+=keyDone?(m_plotFlags.contains("key_destroyed")?QStringLiteral("   万魔之钥已摧毁 → 可前往城堡决战\n"):QStringLiteral("   万魔之钥已取走\n")):QStringLiteral("   下一步：去矿洞「摧毁钥匙」\n");}
    else if(m_worldState=="darkness"){
        h+=QStringLiteral("→ 黑暗线：拥抱深渊，毁灭一切\n");h+=keyDone?QStringLiteral("   万魔之钥已取得 → 可前往城堡决战\n"):QStringLiteral("   下一步：去矿洞「取走钥匙」\n");}
    else if(m_worldState=="redemption"){
        h+=QStringLiteral("→ 救赎线：揭穿圣王，解放勇者\n  ★ 勇者已站在你这边 → 输入「决战」打倒圣王！\n");}
    else if(m_worldState=="lilith_true")h+=QStringLiteral("→ 隐藏线已触发 ★\n");

    // 救赎条件（revenge下显示）
    if(m_worldState=="revenge"){
        h+=QStringLiteral("═══ 救赎线条件 ═══\n");h+=hasCrown?QStringLiteral("◆ 破碎王冠 [✓]\n"):QStringLiteral("◇ 破碎王冠\n");h+=hasRelic?QStringLiteral("◆ 精灵圣物 [✓]\n"):QStringLiteral("◇ 精灵圣物\n");
        h+=lilith100&&lilithIn?QStringLiteral("◆ 莉莉丝好感满&入队 [✓]\n"):QStringLiteral("◇ 莉莉丝好感≥100并入队\n");
        h+=silence100&&silenceIn?QStringLiteral("◆ 沉默精灵好感满&入队 [✓]\n"):QStringLiteral("◇ 沉默精灵好感≥100并入队\n");
        h+=zenos100&&zenosIn?QStringLiteral("◆ 泽诺斯好感满&入队 [✓]\n"):QStringLiteral("◇ 泽诺斯好感≥100并入队（他在城堡）\n");
        h+=cluesDone?QStringLiteral("◆ 三情报集齐 [✓]\n"):QStringLiteral("◇ 三情报 → 找佣兵/赛琳/格伦分别对话\n");h+=keyDone?QStringLiteral("◆ 摧毁万魔之钥 [✓]\n"):QStringLiteral("◇ 在矿洞「摧毁钥匙」\n");
        bool allRed=hasCrown&&hasRelic&&lilith100&&lilithIn&&silence100&&silenceIn&&zenos100&&zenosIn&&cluesDone&&keyDone;
        if(allRed)h+=QStringLiteral("\n★★ 救赎条件全部满足！去城堡输入「谈判」\n");}
    // 隐藏线条件
    bool dCond=hasCrown&&hasRelic&&lilithIn&&lilith100&&m_plotFlags.contains("lilith_key_broken")&&zenosIn&&zenos100&&m_plotFlags.contains("lilith_portrait_seen");
    if(!dCond&&m_worldState!="darkness"){
        h+=QStringLiteral("═══ 隐藏线D条件 ═══\n");h+=hasCrown?QStringLiteral("◆ 破碎王冠 [✓]\n"):QStringLiteral("◇ 破碎王冠\n");h+=hasRelic?QStringLiteral("◆ 精灵圣物 [✓]\n"):QStringLiteral("◇ 精灵圣物\n");
        h+=lilithIn&&lilith100?QStringLiteral("◆ 莉莉丝入队&好感≥100 [✓]\n"):QStringLiteral("◇ 莉莉丝入队&好感≥100\n");
        h+=zenosIn&&zenos100?QStringLiteral("◆ 泽诺斯入队&好感≥100 [✓]\n"):QStringLiteral("◇ 泽诺斯入队&好感≥100（他在城堡）\n");
        h+=m_plotFlags.contains("lilith_key_broken")?QStringLiteral("◆ 矿洞碎钥匙事件 [已触发]\n"):QStringLiteral("◇ 带莉莉丝去矿洞调查\n");
        h+=m_plotFlags.contains("lilith_portrait_seen")?QStringLiteral("◆ 泽诺斯画像事件 [已触发]\n"):QStringLiteral("◇ 对话泽诺斯触发画像事件\n");
        if(dCond)h+=QStringLiteral("\n★★★ 隐藏线条件全部满足！前往城堡。\n");}
    if(!townDone&&!hasCrown&&!hasRelic)h+=QStringLiteral("\n提示：先在废墟和森林「调查」，与NPC「交谈」收集信息。\n");
    return h;
}
// ============ 特殊命令 ============
QString GameWorld::handleSpecialCommand(const QString& cmd){
    if(cmd==QStringLiteral("帮助魔族")){if(m_currentScene->getId()!="town")return QStringLiteral("只能在边境小镇做出这个选择。");m_worldState="revenge";autoSave();return QStringLiteral(
        "\n══════════════════════════════════\n"
        "你选择帮助魔族移民。你站在了被压迫者一边，\n"
        "以复仇为名，以秩序为剑。\n"
        "复仇与新秩序的路线已被点亮。\n"
        "◆ 下一步：前往腐化矿洞，在调查后输入「摧毁钥匙」\n"
        "   防止深渊之力扩散。\n"
        "══════════════════════════════════\n");}
    if(cmd==QStringLiteral("屠杀小镇")){if(m_currentScene->getId()!="town")return QStringLiteral("只能在边境小镇。");m_worldState="darkness";m_player->addBonus({20,10,5,0,0});autoSave();return QStringLiteral(
        "\n══════════════════════════════════\n"
        "你拥抱了黑暗。火焰在街道上蔓延，惨叫声渐渐消失。\n"
        "力量在你体内奔涌——HP+20 MP+10 力量+5\n"
        "黑暗之路已经开启。\n"
        "◆ 下一步：前往腐化矿洞，在调查后输入「取走钥匙」\n"
        "   获得万魔之钥的力量。\n"
        "══════════════════════════════════\n");}
    if((cmd==QStringLiteral("摧毁钥匙"))&&m_currentScene->getId()=="mine"){m_plotFlags.insert("key_destroyed");return QStringLiteral(
        "\n你用力一握，万魔之钥化为粉末，散落在矿洞深处。\n"
        "深渊的力量永远不会扩散了——至少以这种方式。\n"
        "◆ 若选择了复仇之路：前往圣王城堡，输入「决战」。\n");}
    if((cmd==QStringLiteral("取走钥匙"))&&m_currentScene->getId()=="mine"){m_plotFlags.insert("key_taken");m_player->addBonus({15,10,0,0,10});return QStringLiteral(
        "\n你将万魔之钥收入怀中。黑暗力量涌入你的体内——\n"
        "HP+15 MP+10 魔力+10\n"
        "你感到深渊之门在你灵魂深处缓缓开启。\n"
        "◆ 若选择了黑暗之路：前往圣王城堡，输入「决战」。\n");}
    if(cmd==QStringLiteral("接受深渊")&&m_currentScene->getId()=="castle"&&m_worldState=="lilith_true"){m_player->addBonus({50,50,50,50,50});m_plotFlags.insert("lilith_accepted");m_plotFlags.insert("lilith_reveal_choice");return QStringLiteral(
        "\n══════════════════════════════════\n"
        "莉莉丝微笑，温暖得像几千年前你初次见到她的那天。\n"
        "深渊之力如潮水涌入——全属性+50\n"
        "你感到世界在你面前变得无比渺小。\n"
        "她转身消失，留下最后一句话：「玩得开心。」\n"
        "◆ 输入「决战」终结这一切。\n"
        "══════════════════════════════════\n");}
    if(cmd==QStringLiteral("拒绝深渊")&&m_currentScene->getId()=="castle"&&m_worldState=="lilith_true"){m_plotFlags.insert("lilith_refused");m_plotFlags.insert("lilith_reveal_choice");return QStringLiteral(
        "\n══════════════════════════════════\n"
        "莉莉丝叹了口气，目光中有一瞬间的失落，\n"
        "然后变成了某种骄傲。\n"
        "「我想也是。你呀，一直是这么温柔的人。」\n"
        "她轻轻一点，城堡的圣光结界崩塌一半。\n"
        "勇者摆脱控制，获得了自由。\n"
        "莉莉丝转身离开，扫帚留在了原地。\n"
        "也许，她还会回来的。\n"
        "◆ 输入「决战」与勇者并肩面对圣王。\n"
        "══════════════════════════════════\n");}
    if(cmd==QStringLiteral("谈判")&&m_currentScene->getId()=="castle"){
        if(m_plotFlags.contains("all_clues_collected")&&m_worldState=="revenge"&&m_plotFlags.contains("key_destroyed")){m_worldState="redemption";autoSave();return QStringLiteral(
        "\n══════════════════════════════════\n"
        "你走进辉石厅，勇者的声音直接传入你的脑海：\n"
        "「你似乎变了，阿撒托尔。或许我们可以谈谈。」\n\n"
        "他告诉你一切真相：\n"
        "圣王用药物控制了他的意志，每天给他服用北境禁药。\n"
        "勇者有时会对着空气说话——那是他仅存的意识在反抗。\n\n"
        "更残忍的真相：圣王的妻子是魔族，在战争中死去。\n"
        "为了复活她，圣王需要所有魔族的生命晶核。\n"
        "这场神魔战争，从头到尾不过是一个男人\n"
        "为一己私利而策划的屠杀。\n\n"
        "勇者收起剑，站到了你这边。\n"
        "◆ 输入「决战」——对象变为圣王本人。\n"
        "══════════════════════════════════\n");}
        return QStringLiteral("条件不满足。救赎线需要：复仇路线 + 摧毁钥匙 + 三情报 + 三名队友(莉莉丝/沉默精灵/泽诺斯)好感≥100并入队 + 破碎王冠 + 精灵圣物。");}
    if(cmd==QStringLiteral("决战")&&m_currentScene->getId()=="castle")return checkEnding();
    return QStringLiteral("未知命令。输入「查看」获取可用命令列表。");
}
