import QtQuick 2.12
import "."
// The Linux connection settings of one loaded firmware, with copy buttons.
Column {
    id: p; spacing: 10
    property string firmware: ""
    readonly property var info: firmware ? library.connection(firmware) : ({})
    readonly property var rows: [["Username", "username"], ["Hostname", "hostname"], ["Address", "address"], ["Port", "port"], ["Type", "type"]]
    readonly property string details: rows.filter(function(r) { return p.info[r[1]] }).map(function(r) { return r[0] + ": " + p.info[r[1]] }).join("\n")
    property string copied: ""
    onFirmwareChanged: copied = ""
    function copy(text, what) { clip.text = text; clip.selectAll(); clip.copy(); clip.text = ""; copied = what }
    TextEdit { id: clip; visible: false }
    Repeater {
        model: p.rows
        Row { width: p.width; spacing: 12
            T { width: 84; text: modelData[0]; color: Ui.muted }
            T { objectName: "conn_" + modelData[1]; width: parent.width - 96; text: p.info[modelData[1]] || "Not available"; color: p.info[modelData[1]] ? Ui.text : Ui.muted } }
    }
    T { objectName: "connNotes"; visible: text !== ""; width: parent.width; wrapMode: Text.Wrap; color: Ui.muted; font.pixelSize: 12
        text: [p.info.notes, p.info.sources ? "Read from " + p.info.sources : "No connection settings were found in this firmware."].filter(function(x) { return x }).join("\n") }
    Row { spacing: 8
        Btn { objectName: "copyDetails"; icon_: "\uE8C8"; text: p.copied === "details" ? "Copied" : "Copy details"; enabled: p.details !== ""; onClicked: p.copy(p.details, "details") }
        Btn { objectName: "copyCommand"; icon_: "\uE756"; text: p.copied === "command" ? "Copied" : "Copy command"; enabled: !!p.info.command; onClicked: p.copy(p.info.command, "command") } }
    T { objectName: "connCommand"; width: parent.width; wrapMode: Text.Wrap; color: Ui.muted; font.pixelSize: 12
        text: p.info.command || "Connection command: Not available" }
}
