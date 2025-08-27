#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTextEdit>
#include <QPushButton>
#include <QList>
#include "common.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

private slots:
    void startStop();
    void onNewConnection();

private:
    void log(const QString& s);
    void sendPacketTo(QTcpSocket* s);

    QTcpServer server_;
    QList<QTcpSocket*> clients_;
    bool running_ = false;

    // simple UI
    QPushButton* btn_;
    QTextEdit*   log_;
};

#endif // MAINWINDOW_H
