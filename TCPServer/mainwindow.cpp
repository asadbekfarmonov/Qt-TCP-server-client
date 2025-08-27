#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHostAddress>
#include <QAbstractSocket>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    auto *central = new QWidget(this);
    auto *layout  = new QVBoxLayout(central);
    btn_ = new QPushButton("Start server (port 5555)", central);
    log_ = new QTextEdit(central);
    log_->setReadOnly(true);
    layout->addWidget(btn_);
    layout->addWidget(log_);
    setCentralWidget(central);
    setWindowTitle("TCPServer");

    connect(btn_, &QPushButton::clicked, this, &MainWindow::startStop);
    connect(&server_, &QTcpServer::newConnection, this, &MainWindow::onNewConnection);
}

void MainWindow::startStop() {
    if (!running_) {
        if (!server_.listen(QHostAddress::AnyIPv4, 5555)) {
            log(QString("Failed to listen: %1").arg(server_.errorString()));
            return;
        }
        running_ = true;
        btn_->setText("Stop server");
        log("Server started on port 5555");
    } else {
        // Gracefully close existing clients
        for (QTcpSocket *s : std::as_const(clients_)) {
            s->disconnectFromHost();
            if (s->state() != QAbstractSocket::UnconnectedState)
                s->waitForDisconnected(200);
            s->deleteLater();
        }
        clients_.clear();

        server_.close();
        running_ = false;
        btn_->setText("Start server (port 5555)");
        log("Server stopped");
    }
}

void MainWindow::onNewConnection() {
    while (server_.hasPendingConnections()) {
        QTcpSocket* s = server_.nextPendingConnection();
        const qintptr desc = s->socketDescriptor();   // capture once (stable for logs)
        clients_.append(s);

        connect(s, &QTcpSocket::disconnected, this, [=]() {
            clients_.removeOne(s);
            log(QString("Client disconnected: %1").arg(desc));
            s->deleteLater();
        });

        log(QString("Client connected: %1").arg(desc));
        sendPacketTo(s);
    }
}

void MainWindow::sendPacketTo(QTcpSocket* s) {
    MyPacket pkt;
    pkt.userName         = "ServerResponse";
    pkt.clientId         = static_cast<quint64>(s->socketDescriptor());
    pkt.serverTime       = QDateTime::currentDateTime();
    pkt.connectedClients = static_cast<quint32>(clients_.size());

    QByteArray frame = packFrame(pkt);
    s->write(frame);
    s->flush();
}

void MainWindow::log(const QString& s) {
    log_->append(s);
}
