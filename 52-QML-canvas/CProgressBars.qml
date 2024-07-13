import QtQuick 2.9

Item {
    id:myroot

    property int size:150
    property int linewidth:5
    property real value:0

    property color primarycolor:"blue"      //加载线
    property color secondarycolor:"red"  //全场

    property int animationduration:1000

    width: size
    height: size

    //改变值触发
    onValueChanged: {
        mycanvas.degree=value*360;

    }

    Canvas{
        id:mycanvas

        property real degree:0

        anchors.fill: parent
        antialiasing: true

        onDegreeChanged: {
            requestPaint();
        }

        onPaint: {

            var ctx=getContext("2d");

            var x=myroot.width/2;
            var y=myroot.height/2;

            var radius=myroot.size/2-myroot.linewidth
            var startangle=(Math.PI/180)*270;
            var fullAngle=(Math.PI/180)*(270+  360);
            var progressAngle=(Math.PI/180)*(270+degree);

            ctx.reset();
            ctx.lineCap='round'; //线条端点的样式为圆角
            ctx.lineWidth=myroot.linewidth;

            ctx.beginPath(); //开始绘画 全场线
            ctx.arc(x,y,radius,startangle,fullAngle); //(x,y) 是圆弧的中心坐标。radius 是圆弧的半径。startangle 和 fullAngle 分别是起始角度和结束角度,单位是弧度。
            ctx.strokeStyle=myroot.secondarycolor;    //设置颜色
            ctx.stroke(); //绘画


            //加载线
            ctx.beginPath();
            ctx.arc(x,y,radius,startangle,progressAngle);
            ctx.strokeStyle=myroot.primarycolor;
            ctx.stroke();
        }


        Behavior on degree {
            NumberAnimation{//过渡动画设置时间
                duration: myroot.animationduration
            }
        }
    }

}
