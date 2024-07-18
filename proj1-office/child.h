#ifndef CHILD_H
#define CHILD_H


#include<QTextEdit>
#include<QtPrintSupport/QPrinter>
#include<QFile>
#include<QString>
#include<QTextCodec>
#include <QFileDialog>
#include <QTextDocumentWriter>
#include <QTextCursor>
#include<QTextList>
#include<QMessageBox>
#include<QObject>
#include<QFileInfo>

class child:public QTextEdit
{
    Q_OBJECT
public:
    child();
    ~child();

    //新建文件
    void newFile();
    //导入文件
    bool loadFile(const QString &fname);
    bool save(); //保存
    bool saveAs(); //另存为
    bool saveFile(QString fname);
    QString userFriendlyCurrentFile(); //文件名称
    QString currentFile(){return _curfile;} //文件路劲
    //格式字体设置
    void mergeFormatOnWordOrSelection(const QTextCharFormat& format);
    //对齐
    void setAlign(int align);
    void setStyle(int style);// //段落标号、编号
protected:
    void closeEvent(QCloseEvent* e);

private:
    bool mayBeSave();//是否可以保存
    void setCurrentFile(const QString &fName);  //设置当前文件
    QString strippedName(const QString &fname);//脱离文件路劲 返回名称

    QString _curfile;   //当前文件
    bool _isUntitled; //判断是否命名

};

#endif // CHILD_H
