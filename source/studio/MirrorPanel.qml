import QtQuick 2.12
import "."
// The see-through window the phone's picture shows in: one for each position and drive mode, saved in the theme.
Rectangle {
    id: m
    radius: 16; color: Ui.panel
    signal closed()
    signal message(string text, bool bad)
    property int place: 0                       // 0 centre, 1 rev counter
    readonly property var places: ["centre", "dial"]
    readonly property var modes: ["eco", "comfort", "sport"]
    readonly property int mode: Math.max(0, [6, 5, 3].indexOf(cluster.driveMode))
    property var all: ({})
    // The 6WB looks have their own window, in the centre or on the rev counter. Every other style keeps the cluster's own CarPlay
    // layout until a custom window is switched on for that style; its settings belong to that style alone.
    readonly property string key: cluster.styleKey
    property bool custom: true
    readonly property string pl: custom ? "centre" : places[place]
    function root(a, make) {
        if (!custom) return a
        if (!a.styles) { if (!make) return {}; a.styles = {} }
        if (!a.styles[key]) { if (!make) return {}; a.styles[key] = {} }
        return a.styles[key]
    }
    readonly property bool on: custom && !!root(all, false).on
    function setOn(v) { var a = JSON.parse(JSON.stringify(all)); root(a, true).on = v; all = a; cluster.mirrorLive(JSON.stringify(a)); store(v ? "Custom CarPlay window" : "Cluster's own CarPlay layout") }
    function read() { var cfg = JSON.parse(theme.config()); custom = !(cfg.sixReal && (key === "7" || key === "7b")); all = cfg.mirror || {}; if (visible) cluster.mirrorLive(JSON.stringify(all)) }
    onKeyChanged: read()
    Connections { target: theme; onChanged: m.read() }
    readonly property var now: merged(root(all, false), pl, modes[mode])
    function defaults(p) { return custom && p !== "dial" ? { shape: 0, x: 960, y: 360, w: 1280, h: 720, round: 0, fade: 24, opacity: 100 } : p === "dial" ? { shape: 1, x: 1417, y: 360, w: 516, h: 516, round: 100, fade: 34, opacity: 100 }
                                              : { shape: 0, x: 960, y: 300, w: 540, h: 408, round: 44, fade: 48, opacity: 100 } }
    function merged(a, p, md) { var d = defaults(p), s = a[p] && a[p][md] || {}; for (var k in s) d[k] = s[k]; return d }
    function changed(mutate) {                       // shown at once; nothing is written yet
        var a = JSON.parse(JSON.stringify(all)), p = pl, r = root(a, true)
        if (!r[p]) r[p] = {}
        mutate(r[p], p)
        all = a; cluster.mirrorLive(JSON.stringify(a))
    }
    function store(label) { if (!theme.saveMirror(JSON.stringify(all), label)) message("The window could not be saved.", true) }
    function save(mutate, label) { changed(mutate); store(label) }
    function show(key, v) { if (now[key] === v) return; var md = modes[mode], e = JSON.parse(JSON.stringify(now)); e[key] = v; changed(function(a) { a[md] = e }) }
    function set(key, v) { show(key, v); store("Mirroring window") }
    function choosePlace(i) { place = i; if (!custom) cluster.mirrorPosition(places[i]) }
    onVisibleChanged: if (visible) { read(); choosePlace(place) }
    MouseArea { anchors.fill: parent; onWheel: wheel.accepted = true }
    Column {
        anchors { fill: parent; margins: 16 }
        spacing: 8
        T { text: "Mirroring window"; font.weight: Font.DemiBold }
        Seg { visible: m.custom; width: parent.width; name: "mirrorOn"; items: ["Cluster's own layout", "Custom window"]; current: m.on ? 1 : 0; onPicked: m.setOn(index === 1) }
        T { visible: m.custom && !m.on; width: parent.width; wrapMode: Text.Wrap; color: Ui.muted; font.pixelSize: 12; text: "This style shows CarPlay the way the cluster does. Choose Custom window to place and shape your own." }
        Seg { visible: !m.custom; width: parent.width; name: "mirrorPlace"; items: ["Centre", "RPM dial"]; current: m.place; onPicked: m.choosePlace(index) }
        Seg { visible: !m.custom || m.on; width: parent.width; name: "mirrorMode"; items: ["Eco", "Comfort", "Sport"]; current: m.mode; onPicked: cluster.setGlobal("driverMode", [6, 5, 3][index]) }
        Seg { visible: !m.custom || m.on; width: parent.width; name: "mirrorShape"; items: ["Rectangle", "Oval"]; current: m.now.shape; onPicked: m.set("shape", index) }
        Repeater {
            model: [["x", "Left and right", 200, 1720, "px"], ["y", "Up and down", 0, 720, "px"], ["w", "Width", 100, 1600, "px"], ["h", "Height", 100, 720, "px"],
                    ["round", "Corner rounding", 0, 100, "%"], ["fade", "Edge fade", 0, 120, "px"], ["opacity", "Opacity", 10, 100, "%"]]
            Sld {
                width: parent.width; name: "mirror_" + modelData[0]; label: modelData[1]; unit: modelData[4]; from: modelData[2]; to: modelData[3]
                visible: (!m.custom || m.on) && (modelData[0] !== "round" || m.now.shape === 0)
                readonly property real saved: m.now[modelData[0]]
                onSavedChanged: value = saved
                Component.onCompleted: value = saved
                // follows the slider as it moves; written to the theme once it rests
                onMoved: { m.show(modelData[0], Math.round(value)); rest.restart() }
                Timer { id: rest; interval: 500; onTriggered: m.store("Mirroring window") }
            }
        }
        Row {
            spacing: 6; visible: !m.custom || m.on
            Btn { objectName: "mirrorAll"; text: "Copy to all modes"; onClicked: { var e = JSON.parse(JSON.stringify(m.now)); m.save(function(a) { m.modes.forEach(function(k) { a[k] = e }) }, "Window in all modes") } }
            Btn { objectName: "mirrorReset"; text: "Reset"; onClicked: { var md = m.modes[m.mode]; m.save(function(a, p) { a[md] = m.defaults(p) }, "Reset window") } }
        }
        Btn { objectName: "mirrorClose"; text: "Close"; flat_: true; onClicked: m.closed() }
    }
}
