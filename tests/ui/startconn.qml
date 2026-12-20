import QtQuick 2.12
// Connection information. Started with --start. Needs emulator/data-zzconn (every setting written), made by the caller.
Steps {
    property var paste: TextEdit { visible: false }
    function text(n) { var i = emu.item(n); return i && i.visible ? i.text : "" }
    function clip() { paste.text = ""; paste.paste(); return paste.text }
    function values() { return ["username", "hostname", "address", "port", "type"].map(function(k) { return text("conn_" + k) }).join("|") }
    steps: [
        function() { emu.click("fw_data-cn") },
        function() { emu.click("page1") },
        function() { ok("only the written values: " + values(), values() === "Not available|Not available|192.168.1.1|Not available|Not available"); ok("no command guessed", !emu.item("copyCommand").enabled); shot("c1"); emu.click("copyDetails") },
        function() { ok("details copied", clip() === "Address: 192.168.1.1"); emu.click("fw_data-zzconn") },
        function() { ok("all values: " + values(), values() === "root|cluster-dev|10.0.0.5|2222|SSH"); shot("c2"); emu.click("copyCommand") },
        function() { ok("command copied: " + clip(), clip() === "ssh -p 2222 root@10.0.0.5"); emu.resize(860, 560) },
        function() { shot("c3"); emu.resize(1040, 680); emu.click("fw_data-gw") },
        function() { ok("missing script reported", text("connNotes").indexOf("adb_start.sh, which is not") > 0); shot("c4"); emu.click("open") },
        function() {}, function() {}, function() {}, function() {}, function() {},
        function() { ok("editor open", launch.running); emu.resize(1120, 700) },
        function() { emu.click("connectionInfo") },
        function() { ok("editor panel shows the running firmware", text("conn_address") === "192.168.1.1"); shot("c5") },
        function() { emu.click("connectionClose") }
    ]
}
