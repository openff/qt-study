#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}
void MainWindow::closeEvent(QCloseEvent *event) // 可以通过参数event来控制是否让窗体关闭。
{

}

void MainWindow::fileNew() // 新建
{

}
void MainWindow::fileOpen() // 打开
{

}
void MainWindow::fileSave() // 保存
{

}
void MainWindow::fileSaveAs() // 另存为
{

}
void MainWindow::filePrint() // 打印
{

}
void MainWindow::filePrintPreview() // 文件打印预览
{

}
void MainWindow::printPreview(QPrinter *) // 打印预览
{

}

void MainWindow::undo() // 撤消
{

}
void MainWindow::redo() // 重做
{

}
void MainWindow::cut() // 剪切
{

}
void MainWindow::copy() // 复制
{

}
void MainWindow::paste() // 粘贴
{

}


void MainWindow::about() // 关于
{

}

void MainWindow::textBold() // 加粗
{

}
void MainWindow::textItalic() // 斜体
{

}
void MainWindow::textUnderline() // 下划线
{

}
void MainWindow::textAlign(QAction *a) // 文本对齐判断函数
{

}
void MainWindow::textStyle(int styleIndex) // 文本样式
{

}
void MainWindow::textFamily(const QString &f) // 函数设置文本格式
{

}
void MainWindow::textSize(const QString &p) // 文本大小
{

}
void MainWindow::textColor() // 文本颜色
{

}


void MainWindow::updateMenus() // 更新菜单
{

}
void MainWindow::updateWindowMenu() // 更新窗口菜单
{

}
child * MainWindow::createMyChild() // 创建子窗口对象
{

}
void MainWindow::setActiveSubWindow(QWidget *window) // 设置active激活窗口
{

}

void MainWindow::createActions() // 创建菜单动作
{

}
void MainWindow::createMenus() // 创建菜单
{

}
void MainWindow::createToolBars() // 创建工具条
{

}
void MainWindow::createStatusBar() // 创建状态条
{

}
void MainWindow::enabledText()         //使得【格式】下的各个子菜单项可用
{

}
void MainWindow::fontChanged(const QFont &f) // 字体更改
{

}
void MainWindow::colorChanged(const QColor &c) // 颜色更改
{

}
void MainWindow::alignmentChanged(Qt::Alignment a) // 对齐判断
{

}

child *activeMyChild() // 激活子窗口
{

}
QMdiSubWindow *findMyChild(const QString &fileName) // 查找子窗口
{

}
