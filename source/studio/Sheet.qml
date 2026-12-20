import QtQuick 2.12
import "."
// Centred dialog over a dimmed window. Esc or a click outside closes it.
FocusScope { id: s; property string title: ""; property int boxWidth: 440; default property alias body: col.data
    visible: false; z: 10; anchors.fill: parent
    function open(){ visible=true; forceActiveFocus() }
    function close(){ visible=false }
    Keys.onEscapePressed: close()
    Rectangle { anchors.fill: parent; color: "#a0000000"; MouseArea { anchors.fill: parent; hoverEnabled: true; acceptedButtons: Qt.AllButtons; onClicked: s.close(); onWheel: wheel.accepted=true } }
    Rectangle { anchors.centerIn: parent; width: s.boxWidth; height: col.height+head.height+62; radius: 14; color: Ui.panel; border.color: Ui.line
        MouseArea { anchors.fill: parent }
        T { id: head; x: 24; y: 24; width: parent.width-48; text: s.title; font.pixelSize: 18; font.weight: Font.DemiBold }
        Column { id: col; x: 24; anchors.top: head.bottom; anchors.topMargin: 14; width: parent.width-48; spacing: 14 } } }
