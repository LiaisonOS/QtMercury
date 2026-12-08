//
// Author  : Sylvain Deguire (VA2OPS)
// Date    : May 2026
// Purpose : Mercury TX audio level + ARQ parameter control
//           TX level sent via TXLEVEL TCP command — no ALSA PCM restart,
//           safe to adjust during an active ARQ session.
//

#include "MainWindow.h"
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLocalSocket>
#include <QSettings>
#include <QCloseEvent>
#include <QDebug>

// QLocalSocket on Linux prepends /tmp/ automatically — pass name only, not full path
static const char *MERCURY_CTL_SOCK = "mercury-ctl.sock";

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Mercury — LiaisonOS");
    // 230 (was 200) leaves room for the status label to wrap to 2-3 lines
    // without clipping the longer messages (e.g. the control-socket error).
    setFixedSize(320, 230);

    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout *vbox = new QVBoxLayout(central);
    vbox->setContentsMargins(16, 16, 16, 16);
    vbox->setSpacing(8);

    QFormLayout *form = new QFormLayout;
    form->setSpacing(6);

    // TX Level
    m_levelSpin = new QSpinBox(central);
    m_levelSpin->setRange(0, 100);
    m_levelSpin->setValue(100);
    m_levelSpin->setSuffix(" %");
    form->addRow("TX Level:", m_levelSpin);

    // Retries
    m_retriesSpin = new QSpinBox(central);
    m_retriesSpin->setRange(1, 30);
    m_retriesSpin->setValue(15);
    form->addRow("Retries:", m_retriesSpin);

    // CallInt
    m_callintSpin = new QSpinBox(central);
    m_callintSpin->setRange(1, 60);
    m_callintSpin->setValue(5);
    form->addRow("Call Interval (s):", m_callintSpin);

    vbox->addLayout(form);

    m_applyBtn = new QPushButton("Apply", central);
    vbox->addWidget(m_applyBtn);

    m_statusLabel = new QLabel("Ready", central);
    m_statusLabel->setAlignment(Qt::AlignCenter);
    // Wrap long messages (e.g. the "control socket not reachable" error) onto
    // multiple lines instead of clipping them to the window width.
    m_statusLabel->setWordWrap(true);
    m_statusLabel->setStyleSheet("font-size: 11px; color: #555;");
    vbox->addWidget(m_statusLabel);

    connect(m_applyBtn, &QPushButton::clicked, this, &MainWindow::applyAll);

    // Restore last saved values
    QSettings s("emcomm-tools", "QtMercury");
    m_levelSpin->setValue(s.value("txlevel", 100).toInt());
    m_retriesSpin->setValue(s.value("retries", 15).toInt());
    m_callintSpin->setValue(s.value("callint", 5).toInt());
}

static bool sendTncCommands(const QStringList &commands, QString &errOut)
{
    for (const QString &cmd : commands) {
        QLocalSocket sock;
        sock.connectToServer(MERCURY_CTL_SOCK);
        if (!sock.waitForConnected(2000)) {
            errOut = "Mercury control socket not reachable — is Mercury mode active?";
            return false;
        }
        sock.write((cmd + "\r").toUtf8());
        sock.waitForBytesWritten(1000);
        sock.disconnectFromServer();
    }
    return true;
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    QSettings s("emcomm-tools", "QtMercury");
    s.setValue("txlevel", m_levelSpin->value());
    s.setValue("retries", m_retriesSpin->value());
    s.setValue("callint", m_callintSpin->value());
    event->accept();
}

void MainWindow::applyAll()
{
    QStringList cmds;
    cmds << QString("TXLEVEL %1").arg(m_levelSpin->value());
    cmds << QString("RETRIES %1").arg(m_retriesSpin->value());
    cmds << QString("CALLINT %1").arg(m_callintSpin->value());

    QString err;
    if (sendTncCommands(cmds, err)) {
        QSettings s("emcomm-tools", "QtMercury");
        s.setValue("txlevel", m_levelSpin->value());
        s.setValue("retries", m_retriesSpin->value());
        s.setValue("callint", m_callintSpin->value());
        m_statusLabel->setStyleSheet("font-size: 11px; color: #27ae60;");
        m_statusLabel->setText(QString("Applied — level: %1%  retries: %2  callint: %3")
            .arg(m_levelSpin->value())
            .arg(m_retriesSpin->value())
            .arg(m_callintSpin->value()));
    } else {
        m_statusLabel->setStyleSheet("font-size: 11px; color: #c0392b;");
        m_statusLabel->setText(err);
    }
}
