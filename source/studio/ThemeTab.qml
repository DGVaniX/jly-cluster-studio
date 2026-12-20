import QtQuick 2.12
import Qt.labs.platform 1.1 as P
import "."

// Theme editor: pick a set of pictures, change a colour everywhere, or replace single pictures.
Item {
    id: r
    property var sets: []
    property int set: 0
    property string selected: ""
    property var info: ({})
    property var chips: []
    property int chip: -1
    property var images: []
    property var layouts: []
    property var picks: []
    property bool onlyChanged: false
    property bool adjusting: false
    signal message(string text, bool bad)
    signal editMode(int mode)
    signal move(string what)
    readonly property string movable: /\/vehicles\/(bmw\/anim|custom)\//.test(selected) ? "car" : /\/door\//.test(selected) ? "door" : /\/images\/alarm\//.test(selected) ? "light:" + selected.replace(/.*\/(\d+)\.\w+$/, "$1") : ""
    readonly property string tag: theme.revision + "m=" + theme.mode
    readonly property var modeNames: ({ 3: "Sport", 5: "Comfort", 6: "Eco" })
    readonly property var cur: sets[set] || ({ paths: [], label: "" })
    onCurChanged: refresh()

    function refresh() {
        if (!cur) return
        layouts = cur.layouts ? theme.layouts(cur.layouts) : []
        var l = cur.layouts ? [] : theme.images(cur.paths, onlyChanged)
        if (cur.marked) {       // show what is on the cluster right now first
            var used = {}; JSON.parse(cluster.usedPictures()).forEach(function(k) { used[k] = true })
            l = l.map(function(i) { return { path: i.path, name: i.name, changed: i.changed, used: !!used[i.path.replace(/\.\w+$/, "")] } })
            l = l.filter(function(i) { return i.used }).concat(l.filter(function(i) { return !i.used }))
        }
        images = l
        if (selected) info = theme.info(selected)
        palette.restart()
    }
    // The firmware uses orange for Comfort, red for Sport and blue for Eco. Show the one being changed.
    function showMode(h) { var m = h > 340 || h < 13 ? 3 : h < 45 ? 5 : h > 195 && h < 235 ? 6 : 0; if (m && set === 0 && !theme.mode) cluster.setGlobal("driverMode", m) }
    function choose(path) { selected = path; info = theme.info(path) }
    function showPicked(list) {
        picks = list
        if (list.length) choose(list[0].path); else message("Nothing you can change at that spot.", true)
    }
    function put(url) { var e = theme.replace(selected, url); message(e || "Picture replaced.", !!e) }
    onSetChanged: { selected = ""; picks = []; chip = -1 }
    onSetsChanged: { if (set >= sets.length) set = 0; chip = -1 }
    onOnlyChangedChanged: refresh()
    Connections { target: theme; onChanged: r.refresh(); onModeChanged: r.refresh() }
    Timer {
        id: palette; interval: 60
        onTriggered: { r.chips = r.cur.layouts || r.cur.noPalette ? [] : theme.palette(r.cur.paths); if (r.chip >= r.chips.length) r.chip = -1 }
    }
    P.FileDialog { id: overlay_; title: "Choose an overlay picture"; nameFilters: ["Pictures (*.png *.svg)"]; onAccepted: { var e = theme.setOverlay(file); r.message(e || "Overlay added.", !!e) } }
    P.FileDialog { id: open_; title: "Choose a picture"; nameFilters: ["Pictures (*.png *.jpg *.jpeg *.bmp *.svg)"]; onAccepted: r.put(file) }
    P.FileDialog {
        id: save_; title: "Save a copy"; fileMode: P.FileDialog.SaveFile; defaultSuffix: "png"; nameFilters: ["PNG picture (*.png)"]
        onAccepted: { var ok = theme.exportImage(r.selected, file); r.message(ok ? "Copy saved." : "The copy could not be saved.", !ok) }
    }

    Column {
        id: head; width: parent.width; spacing: 12
        Drop { z: 2; name: "set"; width: parent.width; text: r.cur.label; icon_: "\uE8B9"; items: r.sets.map(function(s) { return s.label }); current: r.set; onPicked: r.set = index }

        Column {
            width: parent.width; spacing: 6; visible: !r.cur.layouts
            Seg { width: parent.width; name: "edit"; items: ["All modes", "Eco", "Comfort", "Sport", "Headlights"]; current: [0, 6, 5, 3, 100].indexOf(theme.mode); onPicked: r.editMode([0, 6, 5, 3, 100][index]) }
            T { visible: theme.mode > 0; width: parent.width; wrapMode: Text.Wrap; font.pixelSize: 12; color: Ui.muted; text: theme.mode === 100 ? "Picture and colour changes apply only when the headlights are on." : "Changes apply only in " + (r.modeNames[theme.mode] || "") + " mode." }
            Row { visible: theme.mode === 100; spacing: 8
                Btn { objectName: "overlayAdd"; icon_: "\uE710"; text: theme.overlay ? "Replace overlay…" : "Add overlay picture…"; tip: "A 1920 × 720 picture with transparency, drawn over the screen"; onClicked: overlay_.open() }
                Btn { visible: theme.overlay; text: "Remove overlay"; flat_: true; onClicked: theme.removeOverlay() } }
        }

        Rectangle {
            width: parent.width; height: colours.height + 24; radius: Ui.radius; color: Ui.bg; visible: r.chips.length > 0
            Column {
                id: colours; x: 12; y: 12; width: parent.width - 24; spacing: 10
                T { text: r.chip < 0 ? "Click a colour to change it everywhere in this set" : "Choose the new colour"; color: Ui.muted; width: parent.width }
                Row {
                    spacing: 8
                    Repeater {
                        model: r.chips
                        Rectangle {
                            objectName: "chip" + index; width: 40; height: 40; radius: 20; color: modelData.color
                            border.width: r.chip === index ? 3 : 0; border.color: "white"; scale: cm.containsMouse ? 1.08 : 1
                            Behavior on scale { NumberAnimation { duration: 80 } }
                            MouseArea { id: cm; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.PointingHandCursor; onClicked: { r.chip = r.chip === index ? -1 : index; if (r.chip >= 0) { picker.set(parent.color); r.showMode(modelData.hue) } } }
                        }
                    }
                }
                ColorPick { id: picker; visible: r.chip >= 0; width: parent.width }
                Row {
                    visible: r.chip >= 0; spacing: 8
                    Btn { objectName: "applyColor"; primary: true; text: "Apply colour"; onClicked: { var n = theme.recolour(r.cur.paths, r.chips[r.chip].hue, picker.value); r.chip = -1; r.message(n ? n + " images recoloured." : "No images use that colour.", !n) } }
                    Btn { text: "Cancel"; flat_: true; onClicked: r.chip = -1 }
                }
            }
        }

        Rectangle {
            width: parent.width; height: sel.height + 24; radius: Ui.radius; color: Ui.bg; visible: r.selected !== "" && !r.cur.layouts && r.chip < 0
            Column {
                id: sel; x: 12; y: 12; width: parent.width - 24; spacing: 10
                Row {
                    spacing: 12; width: parent.width
                    Rectangle {
                        width: 130; height: 84; radius: 8; color: "#05060a"; border.color: drop.containsDrag ? Ui.accent : Ui.line; border.width: drop.containsDrag ? 2 : 1
                        Image { anchors.fill: parent; anchors.margins: 6; fillMode: Image.PreserveAspectFit; sourceSize: Qt.size(400, 260); source: r.selected ? (cmp.down ? "image://orig/" : "image://img/") + r.selected + "?" + r.tag : "" }
                        DropArea { id: drop; anchors.fill: parent; onDropped: if (drop.hasUrls) r.put(drop.urls[0]) }
                    }
                    Column {
                        width: parent.width - 142; spacing: 4
                        T { width: parent.width; text: r.selected.split("/").pop(); font.weight: Font.DemiBold; elide: Text.ElideMiddle }
                        T { width: parent.width; color: Ui.muted; text: (r.info.width || 0) + " × " + (r.info.height || 0) + " px" + (r.info.changed ? "  ·  changed" : "") }
                        Btn { id: cmp; visible: !!r.info.changed; height: 30; text: "Hold to see original"; flat_: true }
                    }
                }
                Flow {
                    visible: r.picks.length > 1; width: parent.width; spacing: 6
                    T { text: "Also at this spot:"; color: Ui.muted; height: 34; verticalAlignment: Text.AlignVCenter }
                    Repeater {
                        model: r.picks.slice(0, 5)
                        Rectangle {
                            objectName: "alt" + index; width: 44; height: 34; radius: 6; color: r.selected === modelData.path ? Ui.accent : Ui.raised
                            Image { anchors.fill: parent; anchors.margins: 4; fillMode: Image.PreserveAspectFit; source: "image://img/" + modelData.path + "?" + r.tag; sourceSize: Qt.size(88, 68) }
                            MouseArea { anchors.fill: parent; onClicked: r.choose(modelData.path) }
                        }
                    }
                }
                Flow {
                    width: parent.width; spacing: 8
                    Btn { objectName: "replace"; primary: true; icon_: "\uE8E5"; text: "Replace…"; tip: "You can also drop a picture on the preview"; onClicked: open_.open() }
                    Btn { objectName: "moveIt"; visible: r.movable !== ""; icon_: "\uE7C2"; text: "Move on screen"; onClicked: r.move(r.movable) }
                    Btn { icon_: "\uE70F"; text: "Edit"; tip: "Opens it in your picture editor. Saving there updates the cluster."; onClicked: theme.edit(r.selected) }
                    Btn { icon_: "\uE896"; tip: "Save a copy"; onClicked: save_.open() }
                    Btn { objectName: "resetOne"; visible: !!r.info.changed; icon_: "\uE72C"; text: "Reset"; onClicked: theme.reset([r.selected]) }
                }
            }
        }

        Btn { objectName: "adjustToggle"; visible: !r.cur.layouts && !r.cur.noPalette; flat_: true; height: 30; icon_: "\uE790"; text: "Adjust the whole set"; checked: r.adjusting; onClicked: r.adjusting = !r.adjusting }
        Column {
            width: parent.width; spacing: 4; visible: r.adjusting && !r.cur.layouts && !r.cur.noPalette
            Sld { id: adjH; width: parent.width; name: "adjHue"; label: "Hue"; unit: "°"; from: -180; to: 180; value: 0 }
            Sld { id: adjS; width: parent.width; name: "adjSat"; label: "Saturation"; unit: "%"; from: 0; to: 200; value: 100 }
            Sld { id: adjV; width: parent.width; name: "adjVal"; label: "Brightness"; unit: "%"; from: 20; to: 200; value: 100 }
            Row { spacing: 8
                Btn { objectName: "adjustApply"; primary: true; text: "Apply"; onClicked: { var n = theme.adjust(r.cur.paths, Math.round(adjH.value), Math.round(adjS.value) / 100, Math.round(adjV.value) / 100); adjH.value = 0; adjS.value = 100; adjV.value = 100; r.message(n ? n + " images adjusted." : "Nothing changed.", false) } }
                Btn { text: "Cancel"; flat_: true; onClicked: { adjH.value = 0; adjS.value = 100; adjV.value = 100; r.adjusting = false } } }
        }
        T { visible: !!r.cur.note; width: parent.width; wrapMode: Text.Wrap; maximumLineCount: 4; font.pixelSize: 12; color: Ui.muted; text: r.cur.note || "" }
        Item {
            width: parent.width; height: 32
            T { anchors.verticalCenter: parent.verticalCenter; color: Ui.muted; text: r.cur.layouts ? r.layouts.length + " layout files" : r.images.length + (r.onlyChanged ? " changed" : "") + " images" }
            Row {
                anchors.right: parent.right; spacing: 6; visible: !r.cur.layouts
                Btn { height: 32; text: "Changed only"; checked: r.onlyChanged; flat_: true; onClicked: r.onlyChanged = !r.onlyChanged }
                Btn { objectName: "resetSet"; height: 32; text: "Reset set"; flat_: true; onClicked: theme.resetAll(r.cur.paths) }
            }
        }
    }

    GridView {
        id: grid; visible: !r.cur.layouts; clip: true; model: r.images; cellWidth: width / 3; cellHeight: 96; boundsBehavior: Flickable.StopAtBounds
        anchors { top: head.bottom; topMargin: 8; bottom: parent.bottom; left: parent.left; right: parent.right }
        delegate: Item {
            width: grid.cellWidth; height: grid.cellHeight
            Rectangle {
                objectName: "image" + index; anchors.fill: parent; anchors.margins: 4; radius: 8; color: "#05060a"
                border.width: r.selected === modelData.path ? 2 : 1; border.color: r.selected === modelData.path ? Ui.accent : gm.containsMouse ? Ui.muted : Ui.line
                Image { anchors.fill: parent; anchors.margins: 8; anchors.bottomMargin: 22; asynchronous: true; fillMode: Image.PreserveAspectFit; source: "image://img/" + modelData.path + "?" + r.tag; sourceSize: Qt.size(220, 140) }
                T { anchors.bottom: parent.bottom; anchors.bottomMargin: 4; x: 6; width: parent.width - 12; horizontalAlignment: Text.AlignHCenter; font.pixelSize: 10; color: Ui.muted; text: modelData.name; elide: Text.ElideMiddle }
                Rectangle { visible: !!modelData.used; x: 6; y: 6; width: ut.width + 12; height: 18; radius: 9; color: Ui.good; T { id: ut; anchors.centerIn: parent; text: "On screen"; font.pixelSize: 10; color: "#06281a" } }
                Rectangle { visible: modelData.changed; width: 8; height: 8; radius: 4; color: Ui.accent; anchors.right: parent.right; anchors.top: parent.top; anchors.margins: 7 }
                MouseArea { id: gm; anchors.fill: parent; hoverEnabled: true; onClicked: { r.picks = []; r.choose(modelData.path) } onDoubleClicked: open_.open() }
            }
        }
    }
    ListView {
        id: files; visible: !!r.cur.layouts; clip: true; model: r.layouts; spacing: 4
        anchors { top: head.bottom; topMargin: 8; bottom: parent.bottom; left: parent.left; right: parent.right }
        delegate: Rectangle {
            width: files.width; height: 40; radius: 8; color: lm.containsMouse ? Ui.hover : Ui.raised
            MouseArea { id: lm; anchors.fill: parent; hoverEnabled: true }
            T { x: 12; width: parent.width - 170; anchors.verticalCenter: parent.verticalCenter; text: modelData.name; elide: Text.ElideMiddle; color: modelData.changed ? Ui.accent : Ui.text }
            Row {
                anchors.right: parent.right; anchors.rightMargin: 4; anchors.verticalCenter: parent.verticalCenter; spacing: 4
                Btn { height: 32; visible: modelData.changed; text: "Reset"; flat_: true; onClicked: theme.reset([modelData.path]) }
                Btn { objectName: "editLayout" + index; height: 32; text: "Edit"; onClicked: theme.edit(modelData.path) }
            }
        }
    }
    T { visible: r.images.length + r.layouts.length === 0; anchors.horizontalCenter: parent.horizontalCenter; y: head.height + 40; color: Ui.muted; text: r.onlyChanged ? "Nothing changed in this set yet." : "Nothing to show here." }
}
