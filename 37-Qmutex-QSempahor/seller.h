#ifndef SELLER_H
#define SELLER_H


#include<QThread>
#include<QMutex>
#include<QDebug>
class seller :public QThread
{
    Q_OBJECT
public:
    seller()=default;
    seller(int* data,QMutex *m){
        tickets=data;
        mtx=m;
    }
signals:
    void ticketsFinsh();
public:
    void run() override{
        while ((*tickets) > 0) { //多线程经典问题 双锁机制
            mtx->lock();
            if((*tickets) > 0){
                mtx->unlock();
                mtx->lock();
                qDebug()<<this->objectName()<<" : " <<--(*tickets);

                mtx->unlock();
                QThread::usleep(100);
            }
        }

        ticketsFinsh();
    }
private:
    int* tickets; // 票
    QMutex *mtx;
};

#endif // SELLER_H
