#ifndef BATTLEDIALOG_H
#define BATTLEDIALOG_H
#include <QDialog>
#include <QTextEdit>
#include <QProgressBar>
#include <QLabel>
#include <QPushButton>
class GameWorld;

class BattleDialog : public QDialog {
    Q_OBJECT
public:
    explicit BattleDialog(GameWorld* world, QWidget *parent = nullptr);
    void updateBars();
private slots:
    void onAttack();void onSpecial();void onDefend();void onItem();void onEscape();
private:
    GameWorld* m_world;
    QProgressBar *m_hpBar,*m_mpBar,*m_enemyHpBar; QLabel *m_hpVal,*m_mpVal,*m_enemyHpVal,*m_enemyName;
    QLabel *m_enemyImage;
    QTextEdit* m_logArea;
    QPushButton *m_attackBtn,*m_specialBtn,*m_defendBtn,*m_itemBtn,*m_escapeBtn;
};
#endif
