import QtQuick 2.12
import "common.js" as C
Item { property int n: 0; property var steps: [ function(){ emu.grab('tests/out/theme.png') } ]
 Timer { interval: 2500; running: true; repeat: true; onTriggered: { if(n===0) C.drive(sim); else if(n-1<steps.length) steps[n-1](); else emu.quit(); n++ } } }
