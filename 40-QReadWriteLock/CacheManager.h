#ifndef CACHEMANAGER_H
#define CACHEMANAGER_H
#include <QDebug>
#include <QReadWriteLock>
#include <QThread>
#include <QVector>

class CacheManger : public QObject
{
    Q_OBJECT
public:
    CacheManger() {}
    virtual ~CacheManger() {}
    CacheManger( QVector<int> * data,QReadWriteLock* rwLock) :m_data(data),m_rwLock(rwLock){}

    void readData(int index) {
        while(1){
            m_rwLock->lockForRead();
            qDebug() << "Reading data at index:" << index << "- Data:" << m_data->at(index);
            m_rwLock->unlock();

        }
    }

    void writeData(int &sum) { //sum
        int &value = sum;
        while (1) {
            m_rwLock->lockForWrite();
            value+=1;
            int index =value % 5;
            (*m_data)[index] = value;
            qDebug() << "Writing data at index:" << index << "- Data:" << value;
            m_rwLock->unlock();
            QThread::usleep(1000);
        }
    }
private:
    QVector<int> * m_data ;
    QReadWriteLock* m_rwLock;
};
#endif // CACHEMANAGER_H
