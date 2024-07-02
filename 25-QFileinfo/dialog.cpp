#include "dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
{
    this->setGeometry(200,200,200,150);
    grid=new QGridLayout(this);

    QLabel* pathk=new QLabel("文件路径名称: ");
    QLineEdit* pathv=new QLineEdit();
    QPushButton* pathPb=new QPushButton("选择文件");
    QHBoxLayout* one = new QHBoxLayout(this);
    one->addWidget(pathk);
    one->addWidget(pathv);
    one->addWidget(pathPb);
    grid->addLayout(one,0,0);

    QLabel* capacityk=new QLabel("容量大小: ");
    QLineEdit* capacityv=new QLineEdit();
    QHBoxLayout* two = new QHBoxLayout(this);
    two->addWidget(capacityk);
    two->addWidget(capacityv);
    grid->addLayout(two,1,0);

    QLabel* createk=new QLabel("文件创建时间: ");
    QLineEdit* createv=new QLineEdit();
    QHBoxLayout* three = new QHBoxLayout(this);
    three->addWidget(createk);
    three->addWidget(createv);
    grid->addLayout(three,2,0);

    QLabel* fin_updatek=new QLabel("最后修改时间: ");
    QLineEdit* fin_updatev=new QLineEdit();
    QHBoxLayout* four = new QHBoxLayout(this);
    four->addWidget(fin_updatek);
    four->addWidget(fin_updatev);
    grid->addLayout(four,3,0);

    QLabel* fin_selectk=new QLabel("最后访问时间: ");
    QLineEdit* fin_selectv=new QLineEdit();
    QHBoxLayout* five = new QHBoxLayout(this);
    five->addWidget(fin_selectk);
    five->addWidget(fin_selectv);
    grid->addLayout(four,4,0);

    QLabel* file=new QLabel("文件属性: ");
    grid->addWidget(file,5,0);

    QCheckBox* filek=new QCheckBox;
    QLabel* filev=new QLabel("文件");
    QCheckBox* hidek=new QCheckBox;
    QLabel* hidev=new QLabel("隐藏属性");
    QCheckBox* readk=new QCheckBox;
    QLabel* readv=new QLabel("只读权限");
    QCheckBox* writek=new QCheckBox;
    QLabel* writev=new QLabel("只写权限");
    QCheckBox* execk=new QCheckBox;
    QLabel* execv=new QLabel("执行权限");

    QHBoxLayout* six = new QHBoxLayout(this);
    six->addWidget(filek);
    six->addWidget(filev);

    six->addWidget(hidek);
    six->addWidget(hidev);
    six->addWidget(readk);
    six->addWidget(readv);
    six->addWidget(writek);
    six->addWidget(writev);
    six->addWidget(execk);
    six->addWidget(execv);

    grid->addLayout(six,6,0);

    QPushButton* getFileInfo=new QPushButton("获取文件属性详细信息",this);
    grid->addWidget(getFileInfo,7,0);

    QObject::connect(pathPb,&QPushButton::clicked,this,[this,pathv](){
        QString filepath = QFileDialog::getOpenFileName(this,tr("打开文件"),"/",tr("Files(*)"));
        pathv->setText(filepath);

    });

    QObject::connect(getFileInfo,&QPushButton::clicked,this,[=](){
        QString str =pathv->text();
        QFileInfo file(str);
        capacityv->setText(QString::number(file.size()));
        createv->setText(file.birthTime().toString());
        fin_updatev->setText(file.lastModified().toString());
        fin_selectv->setText(file.lastRead().toString());
        filek->setCheckState(file.isFile()?Qt::Checked:Qt::Unchecked);
        hidek->setCheckState(file.isHidden()?Qt::Checked:Qt::Unchecked);
        readk->setCheckState(file.isReadable()?Qt::Checked:Qt::Unchecked);
        writek->setCheckState(file.isWritable()?Qt::Checked:Qt::Unchecked);
        execk->setCheckState(file.isExecutable()?Qt::Checked:Qt::Unchecked);
    });

    setLayout(grid);
}

Dialog::~Dialog()
{
}

