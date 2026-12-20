import QtQuick 2.12
// Move things > Anything: pick any element or menu page, move it, remove it and bring it back.
Steps {
    id: t; pace: 900
    property var first: null
    property string page: ""
    property var at: null
    function list() { return JSON.parse(cluster.elements()) }
    function find(id) { return list().filter(function(e) { return e.id === id })[0] || null }
    function arr() { return emu.item("arrange") }
    steps: [
        function() {}, function() {}, function() {},
        function() { emu.click("arrangeBtn") }, function() { emu.click("what4") }, function() {},
        function() { var l = list(); ok("elements offered: " + l.length, l.length > 30); l.forEach(function(e) { if (!first && e.label.indexOf("Text 123456") === 0) first = e }); ok("odometer text can be picked", !!first); arr().sel = first.id; shot("i1") },
        function() { emu.drag("thing_" + first.id, -90, -50) }, function() {}, function() {},
        function() { ok("list shows elements " + emu.item("layerList").count, emu.item("layerList").count > 30); shot("i2b") },
        function() { var n = find(first.id); ok("text moved " + Math.round(n.x - first.x) + "," + Math.round(n.y - first.y), n.x < first.x - 80 && n.y < first.y - 40); shot("i2"); arr().sel = first.id; emu.click("hideItem") }, function() {}, function() {},
        function() { ok("text removed", find(first.id).hidden); shot("i3"); emu.click("showHidden") }, function() {}, function() {},
        function() { ok("text back where it was", !!find(first.id) && !find(first.id).hidden && find(first.id).x < first.x - 80); var p = list().filter(function(e) { return /^Part Since/.test(e.label) })[0]; ok("a menu page can be picked " + (p ? p.label : list().filter(function(e) { return /^Part/.test(e.label) }).map(function(e) { return e.label }).join()), !!p); if (p) { page = p.id; arr().sel = page } },
        function() { emu.click("hideItem") }, function() {}, function() {},
        function() { ok("removed page is passed over", !find(page) || find(page).hidden); shot("i4"); emu.click("nextPage") }, function() {}, function() { emu.click("nextPage") }, function() {}, function() { emu.click("nextPage") }, function() {}, function() { emu.click("nextPage") }, function() {},
        function() { ok("and stays out of the rotation", !find(page) || find(page).hidden); shot("i5"); } ,
        function() { emu.item("layerSearch").text = "455" }, function() {},
        function() { ok("search narrows the list " + emu.item("layerList").count, emu.item("layerList").count > 0 && emu.item("layerList").count < 10); emu.click("layer0") }, function() {},
        function() { ok("picked from the list " + arr().sel, arr().sel.indexOf("item:") === 0 && !!arr().current); shot("i6"); page = arr().sel; emu.click("eye0") }, function() {}, function() {},
        function() { ok("removed from the list", find(page) && find(page).hidden); shot("i7"); emu.click("eye0") }, function() {}, function() {},
        function() { ok("brought back", find(page) && !find(page).hidden); emu.item("layerSearch").text = "" },
        function() { emu.click("arrangeDone") }
    ]
}
