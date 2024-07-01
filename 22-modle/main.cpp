#include "mainwindow.h"

#include <QApplication>
#include<QTreeView>
#include<QTableView>
#include<QListView>
#include<QSplitter>
#include<QDirModel>
/*
在 Qt 中,interview 是一个特殊的模型-视图交互机制,用于在视图和模型之间传递数据和交换事件。
具体来说:
1. 视图(View)
   - 视图表示用户界面中用于显示和编辑数据的组件,如 QTreeView、QTableView 等。
   - 视图负责从模型中获取数据并将其显示出来,同时还处理用户的交互操作。
2. 模型(Model)
   - 模型是数据的抽象表示,负责存储和管理应用程序的核心数据。
   - 模型独立于视图,不关心数据如何被呈现。
3. 委托(Delegate)
   - 委托负责控制视图中单个数据项目的绘制和编辑。
   - 委托位于视图和模型之间,对视图和模型进行解耦。
而 interview 就是视图和模型之间的通信机制。当视图需要从模型获取数据时,会发起一个 interview 请求。模型会响应这个请求,提供所需的数据。同样地,当用户在视图上进行编辑操作时,视图也会通过 interview 将编辑后的数据传回模型。

interview 的优点是:
1. 提高可重用性:视图和模型可以独立开发和测试。
2. 提高灵活性:可以方便地更换视图或模型而不影响其他组件。
3. 提高可维护性:各组件之间的职责明确,便于代码管理和调试。
总之,interview 是 Qt 中模型-视图-委托模式的一个重要组成部分,它通过定义标准化的数据交换接口,实现了视图和模型之间的解耦。
*/
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QDirModel dir;
    QTreeView tree;
    QTableView table;
    QListView list;

    tree.setModel(&dir);
    list.setModel(&dir);
    table.setModel(&dir);
    //设置文件夹列表位打开模式
    tree.setSelectionMode(QAbstractItemView::MultiSelection);
    //同步选择状态
    list.setSelectionModel(tree.selectionModel());
    //由于table没有设置选择模式 因此下行代码无效
    QObject::connect(&tree,SIGNAL(doubleClicked(QModelIndex)),
                     &table,SLOT(QTableView::setRootIndex(QModelIndex)));
    QObject::connect(&tree,SIGNAL(doubleClicked(QModelIndex)),
                     &list,SLOT(setRootIndex(QModelIndex)));

    QSplitter *sp = new QSplitter;
    sp->addWidget(&list);
    sp->addWidget(&tree);
    sp->addWidget(&table);

    sp->show();



    return a.exec();
}
