import QtQuick 2.12
import "."
// A place for one picture. Click to choose, or drop a file on it.
Rectangle { id: s; property string label; property string path: ""; property bool locked: false; signal chosen(); signal dropped(url file); signal cleared()
    width: 110; height: 112; radius: 8; color: "#05060a"; opacity: locked?.4:1; border.width: d.containsDrag?2:1; border.color: d.containsDrag?Ui.accent:m.containsMouse&&!locked?Ui.muted:Ui.line
    Image { anchors.fill: parent; anchors.margins: 8; anchors.bottomMargin: 24; asynchronous: true; fillMode: Image.PreserveAspectFit; sourceSize: Qt.size(240,240); source: s.path?"image://img/"+s.path+"?"+theme.revision:"" }
    Text { visible: !s.path; anchors.centerIn: parent; anchors.verticalCenterOffset: -8; text: "\uE710"; font.family: Ui.icons; font.pixelSize: 18; color: Ui.muted }
    T { anchors.bottom: parent.bottom; anchors.bottomMargin: 5; width: parent.width; horizontalAlignment: Text.AlignHCenter; font.pixelSize: 11; color: Ui.muted; text: s.label }
    MouseArea { id: m; anchors.fill: parent; hoverEnabled: true; enabled: !s.locked; cursorShape: Qt.PointingHandCursor; onClicked: s.chosen() }
    DropArea { id: d; anchors.fill: parent; enabled: !s.locked; onDropped: if(drop.hasUrls) s.dropped(drop.urls[0]) }
    Rectangle { visible: s.path!==""&&(m.containsMouse||x_.containsMouse); anchors { right: parent.right; top: parent.top; margins: 4 } width: 22; height: 22; radius: 11; color: x_.containsMouse?Ui.bad:Ui.raised
        Text { anchors.centerIn: parent; text: "\uE711"; font.family: Ui.icons; font.pixelSize: 9; color: "white" } MouseArea { id: x_; anchors.fill: parent; hoverEnabled: true; onClicked: s.cleared() } } }
