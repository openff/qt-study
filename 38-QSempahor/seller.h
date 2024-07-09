#ifndef SELLER_H
#define SELLER_H

#include<QThread>
#include<QSemaphore>
#include<QtDebug>
#include<QMutex>
class seller : public QObject
{
    Q_OBJECT

public:
    seller()=default;
    seller(QSemaphore* sem) : sem(sem) {i=0;}

signals:
    void emptyTicket();
public slots:
    void display(){

        while(sem->tryAcquire(3)) {
            qDebug() << this->objectName() << "售出："<<++i<<"个家庭"<<" 剩余票数："<<sem->available();
            QThread::yieldCurrentThread(); //让出当前时间片
        }

        emit emptyTicket();
    }

private:
    int i;
    QSemaphore *sem;

};

#endif // SELLER_H
