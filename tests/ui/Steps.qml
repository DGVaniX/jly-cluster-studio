import QtQuick 2.12
import QtQuick.Window 2.12
// Runs a list of steps, one every "pace" milliseconds, then quits.
Item { id: r; property var steps: []; property int n: 0; property int pace: 450; property bool steal: false
    property var other: Window { width: 160; height: 60; x: 0; y: 0; visible: r.steal; title: "another window" }
    function ok(name,v){ emu.check(name,!!v) } function shot(n){ emu.grab("tests/out/"+n+".png") }
    Timer { interval: 3500; running: true; onTriggered: { if(r.steal){ r.other.raise(); r.other.requestActivate() } go.start() } }
    Timer { id: go; interval: r.pace; repeat: true; onTriggered: { if(r.n<r.steps.length) r.steps[r.n++](); else { stop(); emu.quit() } } } }
