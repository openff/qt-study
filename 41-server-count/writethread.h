#ifndef WRITETHREAD_H
#define WRITETHREAD_H

#include<QThread>
#include<QTcpSocket>
#include<QtNetwork>  //cs两端的对象
#include<QByteArray>
#include<QDataStream>

class WriteThread : public QThread
{
Q_OBJECT
public:
    WriteThread()=default;
    ~WriteThread()=default;
     WriteThread(int socket,QObject* obj);
    void run() override;
signals:
    void myerror(QTcpSocket::SocketError socketerror);

private:
    int socketdescriptor; //记录描述符
};

#endif // WRITETHREAD_H
