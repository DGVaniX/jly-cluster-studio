import QtQuick 2.12
// Imports an encrypted firmware through the app: no/wrong password is refused, the right one works and becomes selectable.
// Self-driven (not the Steps harness), because the import runs asynchronously.
Item {
    id: t
    property url zip: Qt.resolvedUrl("../pwzip/custom.zip")
    property string state: ""
    property string newId: ""
    function ok(n, v) { emu.check(n, !!v) }
    Connections { target: importer2
        onFinished: t.state = ok ? "ok:" + folderOrError.split(/[\\/]/).pop() : "err:" + folderOrError
        onNeedPassword: t.state = "needpw" }
    // run f once the current import has reported (or after ~30 s)
    Timer { id: w; property var f; property int n: 0; interval: 400; repeat: true; onTriggered: { if ((!importer2.busy && t.state !== "") || ++n > 80) { stop(); var g = f; n = 0; g() } } }
    function go(pw, then) { t.state = ""; importer2.start(t.zip, pw, "Imported BMW"); w.f = then; w.restart() }
    Timer { id: guard; interval: 90000; running: true; onTriggered: { emu.check("import did not hang", false); emu.quit() } }

    Component.onCompleted: start.restart()
    Timer { id: start; interval: 3000; onTriggered: { ok("import tool available", importer2.available); go("", step2) } }
    function step2() { ok("locked firmware asks for a password", state === "needpw"); go("nope", step3) }
    function step3() { ok("wrong password refused", state === "needpw"); go("letmein", step4) }
    function step4() {
        ok("import finished " + state, state.indexOf("ok:") === 0)
        newId = state.slice(3); cluster.refreshFirmwares()
        ok("new firmware appears in the list", cluster.firmwares.map(function(f) { return f.id }).indexOf(newId) >= 0)
        cluster.setFirmware(newId); done.restart()
    }
    Timer { id: done; interval: 2200; onTriggered: {
        ok("cluster runs the imported firmware", cluster.ready && JSON.parse(cluster.carList()).length > 40)
        emu.grab("tests/out/i1.png"); emu.quit() } }
}
