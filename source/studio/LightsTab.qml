import QtQuick 2.12
import "."
Item { id: r; property var car
    Row { width: parent.width; height: 36
        T { width: parent.width-90; anchors.verticalCenter: parent.verticalCenter; color: Ui.muted; text: "Click a light to switch it on or off" }
        Btn { width: 90; text: "All off"; enabled: Object.keys(car.lights).length>0; onClicked: car.lightsOff() } }
    GridView { id: g; anchors.fill: parent; anchors.topMargin: 48; clip: true; cellWidth: width/6; cellHeight: cellWidth; model: 210; boundsBehavior: Flickable.StopAtBounds
        delegate: Item { width: g.cellWidth; height: width
            Rectangle { objectName: "light"+index; anchors.fill: parent; anchors.margins: 3; radius: 8; property bool on: !!r.car.lights[index]; color: on?"#2a4a86":m.containsMouse?Ui.hover:Ui.raised; border.width: on?2:0; border.color: Ui.accent
                Image { anchors.centerIn: parent; width: 32; height: 32; fillMode: Image.PreserveAspectFit; asynchronous: true; source: "image://img/etc/images/alarm/"+index+".png?"+theme.revision; sourceSize: Qt.size(64,64) }
                T { x: 5; y: 2; text: index; font.pixelSize: 9; color: Ui.muted }
                MouseArea { id: m; anchors.fill: parent; hoverEnabled: true; onClicked: r.car.light(index,!parent.on) } } } } }
