#include "modleextend.h"



modleextend::modleextend(QObject *parent):QAbstractTableModel(parent)
{
       id_index[1]="2022001";
       id_index[2]="2022002";
       id_index[3]="2022003";
       id_index[4]="2022004";
       id_index[5]="2022005";

       name_index[1]="张三";
       name_index[2]="李四";
       name_index[3]="王五";
       name_index[4]="刘山";
       name_index[5]="张平";

       index<<1<<2<<3<<4<<5;

     view_title<<"id"<<"员工号"<<"姓名";
}
int modleextend::rowCount(const QModelIndex &parent) const {
    return index.size();
}

int modleextend::columnCount(const QModelIndex &parent) const {
    return 2;
}

// 显示数据  index 参数指定了要查询的单元格位置,role 参数指定了要获取的数据的角色
QVariant modleextend::data(const QModelIndex &index,int role) const{
    if(!index.isValid())return QVariant();

    if(role==Qt::DisplayRole)
    {
        switch (index.column()) {
        case 0:
            return id_index[this->index[index.row()]];
            break;
        case 1:
            return name_index[this->index[index.row()]];
            break;
        default:
            return QVariant();
        }
    }
}
 // 设置表头数据 section 参数指定了要查询的行或列索引,orientation 参数指定了表头的方向(水平或垂直),role 参数指定了要获取的数据的角色。
QVariant modleextend::headerData(int index,Qt::Orientation orientateion,int role) const{
    if(role==Qt::DisplayRole && orientateion==Qt::Horizontal)
            return view_title[index];

        return QAbstractTableModel::headerData(index,orientateion,role);

}
