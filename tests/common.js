.pragma library
function drive(sim){ var v={getAcc:1,getVehicleSpeed:128,getTachoSpeed:3400,getFuelPercentage:65,getDte:455,getOilTemp:95,getOilTempPercentage:45,getOutSideTemp:21,getWaterTemp:90,getWaterTempPercentage:50,getOdo:123456,"getTrip:0":321.5,getGear:"D",getGearIndex:3,getRtc:"2026-12-19 14:35:00 6",getTime24h:1,getTempUnit:1,getLpk:7.8}
 for(var k in v) sim.set(k,v[k]); ["accInfoNotify","unitInfoNotify","speedInfoNotify","fuelInfoNotify","vehicleInfoNotify","waterInfoNotify","tripInfoNotify","gearInfoNotify","rtcInfoNotify"].forEach(function(s){sim.fire(s)}) }
