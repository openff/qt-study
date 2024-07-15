import QtQuick 2.12
import QtQuick.Window 2.12

import QtQuick.Controls 2.0
Window {
    visible: true
    width: 700
    height: 480
    title: qsTr("Hello World")


    Rectangle{
        id :rect1
        width: 20;
        height: 20;
        color: "red"

    }
    Rectangle{
        id:rect2
        y:rect1.height
        width: 20
        height: 20;
        color: "darkorange" // 深橘色
    }
    PropertyAnimation{
        id:myannimation
        targets:[rect1,rect2]
        properties: "width"
        from:30
        to:640


        duration: 3000
    }

    MouseArea{
        anchors.fill: parent
        onClicked: {
            myannimation.running=true
        }
    }


    Rectangle{
        id:rect3
        width: 200
        height: 200
        color: "black"
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.verticalCenter: parent.verticalCenter

        QtObject{
            id :mytimercount
            property int  count:0
            Component.onCompleted: { //初始化完成后执行某些操作。
                count=10;
            }

        }
    }

    Text {
        id: textcount
        anchors.centerIn: rect3
        color: "white"
        font.pixelSize: 50
    }

    Timer{
        id:timer
        interval: 1000
        repeat: true;  //重复触发事件
        triggeredOnStart: true;  //开始立刻触发

        onTriggered: { //触发的事件
            textcount.text=mytimercount.count;
            mytimercount.count--;
            if(mytimercount.count<0){
                timer.stop();
            }
        }
    }

    Button{
        width: rect3.width
        height: 30;
        anchors.top: rect3.bottom;
        anchors.left: rect3.left
        text: "start"

        onClicked: {
            mytimercount.count=10;
            timer.start();
        }

    }



    property int rangevalue: 100;
       property int nowrange:0;

       // 画布大小
       property int mw:300;
       property int mh:300;
       property int linewidth:3;

       // 画圆
       property double r:mh/2; // 圆心
       property double cr:r-20*linewidth; // 圆半径

       // 绘制曲线
       property int sx:0;
       property int sy:mh/2;
       property int axislength:mw; // 画轴长度
       property double wavewidth:0.01;  // 波浪宽度，数字越小越宽
       property double waveheight:5; // 波浪调度，数字越大越高
       property double speed:0.08;  // 波浪速度 数字越大速度越快
       property double xoffset:0; // 波浪x偏移量

       Canvas {
           id:mycanvas
           width: mw
           height: mh
           anchors.left: rect3.right

           onPaint: {
               var mytx=getContext("2d");

               mytx.clearRect(0,0,mw,mh);

               // 显示外面圈
               mytx.beginPath();
               mytx.strokeStyle='red'; // 红色
               mytx.arc(r,r,cr+2,0,2*Math.PI);
               mytx.stroke();

               mytx.beginPath();
               mytx.arc(r,r,cr,0,2*Math.PI);
               mytx.clip();

               // 显示曲线 sin
               mytx.save();
               var points=[];
               mytx.beginPath();

               for(var x = sx; x < sx + axislength; x += 20 / axislength){
                   var y = -Math.sin((sx + x) * wavewidth + xoffset);
                   var dy = mh * (1 - nowrange / 100 );
                   points.push([x, dy + y * waveheight]);
                   mytx.lineTo(x, dy + y * waveheight);
               }

               // 显示波浪
               mytx.lineTo(axislength,mh);
               mytx.lineTo(sx,mh);
               mytx.lineTo(points[0][0],points[0][1]);
               mytx.fillStyle='blue';
               mytx.fill();
               mytx.restore();

               // 显示百分数操作
               mytx.save();
               var size = 0.4*cr;
               mytx.font = size + 'px Arial';
               mytx.textAlign = 'center';
               mytx.fillStyle = "rgba(0, 255, 0, 0.8)";
               mytx.fillText(nowrange + '%', r, r + size / 2);
               mytx.restore();

               // 增加Rang值
               if(nowrange<=rangevalue)
               {
                   nowrange=nowrange+1;
               }

               if(nowrange>rangevalue){
                   nowrange=nowrange-1;
               }
               xoffset=xoffset+speed;
           }

           // 设计定时器
           Timer {
               id:mytimer
               running: false;
               repeat: true;
               interval: 100;
               onTriggered: {
                   parent.requestPaint();
               }
           }
       }

       // 设计命令按钮
       Button {
           id:mybutton
           width: 80;
           height: 30;
           anchors.horizontalCenter: parent.horizontalCenter

           text: "开始运行"
           onClicked: {
               if(mytimer.running==false)
               {
                   mytimer.start();
                   mybutton.text="停止运行";
               }
               else
               {
                   mytimer.stop();
                   mybutton.text="开始运行";
               }
           }
       }

}
