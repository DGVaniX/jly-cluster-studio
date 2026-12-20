import QtQuick 2.12
// Glowing text is one element, and Remove really takes it off the screen.
Steps {
    pace: 900
    property var picked: []
    function list() { return JSON.parse(cluster.elements()) }
    function named(re) { return list().filter(function(e) { return re.test(e.label) }) }
    steps: [
        function() {}, function() {}, function() {},
        function() { emu.click("arrangeBtn") }, function() { emu.click("what4") }, function() {}, function() {},
        function() { console.log("MARK", named(/^Text/).map(function(e) { return e.label + "@" + Math.round(e.x) + "," + Math.round(e.y) }).join(" / ")); picked = named(/^Text (455|COMFORT|\+21)/); ok("one entry each: " + picked.length, picked.length === 3); shot("g1")
            picked.forEach(function(e) { emu.item("arrange").setRemoved(e.id, true) }) }, function() {}, function() {}, function() {},
        function() { var left = named(/^Text (455|COMFORT|\+21)/); ok("all marked removed " + left.length, left.length === 3 && left.every(function(e) { return e.hidden })); shot("g2") }
    ]
}
