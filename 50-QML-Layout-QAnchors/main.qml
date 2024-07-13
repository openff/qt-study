import QtQuick 2.12
import QtQuick.Window 2.12

Window {
    visible: true
    width: 640
    height: 480
    title: qsTr("Hello World")


    Text {
        id: title
        text: qsTr("我是测试文本")
        x:100;y:100;


        anchors.topMargin: 300
        color: "blue";
        font.pixelSize: 25;
    }

    Rectangle{
        id :rect
        x:50;y:100
        anchors.horizontalCenter: parent.horizontalCenter;
        anchors.verticalCenter: parent.verticalCenter

        width: 200;
        height: 200;

        color: "cyan"
        border.width: 20
        border.color: "red"

        radius: 10;

        TextInput{
            id:rect_text;
            width: 50;
            height: 50;

            anchors.top:parent.top
            anchors.topMargin: 30
            anchors.left: parent.left
            anchors.leftMargin: 30

            color: "blue"
            //字体
            font.pixelSize: 22
            focus: true;

        }


    }


}
