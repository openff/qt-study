#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("图形绘制综合案例");
    draw = new drawWidget();
    setCentralWidget(draw); //设置中心控件


    MainWindow::setToolbar();

    setMinimumSize(600,400);

}
void MainWindow::setToolbar(){
    stylek = new QLabel("线性样式：");
    stylev= new QComboBox;
    stylev->addItem("实线",static_cast<int>(Qt::SolidLine));
    stylev->addItem("虚线",static_cast<int>(Qt::DashLine));
    stylev->addItem("点线",static_cast<int>(Qt::DotLine));
    stylev->setCurrentIndex(0);
    this->draw->setStyle(stylev->currentData().toInt());


    widthk= new QLabel("线宽");
    widthv = new QSpinBox();
    widthv->setValue(2);
    widthv->setSingleStep(2);
    this->draw->setWidths(2);


    color =new QToolButton();
    colorv =new QPixmap(20,20);
    colorv->fill(Qt::black);
    color->setIcon(QIcon(*colorv));
    this->draw->setColor(Qt::black);


    clear = new QToolButton;
    clear->setText("清空画板");

    QToolBar * bar =addToolBar("工具栏");
    bar->addWidget(stylek);
    bar->addWidget(stylev);
    bar->addWidget(widthk);
    bar->addWidget(widthv);
    bar->addWidget(color);
    bar->addWidget(clear);

    //设置线性样式功能
    connect(stylev, QOverload<int>::of(&QComboBox::currentIndexChanged),this, [this](){
            int selectedPenStyle = stylev->currentData().toInt();
            this->draw->setStyle(selectedPenStyle);
    });
    //设置字宽功能
    connect(widthv, QOverload<int>::of(&QSpinBox::valueChanged),draw,&drawWidget::setWidths);
    //设置颜色功能
    connect(color,&QToolButton::clicked,this, [this](){
        QColor color =QColorDialog::getColor(Qt::black,this);
        if(color.isValid()){ //重设颜色并替换图标
            this->draw->setColor(color);
            this->colorv->fill(color);
            this->color->setIcon(QIcon(*colorv));
        }
    });

    //设置清除功能
    connect(clear,&QToolButton::clicked,draw,&drawWidget::drawClear);
}

MainWindow::~MainWindow()
{
}

