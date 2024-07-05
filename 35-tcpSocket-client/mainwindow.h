#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include<QTcpSocket>
#include<QtNetwork>


QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_send_clicked();

    void on_tcpconnect_clicked();

    void on_tcpclose_clicked();

private:
    void closeEvent(QCloseEvent* event)override;

    Ui::MainWindow *ui;
    QTcpSocket* client;
};
#endif // MAINWINDOW_H
