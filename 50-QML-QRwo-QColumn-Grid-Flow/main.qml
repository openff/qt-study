import QtQuick 2.12
import QtQuick.Window 2.12

Window {
    visible: true
    width: 610
    height: 480
    title: qsTr("Hello World")

    Rectangle{
        id:myrow
        x:30;y:0;
        width: 200;
        height: 200;
        border.color: "red"
        border.width: 20
        Text {
            id: rowtext
            text: qsTr("Row布局")
            x:10;y:10
        }
        Row{
            anchors.centerIn: parent
            spacing: 20
            Rectangle{color:"green";width: 10;height: 10 }
            Rectangle{color:"red";width: 10;height: 10 }
            Rectangle{color:"blue";width: 10;height: 10 }
            Rectangle{color:"cyan";width: 10;height: 10 }
            Rectangle{color:"orange";width: 10;height: 10 }
            Rectangle{color:"black";width: 10;height: 10 }
        }
    }


    Rectangle{
        id:mycolum
        anchors.top: myrow.bottom
        width: 200
        height: 200
        border.width: 4
        border.color: "green"
        // radius:数字
        Text {
            id: coloumtext
            text: qsTr("Column布局")
            x:10;y:10
        }
        Column{
            anchors.centerIn: parent // 相对背景父窗口居中
            spacing: 10 // 设置行与行之间的间距
            Rectangle{color:"green";width: 10;height: 10 }
            Rectangle{color:"red";width: 10;height: 10 }
            Rectangle{color:"blue";width: 10;height: 10 }
            Rectangle{color:"cyan";width: 10;height: 10 }
            Rectangle{color:"orange";width: 10;height: 10 }
            Rectangle{color:"black";width: 10;height: 10 }
        }
    }


    Rectangle{
        id:mygrid
        anchors.left: myrow.right
        width: 200
        height: 200
        border.width: 4
        border.color: "blue"

        Text {
            id: gridtext
            text: qsTr("网格布局")
            x:10;y:10
        }
        Grid{
            anchors.centerIn: parent // 相对背景父窗口居中
            spacing: 20 // 设置行与行之间的间距
            columns: 5
            Rectangle{color:"green";width: 10;height: 10 }
            Rectangle{color:"red";width: 10;height: 10 }
            Rectangle{color:"blue";width: 10;height: 10 }
            Rectangle{color:"cyan";width: 10;height: 10 }
            Rectangle{color:"orange";width: 10;height: 10 }
            Rectangle{color:"black";width: 10;height: 10 }
            Rectangle{color:"green";width: 10;height: 10 }
            Rectangle{color:"red";width: 10;height: 10 }
            Rectangle{color:"blue";width: 10;height: 10 }
            Rectangle{color:"cyan";width: 10;height: 10 }
            Rectangle{color:"orange";width: 10;height: 10 }
            Rectangle{color:"black";width: 10;height: 10 }
            Rectangle{color:"green";width: 10;height: 10 }
            Rectangle{color:"red";width: 10;height: 10 }
            Rectangle{color:"blue";width: 10;height: 10 }
            Rectangle{color:"cyan";width: 10;height: 10 }
            Rectangle{color:"orange";width: 10;height: 10 }
            Rectangle{color:"black";width: 10;height: 10 }
            Rectangle{color:"green";width: 10;height: 10 }
            Rectangle{color:"red";width: 10;height: 10 }
            Rectangle{color:"blue";width: 10;height: 10 }
            Rectangle{color:"cyan";width: 10;height: 10 }
            Rectangle{color:"orange";width: 10;height: 10 }
            Rectangle{color:"black";width: 10;height: 10 }
            Rectangle{color:"green";width: 10;height: 10 }
        }
    }


    Rectangle{
        id:myflow
        width: 200
        height: 200
        border.color: "red"
        border.width: 4

        anchors.top:mygrid.bottom
        anchors.left: mygrid.left

        Text {
            id: flowtext
            text: qsTr("flow布局")
            x:10;y:10
        }
        //流水线
        Flow{
                //  填充方式
                anchors.fill:parent
                anchors.margins: 5
                spacing: 20 // 设置行与行之间的间距

                Rectangle{color:"green";width: 10;height: 10 }
                Rectangle{color:"red";width: 10;height: 10 }
                Rectangle{color:"blue";width: 10;height: 10 }
                Rectangle{color:"cyan";width: 10;height: 10 }
                Rectangle{color:"orange";width: 10;height: 10 }
                Rectangle{color:"black";width: 10;height: 10 }
                Rectangle{color:"green";width: 10;height: 10 }
                Rectangle{color:"red";width: 10;height: 10 }
                Rectangle{color:"blue";width: 10;height: 10 }
                Rectangle{color:"cyan";width: 10;height: 10 }
                Rectangle{color:"orange";width: 10;height: 10 }
                Rectangle{color:"black";width: 10;height: 10 }
                Rectangle{color:"green";width: 10;height: 10 }
                Rectangle{color:"red";width: 10;height: 10 }
                Rectangle{color:"blue";width: 10;height: 10 }
                Rectangle{color:"cyan";width: 10;height: 10 }
                Rectangle{color:"orange";width: 10;height: 10 }
                Rectangle{color:"black";width: 10;height: 10 }
                Rectangle{color:"green";width: 10;height: 10 }
                Rectangle{color:"red";width: 10;height: 10 }
                Rectangle{color:"blue";width: 10;height: 10 }
                Rectangle{color:"cyan";width: 10;height: 10 }
                Rectangle{color:"orange";width: 10;height: 10 }
                Rectangle{color:"black";width: 10;height: 10 }
                Rectangle{color:"green";width: 10;height: 10 }
            }
    }

}
