#include <QCoreApplication>
#include"CacheManager.h"

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    QVector<int> m_data = {1, 2, 3, 4, 5};
    QReadWriteLock m_rwLock;


    for(int i=0;i<5;i++){
        QThread* t =new QThread;
        CacheManger* read = new CacheManger(&m_data,&m_rwLock);
        read->moveToThread(t);

        QObject::connect(t,&QThread::started,read,[read,i](){
                read->readData(i);
        });
        t->start();
    }

    int sum=0;
    for(int i=0;i<3;i++){
        QThread* t =new QThread;
        CacheManger* write = new CacheManger(&m_data,&m_rwLock);
        write->moveToThread(t);

        QObject::connect(t,&QThread::started,write,[write,&sum](){  //3个线程对缓冲区循环写入数据

              write->writeData(sum);

        });
        t->start();
    }
    return a.exec();
}
