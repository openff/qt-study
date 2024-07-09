#ifndef SELLERWORKER_H
#define SELLERWORKER_H
#include <QWaitCondition>
#include <QThread>
#include <QMutex>
#include <QQueue>
#include <QDebug>


//模拟售票
class SellerWorker : public QObject {
    Q_OBJECT
private:
    QQueue<int> *curTicket;
    QMutex* mtx;
    QWaitCondition* cond;
    int *curTicketid ;
public:
    SellerWorker()=default;
    SellerWorker(QQueue<int> *curTicket,
    QMutex* mtx,
    QWaitCondition* cond,
    int *curTicketid){
        this->curTicket=curTicket;
        this->mtx=mtx;
        this->cond=cond;
        this->curTicketid=curTicketid;
    }
    ~SellerWorker()=default;
public slots:
    void work() {
        while (1) {
            {
                QMutexLocker lock(mtx);
                if (!curTicket->isEmpty()) {

                    qDebug() << "售票：" << curTicket->front();
                    curTicket->pop_front();
                    cond->wakeOne(); //通知生产者 生产一张
                } else {
                    cond->wait(mtx);
                }
                QThread::usleep(1000);
            }
        }
    }
};
#endif // SELLERWORKER_H
