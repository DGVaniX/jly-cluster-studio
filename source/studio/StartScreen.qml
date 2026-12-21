import QtQuick 2.12
import QtQuick.Window 2.12
import QtQuick.Templates 2.12 as C
import Qt.labs.platform 1.1 as P2
import "."

// The first window: choose loaded firmware or a firmware file, see what it is, and open it.
C.ApplicationWindow {
    id: s
    visible: true; width: 1040; height: 680; minimumWidth: 860; minimumHeight: 560; title: "Cluster Studio"; color: Ui.bg

    property string selected: library.last      // a loaded firmware, or "" while a file is being looked at
    property string openError: ""
    property bool importing: false
    property bool starting: false
    property string password: ""
    property int page: 0                        // 0 details, 1 connection
    readonly property bool showFile: selected === ""
    readonly property var entry: library.items.filter(function(x) { return x.id === s.selected })[0] || null
    readonly property var file: inspector.info
    readonly property string already: showFile && file.state === "ok" ? library.findFile(file.sha256) : ""
    readonly property string problem: openError || (showFile ? (file.state === "error" ? file.text : "") : entry ? entry.error : "")
    readonly property bool canOpen: !importing && !starting && (showFile ? file.state === "ok" : !!entry && !entry.error)

    function size(b) { return !b ? "" : b >= 1048576 ? (b / 1048576).toFixed(1) + " MB" : Math.max(1, Math.round(b / 1024)) + " KB" }
    property var removeId: ""              // the firmware the popup asks about
    property string removeLabel: ""
    function choose(id) { if (importing || starting) return; openError = ""; password = ""; inspector.clear(); selected = id }
    function removeNow() { var gone = removeId; removeId = ""; if (!gone || !library.remove(gone)) return; if (selected === gone) { selected = library.last; inspector.clear() } }
    function look(url) { if (importing || starting) return; openError = ""; password = ""; pw.text = ""; selected = ""; inspector.inspect(url, "") }
    function unlock() { password = pw.text; inspector.inspect(inspector.file, password) }
    function go() {
        if (!canOpen) return
        openError = ""
        if (!showFile) openSoon(selected)
        else if (already) openSoon(already)
        else { importing = true; importer2.start(inspector.file, password, "") }
    }
    // Opening blocks for a moment, so the window gets to show that first.
    property string next: ""
    function openSoon(id) { next = id; starting = true; openTimer.start() }
    Timer { id: openTimer; interval: 60; onTriggered: { var e = launch.open(s.next); s.starting = false; if (e) { s.selected = s.next; s.openError = e } } }

    Connections { target: launch
        onOpened: s.visible = false
        onShown: { library.refresh(); s.choose(library.last); s.visible = true; s.raise(); s.requestActivate() } }
    Connections { target: importer2
        onFinished: { if (!s.importing) return; s.importing = false; library.refresh(); if (ok) s.openSoon(folderOrError.split(/[\\/]/).pop()); else s.openError = folderOrError }
        onNeedPassword: { if (!s.importing) return; s.importing = false; s.openError = "The password did not work. Choose the file again." } }

    P2.FileDialog { id: dialog; title: "Choose a cluster firmware file"; nameFilters: ["Firmware zip (*.zip)", "All files (*)"]; onAccepted: s.look(file) }

    Column {
        id: head; x: 32; y: 28; width: parent.width - 64; spacing: 4
        T { text: "Cluster Studio"; font.pixelSize: 24; font.weight: Font.DemiBold }
        T { text: "Choose the cluster firmware to open."; color: Ui.muted; font.pixelSize: 14 }
    }

    // ---- the maker's newest software, for BMW clusters
    Component.onCompleted: online.check()
    Connections { target: online
        onReady: s.look(file)
        onProblem: { s.selected = ""; inspector.clear(); s.openError = text } }

    Row { anchors.right: parent.right; anchors.rightMargin: 32; anchors.bottom: parent.bottom; anchors.bottomMargin: 8; spacing: 6
        T { text: appTag + "  ·"; color: Ui.muted; font.pixelSize: 11 }
        T { objectName: "appLink"; text: "GitHub"; color: Ui.accent; font.pixelSize: 11; font.underline: true
            MouseArea { anchors.fill: parent; anchors.margins: -4; cursorShape: Qt.PointingHandCursor; onClicked: Qt.openUrlExternally(appLink) } } }

    UpdateNotice { anchors.right: parent.right; anchors.rightMargin: 32; y: 30 }

    // ---- loaded firmware
    Rectangle {
        id: left; x: 32; width: (parent.width - 84) * .5; radius: 16; color: Ui.panel
        anchors { top: head.bottom; topMargin: 24; bottom: parent.bottom; bottomMargin: 32 }
        T { id: lt; x: 20; y: 18; text: "Loaded firmware"; font.pixelSize: 15; font.weight: Font.DemiBold }
        ListView {
            id: list; objectName: "firmwareList"; clip: true; spacing: 4; boundsBehavior: Flickable.StopAtBounds; model: library.items
            anchors { left: parent.left; right: parent.right; top: lt.bottom; bottom: latest.top; margins: 12 }
            delegate: Rectangle {
                objectName: "fw_" + modelData.id; width: list.width; height: 60; radius: 10
                readonly property bool on: s.selected === modelData.id
                color: on ? Ui.raised : rm.containsMouse ? Ui.hover : "transparent"; border.width: on ? 2 : 0; border.color: Ui.accent
                Accessible.role: Accessible.RadioButton; Accessible.name: modelData.label
                Text { id: ic; x: 16; anchors.verticalCenter: parent.verticalCenter; text: modelData.error ? "\uE7BA" : "\uE950"; font.family: Ui.icons; font.pixelSize: 18; color: modelData.error ? Ui.bad : parent.on ? Ui.accent : Ui.muted }
                Column {
                    anchors { left: ic.right; leftMargin: 14; right: parent.right; rightMargin: 52; verticalCenter: parent.verticalCenter } spacing: 3
                    T { width: parent.width; text: modelData.label; font.pixelSize: 14 }
                    T { width: parent.width; font.pixelSize: 12; color: modelData.error ? Ui.bad : Ui.muted
                        text: modelData.error ? "Can't be opened" : [modelData.builtIn ? "Comes with the app" : modelData.file || "Imported", modelData.id === library.last ? "last used" : ""].filter(function(x) { return x }).join("  ·  ") }
                }
                MouseArea { id: rm; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.PointingHandCursor; onClicked: s.choose(modelData.id); onDoubleClicked: { s.choose(modelData.id); s.go() } }
                Rectangle { id: xb; objectName: "remove_" + modelData.id; visible: !s.importing && !s.starting
                    anchors { right: parent.right; rightMargin: 10; verticalCenter: parent.verticalCenter } width: 30; height: 30; radius: 15
                    color: xa.containsMouse ? Ui.line : "transparent"
                    Accessible.role: Accessible.Button; Accessible.name: "Remove " + modelData.label
                    Text { anchors.centerIn: parent; text: "\uE711"; font.family: Ui.icons; font.pixelSize: 13; color: xa.containsMouse ? Ui.text : Ui.muted }
                    MouseArea { id: xa; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.PointingHandCursor; onClicked: { s.removeId = modelData.id; s.removeLabel = modelData.label; ask.open() } } }
            }
            T { visible: !list.count; anchors.centerIn: parent; text: "Nothing loaded yet. Choose a firmware file below."; color: Ui.muted }
        }
        Rectangle {
            id: latest; height: 96; radius: 10; color: Ui.raised; clip: true
            anchors { left: parent.left; right: parent.right; bottom: drop.top; leftMargin: 16; rightMargin: 16 }
            Rectangle { visible: online.state === "downloading"; height: 3; radius: 2; color: Ui.accent; anchors.left: parent.left; anchors.bottom: parent.bottom; width: parent.width * online.progress }
            Column {
                anchors { left: parent.left; leftMargin: 14; right: get.left; rightMargin: 10; verticalCenter: parent.verticalCenter } spacing: 4
                T { width: parent.width; elide: Text.ElideRight; text: "Latest software · BMW only"; font.weight: Font.DemiBold }
                T { objectName: "latestText"; width: parent.width; wrapMode: Text.Wrap; maximumLineCount: 2; elide: Text.ElideRight; font.pixelSize: 12; color: Ui.muted
                    text: online.state === "downloading" ? online.text + "… " + Math.round(online.progress * 100) + " %" : online.text }
                T { width: parent.width; wrapMode: Text.Wrap; font.pixelSize: 11; color: Ui.muted; text: "Download gets everything needed; the first time about 130 MB." }
            }
            Btn { id: get; objectName: "latestGet"; anchors { right: parent.right; rightMargin: 10; verticalCenter: parent.verticalCenter }
                text: online.state === "error" ? "Retry" : "Download"; enabled: (online.state === "ok" || online.state === "failed" || online.state === "error") && !s.importing && !s.starting
                tip: "From api.sntron.cn, checked against the listed checksum"; onClicked: online.state === "error" ? online.check() : online.download() }
        }
        Rectangle {
            id: drop; height: 104; radius: 10; color: da.containsDrag ? Ui.hover : "transparent"; border.color: da.containsDrag ? Ui.accent : Ui.line
            anchors { left: parent.left; right: parent.right; bottom: parent.bottom; margins: 16 }
            Column { anchors.centerIn: parent; spacing: 10
                Btn { objectName: "chooseFile"; anchors.horizontalCenter: parent.horizontalCenter; icon_: "\uE8E5"; text: "Choose a firmware file…"; enabled: !s.importing && !s.starting; onClicked: dialog.open() }
                T { anchors.horizontalCenter: parent.horizontalCenter; text: "or drop a JLY_Dash.zip here"; color: Ui.muted; font.pixelSize: 12 } }
        }
    }
    DropArea { id: da; anchors.fill: parent; enabled: !s.importing && !s.starting
        onEntered: if (!drag.hasUrls) drag.accepted = false
        onDropped: if (drop.urls.length) { drop.accept(Qt.CopyAction); s.look(drop.urls[0]) } }

    // ---- what it is
    Rectangle {
        id: right; radius: 16; color: Ui.panel
        anchors { left: left.right; leftMargin: 20; right: parent.right; rightMargin: 32; top: left.top; bottom: left.bottom }
        T { visible: !s.entry && !s.file.state; anchors.centerIn: parent; text: "Choose firmware to see its details."; color: Ui.muted }

        Column {
            id: info; x: 24; y: 22; width: parent.width - 48; spacing: 16; visible: !!s.entry || !!s.file.state
            readonly property var d: s.showFile ? s.file : s.entry || ({})
            readonly property bool checking: s.showFile && inspector.busy
            T { objectName: "detailTitle"; width: parent.width; font.pixelSize: 18; font.weight: Font.DemiBold; elide: Text.ElideMiddle; text: s.showFile ? s.file.file || "" : s.entry ? s.entry.label : "" }
            Seg { visible: !s.showFile; width: 240; name: "page"; items: ["Details", "Connection"]; current: s.page; onPicked: s.page = index }
            ConnectionPanel { visible: !s.showFile && s.page === 1; width: parent.width; firmware: s.entry ? s.entry.id : "" }
            Column {
                visible: s.showFile || s.page === 0; width: parent.width; spacing: 10
                Repeater {
                    model: [["File", s.showFile ? "" : info.d.file || (info.d.builtIn ? "Comes with the app" : "")], ["Size", s.size(info.d.size)],
                        ["Version", info.d.version || (info.checking ? "Reading…" : info.d.state === "error" || info.d.state === "password" ? "" : "Not identified")],
                        ["Build", info.d.build || ""], ["Region", info.d.region || ""], ["Cluster", info.d.format || ""], ["Imported", info.d.imported || ""]].filter(function(r) { return r[1] })
                    Row { width: info.width; spacing: 12; T { width: 84; text: modelData[0]; color: Ui.muted } T { objectName: "detail" + modelData[0]; width: parent.width - 96; text: modelData[1]; elide: Text.ElideMiddle } }
                }
            }
            Row { visible: (s.showFile || s.page === 0) && (s.canOpen || s.importing || s.starting); spacing: 8
                Text { text: "\uE73E"; font.family: Ui.icons; font.pixelSize: 14; color: Ui.good; anchors.verticalCenter: parent.verticalCenter }
                T { objectName: "compatible"; text: s.already ? "Compatible. This file is already loaded." : "Compatible with the emulator and editor"; color: Ui.good } }
            T { visible: info.checking; text: "Checking the file…"; color: Ui.muted }
            Rectangle { visible: s.problem !== ""; width: parent.width; height: pt.height + 24; radius: 8; color: "#3a1f23"
                Text { x: 14; y: 13; text: "\uE7BA"; font.family: Ui.icons; font.pixelSize: 14; color: Ui.bad }
                T { id: pt; objectName: "problem"; x: 40; y: 12; width: parent.width - 54; wrapMode: Text.Wrap; lineHeight: 1.15; text: s.problem } }
            Column { visible: s.showFile && s.file.state === "password"; width: parent.width; spacing: 10
                T { objectName: "locked"; width: parent.width; wrapMode: Text.Wrap; color: s.password ? Ui.bad : Ui.muted; text: s.password ? "That password did not work. Try another." : "This firmware is locked. Enter the password from your seller." }
                Rectangle { width: parent.width; height: 40; radius: 8; color: Ui.raised; border.width: pw.activeFocus ? 2 : 0; border.color: Ui.accent
                    TextInput { id: pw; objectName: "password"; anchors.fill: parent; anchors.margins: 11; echoMode: TextInput.Password; color: Ui.text; font.family: Ui.font; font.pixelSize: 14; selectByMouse: true; clip: true; onAccepted: if (text) s.unlock() } }
                Btn { objectName: "unlock"; text: "Unlock"; enabled: pw.text !== ""; onClicked: s.unlock() } }
        }
        Column {
            anchors { left: parent.left; right: parent.right; bottom: parent.bottom; margins: 24 } spacing: 12
            T { objectName: "progress"; visible: s.importing || s.starting; width: parent.width; color: Ui.muted; text: s.starting ? "Opening the cluster…" : importer2.step + "…  Importing takes about half a minute." }
            Btn { objectName: "open"; width: parent.width; implicitHeight: 44; primary: true; font.pixelSize: 14; enabled: s.canOpen; onClicked: s.go()
                text: s.importing ? "Importing…" : s.starting ? "Opening…" : s.showFile && !s.already ? "Import and open" : "Open" }
        }
    }
    C.Popup { id: ask; objectName: "removeAsk"; modal: true; focus: true; closePolicy: C.Popup.CloseOnEscape; parent: C.Overlay.overlay
        x: (s.width - width) / 2; y: (s.height - height) / 2; width: 400; padding: 22
        background: Rectangle { radius: 14; color: Ui.panel; border.width: 1; border.color: Ui.line }
        C.Overlay.modal: Rectangle { color: "#99000000" }
        contentItem: Column { spacing: 14
            T { width: parent.width; text: "Remove firmware?"; font.pixelSize: 16; font.weight: Font.DemiBold }
            T { width: parent.width; wrapMode: Text.Wrap; color: Ui.muted; text: s.removeLabel + " will be deleted from this computer. To get it back, choose its firmware file again." }
            Row { spacing: 10; anchors.right: parent.right
                Btn { objectName: "removeCancel"; text: "Cancel"; onClicked: { s.removeId = ""; ask.close() } }
                Btn { objectName: "removeConfirm"; text: "Remove"; primary: true; onClicked: { ask.close(); s.removeNow() } } } } }
}
