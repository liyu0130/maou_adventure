#ifndef STATUSWIDGET_H
#define STATUSWIDGET_H
#include <QWidget>
#include <QLabel>
#include <QProgressBar>
#include <QPushButton>
#include "Character.h"
class GameWorld;

class StatusWidget : public QWidget {
    Q_OBJECT
public:
    explicit StatusWidget(Player* player=nullptr, GameWorld* world=nullptr, QWidget *parent=nullptr);
    void showFullStatus();void updateStatus();
    void setPlayer(Player* p){m_player=p;}void setWorld(GameWorld* w){m_world=w;}
private slots:void onCloseClicked();
private:void initUI();
    Player* m_player; GameWorld* m_world;
    QLabel *m_titleLabel,*m_nameLabel,*m_titleTextLabel,*m_levelLabel,*m_expLabel,*m_goldLabel;
    QProgressBar *m_hpBar,*m_mpBar; QLabel *m_hpValue,*m_mpValue,*m_statsLabel;
    QLabel *m_skillTitleLabel,*m_skillNameLabel,*m_passiveLabel,*m_skillDescLabel;
    QLabel *m_partyTitle,*m_partyList; QPushButton* m_closeBtn;
};
#endif
