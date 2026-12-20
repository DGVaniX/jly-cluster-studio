import QtQuick 2.12
import Qt.labs.platform 1.1 as P
import "."

// Contents of a style made in Cluster Studio: background, colours and a checklist of elements.
Flickable {
    id: r
    property var conf: ({})
    property string picking: ""
    signal message(string text, bool bad)
    signal arrange()
    contentHeight: col.height + 20; clip: true; boundsBehavior: Flickable.StopAtBounds
    // [name, label, 1 = drawn by us and off by default, 0 = the cluster's own block and on by default]
    readonly property var parts: [
        { t: "Speed", need: 1, items: [["speeddial", "Speed dial", 1], ["speednum", "Speed number", 1], ["leftinfo", "Original speed digits", 0]] },
        { t: "Engine speed", need: 1, items: [["rpmdial", "RPM dial", 1], ["rpmnum", "RPM number", 1], ["info", "Original info panel", 0]] },
        { t: "Fuel", need: 1, items: [["fuelbar", "Fuel bar", 1], ["fuel", "Original fuel gauge", 0], ["fuelicon", "Fuel icon", 0]] },
        { t: "Temperature", need: 1, items: [["waterbar", "Coolant bar", 1], ["oilbar", "Oil bar", 1], ["oil", "Original oil gauge", 0], ["oilicon", "Oil icon", 0]] },
        { t: "Gear and drive mode", need: 1, items: [["gear", "Gear", 0], ["mode", "Drive mode", 0]] },
        { t: "Other", need: 0, items: [["clock", "Clock", 0], ["temp", "Outside temperature", 0], ["range", "Range", 0]] }]
    readonly property var missing: {
        conf
        return parts.filter(function(s) { return s.need && !s.items.some(function(p) { return isOn(p) && p[0] !== "mode" && p[0].indexOf("icon") < 0 }) }).map(function(s) { return s.t.toLowerCase() })
    }
    readonly property var modes: ({ eco: 6, comfort: 5, sport: 3 })

    function isOn(p) { return p[2] ? !!(conf.on || {})[p[0]] : (conf.off || []).indexOf(p[0]) < 0 }
    function change(label, f) {
        var c = JSON.parse(theme.config()), e = c.styles.filter(function(x) { return x.id === conf.id })[0]
        if (!e) return
        f(e); theme.saveConfig(JSON.stringify(c), label, false); cluster.configure(theme.helperConfig())
    }
    function toggle(p) {
        var on = !isOn(p)
        change((on ? "Add " : "Remove ") + p[1], function(e) {
            if (p[2]) { if (!e.on) e.on = {}; if (on) e.on[p[0]] = 1; else delete e.on[p[0]] }
            else { e.off = (e.off || []).filter(function(x) { return x !== p[0] }); if (!on) e.off.push(p[0]) }
        })
    }
    function background(file) {
        var v = theme.addBackground(conf.id, file)
        if (v.error) { message(v.error, true); return }
        var c = JSON.parse(theme.config()); c.styles.filter(function(x) { return x.id === conf.id })[0].bg = v.path
        theme.saveConfig(JSON.stringify(c), "Background", true)
    }
    function remove() {
        var id = conf.id, c = JSON.parse(theme.config())
        cluster.chooseStyle(0, "")
        c.styles = c.styles.filter(function(x) { return x.id !== id }); if (!c.styles.length) delete c.styles
        if (c.pos) delete c.pos[id]
        theme.saveConfig(JSON.stringify(c), "Delete style", true)
    }
    P.FileDialog { id: dlg; title: "Choose a background"; nameFilters: ["Pictures (*.png *.jpg *.jpeg *.bmp *.webp)"]; onAccepted: r.background(file) }

    Column {
        id: col; width: parent.width; spacing: 12
        T { text: r.conf.name || ""; font.pixelSize: 16; font.weight: Font.DemiBold; width: parent.width }
        Rectangle {
            visible: r.missing.length > 0; width: parent.width; height: wt.height + 20; radius: 8; color: "#5a2428"
            T { id: wt; x: 12; y: 10; width: parent.width - 24; wrapMode: Text.Wrap; text: "Needed for driving but missing: " + r.missing.join(", ") + "." }
        }
        Btn { objectName: "styleArrange"; width: parent.width; primary: true; icon_: "\uE7C2"; text: "Position the elements"; onClicked: r.arrange() }
        Row {
            spacing: 8
            Btn { objectName: "styleBg"; icon_: "\uE8B9"; text: "Background picture"; onClicked: dlg.open() }
            Btn { visible: !!r.conf.bg; text: "Remove"; flat_: true; onClicked: r.change("Remove background", function(e) { delete e.bg }) }
        }
        T { text: "Colours"; color: Ui.muted }
        Row {
            spacing: 16
            Repeater {
                model: [["eco", "Eco"], ["comfort", "Comfort"], ["sport", "Sport"], ["ink", "Text"]]
                Column {
                    spacing: 4
                    Rectangle {
                        objectName: "sc_" + modelData[0]; width: 40; height: 40; radius: 20
                        color: modelData[0] === "ink" ? (r.conf.ink || "#ffffff") : ((r.conf.colors || {})[modelData[0]] || "#ff7a00")
                        border.width: r.picking === modelData[0] ? 3 : 1; border.color: r.picking === modelData[0] ? "white" : Ui.line
                        MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: { r.picking = r.picking === modelData[0] ? "" : modelData[0]; cp.set(parent.color); if (r.modes[modelData[0]]) cluster.setGlobal("driverMode", r.modes[modelData[0]]) } }
                    }
                    T { font.pixelSize: 11; color: Ui.muted; text: modelData[1] }
                }
            }
        }
        ColorPick { id: cp; visible: r.picking !== ""; width: parent.width }
        Btn {
            objectName: "scApply"; visible: r.picking !== ""; text: "Apply colour"; primary: true
            onClicked: { var k = r.picking, v = cp.value.toString(); r.change("Style colour", function(e) { if (k === "ink") e.ink = v; else { if (!e.colors) e.colors = {}; e.colors[k] = v } }); r.picking = "" }
        }
        Repeater {
            model: r.parts
            Column {
                width: col.width; spacing: 6
                readonly property var part: modelData
                T { text: part.t + (part.need ? "  ·  needed" : ""); color: part.need && r.missing.indexOf(part.t.toLowerCase()) >= 0 ? Ui.bad : Ui.muted }
                Flow {
                    width: parent.width; spacing: 6
                    Repeater {
                        model: part.items
                        Btn { objectName: "el_" + modelData[0]; height: 32; checked: { r.conf; return r.isOn(modelData) } icon_: checked ? "\uE73E" : "\uE710"; text: modelData[1]; onClicked: r.toggle(modelData) }
                    }
                }
            }
        }
        T { width: parent.width; wrapMode: Text.Wrap; maximumLineCount: 4; font.pixelSize: 12; color: Ui.muted; text: "Warning lights, turn signals, messages and the door diagram are always included. You can move them, but not remove them." }
        Btn { objectName: "styleDelete"; flat_: true; tint: Ui.bad; icon_: "\uE74D"; text: "Delete this style"; onClicked: r.remove() }
    }
}
