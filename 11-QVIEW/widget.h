#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include<QGridLayout>
/*
在 Qt 中,控件(Widget)是构建 UI 界面的基本元素,而视图(View)则是用于管理和显示数据模型的专门控件。
控件(Widget)用于构建应用程序的用户界面。
视图(View)通常用于显示列表、表格、树形结构等数据。
*/

//三大视图  清单 树 列表
//列表数据的视图控件
#include<QListView>
#include<QStringListModel>
#include<QMessageBox>
//树型视图
#include<QTreeView>
#include<QStandardItemModel>
//列表视图
#include<QTableView>


//三大控件  清单 树 列表
#include<QListWidget>
#include<QTreeWidget>
#include<QTableWidget>
#include<QList>
#include<QString>

QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

    void setQListView();
    void setQTreeView();
    void setQTableView();
    void setQTableWidget();
    void setQListWidget();
    void setQTreeWidget();
public slots:
    void QListViewslot(const QModelIndex &data);

private:
    Ui::Widget *ui;

    QGridLayout* qgrid;
};
#endif // WIDGET_H
