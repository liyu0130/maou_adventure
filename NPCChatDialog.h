#ifndef NPCCHATDIALOG_H
#define NPCCHATDIALOG_H
#include <QDialog>
#include <QTextEdit>
#include <QPushButton>
#include <QLabel>
class GameWorld;

class NPCChatDialog : public QDialog {
    Q_OBJECT
public:
    explicit NPCChatDialog(GameWorld* world, const QString& npcName, QWidget *parent = nullptr);
private slots:
    void onChat1();void onChat2();void onChat3();void onShop();
    void onInfo();void onInvite();void onEndChat();
private:
    void refreshButtons();
    GameWorld* m_world; QString m_npcName; QTextEdit* m_chatArea;
    QLabel *m_npcImage;
    QPushButton *m_shopBtn,*m_infoBtn,*m_inviteBtn;
};
#endif
