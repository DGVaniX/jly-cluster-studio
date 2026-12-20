import QtQuick 2.12
import QtQuick.Templates 2.12 as C
import "."
Item { id: r; property string label; property string unit; property alias from: s.from; property alias to: s.to; property alias value: s.value; property string name; signal moved()
    implicitHeight: 46
    T { text: r.label; color: Ui.muted } T { anchors.right: parent.right; text: Math.round(s.value)+" "+r.unit; font.weight: Font.DemiBold }
    C.Slider { id: s; objectName: r.name; y: 20; width: parent.width; height: 24; focusPolicy: Qt.NoFocus; onMoved: r.moved(); Accessible.name: r.label
        background: Rectangle { y: 10; width: s.width; height: 4; radius: 2; color: Ui.raised; Rectangle { width: s.handle.x+8; height: 4; radius: 2; color: Ui.accent } }
        handle: Rectangle { x: s.visualPosition*(s.width-width); y: 4; width: 16; height: 16; radius: 8; color: "white"; scale: s.pressed?1.15:1; Behavior on scale { NumberAnimation { duration: 80 } } } } }
