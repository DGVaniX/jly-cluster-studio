import QtQuick 2.12
import "."
// Steering-wheel buttons. Supports holding a button down.
Item { id: p; implicitWidth: 300; implicitHeight: 116
    Repeater { model: [["up","\uE70E",92,0],["left","\uE76B",50,40],["ok","",92,40],["right","\uE76C",134,40],["down","\uE70D",92,80]]
        Rectangle { id: k; objectName: "wheel_"+modelData[0]; x: modelData[2]; y: modelData[3]; width: 38; height: 36; radius: modelData[0]==="ok"?18:8
            property bool lit: false; color: lit||m.pressed?Ui.accent:m.containsMouse?Ui.hover:Ui.raised; Accessible.role: Accessible.Button; Accessible.name: modelData[0]
            Connections { target: cluster; onButton: if(name===modelData[0]) k.lit=down }
            Text { anchors.centerIn: parent; text: modelData[1]||"OK"; font.family: modelData[1]?Ui.icons:Ui.font; font.pixelSize: 13; font.weight: Font.DemiBold; color: "white" }
            MouseArea { id: m; anchors.fill: parent; hoverEnabled: true; onPressed: cluster.press(modelData[0]); onReleased: cluster.release(modelData[0]); onCanceled: cluster.release(modelData[0]) } } }
    Btn { objectName: "wheel_menu"; x: 192; y: 14; width: 108; icon_: "\uE700"; text: cluster.menuOpen?"Close menu":"Menu"; primary: !cluster.menuOpen; onClicked: cluster.toggleMenu() }
    Btn { objectName: "wheel_back"; x: 192; y: 58; width: 108; icon_: "\uE72B"; text: "Back"; onClicked: cluster.tap("back") }
    T { x: 0; y: 2; text: ""; visible: false } }
