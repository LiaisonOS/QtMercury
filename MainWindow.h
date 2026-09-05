//
// Author  : Sylvain Deguire (VA2OPS)
// Date    : May 2026
// Purpose : Mercury TX audio level + ARQ parameter control
//

#pragma once

#include <QMainWindow>
#include <QSpinBox>
#include <QLabel>
#include <QPushButton>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void applyAll();

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    QSpinBox    *m_levelSpin   = nullptr;
    QSpinBox    *m_retriesSpin = nullptr;
    QSpinBox    *m_callintSpin = nullptr;
    QLabel      *m_statusLabel = nullptr;
    QPushButton *m_applyBtn    = nullptr;
};
