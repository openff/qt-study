#include "widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("GraphicsView图形视图架构--应用程序测试");
    angle=3;
    scale=3;
    lean=3;

    Widget::setGrraphics();
}
void Widget::setGrraphics(){
    QPixmap * p = new QPixmap("C:\\Users\\jbj\\Downloads\\Telegram Desktop\\IMG_5039.JPG");
    pix =new pixmapItem(p);
    pix->setPos(0,0);

    QGraphicsScene* sence =new QGraphicsScene;
    sence->setSceneRect(-200,-200,380,380);
    sence->addItem(pix);

    view = new QGraphicsView;
    view->setScene(sence);
    view->setMinimumSize(600,400);

    frame = new QFrame;
    Widget::setGrraphicsRight();

    QHBoxLayout* h =new QHBoxLayout(this);
    h->addWidget(view);
    h->addWidget(frame);

    setLayout(h);
}
void Widget::setGrraphicsRight(){
    QSlider* rotate =new QSlider;
    rotate->setOrientation(Qt::Horizontal);
    rotate->setRange(0,360);
    QHBoxLayout *hrotate=new QHBoxLayout;
    hrotate->addWidget(rotate);
    QGroupBox *rotategroup=new QGroupBox("图形旋转");
    rotategroup->setLayout(hrotate);

    QSlider* scale =new QSlider;
    scale->setOrientation(Qt::Horizontal);
    scale->setRange(0,2*this->scale);
    scale->setValue(this->scale);
    QHBoxLayout *hscale=new QHBoxLayout;
    hscale->addWidget(scale);
    QGroupBox *gscale=new QGroupBox("图形缩放");
    gscale->setLayout(hscale);

    QSlider* lean =new QSlider;
    lean->setOrientation(Qt::Horizontal);
    lean->setRange(0,2*this->lean);
    lean->setValue(this->lean);
    QHBoxLayout *hlean=new QHBoxLayout;
    hlean->addWidget(lean);
    QGroupBox *glean=new QGroupBox("图形倾斜");
    glean->setLayout(hlean);


    QVBoxLayout* v =new QVBoxLayout(this);
    v->addWidget(rotategroup);
    v->addWidget(gscale);
    v->addWidget(glean);

    frame->setLayout(v);


    connect(rotate,QOverload<int>::of(&QSlider::valueChanged),this,[this](int values){
        view->rotate(values - this->angle);
        angle=values;
    });

    connect(scale,QOverload<int>::of(&QSlider::valueChanged),this,[this](int values){
        qreal qs;
        if(values > this->scale){
            qs = pow(1.1,(values-this->scale));
        }else{
            qs = pow(1/1.1,(this->scale - values));
        }
        view->scale(qs,qs);
        this->scale=values;
    });

    connect(lean,QOverload<int>::of(&QSlider::valueChanged),this,[this](int values){
        view->shear((values-this->lean)/2.0,0);
        this->lean=values;
    });
}
Widget::~Widget()
{
}

