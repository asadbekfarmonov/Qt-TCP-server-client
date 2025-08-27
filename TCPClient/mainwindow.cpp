#include "mainwindow.h"
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    auto *central = new QWidget(this);
    auto *vbox = new QVBoxLayout(central);
    auto *form = new QFormLayout;

    edUserName_ = new QLineEdit;   edUserName_->setReadOnly(true);
    edClientId_ = new QLineEdit;   edClientId_->setReadOnly(true);
    edServerTime_ = new QLineEdit; edServerTime_->setReadOnly(true);
    edConnected_ = new QLineEdit;  edConnected_->setReadOnly(true);

    form->addRow("userName:", edUserName_);
    form->addRow("clientId:", edClientId_);
    form->addRow("serverTime:", edServerTime_);
    form->addRow("connectedClients:", edConnected_);

    btnConnect_ = new QPushButton("Connect to 127.0.0.1:5555");
    lblStatus_  = new QLabel("Status: idle");

    vbox->addLayout(form);
    vbox->addWidget(btnConnect_);
    vbox->addWidget(lblStatus_);
    setCentralWidget(central);
    setWindowTitle("TCPClient");

    connect(btnConnect_, &QPushButton::clicked, this, &MainWindow::connectToServer);
    connect(&socket_, &QTcpSocket::readyRead, this, &MainWindow::onReadyRead);
    connect(&socket_, &QTcpSocket::errorOccurred, this, &MainWindow::onErrorOccurred);
}

void MainWindow::connectToServer() {
    resetFrame();
    lblStatus_->setText("Status: connecting…");
    socket_.connectToHost("127.0.0.1", 5555);
}

void MainWindow::onReadyRead() {
    while (tryReadFrame()) { /* keep draining */ }
}

bool MainWindow::tryReadFrame() {
    QDataStream in(&socket_);
    in.setVersion(QDataStream::Qt_6_5);

    if (blockSize_ == 0) {
        if (socket_.bytesAvailable() < (int)sizeof(quint32)) return false;
        in >> blockSize_;
    }
    if (socket_.bytesAvailable() < blockSize_) return false;

    QByteArray payload = socket_.read(blockSize_);
    QDataStream payIn(payload);
    payIn.setVersion(QDataStream::Qt_6_5);

    MyPacket pkt;
    payIn >> pkt;

    edUserName_->setText(pkt.userName);
    edClientId_->setText(QString::number(static_cast<qulonglong>(pkt.clientId)));
    edServerTime_->setText(pkt.serverTime.toString(Qt::ISODate));
    edConnected_->setText(QString::number(pkt.connectedClients));
    lblStatus_->setText("Status: received packet");

    blockSize_ = 0;
    return true;
}

void MainWindow::onErrorOccurred(QAbstractSocket::SocketError) {
    lblStatus_->setText(QString("Error: %1").arg(socket_.errorString()));
}

void MainWindow::resetFrame() { blockSize_ = 0; }
