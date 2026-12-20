import QtQuick 2.12
import "common.js" as C
Item { property int n: 0; property var steps: [ function(){ [1,7,9,15,20].forEach(function(i){ sim.set('getAlarm:'+i,1) }); sim.fire('alarmInfoNotify'); sim.set('getDoor:0',1); sim.fire('doorInfoNotify'); sim.set('getTurnLeftLight',1); sim.set('getTurnLeftLightEnabled',1); sim.fire('turnLightInfoNotify') },
 function(){ emu.grab('tests/out/alarms.png') } ]
 Timer { interval: 2500; running: true; repeat: true; onTriggered: { if(n===0) C.drive(sim); else if(n-1<steps.length) steps[n-1](); else emu.quit(); n++ } } }
