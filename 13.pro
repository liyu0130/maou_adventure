QT += core gui multimedia multimediawidgets
greaterThan(QT_MAJOR_VERSION,4):QT+=widgets
CONFIG+=c++14

SOURCES+= \
    BattleDialog.cpp \
    Character.cpp \
    Enemy.cpp \
    GameDialogs.cpp \
    GameScene.cpp \
    GameWidget.cpp \
    GameWorld_Battle.cpp \
    GameWorld_Endings.cpp \
    GameWorld_NPC.cpp \
    GameWorld_Plot.cpp \
    Inventory.cpp \
    Item.cpp \
    MusicManager.cpp \
    NPCChatDialog.cpp \
    PathSelectDialog.cpp \
    Player.cpp \
    SceneClasses.cpp \
    ShopDialog.cpp \
    StatusWidget.cpp \
    main.cpp

HEADERS+= \
    BattleDialog.h \
    Character.h \
    Enemy.h \
    GameDialogs.h \
    GameScene.h \
    GameWidget.h \
    Inventory.h \
    Item.h \
    MusicManager.h \
    NPCChatDialog.h \
    PathSelectDialog.h \
    ScenePanel.h \
    ShopDialog.h \
    StatusWidget.h \
    jrpg_style.h

DISTFILES+=1.wav 2.wav 3.wav 4.wav 5.wav enemies.cfg items.cfg npcs.cfg \
    picture/monster/Mine Guard.png \
    picture/monster/Warrior Phantom.png \
    picture/npc/lilis.png \
    picture/npc/maou.png \
    picture/npc/seling.png \
    picture/npc/soldier.png \
    picture/npc/wolf.png \
    picture/npc/zenos.png
DESTDIR = $$OUT_PWD/debug

QMAKE_POST_LINK += copy /Y $$PWD\*.cfg $$DESTDIR\ && xcopy /E /Y $$PWD\picture $$DESTDIR\picture\
