#ifndef MODLEEXTEND_H
#define MODLEEXTEND_H

#include<QAbstractTableModel>
class modleextend : public QAbstractTableModel
{
public:

    //自定义数据模型
    explicit modleextend(QObject *parent = 0);
public:
    // 系统自的model相关的函数进行重新定义
    virtual int rowCount(const QModelIndex &parent=QModelIndex()) const; // 行
    virtual int columnCount(const QModelIndex &parent=QModelIndex()) const; // 列
    virtual QVariant data(const QModelIndex &index,int role) const; // 显示数据
    virtual QVariant headerData(int section,Qt::Orientation orientateion,int role) const; // 设置表头数据
private:
    QVector<short> index;
    QVector<short> id;

    QMap<short,QString> id_index;
    QMap<short,QString> name_index;

    QStringList view_title;
};

#endif // MODLEEXTEND_H
