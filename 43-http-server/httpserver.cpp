#include "httpserver.h"

HttpServer::HttpServer(QObject *parent) : QObject(parent)
{
    server =new QTcpServer(this);
    //连接回调
    connect(server,&QTcpServer::newConnection,this,&HttpServer::MyselfNewConnectCalllSlot);
    //开始监听
    if(!server->listen(QHostAddress::Any,8088))
    {
        qDebug()<<"\n致命错误：Web服务器没有启动，请重新检查!"<<endl;
    }
    else
    {
        qDebug()<<"\n正常启动：Web服务器端口:8088，等待客户端连接......"<<endl;;
    }
}
void HttpServer::MyselfNewConnectCalllSlot(){
    socket = server->nextPendingConnection();  //获取连接
    while(!(socket->waitForReadyRead(100))); //等待套接字是否有可读数据。 一直阻塞线程等待,直到有可读数据到达套接字,或者超时返回。

    QString webdata;
    webdata.resize(1000);
    webdata=socket->read(1000);

    qDebug()<<"正常运行：从浏览器读取数据信息......"<<webdata;

    //封装http协议
    socket->write("HTTP/1.1 200 OK\r\n");
    socket->write("Content-Type: text/html\r\n");
    socket->write("Connection: close\r\n");
    socket->write("Refresh: 3\r\n\r\n"); // 每秒刷新Web浏览器
    socket->write("<!DOCTYPE>"
                  "<html>"
                  "<header>"
                  "<meta http-equiv=\"Content-Type\" content=\"text/html; charset=utf-8\"/>"
                  "<title>HttpServer</title>"
                  "</header>"
                  "<body>客户端已经连接HttpSever服务器秒数为：");

    QByteArray byte;
    static qint16 icount=0;
    byte.setNum(icount++);
    socket->write(byte);
    socket->write("</html>");
    /*
    flush() 不会等待数据真正发送出去,只是把数据从本地缓冲区 flush 到内核缓冲区。
    如果输出缓冲区没有数据,flush() 有可能不做任何操作。
    调用 flush() 可以确保目前为止写到 socket 的所有数据都发送给对端,而不是 buffered 在本地。
    一般在发送完请求或应答后调用,保证数据及时发送出去。
    */
    socket->flush(); //刷新 socket 对象的输出缓冲区。


    connect(socket, &QTcpSocket::disconnected, socket, &QTcpSocket::deleteLater);
    socket->disconnectFromHost();
}
