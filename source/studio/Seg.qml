import QtQuick 2.12
import "."
// A row of choices, one active.
Rectangle { id: s; property var items: []; property int current: 0; property string name: ""; signal picked(int index)
    implicitHeight: 36; implicitWidth: 200; radius: 8; color: Ui.raised
    Row { anchors.fill: parent; anchors.margins: 3
        Repeater { model: s.items
            Rectangle { objectName: s.name+index; width: (s.width-6)/s.items.length; height: s.height-6; radius: 6; color: s.current===index?Ui.accent:ma.containsMouse?Ui.hover:"transparent"
                Accessible.role: Accessible.RadioButton; Accessible.name: modelData
                T { anchors.centerIn: parent; text: modelData; color: s.current===index?"white":Ui.muted; font.weight: s.current===index?Font.DemiBold:Font.Normal }
                MouseArea { id: ma; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.PointingHandCursor; onClicked: s.picked(index) } } } } }
