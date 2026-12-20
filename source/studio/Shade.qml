import QtQuick 2.12
import "."
// Covers part of the editor while nothing there may be changed.
Rectangle {
    property alias text: label.text
    visible: theme.showingOriginal; anchors.fill: parent; z: 5; color: "#b00d0f13"
    MouseArea { anchors.fill: parent; hoverEnabled: true; onWheel: wheel.accepted = true }
    T { id: label; anchors.centerIn: parent; color: Ui.muted }
}
