import QtQuick 2.12
// Factory codes, redo, original look, colour sliders, check, share a theme, fonts and the preview sheet.
Steps {
    id: t; pace: 900
    function url(p) { return Qt.resolvedUrl("../out/" + p) }
    function text(n) { var i = emu.item(n); return i && i.visible ? i.text : "" }
    property string font: ""
    property string shared: "shared-" + Date.now() + ".cstheme"
    property int before: 0
    steps: [
        function() { emu.click("codes") },
        function() { ok("all codes listed: " + emu.item("codeList").count, emu.item("codeList").count === 17); shot("t1"); emu.item("codeSearch").text = "5001" },
        function() { ok("search finds 5001", emu.item("codeList").count === 1); shot("t2"); emu.click("codesClose") },
        function() { before = theme.changedCount; var n = theme.adjust(["T507/images/bmw/ui1"], 90, 1, 1); ok("colour sliders change pictures: " + n, n > 0) }, function() {},
        function() { ok("undo offered", theme.undoLabel === "Adjust colours"); emu.click("undo") }, function() {},
        function() { ok("undone", theme.changedCount === before && theme.redoLabel === "Adjust colours"); emu.click("redo") }, function() {},
        function() { ok("redone", theme.changedCount > before); emu.click("originalBtn") }, function() {}, function() {},
        function() { ok("original look shown, theme name kept: " + theme.name, theme.showingOriginal && theme.changedCount === 0 && theme.name === "My theme"); shot("t3"); emu.click("originalBtn") }, function() {}, function() {},
        function() { ok("theme is back", !theme.showingOriginal && theme.changedCount > before); emu.click("themeTools") },
        function() { shot("t4"); emu.click("toolCheck") },
        function() { ok("check runs: " + text("checkResult"), text("checkResult") !== ""); shot("t5"); emu.click("checkClose") },
        function() { var e = theme.exportTheme(url(t.shared)); ok("exported " + e, e === ""); before = theme.changedCount; e = theme.importTheme(url(t.shared)); ok("imported as a new theme " + theme.name + " " + e, e === "" && theme.name !== "My theme" && theme.changedCount === before) }, function() {}, function() {},
        function() { var f = theme.fonts(); ok("fonts listed " + f.length, f.length > 3); font = f[f.length - 1].name; var e = theme.replaceFont(font, Qt.resolvedUrl("../../emulator/data-cn/fonts/impact.ttf")); ok("font replaced " + font + " " + e, e === "" && theme.fonts()[f.length - 1].changed) }, function() {}, function() {},
        function() { ok("cluster still runs with it", cluster.ready); theme.resetFont(font) }, function() {}, function() {}
    ]
}
