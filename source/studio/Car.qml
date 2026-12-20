import QtQuick 2.12
// The simulated car. Sets the values the cluster would receive, then tells it they changed.
QtObject { id: c
    property real speed: 0; property real rpm: 800; property real fuel: 65; property real oil: 95; property real water: 90; property real outside: 21; property int gear: 0
    property bool left: false; property bool right: false; property var doors: [false,false,false,false,false,false]; property var lights: ({}); property bool demo: false; property real clockT: 0
    readonly property var gears: ["P","R","N","D"]
    function push(v,signal){ for(var k in v) sim.set(k,v[k]); sim.fire(signal) }
    function pct(x,a,b){ return Math.round(Math.max(0,Math.min(100,(x-a)*100/(b-a)))) }
    onSpeedChanged: move()
    onRpmChanged: move()
    onFuelChanged: tank()
    onOilChanged: temps()
    onWaterChanged: temps()
    onOutsideChanged: temps()
    onGearChanged: shift()
    onLeftChanged: turn()
    onRightChanged: turn()
    function move(){ push({getVehicleSpeed: Math.round(speed), getTachoSpeed: Math.round(rpm)},"speedInfoNotify") }
    function tank(){ push({getFuelPercentage: Math.round(fuel), getDte: Math.round(fuel*7), getFuelState: fuel<12?2:0},"fuelInfoNotify") }
    function temps(){ push({getOilTemp: Math.round(oil), getOilTempPercentage: pct(oil,50,150), getOutSideTemp: Math.round(outside), getBatteryVoltage: 14.1, getOilDepthPercentage: 80},"vehicleInfoNotify"); push({getWaterTemp: Math.round(water), getWaterTempPercentage: pct(water,40,140), getWaterTempState: water>115?2:0},"waterInfoNotify") }
    function shift(){ push({getGear: gears[gear], getGearIndex: gear},"gearInfoNotify") }
    function turn(){ push({getTurnLeftLightEnabled: +left, getTurnRightLightEnabled: +right, getTurnLeftLight: +left, getTurnRightLight: +right},"turnLightInfoNotify") }
    function door(i,on){ var d=doors.slice(); d[i]=on; doors=d; pushDoors() }
    function pushDoors(){ var v={}; for(var i=0;i<6;i++) v["getDoor:"+i]=+doors[i]; push(v,"doorInfoNotify") }
    function light(i,on){ var l={}; for(var k in lights) l[k]=lights[k]; if(on) l[i]=true; else delete l[i]; lights=l; sim.set("getAlarm:"+i,+on); sim.fire("alarmInfoNotify") }
    function lightsOff(){ for(var k in lights) sim.set("getAlarm:"+k,0); lights={}; sim.fire("alarmInfoNotify") }
    function clock(){ var d=new Date(); push({getRtc: Qt.formatDateTime(d,"yyyy-MM-dd hh:mm:ss")+" "+d.getDay()},"rtcInfoNotify") }
    function all(){ push({getAcc: 1},"accInfoNotify"); push({getTime24h: 1, getTempUnit: 1, getFuelUnit: 0, getPressureUnit: 0},"unitInfoNotify"); push({getOdo: 123456, "getTrip:0": 321.5, "getTrip:1": 42.0},"tripInfoNotify"); push({getLpk: 7.8, getLpkUnit: 0},"lpkInfoNotify")
        move(); tank(); temps(); shift(); turn(); pushDoors(); clock(); sim.fire("alarmInfoNotify") }
    property var t1: Timer { id: first; interval: 250; repeat: true; property int n: 0; onTriggered: { c.all(); if(++n>7) stop() } }
    property var t2: Timer { interval: 10000; running: true; repeat: true; onTriggered: c.clock() }
    property var t3: Timer { interval: 40; running: c.demo; repeat: true; onTriggered: { c.clockT+=.04; var v=115-115*Math.cos(c.clockT/7); c.gear=v<1?0:3; c.speed=v; c.rpm=v<2?800:1500+(v*97)%4500 } }
    property var t4: Connections { target: cluster; onLoaded: { first.n=0; first.start() } }
}
