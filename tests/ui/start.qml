import QtQuick 2.12
// The start screen: loaded firmware, a bad file, a locked file, importing, opening, and coming back. Started with --start.
Item {
    id: t; property var q: []; property var until: null; property int n: 0
    function ok(name, v) { emu.check(name, !!v) } function shot(f) { emu.grab("tests/out/" + f + ".png") }
    function text(name) { var i = emu.item(name); return i && i.visible ? i.text : "" }
    function url(p) { return Qt.resolvedUrl("../" + p) }
    function checked() { return !inspector.busy }
    // each step waits for its condition (up to 60 s), then runs
    Timer { interval: 250; running: true; repeat: true; onTriggered: { if (!t.q.length) { emu.quit(); return } var s = t.q[0]; if (s[0]() || ++t.n > 240) { if (t.n > 240) t.ok("waited too long", false); t.n = 0; t.q.shift(); s[1]() } } }
   
    property double mark: 0
    function after(ms) { return function() { if (!mark) mark = Date.now(); if (Date.now() - mark < ms) return false; mark = 0; return true } }
    property string newId: ""
    Component.onCompleted: q = [
        [after(1500), function() { ok("starts without the emulator", !launch.running); ok("lists loaded firmware", library.items.length >= 3 && !!emu.item("fw_data-gw")); emu.click("fw_data-gw") }],
        [after(400), function() { ok("details of loaded firmware", text("detailVersion") === "Dec 2025 (r39901)"); ok("can be opened", emu.item("open").enabled); shot("s1"); emu.resize(860, 560) }],
        [after(400), function() { shot("s2"); emu.resize(1040, 680); inspector.clear(); emu.window().look(url("ui/start.qml")) }],
        [after(300), function() {}], [checked, function() { ok("wrong file explained: " + text("problem"), text("problem").indexOf("not a firmware zip") > 0); ok("wrong file can't be opened", !emu.item("open").enabled); shot("s3"); emu.window().look(url("pwzip/custom.zip")) }],
        [after(300), function() {}], [checked, function() { ok("locked file asks for a password", inspector.info.state === "password" && text("locked") !== ""); emu.item("password").text = "nope"; emu.click("unlock") }],
        [after(300), function() {}], [checked, function() { ok("wrong password refused", text("locked").indexOf("did not work") > 0); shot("s4"); emu.item("password").text = "letmein"; emu.click("unlock") }],
        [after(300), function() {}], [checked, function() { ok("file details", text("detailVersion") === "Sep 2025 (r38174)" && text("detailSize") !== "" && text("compatible") !== ""); shot("s5"); emu.click("open") }],
        [after(1500), function() { ok("import shows progress", text("progress") !== ""); shot("s6") }],
        [function() { return launch.running || text("problem") }, function() { ok("imported and opened " + text("problem"), launch.running) }],
        [after(2500), function() { newId = library.last; ok("emulator runs it", cluster.ready && cluster.firmware === newId && newId !== "data-cn"); ok("importer saved the details", library.findFile(inspector.info.sha256) === newId); launch.showStart() }],
        [after(500), function() { ok("start screen comes back with it chosen", text("detailVersion") === "Sep 2025 (r38174)"); shot("s7"); emu.window().look(url("pwzip/custom.zip")) }],
        [after(300), function() {}], [checked, function() { emu.item("password").text = "letmein"; emu.click("unlock") }],
        [after(300), function() {}], [checked, function() { ok("same file isn't imported twice", text("compatible").indexOf("already loaded") > 0 && emu.item("open").text === "Open"); emu.click("fw_data-cn"); emu.click("open") }],
        [after(3000), function() { ok("switched the running emulator", cluster.ready && cluster.firmware === "data-cn" && library.last === "data-cn") }]
    ]
}
