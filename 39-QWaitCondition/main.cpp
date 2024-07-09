#include <QCoreApplication>
#include"ProducWorker.h"
#include"ProducWorker.h"





int main(int argc, char *argv[]) {
    QCoreApplication a(argc, argv);

    QQueue<int> curTicket;

    QMutex mtx;
    QWaitCondition cond;
    int curTicketid =0;
    QThread t1, t2;

    SellerWorker *sellerWorker =new SellerWorker(&curTicket,&mtx,&cond,&curTicketid);
    ProducWorker *producWorker =new ProducWorker(&curTicket,&mtx,&cond,&curTicketid);

    sellerWorker->moveToThread(&t1);
    producWorker->moveToThread(&t2);



    QObject::connect(&t1, &QThread::started, sellerWorker, &SellerWorker::work);
    QObject::connect(&t2, &QThread::started, producWorker, &ProducWorker::work);

    t1.start();
    t2.start();



    return a.exec();
}
