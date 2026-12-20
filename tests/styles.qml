import QtQuick 2.12
import "common.js" as C
Item { property int n: 0; property var steps: [ function(){ emu.setGlobal('dashboard',0) },
 function(){ emu.grab('tests/out/style0.png') },
 function(){ emu.setGlobal('dashboard',1) },
 function(){ emu.grab('tests/out/style1.png') },
 function(){ emu.setGlobal('dashboard',2) },
 function(){ emu.grab('tests/out/style2.png') },
 function(){ emu.setGlobal('dashboard',3) },
 function(){ emu.grab('tests/out/style3.png') },
 function(){ emu.setGlobal('dashboard',4) },
 function(){ emu.grab('tests/out/style4.png') },
 function(){ emu.setGlobal('dashboard',5) },
 function(){ emu.grab('tests/out/style5.png') },
 function(){ emu.setGlobal('dashboard',6) },
 function(){ emu.grab('tests/out/style6.png') },
 function(){ emu.setGlobal('dashboard',7) },
 function(){ emu.grab('tests/out/style7.png') },
 function(){ emu.setGlobal('dashboard',8) },
 function(){ emu.grab('tests/out/style8.png') } ]
 Timer { interval: 2500; running: true; repeat: true; onTriggered: { if(n===0) C.drive(sim); else if(n-1<steps.length) steps[n-1](); else emu.quit(); n++ } } }
