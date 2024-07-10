#ifndef HTTPSERVER_H
#define HTTPSERVER_H

#include<QObject>

#include<QTcpServer>
#include<QTcpSocket>

#include<QString>
class HttpServer : public QObject
{
    Q_OBJECT
public:
    explicit HttpServer(QObject *parent = nullptr);

    ~HttpServer(){
        socket->close();
    }
public:
    QTcpSocket *socket;
    QTcpServer *server;
public slots:
    void MyselfNewConnectCalllSlot(); // 连接
};

#endif // HTTPSERVER_H
