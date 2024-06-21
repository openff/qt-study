#include "dialog.h"
#include "ui_dialog.h"
/*
    QFileDialog 主要函数介绍：
    打开文件对话框
    QString filePath = QFileDialog::getOpenFileName(
                                    this,                   // 父窗口对象
                                    tr("Open File"),        // 对话框标题
                                    QDir::homePath(),       // 初始目录     这里使用用户的家目录。
                                    tr("All Files (*.*)"));  // 文件过滤器  这里设置为显示所有类型的文件。

    QFileInfo
    构造函数:
    QFileInfo(const QString& file): 根据给定的文件路径创建 QFileInfo 对象。
    QFileInfo(const QFile& file): 根据给定的 QFile 对象创建 QFileInfo 对象。
    QFileInfo(const QDir& dir, const QString& file): 根据给定的目录和文件名创建 QFileInfo 对象。
    文件属性:
    bool exists(): 检查文件是否存在。
    bool isFile(): 检查是否为常规文件。
    bool isDir(): 检查是否为目录。
    bool isSymLink(): 检查是否为符号链接。
    bool isWritable(): 检查文件是否可写。
    bool isReadable(): 检查文件是否可读。
    bool isExecutable(): 检查文件是否可执行。
    文件路径:
    QString fileName(): 获取文件名。
    QString baseName(): 获取文件名的基本名称(不含扩展名)。
    QString completeSuffix(): 获取文件扩展名。
    QString absoluteFilePath(): 获取文件的绝对路径。
    QString canonicalPath(): 获取文件的规范路径。
    文件时间:
    QDateTime created(): 获取文件创建时间。
    QDateTime lastModified(): 获取文件最后修改时间。
    QDateTime lastRead(): 获取文件最后访问时间。
    文件大小:
    qint64 size(): 获取文件大小(以字节为单位)。
    文件权限:
    bool permission(QFile::Permissions permissions): 检查文件是否具有指定的权限。
    目录相关:
    QString path(): 获取文件所在目录的路径。
    QString absolutePath(): 获取文件所在目录的绝对路径。
    QString canonicalPath(): 获取文件所在目录的规范路径。


    QColorDialog 打开颜色选择对话框
    QColor select = QColorDialog::getColor(Qt::red,this,"选择颜色对话框");//默认颜色，父窗口，对话框标题

    QInputDialog  打开输入对话框
    QString text = QInputDialog::getText(
        this,                       // 父窗口
        "Enter Text",               // 对话框标题
        "Please input some text:",  // 提示文本
        QLineEdit::Normal,          // 文本框回显模式
        "Default Text"              // 初始文本
        &ok                         // 用于返回用户是否确认
    );

    自定义按钮
    QMessageBox::AcceptRole: 表示这个按钮是一个接受操作的按钮,通常位于对话框的右侧。
    QMessageBox::RejectRole: 表示这个按钮是一个拒绝操作的按钮,通常位于对话框的右侧。
    QMessageBox::DestructiveRole: 表示这个按钮执行一个破坏性的操作,通常位于对话框的左侧。
    QMessageBox::HelpRole: 表示这个按钮用于显示帮助信息。
    QMessageBox::YesRole: 表示这个按钮用于表示"是"。
    QMessageBox::NoRole: 表示这个按钮用于表示"否"。
    QMessageBox::ApplyRole: 表示这个按钮用于应用当前设置。
    QMessageBox::ResetRole: 表示这个按钮用于重置设置。
*/
Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);
    setGeometry(300,300,400,400);
    grid = new QGridLayout(this);
    grid->setHorizontalSpacing(40);   // 设置水平网格线宽度
    grid->setVerticalSpacing(40);

    Dialog::setFileDialog();

    Dialog::setColorDialog();

    Dialog::setFontDialog();

    Dialog::setInputDialog();

    //消息对话框
    Dialog::setMessageBox();

    //自定义消息框  借助QMessageBox
    Dialog::setMYselftMessageBox();
}
void Dialog::setMYselftMessageBox(){
    QLabel* lb = new QLabel("自定义消息框：");
    QLabel* data = new QLabel;
    QPushButton* pb = new QPushButton("测试");

    QVBoxLayout * V = new QVBoxLayout;
    V->addWidget(lb);
    V->addWidget(pb);
    V->addWidget(data);

    connect(pb,QOverload<bool>::of(&QPushButton::clicked),this,[this,data](){
            QMessageBox box;
            box.setWindowTitle("自定义消息框测试");

            QPushButton* pb1 = box.addButton("yes",QMessageBox::ActionRole);
            QPushButton* pb2 = box.addButton("no",QMessageBox::RejectRole);

            box.setIconPixmap(QPixmap(QSize(100, 100)));
            box.exec();

            // 判断用户点击按钮 yes no
            if(box.clickedButton() == pb1)
            {
                data->setText("用户点击YES按钮");
            }
            else if(box.clickedButton() == pb2)
            {
                data->setText("用户点击NO按钮");
            }
    });


    grid->addLayout(V,2,3);
}
void Dialog::setMessageBox(){
     QLabel* displabel=new QLabel("请你选择一个消息框:");

     QPushButton* questionbutton=new QPushButton("question"); // 问题消息框命令按钮
     QPushButton* informationbutton=new QPushButton("information"); // 信息消息框命令按钮
     QPushButton* warningbutton=new QPushButton("warning"); // 警告消息框命令按钮
     QPushButton* criticalbutton=new QPushButton("critical"); // 错误消息框命令按钮
     QPushButton* aboutbutton=new QPushButton("about"); // 关于消息框命令按钮
     QPushButton* aboutqtbutton=new QPushButton("aboutQt"); //

     QVBoxLayout * v = new QVBoxLayout;
     v->addWidget(displabel);
     QHBoxLayout * h = new QHBoxLayout;
     h->addWidget(questionbutton);
     h->addWidget(informationbutton);
     h->addWidget(warningbutton);
     QHBoxLayout * h2 = new QHBoxLayout;
     h2->addWidget(criticalbutton);
     h2->addWidget(aboutbutton);
     h2->addWidget(aboutqtbutton);
     v->addLayout(h);
     v->addLayout(h2);

     grid->addLayout(v,2,1);

     //槽函数传参
     /*
      * 5.0
        signals:
            void qpbSignal(QPushButton*);
        public slots:
            void setMessageBoxSLOT(QPushButton* pb);
        */
     //先建立 信号与我的自定义信号映射   注意conenct参数5可指定类型  DirectConnection多线程不做同步 QueuedConnection做同步
     connect(questionbutton, &QPushButton::clicked, this, &Dialog::setMessageBoxSLOT);
     connect(informationbutton, &QPushButton::clicked, this, &Dialog::setMessageBoxSLOT);
     connect(criticalbutton, &QPushButton::clicked, this, &Dialog::setMessageBoxSLOT);
     connect(warningbutton, &QPushButton::clicked, this, &Dialog::setMessageBoxSLOT);
     connect(aboutbutton, &QPushButton::clicked, this, &Dialog::setMessageBoxSLOT);
     connect(aboutqtbutton, &QPushButton::clicked, this, &Dialog::setMessageBoxSLOT);
}
void Dialog::setMessageBoxSLOT() {
    //获取发起信号的对象
    QPushButton* button = qobject_cast<QPushButton*>(sender());
    QString str = button->text();
    if (str == "question") {
        QMessageBox::question(this, "Question", "This is a question message box.");
    } else if (str == "information") {
        QMessageBox::information(this, "Information", "This is an information message box.");
    } else if (str == "warning") {
        QMessageBox::warning(this, "Warning", "This is a warning message box.");
    } else if (str == "critical") {
        QMessageBox::critical(this, "Critical", "This is a critical message box.");
    } else if (str == "about") {
        QMessageBox::about(this, "About", "This is an about message box.");
    } else if (str == "aboutQt") {
        QMessageBox::aboutQt(this, "aboutQt消息框测试");
    }
}

void Dialog::setInputDialog(){
    QLabel * student = new QLabel("学生:");
    QPushButton* studentV = new QPushButton("修改信息");
    QTextEdit* studentk = new QTextEdit("张三");
    studentk->setReadOnly(true);

    QHBoxLayout * h= new QHBoxLayout;
    h->addWidget(student);
    h->addWidget(studentk);
    h->addWidget(studentV);

    QLabel * student2 = new QLabel("性别:");
    QPushButton* studentV2 = new QPushButton("修改信息");
    QTextEdit* studentk2 = new QTextEdit("男");

    QHBoxLayout * h2= new QHBoxLayout;
    h2->addWidget(student2);
    h2->addWidget(studentk2);
    h2->addWidget(studentV2);

    QVBoxLayout * set= new QVBoxLayout;
    set->addLayout(h);
    set->addLayout(h2);
    grid->addLayout(set,2,0);


    connect(studentV,&QPushButton::clicked,this,[this,studentk](){
        bool ok =false;
        QString result =  QInputDialog::getText(this,"修改姓名","请输入你的新姓名",
                                                QLineEdit::Normal,studentk->toPlainText(),&ok);
        if(ok && !result.isEmpty())
            studentk->setText(result);
    });

    connect(studentV2,&QPushButton::clicked,this,[this,studentk2](){
        bool ok =false;
        QString result =  QInputDialog::getText(this,"修改性别","请输入你的新性别",
                                                QLineEdit::Normal,studentk2->toPlainText(),&ok);
        if(ok && !result.isEmpty())
            studentk2->setText(result);
    });
}
void Dialog::setFontDialog(){
     QTextEdit * text = new QTextEdit("这是字体样式 QWER");
     QPushButton* fontv = new QPushButton();
     QLabel* fontk = new QLabel("请选择字体格式:");
     QHBoxLayout * h = new QHBoxLayout;
     h->addWidget(fontk);
     h->addWidget(fontv);

     connect(fontv,&QPushButton::clicked,this,[this,text](){
        bool ok;
        QFont  select = QFontDialog::getFont(&ok,QFont("微软雅黑", 20), this, "选择字体");//初始字体、父窗口、对话框标题
        if(ok){
           text->setFont(select );
        }
     });

     grid->addLayout(h,0,3);
     grid->addWidget(text,1,3);
}
void Dialog::setColorDialog(){
    QLabel* colork = new QLabel("请选择颜色:");
    QPushButton* colorV= new QPushButton();
    QFrame* fram = new QFrame(this);
    //设置形状和背景填充
    fram->setFrameShape(QFrame::Box);
    fram->setAutoFillBackground(true);

    QHBoxLayout * h = new QHBoxLayout;
    h->addWidget(colork);
    h->addWidget(colorV);

    grid->addLayout(h,0,1);
    grid->addWidget(fram,1,1);

    //赋予选择颜色，改变fram颜色
    connect(colorV,&QPushButton::clicked,this,[this,fram](){
        QColor select = QColorDialog::getColor(Qt::red,this,"选择颜色对话框");

        if(select.isValid()){
            fram->setPalette(QPalette(select));
        }
    });



}
void Dialog::setFileDialog(){
    QLabel* filenaemk =new QLabel("文件名称:");
    QLabel* filesizek =new QLabel("文件大小：");
    QTextEdit* textname =new QTextEdit;
    QTextEdit* textsize =new QTextEdit;

    QPushButton* filenaemv = new QPushButton("选择...");
    QPushButton* getFileSize = new QPushButton("获取文件大小");

    QHBoxLayout * f1 =new QHBoxLayout(this);
    f1->addWidget(filesizek);
    f1->addWidget(textsize);
    f1->addWidget(getFileSize);

    QHBoxLayout * f2 =new QHBoxLayout(this);
    f2->addWidget(filenaemk);
    f2->addWidget(textname);
    f2->addWidget(filenaemv);



    grid->addLayout(f1,1,0);
    grid->addLayout(f2,0,0);

    //给按钮赋予 选择文件，获取路径
    QObject::connect(filenaemv, &QPushButton::clicked, this, [this,textname](){
        QString filepath = QFileDialog::getOpenFileName(this,tr("打开文件"),"/",tr("Files(*)"));
        textname->setText(filepath);
    });
     //给按钮赋予 根据文件获取大小
    QObject::connect(getFileSize,&QPushButton::clicked,this,[textsize,textname](){
            QString filepath = textname->toPlainText();
            QFileInfo finfo(filepath);
            textsize->setText(QString::number(finfo.size()));
    });

}
Dialog::~Dialog()
{
    delete ui;
}

