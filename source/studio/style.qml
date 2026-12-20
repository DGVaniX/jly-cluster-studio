import QtQuick 2.12

// Screen of a style made in Cluster Studio. The helper sets "conf"; every element can be moved like the cluster's own blocks.
Item {
    id: s
    property bool studioStyle: true
    property var conf: ({})
    readonly property var g: mGlobalId.item
    readonly property var on: conf.on || ({})
    readonly property color accent: (conf.colors || {})[g.driverMode === 3 || g.driverMode === 9 ? "sport" : g.driverMode === 6 || g.driverMode === 11 ? "eco" : "comfort"] || "#ff7a00"
    readonly property color ink: conf.ink || "white"
    readonly property int speed: g.vehicleSpeed
    readonly property int rpm: g.tachoSpeed
    width: 1920; height: 720

    Rectangle { anchors.fill: parent; color: "black" }
    Image { anchors.fill: parent; source: s.conf.bg ? "qrc:/" + s.conf.bg : ""; visible: !!s.conf.bg }

    Component {
        id: dialC
        Item {
            id: d
            property real value: 0
            property real max: 260
            property real step: 20
            property real show: 1
            property string unit: ""
            property real warn: 2
            property real f: Math.max(0, Math.min(1, value / max))
            readonly property int marks: Math.round(max / step) * 2
            Behavior on f { SmoothedAnimation { velocity: 1.6 } }
            width: 520; height: 520
            Rectangle { anchors.fill: parent; radius: width / 2; color: "#14000000"; border.width: 4; border.color: s.ink; opacity: 0.85 }
            Rectangle { anchors.centerIn: parent; width: 322; height: 322; radius: 161; color: "transparent"; border.width: 3; border.color: s.accent; opacity: 0.8 }
            Repeater {
                model: d.marks + 1
                Item {
                    readonly property real part: index / d.marks
                    readonly property color tint: part >= d.warn ? "#ff3030" : s.ink
                    anchors.fill: parent; rotation: -135 + 270 * part
                    Rectangle { anchors.horizontalCenter: parent.horizontalCenter; y: 8; width: index % 2 ? 2 : 5; height: index % 2 ? 14 : 26; antialiasing: true; color: parent.tint }
                    Text { visible: index % 2 === 0; anchors.horizontalCenter: parent.horizontalCenter; y: 40; rotation: -parent.rotation; text: Math.round(index / 2 * d.step / d.show); color: parent.tint; font.pixelSize: 30; font.bold: true }
                }
            }
            Text { anchors.horizontalCenter: parent.horizontalCenter; y: 374; text: d.unit; color: s.ink; opacity: 0.7; font.pixelSize: 22 }
            Item { anchors.fill: parent; rotation: -135 + 270 * d.f; Rectangle { anchors.horizontalCenter: parent.horizontalCenter; y: 26; width: 7; height: 250; radius: 3; antialiasing: true; color: s.accent } }
            Rectangle { anchors.centerIn: parent; width: 54; height: 54; radius: 27; color: "#202020"; border.width: 3; border.color: s.accent }
        }
    }
    Component {
        id: barC
        Item {
            id: b
            property real value: 0
            property string from: ""
            property string to: ""
            property string label: ""
            width: 260; height: 58
            Text { text: b.label; color: s.ink; font.pixelSize: 20 }
            Rectangle { y: 28; width: 260; height: 12; radius: 6; color: "#40ffffff"; Rectangle { width: Math.max(12, 260 * Math.max(0, Math.min(100, b.value)) / 100); height: 12; radius: 6; color: s.accent } }
            Text { y: 41; text: b.from; color: s.ink; opacity: 0.7; font.pixelSize: 15 }
            Text { y: 41; anchors.right: parent.right; text: b.to; color: s.ink; opacity: 0.7; font.pixelSize: 15 }
        }
    }
    Component {
        id: numberC
        Item {
            id: n
            property string value: ""
            property string unit: ""
            property int size: 110
            width: 360; height: size * 1.3
            Text { id: t; anchors.centerIn: parent; text: n.value; color: s.ink; font.pixelSize: n.size; font.bold: true }
            Text { anchors.left: t.right; anchors.leftMargin: 10; anchors.baseline: t.baseline; text: n.unit; color: s.ink; opacity: 0.7; font.pixelSize: 24 }
        }
    }

    // studioName is what "Move things" and the checklist use
    Loader { property string studioName: "speeddial"; x: 120; y: 80; active: !!s.on.speeddial; sourceComponent: dialC; onLoaded: { item.unit = "km/h"; item.value = Qt.binding(function() { return s.speed }) } }
    Loader { property string studioName: "rpmdial"; x: 1280; y: 80; active: !!s.on.rpmdial; sourceComponent: dialC; onLoaded: { item.max = 8000; item.step = 1000; item.show = 1000; item.unit = "1/min x1000"; item.warn = 0.81; item.value = Qt.binding(function() { return s.rpm }) } }
    Loader { property string studioName: "speednum"; x: 780; y: 170; active: !!s.on.speednum; sourceComponent: numberC; onLoaded: { item.unit = "km/h"; item.value = Qt.binding(function() { return String(s.speed) }) } }
    Loader { property string studioName: "rpmnum"; x: 780; y: 330; active: !!s.on.rpmnum; sourceComponent: numberC; onLoaded: { item.size = 70; item.unit = "x1000"; item.value = Qt.binding(function() { return (s.rpm / 1000).toFixed(1) }) } }
    Loader { property string studioName: "fuelbar"; x: 250; y: 600; active: !!s.on.fuelbar; sourceComponent: barC; onLoaded: { item.label = "Fuel"; item.from = "0"; item.to = "1"; item.value = Qt.binding(function() { return s.g.fuelPercentage }) } }
    Loader { property string studioName: "waterbar"; x: 1410; y: 600; active: !!s.on.waterbar; sourceComponent: barC; onLoaded: { item.label = "Coolant"; item.from = "C"; item.to = "H"; item.value = Qt.binding(function() { return s.g.waterTempPercentage }) } }
    Loader { property string studioName: "oilbar"; x: 830; y: 520; active: !!s.on.oilbar; sourceComponent: barC; onLoaded: { item.label = "Oil"; item.from = "C"; item.to = "H"; item.value = Qt.binding(function() { return s.g.oilTempPercentage > 100 ? 0 : s.g.oilTempPercentage }) } }
}
