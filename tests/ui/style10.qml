import QtQuick 2.12
// Adds a style, then selects it in the cluster's own menu with the steering-wheel buttons.
Steps {
    id: t; pace: 700
    property string sid: ""
    property var o: null
    function key() { return cluster.styleKey }
    function cur() { return emu.menuIndex() }
    function entries() { return emu.dump("^MenuItemSelectStyleButton").length }
    function th(i) { var l = JSON.parse(cluster.things()); for (var k = 0; k < l.length; k++) if (l[k].id === i) return l[k]; return null }
    function hop(k) { return function() { emu.click("wheel_" + k) } }
    Component.onCompleted: {
        var nop = function() {}, i, s = [
            function() { emu.click("addStyle") },
            function() { shot("v1"); emu.item("nameField").text = "Track day"; emu.click("nameOk") }, nop, nop, nop, nop, nop,
            function() { sid = key(); ok("new style opens " + sid, sid.indexOf("style") === 0); ok("cluster keeps a known number", emu.global("dashboard") === 0); sim.set("getVehicleSpeed", 120); sim.set("getTachoSpeed", 4200); sim.fire("speedInfoNotify") }, nop, nop,
            function() { shot("v2"); emu.click("style1") }, nop,
            function() { ok("left to style 2", key() === "1"); emu.click("wheel_menu") }, hop("right"),
            function() { shot("v3"); emu.click("wheel_ok") }, hop("ok"), nop, nop,
            function() { shot("v4"); ok("menu has " + entries() + " style entries", entries() >= 7) }]
        for (i = 0; i < 9; i++) s.push(function() { if (cur() !== 10) emu.click("wheel_down") })
        s = s.concat([function() { shot("v5"); ok("Style 10 entry reached by scrolling " + cur(), cur() === 10) }, hop("ok"), nop, nop,
            function() { shot("v6"); ok("selected from the cluster's menu", key() === sid) }, nop])
        for (i = 0; i < 9; i++) s.push(function() { if (cur() !== 1) emu.click("wheel_down") })
        s = s.concat([hop("ok"), nop, nop,
            function() { ok("back to style 2 from the menu", key() === "1"); cluster.chooseStyle(0, sid) }, nop,
            function() { cluster.reloadSoon() }, nop, nop, nop, nop,
            function() { ok("kept after restart", key() === sid); emu.click("el_rpmdial") }, nop,
            function() { shot("v7"); emu.click("styleArrange") }, nop,
            function() { emu.click("lock1") },
            function() { o = th("text:speeddial"); emu.drag("thing_text:speeddial", 60, 50) }, nop,
            function() { var n = th("text:speeddial"); ok("straight line: moved " + Math.round(n.x - o.x) + "," + Math.round(n.y - o.y), n.x - o.x > 90 && Math.abs(n.y - o.y) < 1.5); shot("v8"); emu.click("arrangeDone") },
            function() { emu.click("styleDelete") }, nop, nop, nop,
            function() { ok("deleted, normal style shown " + key(), key() === "0" && cluster.ready); shot("v9") }])
        steps = s
    }
}
