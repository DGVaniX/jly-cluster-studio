import QtQuick 2.12
import "."
// Shade box, hue strip, ready-made colours and a hex field.
Column { id: p; spacing: 10; property real h: .6; property real s: .9; property real v: 1; readonly property color value: Qt.hsva(h,s,v,1)
    function set(c){ h=Math.max(0,c.hsvHue); s=c.hsvSaturation; v=c.hsvValue }
    Rectangle { objectName: "pick_shade"; width: parent.width; height: 110; radius: 8; color: Qt.hsva(p.h,1,1,1)
        Rectangle { anchors.fill: parent; radius: 8; gradient: Gradient { orientation: Gradient.Horizontal; GradientStop { position: 0; color: "white" } GradientStop { position: 1; color: "#00ffffff" } } }
        Rectangle { anchors.fill: parent; radius: 8; gradient: Gradient { GradientStop { position: 0; color: "#00000000" } GradientStop { position: 1; color: "black" } } }
        Rectangle { x: p.s*parent.width-8; y: (1-p.v)*parent.height-8; width: 16; height: 16; radius: 8; color: p.value; border.color: "white"; border.width: 2 }
        MouseArea { anchors.fill: parent; preventStealing: true; function f(m){ p.s=Math.max(0,Math.min(1,m.x/width)); p.v=1-Math.max(0,Math.min(1,m.y/height)) } onPressed: f(mouse); onPositionChanged: f(mouse) } }
    Rectangle { objectName: "pick_hue"; width: parent.width; height: 18; radius: 9
        gradient: Gradient { orientation: Gradient.Horizontal; GradientStop { position: 0; color: "#f00" } GradientStop { position: .17; color: "#ff0" } GradientStop { position: .33; color: "#0f0" } GradientStop { position: .5; color: "#0ff" } GradientStop { position: .67; color: "#00f" } GradientStop { position: .83; color: "#f0f" } GradientStop { position: 1; color: "#f00" } }
        Rectangle { x: p.h*(parent.width-18); width: 18; height: 18; radius: 9; color: Qt.hsva(p.h,1,1,1); border.color: "white"; border.width: 2 }
        MouseArea { anchors.fill: parent; preventStealing: true; function f(m){ p.h=Math.max(0,Math.min(.999,m.x/width)) } onPressed: f(mouse); onPositionChanged: f(mouse) } }
    Row { spacing: 6
        Repeater { model: ["#1c69d4","#00b7ff","#00e0a4","#7ddc1f","#ffd400","#ff7a00","#ff2d2d","#ff3fa4","#ffffff"]
            Rectangle { objectName: "swatch"+index; width: 24; height: 24; radius: 12; color: modelData; border.width: Qt.colorEqual(p.value,modelData)?3:0; border.color: "white"; MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: p.set(parent.color) } } }
        Rectangle { width: 74; height: 24; radius: 6; color: Ui.raised; TextInput { id: hex; anchors.centerIn: parent; text: p.value.toString(); color: Ui.text; font.family: Ui.font; font.pixelSize: 12; selectByMouse: true; maximumLength: 7
                onEditingFinished: { if(/^#[0-9a-fA-F]{6}$/.test(text)) p.set(Qt.darker(text,1)); text=Qt.binding(function(){ return p.value.toString() }); focus=false } } } }
}
