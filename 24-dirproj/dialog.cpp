#include "dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
{
    setGeometry(200,200,500,300);

    le=new QLineEdit("/");
    ls=new QListWidget(this);
    v= new QVBoxLayout(this);
    v->addWidget(le);
    v->addWidget(ls);

    QString root ="/";
    QStringList rule("*");
    QDir dir(root);

    QFileInfoList list= dir.entryInfoList(rule);
    display(list);
    //当用户按下 Enter 键或 Return 键时该信号会被触发。
    connect(le,SIGNAL(returnPressed()),this,SLOT(displayPath(DIR)));
    connect(ls,SIGNAL(itemDoubleClicked(QListWidgetItem*)),this,SLOT(displayItem(QListWidgetItem*)));
}

Dialog::~Dialog()
{
}
// 显示目录和文件所对应图标
void Dialog::display(QFileInfoList &list){
    ls->clear();

    for(int i=0;i<list.size();i++){
        QFileInfo file=list.at(i);

        QIcon ico;

        if(file.isDir()){
            ico.addFile(":/new/prefix1/dir.jpg");
        }
        else if(file.isFile()){
            ico.addFile(":/new/prefix1/file.jpg");
        }

        QListWidgetItem* item=new QListWidgetItem(ico,file.fileName());
        ls->addItem(item);
    }
}


//修改列表控件
void Dialog::displayPath(QDir dir){
    QStringList rule("*");
    //QDir::AllEntries 表示包括文件和目录。 QDir::DirsFirst表示首先返回目录项,然后是文件项。
    QFileInfoList list =dir.entryInfoList(rule,QDir::AllEntries,QDir::DirsFirst);
    display(list);

}
//修改路径
void Dialog::displayItem(QListWidgetItem *item){
    QDir dir(le->text()); //记录当前

    dir.cd(item->text());//cd 双击的
    le->setText(dir.absolutePath());
    displayPath(dir);
}
