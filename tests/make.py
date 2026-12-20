def mk(n,steps):
    open(f'tests/{n}.qml','w').write('''import QtQuick 2.12
import "common.js" as C
Item { property int n: 0; property var steps: [ %s ]
 Timer { interval: 2500; running: true; repeat: true; onTriggered: { if(n===0) C.drive(sim); else if(n-1<steps.length) steps[n-1](); else emu.quit(); n++ } } }
'''%',\n '.join('function(){ %s }'%s for s in steps))
G=lambda n:f"emu.grab('tests/out/{n}.png')"
mk('drive',[G('drive')])
mk('styles',[s for i in range(9) for s in (f"emu.setGlobal('dashboard',{i})",G(f'style{i}'))])
K=lambda k:f'emu.key(Qt.Key_{k})'
mk('menu',[K('Return'),G('menu1'),K('Right'),G('menu2'),K('Return'),G('menu3')])
mk('alarms',["[1,7,9,15,20].forEach(function(i){ sim.set('getAlarm:'+i,1) }); sim.fire('alarmInfoNotify'); sim.set('getDoor:0',1); sim.fire('doorInfoNotify'); sim.set('getTurnLeftLight',1); sim.set('getTurnLeftLightEnabled',1); sim.fire('turnLightInfoNotify')",G('alarms')])
mk('gw',[G('gw0'),"emu.setGlobal('dashboard',7)",G('gw7'),"emu.setGlobal('dashboard',8)",G('gw8')])
mk('theme',[G('theme')])
mk('menubar',["emu.setGlobal('menuBarIndex',1)",G('menubar'),K('Right'),K('Return'),G('menubar2'),K('Return'),G('menubar3')])
mk('theme2',["sim.set('getAlarm:9',1); sim.fire('alarmInfoNotify')",G('theme2'),"emu.setGlobal('menuBarIndex',1)",G('theme2b')])

