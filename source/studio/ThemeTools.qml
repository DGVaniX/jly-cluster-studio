import QtQuick 2.12
import Qt.labs.platform 1.1 as P
import "."
// Sharing, checking, previewing and fonts of the current theme.
Item {
    id: t
    property var screen: null        // the item the cluster is shown in
    property var styles: []
    signal message(string text, bool bad)
    readonly property bool open_: menu_.visible || check_.visible || fonts_.visible || queue.length > 0
    property var found: []
    property var fontList: []
    property string font_: ""
    property var queue: []           // preview sheet: what is still to be photographed
    property var was: null
    property int total: 0
    readonly property int remaining: queue.length
    function menu() { menu_.open() }
    function check() { found = theme.check(); menu_.close(); check_.open() }
    function showFonts() { fontList = theme.fonts(); menu_.close(); fonts_.open() }
    function preview(url) {
        var l = []
        styles.filter(function(s) { return s.n >= 0 }).forEach(function(s) { [[6, "Eco"], [5, "Comfort"], [3, "Sport"]].forEach(function(m) { l.push({ n: s.n, six: s.six, mode: m[0], label: s.label + "  ·  " + m[1], url: url }) }) })
        was = { style: cluster.style, key: cluster.styleKey, mode: cluster.driveMode }
        theme.sheetClear(); total = l.length; queue = l; next()
    }
    function next() { var q = queue[0]; cluster.chooseStyle(q.n, q.six); cluster.setGlobal("driverMode", q.mode); settle.restart() }
    function taken(picture) {
        if (!queue.length) return
        var q = queue[0]; theme.sheetAdd(q.label, picture); var rest = queue.slice(1)
        if (rest.length) { queue = rest; next(); return }
        cluster.chooseStyle(was.style, was.key.length > 1 ? was.key : ""); cluster.setGlobal("driverMode", was.mode)
        var ok = theme.sheetSave(q.url); queue = []; message(ok ? "Preview sheet saved." : "The preview sheet could not be saved.", !ok)
    }
    Timer { id: settle; interval: 1200; onTriggered: { if (!t.screen.grabToImage(function(r) { t.taken(r.image) }, Qt.size(960, 360))) { t.queue = []; t.message("The screen could not be captured.", true) } } }

    P.FileDialog { id: exportFile; title: "Save theme"; fileMode: P.FileDialog.SaveFile; defaultSuffix: "cstheme"; nameFilters: ["Cluster theme (*.cstheme)"]; onAccepted: { var e = theme.exportTheme(file); t.message(e || "Theme saved.", !!e) } }
    P.FileDialog { id: importFile; title: "Import theme"; nameFilters: ["Cluster theme (*.cstheme)"]; onAccepted: { var e = theme.importTheme(file); t.message(e || "Theme imported: " + theme.name, !!e) } }
    P.FileDialog { id: sheetFile; title: "Save preview sheet"; fileMode: P.FileDialog.SaveFile; defaultSuffix: "png"; nameFilters: ["PNG picture (*.png)"]; onAccepted: t.preview(file) }
    P.FileDialog { id: fontFile; title: "Choose a font"; nameFilters: ["Fonts (*.ttf *.otf)"]; onAccepted: { var e = theme.replaceFont(t.font_, file); t.fontList = theme.fonts(); t.message(e || "Font replaced.", !!e) } }

    // while the sheet is being made, clicks are held back
    Rectangle { visible: t.queue.length > 0; anchors.bottom: parent.bottom; anchors.bottomMargin: 30; anchors.horizontalCenter: parent.horizontalCenter; width: pt.width + 40; height: 36; radius: 8; color: Ui.raised; z: 2
        T { id: pt; anchors.centerIn: parent; text: "Making the preview sheet: " + (t.total - t.queue.length + 1) + " of " + t.total } }
    MouseArea { visible: t.queue.length > 0; anchors.fill: parent; hoverEnabled: true; onWheel: wheel.accepted = true }

    Sheet {
        id: menu_; title: "Theme tools"
        Btn { objectName: "toolExport"; width: parent.width; icon_: "\uE74E"; text: "Save theme as a file…"; onClicked: { menu_.close(); exportFile.open() } }
        Btn { objectName: "toolImport"; width: parent.width; icon_: "\uE8B5"; text: "Import a theme file…"; onClicked: { menu_.close(); importFile.open() } }
        T { width: parent.width; wrapMode: Text.Wrap; font.pixelSize: 12; color: Ui.muted; text: "Only import themes from people you trust: a theme can contain screen code." }
        Btn { objectName: "toolCheck"; width: parent.width; icon_: "\uE73E"; text: "Check against this firmware"; onClicked: t.check() }
        Btn { objectName: "toolSheet"; width: parent.width; icon_: "\uE8B9"; text: "Preview sheet of every style and mode…"; onClicked: { menu_.close(); sheetFile.open() } }
        Btn { objectName: "toolFonts"; width: parent.width; icon_: "\uE8D2"; text: "Fonts…"; onClicked: t.showFonts() }
        Btn { text: "Close"; flat_: true; onClicked: menu_.close() }
    }
    Sheet {
        id: check_; boxWidth: 620; title: "Compatibility check"
        T { objectName: "checkResult"; width: parent.width; wrapMode: Text.Wrap; color: t.found.length ? Ui.text : Ui.good; text: t.found.length ? t.found.length + " things to look at:" : "Nothing in this theme looks unsuited to this firmware. Errors can still only show when a screen is used." }
        ListView {
            visible: t.found.length > 0; width: parent.width; height: Math.min(contentHeight, 360); clip: true; spacing: 6; model: t.found; boundsBehavior: Flickable.StopAtBounds
            delegate: Column { width: parent ? parent.width : 0
                T { width: parent.width; text: modelData.file; elide: Text.ElideMiddle; font.weight: Font.DemiBold }
                T { width: parent.width; wrapMode: Text.Wrap; color: Ui.muted; text: modelData.text } }
        }
        Btn { objectName: "checkClose"; text: "Close"; flat_: true; onClicked: check_.close() }
    }
    Sheet {
        id: fonts_; boxWidth: 560; title: "Fonts"
        T { width: parent.width; wrapMode: Text.Wrap; color: Ui.muted; text: "A replacement takes the original's name, so the cluster uses it wherever that font was used. A wider font may not fit." }
        ListView {
            width: parent.width; height: Math.min(contentHeight, 360); clip: true; spacing: 4; model: t.fontList; boundsBehavior: Flickable.StopAtBounds
            delegate: Rectangle { width: parent ? parent.width : 0; height: 40; radius: 8; color: Ui.raised
                T { x: 12; width: parent.width - 200; anchors.verticalCenter: parent.verticalCenter; text: modelData.name; elide: Text.ElideMiddle; color: modelData.changed ? Ui.accent : Ui.text }
                Row { anchors.right: parent.right; anchors.rightMargin: 4; anchors.verticalCenter: parent.verticalCenter; spacing: 4
                    Btn { height: 32; visible: modelData.changed; text: "Reset"; flat_: true; onClicked: { theme.resetFont(modelData.name); t.fontList = theme.fonts() } }
                    Btn { height: 32; text: "Replace…"; onClicked: { t.font_ = modelData.name; fontFile.open() } } } }
        }
        Btn { text: "Close"; flat_: true; onClicked: fonts_.close() }
    }
}
