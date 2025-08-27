#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTcpSocket>
#include <QLineEdit>
#include <QPushButton>
#include <QFormLayout>
#include <QLabel>
#include "common.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

private slots:
    void connectToServer();
    void onReadyRead();
    void onErrorOccurred(QAbstractSocket::SocketError);

private:
    void resetFrame();
    bool tryReadFrame();

    QTcpSocket socket_;
    quint32 blockSize_ = 0;

    // UI
    QLineEdit *edUserName_, *edClientId_, *edServerTime_, *edConnected_;
    QPushButton *btnConnect_;
    QLabel *lblStatus_;
};

#endif // MAINWINDOW_H
