import QtQuick 2.12
import "."
Flickable { id: f; property var car; contentHeight: col.height+24; clip: true; boundsBehavior: Flickable.StopAtBounds
    Column { id: col; width: parent.width; spacing: 10; readonly property real half: (width-8)/2
        Btn { objectName: "demo"; width: parent.width; icon_: car.demo?"\uE71A":"\uE768"; text: car.demo?"Stop demo drive":"Start demo drive"; primary: !car.demo; onClicked: car.demo=!car.demo }
        Sld { width: parent.width; name: "speed"; label: "Speed"; unit: "km/h"; to: 260; value: car.speed; onMoved: { var v=value; car.demo=false; car.speed=v } }
        Sld { width: parent.width; name: "rpm"; label: "Engine speed"; unit: "rpm"; to: 8000; value: car.rpm; onMoved: { var v=value; car.demo=false; car.rpm=v } }
        Sld { width: parent.width; label: "Fuel"; unit: "%"; to: 100; value: car.fuel; onMoved: car.fuel=value }
        Sld { width: parent.width; label: "Oil temperature"; unit: "°C"; from: 40; to: 150; value: car.oil; onMoved: car.oil=value }
        Sld { width: parent.width; label: "Coolant temperature"; unit: "°C"; from: 40; to: 130; value: car.water; onMoved: car.water=value }
        Sld { width: parent.width; label: "Outside temperature"; unit: "°C"; from: -20; to: 45; value: car.outside; onMoved: car.outside=value }
        T { text: "Gear"; color: Ui.muted }
        Seg { width: parent.width; name: "gear"; items: car.gears; current: car.gear; onPicked: { car.demo=false; car.gear=index } }
        T { text: "Doors and signals"; color: Ui.muted }
        Grid { columns: 2; spacing: 8; width: parent.width
            Repeater { model: ["Front left door","Front right door","Rear left door","Rear right door","Trunk","Hood"]; Btn { objectName: "door"+index; width: col.half; text: modelData; checked: car.doors[index]; onClicked: car.door(index,!car.doors[index]) } }
            Btn { objectName: "left"; width: col.half; text: "Left signal"; checked: car.left; onClicked: car.left=!car.left }
            Btn { width: col.half; text: "Right signal"; checked: car.right; onClicked: car.right=!car.right } } } }
