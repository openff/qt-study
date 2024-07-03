#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    img1.load("C:/Users/jbj/Pictures/test/a.jpg");
    img2.load("C:/Users/jbj/Pictures/test/b.jpg");
    img3.load("C:/Users/jbj/Pictures/test/c.jpg");
    jpg1 =new QLabel;
    jpg2 =new QLabel;
    jpg3 =new QLabel;

    jpg1->setAlignment(Qt::AlignCenter);
    jpg1->setPixmap(QPixmap::fromImage(img1));

    jpg2->setAlignment(Qt::AlignCenter);
    jpg2->setPixmap(QPixmap::fromImage(img2));

    jpg3->setAlignment(Qt::AlignCenter);
    jpg3->setPixmap(QPixmap::fromImage(img3));

    QHBoxLayout* h=new QHBoxLayout;
    h->addWidget(jpg1);
    h->addWidget(jpg2);
    h->addWidget(jpg3);

    QWidget *wgt=new QWidget(this);
    QVBoxLayout* v= new QVBoxLayout(wgt);
    v->addLayout(h);
    status =new QLabel("鼠标按键提示信息!");
    status->setAlignment(Qt::AlignCenter);
    v->addWidget(status);

    setCentralWidget(wgt);//中心控件

    setGeometry(200,200,600,300);

    // 安装事件过滤
    jpg1->installEventFilter(this);
    jpg2->installEventFilter(this);
    jpg3->installEventFilter(this);

}

MainWindow::~MainWindow()
{
}
/*
 * 这个函数是 QObject 类的一个虚函数,需要在自定义的事件过滤器类中进行重写。
 * 它接受两个参数:
QObject* obj: 事件发生的目标对象。QEvent* event: 正在被处理的事件对象。
函数返回值:
如果事件过滤器处理了这个事件,返回 true。
如果事件过滤器没有处理这个事件,返回 false。这样事件就会继续传播给目标对象。
*/
bool MainWindow::eventFilter(QObject* watch,QEvent*e)   {
    if (watch  == jpg1){
        if(e->type() == QEvent::MouseButtonPress){// 鼠标移动区域事件，发生在窗户区域
            QMouseEvent *m =(QMouseEvent*)e;
            if(m->buttons() & Qt::LeftButton) status->setText("鼠标左键被按下：[左边图片]");
            if(m->buttons() & Qt::MidButton) status->setText("鼠标中键被按下：[左边图片]");
            if(m->buttons() & Qt::RightButton) status->setText("鼠标右键被按下：[左边图片]");

            //对当前图片进行放大2倍 创建了一个 QMatrix 对象,用于存储图像变换矩阵。
            QMatrix matrix;
            matrix.scale(2,2);
            QImage img =img1.transformed(matrix);
            jpg1->setPixmap(QPixmap::fromImage(img));
        }
        if(e->type()== QEvent::MouseButtonRelease)//鼠标松开事件
        {
            status->setText("鼠标按键已经释放：[左边图片]");
            jpg1->setPixmap(QPixmap::fromImage(img1));
        }

    }

    if (watch  == jpg2){
        if(e->type() == QEvent::MouseButtonPress){// 鼠标移动区域事件，发生在窗户区域
            QMouseEvent *m =(QMouseEvent*)e;
            if(m->buttons() & Qt::LeftButton) status->setText("鼠标左键被按下：[中间图片]");
            if(m->buttons() & Qt::MidButton) status->setText("鼠标中键被按下：[中间图片]");
            if(m->buttons() & Qt::RightButton) status->setText("鼠标右键被按下：[中间图片]");

            //对当前图片进行放大2倍
            QMatrix matrix;
            matrix.scale(2,2);
            jpg2->setPixmap(QPixmap::fromImage(img2.transformed(matrix)));
        }
        if(e->type()== QEvent::MouseButtonRelease)//鼠标松开事件
        {
            status->setText("鼠标按键已经释放：[中间图片]");
            jpg2->setPixmap(QPixmap::fromImage(img2));
        }

    }

    if (watch  == jpg3){
        if(e->type() == QEvent::MouseButtonPress){// 鼠标移动区域事件，发生在窗户区域
            QMouseEvent *m =(QMouseEvent*)e;
            if(m->buttons() & Qt::LeftButton) status->setText("鼠标左键被按下：[右边图片]");
            if(m->buttons() & Qt::MidButton) status->setText("鼠标中键被按下：[右边图片]");
            if(m->buttons() & Qt::RightButton) status->setText("鼠标右键被按下：[右边图片]");

            //对当前图片进行放大2倍
            QMatrix matrix;
            matrix.scale(2,2);
            jpg3->setPixmap(QPixmap::fromImage(img3.transformed(matrix)));
        }
        if(e->type()== QEvent::MouseButtonRelease)//鼠标松开事件
        {
            status->setText("鼠标按键已经释放：[右边图片]");
            jpg3->setPixmap(QPixmap::fromImage(img3));
        }

    }
    return QMainWindow::eventFilter(watch,e);
}
