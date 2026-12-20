import QtQuick 2.12
import QtQuick.Templates 2.12 as C
import "."
// Button that opens a list of choices.
Btn { id: d; property var items: []; property int current: -1; property string name: ""; signal picked(int index)
    objectName: name; onClicked: pop.opened?pop.close():pop.open()
    C.Popup { id: pop; y: d.height+6; width: Math.max(d.width,200); height: Math.min(list.contentHeight+12,340); padding: 6; closePolicy: C.Popup.CloseOnEscape|C.Popup.CloseOnPressOutsideParent
        background: Rectangle { color: Ui.raised; radius: 10; border.color: Ui.hover }
        contentItem: ListView { id: list; clip: true; model: d.items; boundsBehavior: Flickable.StopAtBounds
            delegate: Rectangle { objectName: d.name+"_"+index; width: list.width; height: 34; radius: 6; color: m.containsMouse?Ui.hover:"transparent"
                T { x: 10; width: parent.width-40; anchors.verticalCenter: parent.verticalCenter; text: modelData }
                Text { visible: index===d.current; text: "\uE73E"; font.family: Ui.icons; color: Ui.accent; anchors.right: parent.right; anchors.rightMargin: 10; anchors.verticalCenter: parent.verticalCenter }
                MouseArea { id: m; anchors.fill: parent; hoverEnabled: true; onClicked: { pop.close(); d.picked(index) } } } } } }
