#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QDesktopServices>
#include<QImage>
#include<QMenu>
#include<QJsonDocument>
#include<QJsonObject>
#include<QTcpSocket>
#include<QAbstractSocket>
#include<QMessageBox>
#include<QtNetwork>
namespace Ui {
class MainWindow;
}

class QLogin : public QMainWindow
{
    Q_OBJECT

public:
    explicit QLogin(QWidget *parent = nullptr);
    ~QLogin();

private slots:
    void on_pushButton_clicked();

private:
    Ui::MainWindow *ui;
private:
    QMenuBar* menuBar;
    QMenu* fileMenu;
    QTcpSocket *conn;
};

#endif // MAINWINDOW_H
