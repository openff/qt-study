#ifndef WIDGET_H
#define WIDGET_H
//这个是服务器端
#include <QWidget>


#include<QAbstractSocket>
#include<QtWebSockets>
#include<QtWebSockets/QWebSocketServer>
#include<QJsonDocument>
#include<QJsonObject>



QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:
    void on_sendpb_clicked();

private:
    Ui::Widget *ui;

    class QWebSocketServer *webServer;
    QList<QWebSocket*> sockets;
public slots:
    void MyselfNewConnectCallBackSlot(); //新连接回调


};
#endif // WIDGET_H
