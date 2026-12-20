import QtQuick 2.12
Steps { id: t; pace: 900
 function d(tag){ var re="^(?!QQuick|AlarmInd|GlowI|GlowT|Text|Vehicle|.*Translation|KeyEm|SwcE)"; var l=emu.dump(re).concat(emu.dump("^QQuickLoader qrc:")); for(var k=0;k<l.length;k++) if(l[k].indexOf("V ")===0) console.log("DUMP",tag,l[k]) }
 Component.onCompleted: { var s=[]; [0,2,5,6,7,8].forEach(function(k){ s.push(function(){ cluster.chooseStyle(k,"") }); s.push(function(){}); s.push(function(){ d("w"+k) }) }); steps=s } }
