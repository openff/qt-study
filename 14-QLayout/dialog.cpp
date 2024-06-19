#include "dialog.h"
#include "ui_dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);
    setGeometry(200,200,400,400);
    grid =new QGridLayout(this);

    setQLayout();

    Dialog::setQLayoutRight();
    //在一个固定的区域内,允许用户进行切换数据
    setStackWidget();
}
void Dialog::setStackWidget(){
    //跟单例模式类似一样，尽管设置了很多 但是只有一个显示。
    QStackedWidget * single = new QStackedWidget();
    single->addWidget(new QLabel("想吃饭"));
    single->addWidget(new QLabel("想睡觉"));
    single->addWidget(new QLabel("想学习"));
    single->setCurrentIndex(2);
    qDebug()<<single->count();  //获取界面数量  3


    QComboBox * combox = new QComboBox(this);
    combox->addItem("选项1");
    combox->addItem("选项2");
    combox->addItem("选项3");

    QHBoxLayout* h = new QHBoxLayout();
    h->addWidget(single);
    h->addWidget(combox);
    h->setMargin(20);
    h->setSpacing(20);

    QObject::connect(combox,QOverload<const int>::of(&QComboBox::currentIndexChanged),
                     this,[single](const  int index){
            single->setCurrentIndex(index);
    });

    grid->addLayout(h,1,0);
}
void Dialog::setQLayoutRight(){
    QLabel* title = new QLabel("个人简历:");
    QTextEdit* data = new QTextEdit();
    QPushButton* yes = new QPushButton("确认");
    QPushButton* no = new QPushButton("取消");

    QVBoxLayout * v = new QVBoxLayout;
    v->addWidget(title);
    v->addWidget(data);
    QHBoxLayout* h = new QHBoxLayout;
    h->addWidget(yes);
    h->addWidget(no);
    v->addLayout(h);

    grid->addLayout(v,0,1);
}
void Dialog::setQLayout(){
    QLabel* namek = new QLabel("员工姓名：");
    QTextEdit* nameV=new QTextEdit(this);

    QLabel* sexK =new QLabel("员工性别：");
    QComboBox* sexV = new QComboBox();
    sexV->addItem("男");
    sexV->addItem("女");

    QLabel* sexDepartK = new QLabel("部门：");
    QTextEdit* sexDepartV = new QTextEdit();

    QGridLayout* leftgrid = new QGridLayout(this);
    leftgrid->addWidget(namek,0,0);
    leftgrid->addWidget(nameV,0,1);
    leftgrid->addWidget(sexK,1,0);
    leftgrid->addWidget(sexV,1,1);
    leftgrid->addWidget(sexDepartK,2,0);
    leftgrid->addWidget(sexDepartV,2,1);
    //用于设置布局中列/行的拉伸系数   拉伸系数：当窗口比例拉大，会根据系数占比扩大。
    leftgrid->setColumnStretch(0, 1); // 第1列拉伸系数为1
    leftgrid->setColumnStretch(1, 2); // 第2列拉伸系数为2

    grid->addLayout(leftgrid,0,0);
}
Dialog::~Dialog()
{
    delete ui;
}

