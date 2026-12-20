import QtQuick 2.12
import "."
// The cluster's factory codes, as written up in docs/factory-codes.md.
Sheet {
    id: c; boxWidth: 640; title: "Factory codes"
    readonly property var codes: [
        {"code": "5001", "group": "Do not use", "what": "Starts flashing the cluster's MCU with an experimental file (/etc/mcu/Experiment/...bin) after half a second, without asking. The file is not in any of our firmware packages", "basis": "Emulator (r38174, r39901)"},
        {"code": "0168", "group": "Open a page", "what": "Odometer, fuel tank and vehicle model", "basis": "Emulator"},
        {"code": "0169", "group": "Open a page", "what": "General factory settings (door swap, gauges, fuel type, units and more)", "basis": "Emulator"},
        {"code": "0856", "group": "Open a page", "what": "Fuel tank setup. The cluster's log calls it \"camera setup\"", "basis": "Emulator"},
        {"code": "0862", "group": "Open a page", "what": "Phone mirroring resolution", "basis": "Emulator"},
        {"code": "4321", "group": "Open a page", "what": "Shell commands: runs command files found on storage", "basis": "Emulator"},
        {"code": "9001 / 9000", "group": "Switches", "what": "ADB on / off", "basis": "Emulator"},
        {"code": "0337", "group": "Switches", "what": "Wi-Fi Direct on, and apparently SSH", "basis": "Code"},
        {"code": "3902", "group": "Switches", "what": "Adds or removes one extra dashboard style. Enter again to undo", "basis": "Emulator"},
        {"code": "0181", "group": "Switches", "what": "Ignores the gear signal and shows P. Saved; enter again to undo", "basis": "Emulator"},
        {"code": "0186", "group": "Switches", "what": "Demo: gauges and warnings run by themselves. Off after a restart", "basis": "Emulator, code"},
        {"code": "8001", "group": "Switches", "what": "Media pictures on. No code turns it off", "basis": "Emulator"},
        {"code": "0241", "group": "Debugging", "what": "Program warnings", "basis": "Emulator"},
        {"code": "0242", "group": "Debugging", "what": "Serial data received", "basis": "Emulator"},
        {"code": "0244", "group": "Debugging", "what": "Serial data sent", "basis": "Emulator"},
        {"code": "0248", "group": "Debugging", "what": "MCU data", "basis": "Emulator"},
        {"code": "5110", "group": "Debugging", "what": "Runs the built-in command file \"ShowCmsg SetID 0 21A\", which appears to show CAN messages", "basis": "Emulator (r38174, r39901), purpose from code"}]
    readonly property var shown: codes.filter(function(x) { return (x.code + " " + x.what + " " + x.group).toLowerCase().indexOf(find.text.toLowerCase()) >= 0 })
    T { width: parent.width; wrapMode: Text.Wrap; color: Ui.muted; text: "System Settings > Factory Settings: set four digits, then hold OK. Nothing on screen confirms a code. None has been tried on a real cluster." }
    Rectangle { width: parent.width; height: 36; radius: 8; color: Ui.raised
        TextInput { id: find; objectName: "codeSearch"; anchors.fill: parent; anchors.margins: 10; color: Ui.text; font.family: Ui.font; font.pixelSize: 13; selectByMouse: true; clip: true
            T { visible: !parent.text; color: Ui.muted; text: "Search" } } }
    ListView {
        objectName: "codeList"; width: parent.width; height: 360; clip: true; spacing: 4; model: c.shown; boundsBehavior: Flickable.StopAtBounds
        delegate: Rectangle {
            readonly property bool danger: modelData.group === "Do not use"
            width: parent ? parent.width : 0; height: body.height + 16; radius: 8; color: danger ? "#3a1f23" : Ui.raised
            T { x: 12; y: 8; width: 92; text: modelData.code; font.weight: Font.DemiBold; font.pixelSize: 14; color: parent.danger ? Ui.bad : Ui.text }
            Column { id: body; x: 112; y: 8; width: parent.width - 124; spacing: 2
                T { width: parent.width; wrapMode: Text.Wrap; text: (modelData.group === "Do not use" ? "Do not use. " : "") + modelData.what }
                T { width: parent.width; wrapMode: Text.Wrap; font.pixelSize: 11; color: Ui.muted; text: modelData.group + "  ·  checked by: " + modelData.basis } }
        }
    }
    Btn { objectName: "codesClose"; text: "Close"; flat_: true; onClicked: c.close() }
}
