import QtQuick 2.12
// The preview sheet of every style and drive mode.
Steps {
    id: t; pace: 900
    function url(p) { return Qt.resolvedUrl("../out/" + p) }
    function text(n) { var i = emu.item(n); return i && i.visible ? i.text : "" }
    property string font: ""
    property string shared: "shared-" + Date.now() + ".cstheme"
    property int before: 0
    steps: [
        function() {},
        function() { emu.item("tools").preview(url("sheet.png")) },
        function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {},
        function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, 
        function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, function() {}, 
        function() { var i = emu.item("tools"); console.log("MARK", i, i ? i.remaining : -1, i ? i.total : -1); ok("preview sheet finished", !!i && i.remaining === 0 && i.total > 0) }
    ]
}
