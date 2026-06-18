#ifndef PATHSELECTDIALOG_H
#define PATHSELECTDIALOG_H
#include <QDialog>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>

class PathSelectDialog : public QDialog {
    Q_OBJECT
public:
    explicit PathSelectDialog(QWidget *parent = nullptr);
    int getSelectedPath() const { return m_selectedPath; }
private slots:
    void onPathSelected(int index);
private:
    int m_selectedPath = 1;
    QComboBox* m_pathCombo;
    QLabel* m_pathInfo;
    QPushButton* m_confirmBtn;
};
#endif
