#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>

#include<QVBoxLayout>
#include<QLineEdit>
#include<QFileInfoList>
#include<QDir>
#include<QListWidget>
#include<QListWidgetItem>
#include<QStringList>


class Dialog : public QDialog
{
    Q_OBJECT

public:
    Dialog(QWidget *parent = nullptr);
    ~Dialog();
public:
    QVBoxLayout* v;
    QLineEdit *le;
    QListWidget* ls;

public:
    // 显示目录和文件所对应图标
    void display(QFileInfoList &list);

public slots:
    //修改路径
    void displayPath(QDir);
    //修改控件
    void displayItem(QListWidgetItem *);
};
#endif // DIALOG_H
