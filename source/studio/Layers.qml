import QtQuick 2.12
import "."
// Every element on the screen as a list with thumbnails, like the layers of a picture editor.
Rectangle {
    id: p
    property var arrange
    property Item screen             // the item the cluster is shown in
    color: Ui.panel; radius: 16
    MouseArea { anchors.fill: parent; hoverEnabled: true; onWheel: wheel.accepted = true }
    readonly property var all: visible && arrange ? arrange.things.filter(function(e) { return e.id.indexOf("item:") === 0 }) : []
    readonly property var shown: all.filter(function(e) { return String(e.label).toLowerCase().indexOf(find.text.toLowerCase()) >= 0 })
    function depth(e) { var n = 0, u = e.up; while (u && n < 6) { var q = all.filter(function(x) { return x.id === u })[0]; u = q ? q.up : ""; n++ } return n }
    function follow() { for (var i = 0; i < shown.length; i++) if (shown[i].id === arrange.sel) { list.positionViewAtIndex(i, ListView.Contain); return } }
    Connections { target: p.arrange; onSelChanged: p.follow() }
    Column {
        id: head; x: 16; y: 16; width: parent.width - 32; spacing: 8
        T { text: "Elements"; font.pixelSize: 15; font.weight: Font.DemiBold }
        Rectangle { width: parent.width; height: 34; radius: 8; color: Ui.raised
            TextInput { id: find; objectName: "layerSearch"; anchors.fill: parent; anchors.margins: 9; color: Ui.text; font.family: Ui.font; font.pixelSize: 13; selectByMouse: true; clip: true
                T { visible: !parent.text; color: Ui.muted; text: "Search: text, picture, a name…" } } }
        Flow { width: parent.width; spacing: 6
            Btn { objectName: "bigger"; height: 30; text: "Select bigger part"; enabled: !!p.arrange && !!p.arrange.current && !!p.arrange.current.up; onClicked: p.arrange.bigger() }
            Btn { objectName: "nextPage"; height: 30; text: "Next menu page"; tip: "Presses OK on the cluster"; onClicked: { p.arrange.sel = ""; cluster.tap("ok") } }
            Btn { objectName: "showHidden"; height: 30; visible: !!p.arrange && p.arrange.hiddenCount > 0; text: "Bring all back (" + (p.arrange ? p.arrange.hiddenCount : 0) + ")"; onClicked: p.arrange.showHidden() } }
        T { color: Ui.muted; font.pixelSize: 12; text: p.shown.length + " on this screen" }
    }
    ListView {
        id: list; objectName: "layerList"; clip: true; spacing: 3; model: p.shown; boundsBehavior: Flickable.StopAtBounds
        anchors { left: parent.left; right: parent.right; top: head.bottom; bottom: parent.bottom; margins: 10 }
        property real keep: 0
        onContentYChanged: if (moving || dragging) keep = contentY
        onModelChanged: contentY = Math.max(0, Math.min(keep, contentHeight - height))   // the list is re-read as the cluster changes
        delegate: Rectangle {
            objectName: "layer" + index; width: list.width; height: 46; radius: 8
            readonly property bool on: !!p.arrange && p.arrange.sel === modelData.id
            color: on ? "#2a4a86" : row.containsMouse ? Ui.hover : Ui.raised; opacity: modelData.hidden ? 0.55 : 1
            MouseArea { id: row; anchors.fill: parent; hoverEnabled: true; onClicked: { list.keep = list.contentY; p.arrange.sel = modelData.id } }
            Rectangle { id: thumb; x: 5 + p.depth(modelData) * 8; y: 4; width: 62; height: 38; radius: 4; color: "black"; clip: true
                ShaderEffectSource {
                    anchors.centerIn: parent; sourceItem: p.screen; live: true
                    sourceRect: Qt.rect(modelData.x, modelData.y, modelData.w, modelData.h)
                    readonly property real k: Math.min(58 / modelData.w, 34 / modelData.h)
                    width: modelData.w * k; height: modelData.h * k
                } }
            T { anchors { left: thumb.right; leftMargin: 8; right: eye.left; verticalCenter: parent.verticalCenter } text: modelData.label.replace(/^Part /, ""); elide: Text.ElideRight; font.pixelSize: 12 }
            Btn { id: eye; objectName: "eye" + index; anchors.right: parent.right; anchors.rightMargin: 4; anchors.verticalCenter: parent.verticalCenter; height: 30; flat_: true
                icon_: modelData.hidden ? "\uED1A" : "\uE7B3"; tip: modelData.hidden ? "Bring back" : "Remove from the screen"; onClicked: { list.keep = list.contentY; p.arrange.setRemoved(modelData.id, !modelData.hidden) } }
        }
    }
}
