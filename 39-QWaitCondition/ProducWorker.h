#ifndef PRODUCWORKER_H
#define PRODUCWORKER_H

#include"SellerWorker.h"

//模拟生产
class ProducWorker : public QObject {
    Q_OBJECT
private:
    QQueue<int> *curTicket;
    QMutex* mtx;
    QWaitCondition* cond;
    int *curTicketid ;
public:
    ProducWorker()=default;
    ProducWorker(QQueue<int> *curTicket,
    QMutex* mtx,
    QWaitCondition* cond,
    int *curTicketid){
        this->curTicket=curTicket;
        this->mtx=mtx;
        this->cond=cond;
        this->curTicketid=curTicketid;
    }
    ~ProducWorker()=default;
public slots:
    void work() {
        while (1) {
            {
                QMutexLocker lock(mtx);
                if (curTicket->length() < 20) { //假设最大生产20张票

                    int data=++(*curTicketid);
                    qDebug() << "生产票：" <<data ;
                    curTicket->push_back(data);
                    cond->wakeAll(); //通知商店售票一张

                } else {
                    cond->wait(mtx); //超过则等待销售
                }
                QThread::usleep(1000);
            }
        }
    }
};
#endif // PRODUCWORKER_H
