import QtQuick 2.12
import QtQuick.Window 2.12


import QtQuick.Controls 2.5  //使用Qt控件头文件
Window {
    visible: true
    width: 640
    height: 480
    title: qsTr("Hello World")

    Button{
        id:btn1
        text: "退出测试"
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 100

        onClicked: {
            Qt.quit();
        }
    }

    Rectangle {
        id: greenRect
        x:200
        y:200
        width: 50; height: 50
        color: "green"

        Rectangle {
            id: blueRect
            width: 10; height: 10
            color: "blue"
            //基于父类左上角 定位
            anchors.left: parent.left
            anchors.top: parent.top
        }
    }

    CheckBox{
        id:check1
        text: qsTr("广东省广州市")
        checked: true;
        x:100;y:100;
    }

    CheckBox{
        id:check2
        text: qsTr("广东省广州市")
        checked: true;
        x:50;y:50;

        //修改指示器
        indicator: Rectangle{
            //默认尺寸
            implicitHeight: 60
            implicitWidth: 60

            //点击颜色
            border.color: check2.down?"#18a81a":"" // 边框颜色
            radius: 30
            Rectangle{
                implicitHeight: 30
                implicitWidth: 30
                x:15;y:15;
                radius: 30
                color:  check2.down?"#18a81a":""
            }
        }

        //修改字体
        contentItem: Text {
            id: font1
            text:check2.text
            //字体大小
            font.pixelSize: 30
            color: check2.down?"#18a81a":""
            //修改对齐方式
            verticalAlignment: Text.AlignVCenter
            leftPadding:check2.implicitIndicatorWidth+check2.spacing
        }
    }


    Rectangle{
        id:irect
        x:250;y:250;
        width: 200;height: 60;

        state: "默认";
        states:[  //状态列表
            State {
                name: "默认"
                PropertyChanges {//定义属性值的变化过程,但不产生动画效果。
                    target: irect
                    color:"red"

                }
            },
            State {
                name: "blue"
                PropertyChanges {
                    target: irect
                    color:"blue"

                }
            }

        ]
        //过渡效果
        transitions: [
            Transition {
                from: "默认"
                to: "blue"
                PropertyAnimation{//用于在一段时间内平滑过渡地改变属性值,实现动画效果。
                    properties: "color,width,height"
                    duration: 2000
                }

            }

        ]

        Button{
            id:start
            anchors.top:irect.bottom
            anchors.left: irect.left
            text: "开始"
            onClicked: irect.state="blue";
        }
        Button{
            id:restart
            anchors.top:irect.bottom
            anchors.right: irect.right
            text: "复位"
            onClicked: irect.state="默认";
        }
    }
}
