#ifndef SHOPDIALOG_H
#define SHOPDIALOG_H
#include <QDialog>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
class GameWorld;

class ShopDialog : public QDialog {
    Q_OBJECT
public:
    explicit ShopDialog(GameWorld* world, const QString& npcName, QWidget *parent = nullptr);
private slots:
    void onBuy(); void onLeave();
private:
    void refreshDisplay();
    GameWorld* m_world; QString m_npcName;
    QTextEdit* m_displayArea; QLineEdit* m_inputEdit;
};
#endif
