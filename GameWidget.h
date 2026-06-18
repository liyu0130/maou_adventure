#ifndef GAMEWIDGET_H
#define GAMEWIDGET_H
#include <QWidget>
#include <QTimer>
#include <QLabel>
#include <QTextEdit>
#include <QPushButton>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QProgressBar>
#include <QListWidget>
#include <QLineEdit>
#include <memory>
#include "GameScene.h"
#include "StatusWidget.h"
#include "MusicManager.h"

class GameDialogHelper;

class GameWidget : public QWidget {
    Q_OBJECT
    friend class GameDialogHelper;
public:
    explicit GameWidget(QWidget *parent = nullptr);
    ~GameWidget();
protected:
    void keyPressEvent(QKeyEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
private slots:
    void onMoveClicked();void onTalkClicked();void onInvestigateClicked();
    void onUseItemClicked();void onSkillClicked();
    void onSaveClicked();void onLoadClicked();void onSettingsClicked();
    void onGameMenuClicked();void onBattleClicked();
    void onLocationSelected(const QString& l);void onNPCSelected(const QString& n);
    void onCommandEntered();void refreshUI();
    void onBattleStarted(const QString& n);void onBattleEnded(bool v,const QString& m);
    void onSceneChanged(const QString& id);void onLevelUp(int lv);
private:
    void initUI();void initGameData();void advanceTime();void updateStatusDisplay();
    void updateLocationDisplay();void updateButtons();void updateCommandHint();
    void showNPCChatDialog(const QString& n);
    void appendLog(const QString& t,const QString& c="#ffffff");
    // 布局面板
    QWidget *m_centralWidget,*m_statusPanel,*m_gamePanel,*m_controlPanel,*m_quickPanel;
    QGridLayout* m_mainLayout; QVBoxLayout *m_statusLayout,*m_gameLayout,*m_controlLayout;
    QHBoxLayout* m_quickLayout;
    // 状态标签
    QLabel *m_titleLabel,*m_nameLabel,*m_titleTextLabel,*m_levelLabel,*m_expLabel,*m_goldLabel;
    QProgressBar *m_hpBar,*m_mpBar; QLabel *m_hpValue,*m_mpValue,*m_statsLabel;
    // 游戏区
    QLabel *m_locationTitle,*m_timeLabel; QTextEdit *m_descriptionArea,*m_logArea,*m_storyHints;
    // 控制按钮
    QPushButton *m_moveBtn,*m_talkBtn,*m_investigateBtn,*m_battleBtn,*m_useItemBtn;
    QPushButton *m_skillBtn,*m_saveBtn,*m_loadBtn,*m_settingsBtn,*m_menuBtn;
    // 底部
    QListWidget *m_locationList,*m_npcList;
    QLineEdit* m_commandInput; QPushButton* m_commandBtn;
    // 数据
    std::unique_ptr<GameWorld> m_gameWorld; std::unique_ptr<StatusWidget> m_statusWidget;
    QTimer* m_refreshTimer; MusicManager* m_musicManager;
    QString m_currentLocation; int m_day,m_hour,m_minute; bool m_gameStarted=false;
};
#endif
