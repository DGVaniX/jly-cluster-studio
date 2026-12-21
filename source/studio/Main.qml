import QtQuick 2.12
import QtQuick.Window 2.12
import QtQuick.Templates 2.12 as C
import Qt.labs.platform 1.1 as P2
import "."

C.ApplicationWindow {
    id: w
    visible: true; width: 1480; height: 820; minimumWidth: 1120; minimumHeight: 700; title: "Cluster Studio"; color: Ui.bg
    property bool picking: false
    property int tab: 0
    property var hover: []          // pictures under the pointer while picking
    property int under: 0           // which of them, changed with the wheel
    onPickingChanged: { hover = []; under = 0; if (picking) arranging = false }
    function look(x, y) { var l = picking ? cluster.pick(x, y) : []; if (JSON.stringify(l) !== JSON.stringify(hover)) { hover = l; under = 0 } }
    property string lastStyle: ""
    property bool arranging: false
    // a pretend phone connection, with a drawn map where CarPlay's picture would lie behind the cluster
    property bool carplay: false
    property bool carplayInDial: false
    property bool mirrorEdit: false
    function connectPhone() { if (carplay) cluster.setGlobal("phonelink", 0); cluster.setGlobal("linkSession", carplay ? 4 : 0); if (!carplay) cluster.setGlobal("map", 0) }
    Timer { interval: 300; repeat: true; running: w.carplay; onTriggered: { if (cluster.global("linkSession") !== 4) w.connectPhone(); w.carplayInDial = cluster.global("mLinkMaskLogic") === 1 } }
    readonly property Item arrangeItem: arrange
    onArrangingChanged: if (arranging) { picking = false; if (cluster.menuOpen) cluster.toggleMenu() }
    function arrangeKey(x, y) { if (picking) picking = false; else if (x || y) arrange.nudge(x, y); else arranging = false }
    // Looks at each drive mode once to learn which pictures it uses.
    property var scanList: []
    property var scanCar: [0, 800]
    function scanModes() { if (scan.running || theme.knowsModes()) return; scanCar = [shared.car.speed, shared.car.rpm]; shared.car.demo = false; shared.car.speed = 140; shared.car.rpm = 4200   // moving needles use pictures that a parked car hides
        scanList = [6, 5, 3].filter(function(m) { return m !== theme.mode }).concat([theme.mode || cluster.driveMode]); cluster.setGlobal("driverMode", scanList[0]); scan.start() }
    Timer { id: scan; interval: 420; repeat: true; onTriggered: { theme.setUsed(w.scanList[0], cluster.usedPictures()); w.scanList = w.scanList.slice(1); if (w.scanList.length) cluster.setGlobal("driverMode", w.scanList[0]); else { stop(); shared.car.speed = w.scanCar[0]; shared.car.rpm = w.scanCar[1]; themeTab.refresh() } } }
    function editMode(m) { theme.mode = m; if (m === 100) { carObject.light(12, true); themeTab.refresh() } else if (m) { cluster.setGlobal("driverMode", m); scanModes() } else themeTab.refresh() }
    property rect mark: Qt.rect(0, 0, 0, 0)
    readonly property bool blockKeys: exportSheet.visible || nameSheet.visible || deleteSheet.visible || askSheet.visible || gallerySheet.visible || importSheet.visible || connectionSheet.visible || codesSheet.visible || tools.open_
    readonly property var folders: ["ui1", "ui2", "ui3", "ui5", "ui4", "ui5-2", "ui6", cluster.sixWB || cluster.six ? "6wb" : "id6", "m3"]
    readonly property var thumbs: ["ui1.png", "ui2.png", "ui3.png", "ui5.png", "ui4.png", "ui5-2.png", "ui6.png", cluster.sixWB ? "6wb/comfort.jpeg" : "id6.png", "ui8.png"]

    property int themeRev: theme.revision
    // which styles carry changes from the theme: they get a dot in the strip
    readonly property var edited: { themeRev; var c = {}; try { c = JSON.parse(theme.config()).pos || {} } catch (e) {} var r = {}; for (var k in c) if (Object.keys(c[k]).length) r[k] = 1; return r }
    readonly property var styles: { themeRev; cluster.firmware; var l = thumbs.map(function(t, i) { return { n: i, six: "", label: "Style " + (i + 1), pic: "image://orig/etc/images/style/bmw/" + t } }); if (!cluster.sixWB && theme.hasSix()) l.push({ n: 7, six: "7b", label: "6WB", pic: "image://img/etc/images/style/bmw/6wb/comfort.jpeg" }); else if (theme.canAddSix()) l.push({ n: -1, six: "", label: "Add 6WB", pic: "" }); ownStyles.forEach(function(x) { l.push({ n: 0, six: x.id, label: x.name, pic: x.bg ? "image://img/" + x.bg : "qrc:/studio/menu.png" }) }); l.push({ n: -2, six: "", label: "New style", pic: "" }); return l }
    function addSixStyle(yes) { if (!yes) return; var e = theme.addSix(); say(e || "6WB style added.", !!e) }
    readonly property var ownStyles: { themeRev; return JSON.parse(theme.config()).styles || [] }
    readonly property var ownStyle: ownStyles.filter(function(x) { return x.id === cluster.styleKey })[0] || null
    property string pendingStyle: ""
    Timer { id: openStyle; interval: 1600; onTriggered: cluster.chooseStyle(0, w.pendingStyle) }
    function newStyle(name) {
        var c = JSON.parse(theme.config()), id = theme.newName("style"); if (!c.styles) c.styles = []; if (!c.pos) c.pos = {}
        c.styles.push({ id: id, name: name, on: { speeddial: 1, rpmdial: 1, speednum: 1, fuelbar: 1, waterbar: 1 }, off: ["fuel", "oil", "leftinfo", "info", "fuelicon", "oilicon"] })
        c.pos[id] = { showCar: 0 }; theme.saveConfig(JSON.stringify(c), "New style", true); pendingStyle = id; openStyle.restart(); tab = 0
    }
    function isStyle(s) { return s.six ? s.six === cluster.styleKey : s.n >= 0 && String(s.n) === cluster.styleKey }
    function makeSets() {
        var f = folders[cluster.style] || "ui1"
        var l = [
            { label: "This style", paths: ["T507/images/bmw/" + f] },
            { label: "Fuel, oil and small parts", paths: ["T507/images/common"] },
            { label: "Menu", paths: ["T507/images/menu"] },
            { label: "Info pages and shared parts", paths: ["T507/images/bmw/common", "T507/images/bmw/m3/common", "T507/images/bmw/navi"] },
            { label: "Warning lights", paths: ["etc/images/alarm"], noPalette: true },
            { label: "Car pictures", paths: ["etc/images/vehicles"], noPalette: true, marked: true, note: "The cluster shows only the selected car. Choose the car, its picture and its door pictures in the Cars tab." },
            { label: "Message pictures", paths: ["etc/images/notify"], noPalette: true }]
        // "shared parts" lives inside the m3 folder, so style 9 already contains it
        if (theme.layouts("T507/bmw/" + f).length)
            l.push({ label: "Layouts of this style (advanced)", layouts: "T507/bmw/" + f }, { label: "Shared layouts (advanced)", layouts: "T507/common" })
        return l
    }
    function say(text, bad) { toast.text = text; toast.bad = !!bad; toast.opacity = 1; hide.restart() }
    function pickAt(x, y) {
        var all = cluster.pick(x, y), l = all.slice(under).concat(all.slice(0, under)); tab = 0
        if (l.length) {
            var s = themeTab.sets
            for (var i = 0; i < s.length; i++)
                if ((s[i].paths || []).some(function(q) { return l[0].path.indexOf(q + "/") === 0 })) { themeTab.set = i; break }
            mark = l[0].rect; flash.restart()
        }
        themeTab.showPicked(l)
    }

    Timer { id: scanLater; interval: 600; onTriggered: w.scanModes() }
    Car { id: carObject }
    Connections {
        target: cluster
        onLoaded: { themeTab.sets = w.makeSets(); busy.visible = false }
        onState: if (w.lastStyle !== cluster.styleKey) { w.lastStyle = cluster.styleKey; theme.forgetModes(); themeTab.sets = w.makeSets(); if (theme.mode) scanLater.restart() }
        onFailed: w.say("The cluster could not start with this theme. Undo your last change.", true)
        onProblem: w.say(file + ", line " + line + ": " + text, true)
    }
    P2.FileDialog { id: importZip; title: "Choose a cluster firmware zip"; nameFilters: ["Firmware zip (*.zip)"]; onAccepted: { importSheet.file = file; importSheet.pw = ""; importSheet.err = ""; importSheet.start() } }
    Connections { target: importer2
        onFinished: { if (!importSheet.running) return; importSheet.running = false; if (ok) { importSheet.close(); cluster.refreshFirmwares(); cluster.setFirmware(folderOrError.split(/[\\/]/).pop()); w.say("Firmware imported.", false) } else { importSheet.err = folderOrError } }
        onNeedPassword: { if (!importSheet.running) return; importSheet.running = false; importSheet.needPw = true; importSheet.err = importSheet.pw ? "That password did not work. Try another." : "" ; if (!importSheet.visible) importSheet.open() }
    }
    Connections { target: exporter; onFinished: { exportSheet.done = ok; exportSheet.log = text; exportSheet.ran = true } }

    Item {
        id: bar; width: parent.width; height: 60; z: 2
        Row {
            x: 20; anchors.verticalCenter: parent.verticalCenter; spacing: 8
            Btn { objectName: "startScreen"; icon_: "\uE80F"; tip: "Start screen: choose firmware"; flat_: true; onClicked: launch.showStart() }
            T { text: "Cluster Studio"; font.pixelSize: 17; font.weight: Font.DemiBold; anchors.verticalCenter: parent.verticalCenter; rightPadding: 12 }
            Btn { icon_: "\uE838"; tip: "Open the theme folder"; flat_: true; onClicked: theme.openFolder() }
            Btn { objectName: "undo"; icon_: "\uE7A7"; text: "Undo"; tip: theme.undoLabel; flat_: true; enabled: theme.undoLabel !== ""; onClicked: theme.undo() }
            Btn { objectName: "redo"; icon_: "\uE7A6"; tip: theme.redoLabel ? "Redo: " + theme.redoLabel : "Redo"; flat_: true; enabled: theme.redoLabel !== ""; onClicked: theme.redo() }
            Btn { objectName: "themeTools"; icon_: "\uE712"; tip: "Theme tools: share, check, preview, fonts"; flat_: true; onClicked: tools.menu() }
        }
        Row {
            anchors.right: parent.right; anchors.rightMargin: 20; anchors.verticalCenter: parent.verticalCenter; spacing: 8
            Drop {
                name: "firmware"; icon_: "\uE950"; tip: "Cluster software version"; flat_: true; text: items[current] || ""
                items: cluster.firmwares.map(function(f) { return f.label }).concat(["＋ Import firmware…"]); current: cluster.firmwares.map(function(f) { return f.id }).indexOf(cluster.firmware)
                onPicked: { if (index < cluster.firmwares.length) cluster.setFirmware(cluster.firmwares[index].id); else importZip.open() }
            }
            Btn { objectName: "codes"; icon_: "\uE8FD"; tip: "Factory codes"; flat_: true; onClicked: codesSheet.open() }
            Btn { objectName: "connectionInfo"; icon_: "\uE946"; tip: "Connection information for this firmware"; flat_: true; onClicked: connectionSheet.open() }
            Btn { objectName: "updateFolder"; icon_: "\uE838"; tip: "Open the folder with your update files"; flat_: true; onClicked: exporter.openFolder() }
            Btn { objectName: "export"; primary: true; icon_: "\uE88E"; text: "Create update"; onClicked: { exportSheet.ran = false; exportSheet.open() } }
        }
    }

    Item {
        id: mainArea
        anchors { left: parent.left; leftMargin: 20; top: bar.bottom; bottom: parent.bottom; bottomMargin: 20; right: side.left; rightMargin: 20 }
        Rectangle {
            id: stage; width: parent.width; height: Math.min(width * 720 / 1920 + 24, parent.height - below.height - 20)
            radius: 18; color: "black"; border.color: w.picking ? Ui.accent : Ui.line; border.width: w.picking ? 2 : 1
            property real rim: w.arranging ? 88 : 24
            readonly property real k: Math.min((width - rim) / 1920, (height - rim) / 720)
            Behavior on rim { NumberAnimation { duration: 150 } }
            Item { id: holder; width: 1920; height: 720; scale: stage.k; transformOrigin: Item.TopLeft; x: (stage.width - 1920 * stage.k) / 2; y: (stage.height - 720 * stage.k) / 2; clip: true; Component.onCompleted: cluster.embed(holder)
                Image { z: -1; visible: w.carplay; source: "qrc:/studio/standin.png"; width: 1920; height: 720; x: w.carplayInDial ? 445 : 0 } }
            Rectangle { x: holder.x - 1; y: holder.y - 1; width: 1920 * stage.k + 2; height: 720 * stage.k + 2; color: "transparent"; border.color: Ui.line; visible: !w.arranging }
            T { visible: w.arranging; x: holder.x; y: holder.y - 24; color: arrange.edge ? Ui.bad : Ui.muted; font.pixelSize: 12; text: arrange.edge ? "That is the edge of the screen" : "Edge of the cluster's screen  ·  1920 × 720" }
            Rectangle {
                id: markR; opacity: 0; color: "transparent"; border.color: Ui.accent; border.width: 2; radius: 4
                x: holder.x + w.mark.x * stage.k; y: holder.y + w.mark.y * stage.k; width: w.mark.width * stage.k; height: w.mark.height * stage.k
                SequentialAnimation { id: flash; NumberAnimation { target: markR; property: "opacity"; to: 1; duration: 100 } PauseAnimation { duration: 1300 } NumberAnimation { target: markR; property: "opacity"; to: 0; duration: 400 } }
            }
            MouseArea {
                objectName: "screen"; anchors.fill: parent; acceptedButtons: Qt.LeftButton | Qt.RightButton; cursorShape: w.picking ? Qt.CrossCursor : Qt.ArrowCursor
                property int acc: 0
                hoverEnabled: w.picking
                onPositionChanged: if (w.picking && !lookTimer.running) lookTimer.start()
                onExited: w.hover = []
                Timer { id: lookTimer; interval: 40; onTriggered: if (parent.containsMouse) w.look((parent.mouseX - holder.x) / stage.k, (parent.mouseY - holder.y) / stage.k) }
                onClicked: {
                    if (w.picking) { if (mouse.button === Qt.RightButton) w.picking = false; else { w.look((mouse.x - holder.x) / stage.k, (mouse.y - holder.y) / stage.k); w.pickAt((mouse.x - holder.x) / stage.k, (mouse.y - holder.y) / stage.k) } }
                    else cluster.tap(mouse.button === Qt.RightButton ? "back" : "ok")
                }
                onWheel: { acc += wheel.angleDelta.y; if (Math.abs(acc) >= 120) { if (w.picking) { if (w.hover.length) w.under = (w.under + (acc > 0 ? w.hover.length - 1 : 1)) % w.hover.length } else cluster.tap(acc > 0 ? "up" : "down"); acc = 0 } }
            }
            Rectangle {
                id: hoverR; objectName: "hoverOutline"; readonly property var h: w.hover[w.under] || null; visible: w.picking && !!h; color: "#184f8cff"; border.color: Ui.accent; border.width: 2; radius: 3
                x: h ? holder.x + h.rect.x * stage.k : 0; y: h ? holder.y + h.rect.y * stage.k : 0; width: h ? h.rect.width * stage.k : 0; height: h ? h.rect.height * stage.k : 0
            }
            Rectangle {
                visible: hoverR.visible; color: Ui.accent; radius: 5; width: hn.width + 16; height: 24; x: Math.max(holder.x, Math.min(hoverR.x, stage.width - width - 14)); y: hoverR.y > 34 ? hoverR.y - 26 : Math.min(hoverR.y + hoverR.height + 2, stage.height - 30)
                T { id: hn; anchors.centerIn: parent; color: "white"; font.pixelSize: 12; text: hoverR.h ? hoverR.h.path.split("/").pop() + (w.hover.length > 1 ? "   " + (w.under + 1) + " of " + w.hover.length + ", scroll for more" : "") : "" }
            }
            Arrange { id: arrange; objectName: "arrange"; z: 2; visible: w.arranging; x: holder.x; y: holder.y; width: 1920 * stage.k; height: 720 * stage.k; k: stage.k; style: cluster.styleKey; car: shared.car; onMessage: w.say(text, bad) }
            T { id: busy; anchors.centerIn: parent; text: "Loading…"; color: Ui.muted }
            T { visible: !cluster.ready && !busy.visible; anchors.centerIn: parent; text: "The cluster could not start. Press Undo to go back."; color: Ui.bad }
        }
        Item {
            id: below; width: parent.width; y: stage.height + 20; height: (w.arranging ? moveControls.height : controls.height) + stylesBox.height + 20
            Row {
                id: controls; spacing: 28; height: 116; visible: !w.arranging
                Pad { id: pad }
                Column {
                    spacing: 12; width: below.width - pad.width - 28
                    Flow {
                        width: parent.width; spacing: 10
                        Seg { width: 196; name: "mode"; items: ["Eco", "Comfort", "Sport"]; current: [6, 5, 3].indexOf(cluster.driveMode); onPicked: cluster.setGlobal("driverMode", [6, 5, 3][index]) }
                        Btn { objectName: "pickBtn"; icon_: "\uE8B0"; text: w.picking ? "Stop" : "Pick"; checked: w.picking; tip: "Click any part of the cluster to find its picture"; onClicked: w.picking = !w.picking }
                        Btn { objectName: "headlights"; icon_: "\uE706"; text: "Headlights"; checked: !!carObject.lights[12]; tip: "Show the cluster as it looks with the headlights on"; onClicked: carObject.light(12, !carObject.lights[12]) }
                        Btn { objectName: "carplay"; icon_: "\uE8EA"; text: "CarPlay"; checked: w.carplay; tip: "Pretend a phone is connected (a drawn map stands in for CarPlay)"; onClicked: { w.carplay = !w.carplay; w.connectPhone() } }
                        Btn { objectName: "mirrorBtn"; visible: w.carplay; icon_: "\uE9E9"; text: ""; checked: w.mirrorEdit; tip: "Move and shape the mirroring window"
                            onClicked: { if (!JSON.parse(theme.config()).sixReal) w.say("The window can be edited in the 6WB Original theme and copies of it.", true); else w.mirrorEdit = !w.mirrorEdit } }
                        Btn { objectName: "originalBtn"; icon_: "\uE7B3"; text: theme.showingOriginal ? "Back" : ""; checked: theme.showingOriginal; tip: theme.showingOriginal ? "Back to my changes" : "Show original: compare with the look before your changes"; onClicked: { w.picking = false; theme.showingOriginal = !theme.showingOriginal } }
                        Btn { objectName: "arrangeBtn"; icon_: "\uE70F"; text: "Edit"; tip: "Edit mode: select, move, resize or remove anything on the cluster"; onClicked: w.arranging = true }
                    }
                    T { width: parent.width; wrapMode: Text.Wrap; maximumLineCount: 3; color: Ui.muted; lineHeight: 1.2; text: w.picking ? "Point at the cluster to see what can be changed, then click it.\nThe cluster's own menu doesn't react while you pick. Esc or right-click to stop." : "Keyboard: arrows, Enter, Esc, and M for the menu.\nOn the cluster: scroll to move, click for OK, right-click for Back."; visible: below.width > 820 }
                }
            }
            Column {
                id: moveControls; visible: w.arranging; spacing: 12; width: parent.width
                Row {
                    spacing: 10; height: 36
                    T { text: "Changes apply to"; color: Ui.muted; anchors.verticalCenter: parent.verticalCenter }
                    Seg { width: 330; name: "scopeMode"; items: ["All modes", "Eco", "Comfort", "Sport"]; current: ["all", "eco", "comfort", "sport"].indexOf(arrange.scopeMode)
                        onPicked: { arrange.scopeMode = ["all", "eco", "comfort", "sport"][index]; var m = [0, 6, 5, 3][index]; if (m) cluster.setGlobal("driverMode", m) } }
                    Seg { width: 210; name: "scopeLights"; items: ["Both", "Lights off", "Lights on"]; current: ["both", "off", "on"].indexOf(arrange.scopeLights)
                        onPicked: { arrange.scopeLights = ["both", "off", "on"][index]; if (index) carObject.light(12, index === 2) } }
                    T { width: 360; anchors.verticalCenter: parent.verticalCenter; elide: Text.ElideRight; color: Ui.muted; font.pixelSize: 12
                        text: arrange.scopeKeys.length ? "Only for this combination; it overrides the general setting." : "General setting, for every mode with the lights on or off." }
                }
                Row {
                    spacing: 10
                    Seg { width: 470; name: "what"; items: ["Car", "Door diagram", "Warning lights", "Texts", "Anything"]; current: ["car", "door", "lights", "texts", "any"].indexOf(arrange.kind); onPicked: arrange.pick(["car", "door", "lights", "texts", "any"][index]) }
                    Btn { objectName: "hideText"; visible: arrange.kind === "texts" && arrange.sel !== ""; text: arrange.want && arrange.want.hide ? "Show it" : "Hide it"; onClicked: arrange.textVisible(!!(arrange.want && arrange.want.hide)) }
                    Btn { objectName: "hideItem"; visible: arrange.kind === "any" && arrange.sel !== ""; text: "Remove"; onClicked: arrange.hideItem() }
                    Btn { objectName: "showCar"; visible: arrange.kind === "car"; text: "Show car in this style"; checked: arrange.showCar; onClicked: arrange.carVisible(!arrange.showCar) }
                    Seg { width: 150; name: "lock"; items: ["Free", "↔", "↕"]; current: arrange.lock; onPicked: arrange.lock = index }
                    Btn { objectName: "arrangeDone"; primary: true; text: "Done"; onClicked: w.arranging = false }
                }
                Flow {
                    width: parent.width; spacing: 14
                    T { width: 250; height: 46; verticalAlignment: Text.AlignVCenter; color: Ui.muted; text: arrange.current ? "Position  " + Math.round(arrange.current.x) + ", " + Math.round(arrange.current.y) + "     Size  " + Math.round(arrange.current.w) + " × " + Math.round(arrange.current.h) : arrange.kind === "lights" || arrange.kind === "texts" || arrange.kind === "any" ? "Click one, then drag it" : "Not shown in this style" }
                    Sld { width: 190; name: "size"; label: "Size"; unit: "%"; from: 30; to: 250; enabled: !!arrange.current; value: arrange.want ? (arrange.want.k || 1) * 100 : 100; onMoved: { var c = arrange.current; if (c) { arrange.set(c.x + c.w / 2, c.y + c.h / 2, value / 100); sizeSave.restart() } } }
                    Timer { id: sizeSave; interval: 400; onTriggered: arrange.save("Resize") }
                    Btn { objectName: "posReset"; text: "Reset"; enabled: !!arrange.want; onClicked: arrange.reset(false) }
                    Btn { objectName: "posAll"; text: "Copy to all styles"; enabled: !!arrange.want; onClicked: arrange.toAll() }
                    Btn { objectName: "posResetAll"; text: "Reset this style"; flat_: true; onClicked: arrange.reset(true) }
                }
                T { width: parent.width; wrapMode: Text.Wrap; color: Ui.muted; font.pixelSize: 12; text: "Drag on the cluster. Hold Shift, or use ↔ and ↕, to move in a straight line. Arrow keys move by 1 pixel, with Shift by 10. Positions are saved separately for each style." }
            }
            Item {
                id: stylesBox; y: (w.arranging ? moveControls.height : controls.height) + 20; width: parent.width; height: (width - 8 * (w.styles.length - 1)) / w.styles.length * 112 / 300 + 30
                Row {
                    spacing: 8
                    Repeater {
                        model: w.styles
                        Column {
                            spacing: 5; width: (below.width - 8 * (w.styles.length - 1)) / w.styles.length; readonly property bool on: w.isStyle(modelData)
                            Rectangle {
                                objectName: modelData.n === -1 ? "addSix" : modelData.n === -2 ? "addStyle" : modelData.six === "7b" ? "style7b" : modelData.six ? "own_" + modelData.label : "style" + modelData.n; width: parent.width; height: width * 112 / 300 + 6; radius: 8; color: "black"
                                border.width: parent.on ? 2 : 1; border.color: parent.on ? Ui.accent : sm.containsMouse ? Ui.muted : Ui.line
                                Image { anchors.fill: parent; anchors.margins: 4; fillMode: Image.PreserveAspectFit; source: modelData.pic ? modelData.pic + "?" + cluster.firmware : "" }
                                Rectangle { visible: modelData.n >= -0 && !!w.edited[modelData.six || String(modelData.n)]; x: parent.width - 14; y: 6; width: 8; height: 8; radius: 4; color: Ui.accent }
                                Text { visible: modelData.n < 0; anchors.centerIn: parent; text: "\uE710"; font.family: Ui.icons; font.pixelSize: 16; color: Ui.muted }
                                MouseArea { id: sm; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.PointingHandCursor; onClicked: { if (modelData.n >= 0) cluster.chooseStyle(modelData.n, modelData.six); else if (modelData.n === -2) nameSheet.start("style"); else askSheet.ask("Add the 6WB style?", "Adds the close 6WB copy from newer cluster software as an extra style. All existing styles stay, and it gets its own entry in the cluster's style menu.", "Add", "Cancel", w.addSixStyle) } }
                            }
                            T { width: parent.width; horizontalAlignment: Text.AlignHCenter; font.pixelSize: 11; color: parent.on ? Ui.text : Ui.muted; text: modelData.label }
                        }
                    }
                }
            }
        }
    }

    Rectangle {
        id: side; width: 410; radius: 16; color: Ui.panel
        anchors { right: parent.right; rightMargin: 20; top: bar.bottom; bottom: parent.bottom; bottomMargin: 20 }
        Seg { x: 12; y: 16; width: parent.width - 24; name: "tab"; items: ["Theme", "Cars", "Drive", "Lights", "Messages", "Texts"]; current: w.tab; onPicked: w.tab = index }
        Item {
            anchors { fill: parent; margins: 16; topMargin: 68 }
            StyleEditor { anchors.fill: parent; visible: w.tab === 0 && !!w.ownStyle; conf: w.ownStyle || ({}); onMessage: w.say(text, bad); onArrange: { w.arranging = true; arrange.pick("texts") } }
            ThemeTab { id: themeTab; anchors.fill: parent; visible: w.tab === 0 && !w.ownStyle; onMessage: w.say(text, bad); onEditMode: w.editMode(mode); onMove: { w.arranging = true; arrange.pick(what.indexOf("light:") === 0 ? "lights" : what); arrange.sel = what } }
            CarsTab { objectName: "carsTab"; anchors.fill: parent; visible: w.tab === 1; onMessage: w.say(text, bad); onQuestion: askSheet.ask(title, text, yes, no, done); onGallery: { gallerySheet.done = done; gallerySheet.open() } }
            CarTab { anchors.fill: parent; visible: w.tab === 2; car: shared.car }
            MessagesTab { anchors.fill: parent; visible: w.tab === 4; onMessage: w.say(text, bad) }
            LanguageTab { anchors.fill: parent; visible: w.tab === 5; onMessage: w.say(text, bad); onOutline: { w.mark = Qt.rect(rect.x - 6, rect.y - 4, rect.w + 12, rect.h + 8); flash.restart() } }
            LightsTab { anchors.fill: parent; visible: w.tab === 3; car: shared.car }
        }
    }
    QtObject { id: shared; readonly property var car: carObject }

    Rectangle {
        id: toast; property alias text: tt.text; property bool bad: false
        opacity: 0; visible: opacity > 0; z: 3; anchors.horizontalCenter: mainArea.horizontalCenter; y: bar.height + 24
        width: tt.width + 40; height: tt.height + 22; radius: 10; color: bad ? "#5a2428" : "#1f4a3a"
        Behavior on opacity { NumberAnimation { duration: 150 } }
        T { id: tt; anchors.centerIn: parent; width: Math.min(implicitWidth, mainArea.width - 80); wrapMode: Text.Wrap }
        Timer { id: hide; interval: 4500; onTriggered: toast.opacity = 0 }
    }

    Sheet {
        id: nameSheet
        property string mode: "new"
        readonly property bool okName: mode === "style" ? /^[\w .()-]{1,24}$/.test(field.text.trim()) : field.text !== "" && theme.validName(field.text)
        title: mode === "style" ? "New style" : mode === "new" ? "New theme" : mode === "copy" ? "Duplicate theme" : "Rename theme"
        function start(m) { mode = m; field.text = m === "rename" ? theme.name : m === "copy" ? theme.name + " copy" : ""; open(); field.forceActiveFocus(); field.selectAll() }
        function go() { if (!okName) return; if (mode === "style") { w.newStyle(field.text.trim()); close(); return } if (mode === "rename" ? theme.rename(field.text) : theme.create(field.text, mode === "copy")) close() }
        Rectangle { width: parent.width; height: 40; radius: 8; color: Ui.raised; TextInput { id: field; objectName: "nameField"; anchors.fill: parent; anchors.margins: 11; color: Ui.text; font.family: Ui.font; font.pixelSize: 14; selectByMouse: true; clip: true; maximumLength: 40; onAccepted: nameSheet.go() } }
        T { width: parent.width; wrapMode: Text.Wrap; color: Ui.bad; visible: field.text !== "" && !nameSheet.okName && !(nameSheet.mode === "rename" && field.text === theme.name); text: "Use a new name with letters, numbers, spaces, dots, dashes or brackets." }
        Row { spacing: 8; Btn { objectName: "nameOk"; primary: true; text: nameSheet.mode === "rename" ? "Rename" : "Create"; enabled: nameSheet.okName; onClicked: nameSheet.go() } Btn { text: "Cancel"; flat_: true; onClicked: nameSheet.close() } }
    }
    Sheet {
        id: importSheet; boxWidth: 480; title: "Import firmware"
        property url file: ""
        property string pw: ""
        property string err: ""
        property bool running: false
        property bool needPw: false
        function start() { running = true; err = ""; open(); importer2.start(file, pw, "") }
        T { visible: !importer2.available; width: parent.width; wrapMode: Text.Wrap; color: Ui.bad; text: "The import tool is missing from this copy of the app." }
        T { width: parent.width; wrapMode: Text.Wrap; color: Ui.muted; text: importSheet.running ? importer2.step + "…  This takes about half a minute." : importSheet.needPw ? "This firmware is locked. Enter the password from your seller." : "Turns a JLY_Dash.zip into a firmware you can preview and theme. Only the file you choose is read." }
        Rectangle { visible: importSheet.needPw && !importSheet.running; width: parent.width; height: 40; radius: 8; color: Ui.raised
            TextInput { id: pwField; anchors.fill: parent; anchors.margins: 11; echoMode: TextInput.Password; color: Ui.text; font.family: Ui.font; font.pixelSize: 14; selectByMouse: true; clip: true; onAccepted: { importSheet.pw = text; importSheet.start() }
                T { visible: !parent.text; anchors.verticalCenter: parent.verticalCenter; color: Ui.muted; text: "Password" } } }
        T { visible: importSheet.err !== ""; width: parent.width; wrapMode: Text.Wrap; color: Ui.bad; text: importSheet.err }
        Row { spacing: 8
            Btn { objectName: "importGo"; visible: !importSheet.running; primary: true; text: importSheet.needPw ? "Unlock and import" : "Import"; enabled: importer2.available && !importer2.busy; onClicked: { if (importSheet.needPw) importSheet.pw = pwField.text; importSheet.start() } }
            Btn { visible: importSheet.running; text: "Running…"; enabled: false }
            Btn { text: "Cancel"; flat_: true; onClicked: importSheet.close() } }
    }
    Sheet {
        id: connectionSheet; boxWidth: 480; title: "Connection information"
        T { width: parent.width; color: Ui.muted; text: cluster.firmwares.filter(function(f) { return f.id === cluster.firmware }).map(function(f) { return f.label })[0] || "" }
        ConnectionPanel { width: parent.width; firmware: connectionSheet.visible ? cluster.firmware : "" }
        Btn { objectName: "connectionClose"; text: "Close"; flat_: true; onClicked: connectionSheet.close() }
    }
    // nothing can be edited while the original look is shown
    Layers { objectName: "layers"; parent: side; anchors.fill: parent; z: 4; visible: w.arranging && arrange.kind === "any"; arrange: w.arrangeItem; screen: holder }
    Shade { parent: bar }
    Shade { parent: side; text: "Showing the original look" }
    Shade { parent: stylesBox }
    MirrorPanel { objectName: "mirrorPanel"; parent: side; anchors.fill: parent; z: 4; visible: w.mirrorEdit && w.carplay; onClosed: w.mirrorEdit = false; onMessage: w.say(text, bad) }
    Row { z: 2; x: 24; anchors.bottom: parent.bottom; anchors.bottomMargin: 6; spacing: 6
        T { text: appTag + "  ·"; color: Ui.muted; font.pixelSize: 11 }
        T { objectName: "appLink"; text: "GitHub"; color: Ui.accent; font.pixelSize: 11; font.underline: true
            MouseArea { anchors.fill: parent; anchors.margins: -4; cursorShape: Qt.PointingHandCursor; onClicked: Qt.openUrlExternally(appLink) } } }
    UpdateNotice { z: 2; x: 190; anchors.bottom: parent.bottom; anchors.bottomMargin: -1 }
    CodesSheet { id: codesSheet }
    ThemeTools { id: tools; objectName: "tools"; anchors.fill: parent; z: 9; screen: holder; styles: w.styles; onMessage: w.say(text, bad) }
    Sheet {
        id: gallerySheet; boxWidth: 760; title: "Pictures in the cluster's software"
        property var done: null
        GridView {
            id: gal; width: parent.width; height: Math.min(460, w.height - 240); clip: true; cellWidth: width / 4; cellHeight: 100; boundsBehavior: Flickable.StopAtBounds; model: gallerySheet.visible ? theme.builtinCars() : []
            delegate: Item {
                width: gal.cellWidth; height: gal.cellHeight
                Rectangle {
                    objectName: "builtin" + index; anchors.fill: parent; anchors.margins: 4; radius: 8; color: "#05060a"; border.color: bm.containsMouse ? Ui.accent : Ui.line
                    Image { anchors.fill: parent; anchors.margins: 8; anchors.bottomMargin: 24; asynchronous: true; fillMode: Image.PreserveAspectFit; source: "image://img/" + modelData.path + "?" + theme.revision; sourceSize: Qt.size(300, 120) }
                    T { anchors.bottom: parent.bottom; anchors.bottomMargin: 5; width: parent.width; horizontalAlignment: Text.AlignHCenter; font.pixelSize: 11; color: Ui.muted; text: modelData.name }
                    MouseArea { id: bm; anchors.fill: parent; hoverEnabled: true; onClicked: { var d = gallerySheet.done; d(modelData.path, modelData.name); gallerySheet.close() } }
                }
            }
        }
        Btn { text: "Close"; flat_: true; onClicked: gallerySheet.close() }
    }
    Sheet {
        id: askSheet
        property string text: ""
        property string yes: ""
        property string no: ""
        property var done: null
        function ask(t, x, y, n, d) { title = t; text = x; yes = y; no = n; done = d; open() }
        T { width: parent.width; wrapMode: Text.Wrap; color: Ui.muted; text: askSheet.text }
        Row { spacing: 8; Btn { objectName: "askYes"; primary: true; text: askSheet.yes; onClicked: { askSheet.close(); askSheet.done(true) } } Btn { objectName: "askNo"; text: askSheet.no; flat_: true; onClicked: { askSheet.close(); askSheet.done(false) } } }
    }
    Sheet {
        id: deleteSheet; title: "Delete “" + theme.name + "”?"
        T { width: parent.width; wrapMode: Text.Wrap; color: Ui.muted; text: "This permanently deletes the theme and its " + theme.changedCount + " changed files. It can't be undone." }
        Row { spacing: 8; Btn { objectName: "deleteOk"; text: "Delete theme"; tint: Ui.bad; onClicked: { deleteSheet.close(); theme.remove() } } Btn { text: "Cancel"; flat_: true; onClicked: deleteSheet.close() } }
    }
    Sheet {
        id: exportSheet; boxWidth: 520
        property bool ran: false
        property bool done: false
        property string log: ""
        property int region: 0
        readonly property bool fits: true      // the builder itself refuses software it does not know
        title: !ran ? "Create a cluster update" : done ? "Update created" : "The update could not be created"
        T {
            visible: !exportSheet.ran; width: parent.width; wrapMode: Text.Wrap; color: Ui.muted
            text: !exporter.available ? "The update builder is missing from this copy of the app."
                : !exportSheet.fits ? ""
                : theme.changedCount === 0 ? "You have not changed anything yet."
                : "Makes two JLY_Dash.zip files from your changes, for the software you have open: one installs them, the other restores the original look. Your cluster must run that same software."
        }
        Column { visible: !exportSheet.ran && cluster.firmware !== "" && exporter.choosesRegion(); spacing: 6; width: parent.width; T { text: "Cluster region"; color: Ui.muted } Seg { width: 280; name: "region"; items: ["Worldwide", "China"]; current: exportSheet.region; onPicked: exportSheet.region = index } }
        Rectangle { visible: !exportSheet.ran && exportSheet.fits; width: parent.width; height: warn.height + 24; radius: 8; color: "#3a2f16"; T { id: warn; x: 12; y: 12; width: parent.width - 24; wrapMode: Text.Wrap; text: "Experimental: not yet tried on a real cluster. Have a recovery file from your seller and the restore update on a second USB stick, and install only while parked." } }
        T { visible: exportSheet.ran; width: parent.width; wrapMode: Text.Wrap; maximumLineCount: 12; color: exportSheet.done ? Ui.muted : Ui.bad; text: exportSheet.log }
        Row {
            spacing: 8
            Btn { objectName: "exportGo"; visible: !exportSheet.ran; primary: true; text: exporter.busy ? "Creating…" : "Create"; enabled: exporter.available && !exporter.busy && exportSheet.fits && theme.changedCount > 0; onClicked: { theme.writeMirrorPictures(); exporter.start(exportSheet.region) } }
            Btn { visible: exportSheet.ran && exportSheet.done; primary: true; text: "Open folder"; onClicked: exporter.openFolder() }
            Btn { text: "Close"; flat_: true; onClicked: exportSheet.close() }
        }
    }
}
