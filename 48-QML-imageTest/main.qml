import QtQuick 2.12
import QtQuick.Window 2.12

Window {
    visible: true
    width: 640
    height: 480
    title: qsTr("Image元素--测试程序")



    Column{
        anchors.centerIn: parent
        spacing: 8 //间隔
        Image {
            width: 60
            height: 60
            source: "qrc:/new/prefix1/C:/Users/jbj/Pictures/test/a.jpg"
            //填充模式不会变形
            fillMode: Image.Pad
        }

        Image {
            width: 20
            height: 20
            source: "qrc:/new/prefix1/C:/Users/jbj/Pictures/test/a.jpg"
            fillMode: Image.PreserveAspectFit // 图像填充模式--按照比例缩放填充 不裁剪
        }

        Image {
            width: 40
            height: 40
            source: "qrc:/new/prefix1/C:/Users/jbj/Pictures/test/a.jpg"

            fillMode: Image.TileVertically // 图像填充模式--水平填充 垂直复制


        }

        Image {
            width: 80
            height: 80
            source: "qrc:/new/prefix1/C:/Users/jbj/Pictures/test/a.jpg"
            fillMode: Image.TileHorizontally // 图像填充模式--垂直填充 水平复制

        }
    }
}
