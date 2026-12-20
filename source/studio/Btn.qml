import QtQuick 2.12
import QtQuick.Templates 2.12 as C
import "."
C.Button {
    id: b
    property string icon_: ""; property bool primary: false; property bool flat_: false; property string tip: ""
    property color tint: Ui.text
    focusPolicy: Qt.TabFocus; hoverEnabled: true; opacity: enabled?1:.4
    implicitHeight: 36; implicitWidth: row.implicitWidth+(text?28:18); font.family: Ui.font; font.pixelSize: 13
    Accessible.name: text||tip
    background: Rectangle { radius: 8; border.width: b.visualFocus?2:0; border.color: "white"
        color: b.primary||b.checked ? (b.down?Qt.darker(Ui.accent,1.2):b.hovered?Qt.lighter(Ui.accent,1.1):Ui.accent) : b.down?Ui.line:b.hovered?Ui.hover:b.flat_?"transparent":Ui.raised
        Behavior on color { ColorAnimation { duration: 90 } } }
    contentItem: Item { Row { id: row; anchors.centerIn: parent; spacing: 8
        Text { visible: b.icon_; text: b.icon_; font.family: Ui.icons; font.pixelSize: 14; color: lab.color; anchors.verticalCenter: parent.verticalCenter }
        Text { id: lab; visible: b.text; text: b.text; font: b.font; color: b.primary||b.checked?"white":b.tint; anchors.verticalCenter: parent.verticalCenter } } }
    property bool used: false
    onClicked: used=true
    onHoveredChanged: if(!hovered) used=false
    Tip { text: b.tip; shown: b.hovered && !b.used && b.tip!=="" }
}
