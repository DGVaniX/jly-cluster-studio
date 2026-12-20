import QtQuick 2.12
Steps { id: t; pace: 900; property int i: -1
 function d(tag,re){ var l=emu.dump(re); for(var k=0;k<l.length;k++) console.log("DUMP",tag,l[k]) }
 Component.onCompleted: { var s=[function(){ d("root","Debug|common/") }]; for(var k=0;k<9;k++) (function(k){ s.push(function(){ cluster.setGlobal("dashboard",k) }); s.push(function(){ d("car"+k,"vehicles/|[Vv]ehicle"); d("al"+k,"ALARM"); sim.set("getDoor:0",1); sim.fire("doorInfoNotify") }); s.push(function(){ d("door"+k,"[Dd]oor"); shot("d"+k); sim.set("getDoor:0",0); sim.fire("doorInfoNotify") }) })(k); steps=s } }
