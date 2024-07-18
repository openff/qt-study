#include "child.h"

child::child() {
    /*
Qt::WA_QuitOnClose: 关闭最后一个窗口时,应用程序也会退出。
Qt::WA_StaticContents: 指示窗口部件的内容不需要重新绘制,可以提高性能。
Qt::WA_TranslucentBackground: 设置背景透明。
Qt::WA_NoSystemBackground: 禁用窗口的系统背景绘制。
当Qt::WA_DeleteOnClose属性被设置后,关闭这个小部件时,Qt会自动释放其占用的内存资源。这对于动态创建的小部件非常有用,可以避免内存泄漏问题。
        */
    setAttribute(Qt::WA_DeleteOnClose); //关闭窗口时销毁
    _isUntitled = true;
}

child::~child(){

}

//新建文件
void child::newFile(){
    static int currentCounetNumber = 1;
    _isUntitled = true;
    _curfile = tr("word文档-%1").arg(currentCounetNumber++);
    setWindowTitle(_curfile);
}
//导入文件
bool child::loadFile(const QString &fname){//加载并显示一个文件的内容
    if(!fname.isEmpty()){
        if(!QFile::exists(fname))return false;
        QFile f(fname);
        if(!f.open(QFile::ReadOnly))return false;
        // 提供一个字节数组,QByteArray可用于存储原始字节（包括“\ 0” ）和传统的8位 “\ 0” 端接字符串 .
        QByteArray data = f.readAll();

        // Qt 使用 Unicode 来存储、绘制、操作字符串。 在许多情况下，可能希望处理使用不同编码的数据。
        QTextCodec *codec = QTextCodec::codecForName("UTF-8");
        QString str = codec->toUnicode(data);

        if(Qt::mightBeRichText(str)){
            //富文本处理
            this->setHtml(str);
        }
        else{
            //设置为简单文本处理
            str=QString::fromLocal8Bit(data);
            this->setPlainText(str);
        }

        setCurrentFile(fname);
        //文档内容发生变化时做出响应
        connect(document(),&QTextDocument::contentsChanged,this,[this](){
            // 在设置改变时，设置窗口已修改
            setWindowModified(document()->isModified());
        });

    }
}
bool child::save() //保存
{
    if(_isUntitled){
        return saveAs();
    }
    else{
        saveFile(_curfile);
    }

}
bool child::saveAs() //另存为
{
    QString fname = QFileDialog::getSaveFileName(this,"另存为",_curfile,"HTML 文档 (*.htm *.html);;所有文件 (*.*)");
    if(fname.isEmpty()) return false;
    return saveFile(fname);

}
bool child::saveFile(QString fname){

    if(!(fname.endsWith(".htm",Qt::CaseInsensitive)
          || fname.endsWith(".html", Qt::CaseInsensitive))){ //html类型文件
        fname +=".html";
    }
    QTextDocumentWriter write(fname);
    bool result = write.write(this->document());
    if(result) setCurrentFile(fname);

    return result;
}
QString child::userFriendlyCurrentFile(){
    return strippedName(_curfile);
}
//格式字体设置
void child::mergeFormatOnWordOrSelection(const QTextCharFormat& format){//作用是对当前光标所在单词或选中的文本应用指定的字符格式。
    QTextCursor cursor=this->textCursor(); //选中块
    if(!cursor.hasSelection()){
        cursor.select(QTextCursor::WordUnderCursor); //没有选中，则当前位置的单词为块
    }
    //应用到块中
    cursor.mergeCharFormat(format);
    //更新编辑器的当前字符格式，以便后续输入一致格式
    this->mergeCurrentCharFormat(format);
}
//对齐
void child::setAlign(int align){
    switch (align) {
    case 1:
        this->setAlignment(Qt::AlignLeft | Qt::AlignAbsolute); // 水平方向靠左。绝对
        break;
    case 2:
        this->setAlignment(Qt::AlignHCenter);
        break;
    case 3:
        this->setAlignment(Qt::AlignRight | Qt::AlignAbsolute); // 水平方向靠右。
               break;
    case 4:
        this->setAlignment(Qt::AlignJustify);// 水平方向调整间距两端对齐。
        break;
    default:
        this->setAlignment(Qt::AlignCenter);
        break;
    }
}
//段落标号、编号
void child::setStyle(int style)//  作用是设置文本编辑器中文本列表的样式。
{
    // 获取当前的文本光标对象。
    QTextCursor cursor = this->textCursor();

    if(style != 0 ){
         // # 样式为圆圈
        QTextListFormat::Style stylename = QTextListFormat::ListDisc;
         switch (style) {
         default:
         case 1:
             stylename = QTextListFormat::ListDisc; // # 样式为圆圈
             break;
         case 2:
             stylename = QTextListFormat::ListCircle; // # 样式为空心圆圈
             break;
         case 3:
             stylename = QTextListFormat::ListSquare;// 样式为方块
             break;
         case 4:
             stylename = QTextListFormat::ListDecimal; // 小写阿拉伯数字，最大4999
             break;
         case 5:
             stylename = QTextListFormat::ListLowerAlpha; // 小写拉丁字符，按字母顺序
             break;
         case 6:
             stylename = QTextListFormat::ListUpperAlpha; // 大写拉丁字符，按字母顺序
             break;
         case 7:
             stylename = QTextListFormat::ListLowerRoman; // 小写罗马数字，最大4999
             break;
         case 8:
             stylename = QTextListFormat::ListUpperRoman; // 大写罗马数字，最大4999
             break;
         }


         cursor.beginEditBlock();
         //获取当前光标所在文本块的格式
         QTextBlockFormat blockfmt = cursor.blockFormat();
         QTextListFormat listfmt;
         if (cursor.currentList()) {//获取当前列表的格式

            listfmt = cursor.currentList()->format();
         } else {
             //如果当前光标不在列表中 创建一个新的列表格式并增加缩进级别。
             listfmt.setIndent(blockfmt.indent() + 1); //listfmt缩进级别+1
             blockfmt.setIndent(0);  //将当前块格式的缩进级别设置为 0,以避免列表项之间出现额外的缩进。
             cursor.setBlockFormat(blockfmt);
         }

         listfmt.setStyle(stylename);
         cursor.createList(listfmt);
         cursor.endEditBlock();

    }else{// 重置块格式,将对象索引设置为 -1。
        QTextBlockFormat bfmt;
        bfmt.setObjectIndex(-1);
        cursor.mergeBlockFormat(bfmt);
    }
}
void child::closeEvent(QCloseEvent* e){
    if(mayBeSave()){
        e->accept();
    }
    else{
        e->ignore();
    }
}

//是否可以保存
bool child::mayBeSave()// 判断是否修改且保存文档
{
    if(!document()->isModified())return true;
    QMessageBox::StandardButton ret =
             QMessageBox::warning(this, tr("Myself Qt Word"),tr("文档'%1'已被修改,保存吗?").arg(userFriendlyCurrentFile()),QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
    if(ret ==QMessageBox::Save)
    {
        return save();
    }else if(QMessageBox::Cancel){
        return false;
    }
    return true;


}
void child::setCurrentFile(const QString &fName) //设置当前文件
{
    //获取完整路径
    _curfile = QFileInfo(fName).canonicalFilePath();
    _isUntitled = false;
    document()->setModified(false);
    setWindowModified(false);
    setWindowTitle(userFriendlyCurrentFile() + "[*]");
}
QString child::strippedName(const QString &fname)//脱离文件路劲 返回名称
{
    return QFileInfo(fname).fileName();
}

