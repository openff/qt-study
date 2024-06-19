#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    grid=new QGridLayout(this);
    //标签控件
    Widget::setLabelImg();
    //文本浏览控件
    Widget::setQTextBrowser();
    //显示进度的控件
    Widget::setQProgressBar();
    //显示计数器
    Widget::setLCD();
}
void Widget::setLCD(){
    // 设置显示位数
    int * n =new int(0);
    this->ui->plcd->setDigitCount(3);
    this->ui->plcd->display(0);

    connect(this->ui->prestart,&QPushButton::clicked,this,[n,this](){
        *n=0;
        this->ui->plcd->display(*n);
    });

    connect(this->ui->psub,&QPushButton::clicked,this,[n,this](){
        (*n)--;
        this->ui->plcd->display(*n);
    });

    connect(this->ui->padd,&QPushButton::clicked,this,[n,this](){
        (*n)++;
        this->ui->plcd->display(*n);
    });


}
void Widget::setQProgressBar(){
    this->ui->probar->setRange(0,100000);
    this->ui->probar->setValue(0);

    connect(this->ui->pb,&QPushButton::clicked,this,[this](){
            for(int i=1;i<=1000000;i++)
           {
               for(int j=0;j<1;j++)
               {
                   this->ui->probar->setValue(i);
               }
           }
    });
}
void Widget::setQTextBrowser(){
    QTextBrowser* browser = new QTextBrowser(this);
    browser->setFixedSize(300,300);
    browser->setAlignment(Qt::AlignCenter);
    QString result;
    QFile f("d:\\VS\\Qtproj\\13-display-widgets\\13-display-widgets.pro");

    if(!(f.open(QIODevice::ReadOnly | QIODevice::Text))){
        QMessageBox::critical(nullptr,"失败","文件错误");
    }

    while (!f.atEnd()) {
        QByteArray data = f.readLine();
        QString temp(data);
        result.append(temp);
    }

    browser->setText(result);
    grid->addWidget(browser,0,1);
}
void Widget::setLabelImg(){
    QLabel* label = new QLabel(this);
    QImage * img = new QImage();
    if(!img->load(":/new/prefix1/C:/Users/jbj/Downloads/Telegram Desktop/IMG_5037.JPG"))
    {
        QMessageBox::warning(nullptr,"失败","图片资源路径有误");
        delete img;
        return ;
    }
    label->setPixmap(QPixmap::fromImage(*img));
    label->setFixedSize(300,300);
    label->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    grid->addWidget(label,0,0);
}
Widget::~Widget()
{
    delete ui;
}

