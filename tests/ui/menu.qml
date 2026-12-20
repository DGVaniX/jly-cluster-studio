import QtQuick 2.12
Steps { id: t; steal: true; property int a: 0; property int s: 0
 function g(n){ return emu.global(n) }
 steps: [ function(){ emu.click("wheel_menu") }, function(){ ok("menu opens",cluster.menuOpen); a=g("menuPageItemIndex"); emu.click("wheel_right") },
 function(){ ok("right moves to the next tab",g("menuPageItemIndex")!==a||g("menuBarItemIndexSelected")!==2); shot("m1"); emu.click("wheel_ok") }, function(){ shot("m2"); emu.click("wheel_down") }, function(){ shot("m3"); emu.click("wheel_up") }, function(){ shot("m4"); emu.click("wheel_back") }, function(){ emu.click("wheel_left") }, function(){ shot("m5") },
 function(){ emu.key(Qt.Key_Right) }, function(){ shot("m6"); console.log("idx",g("menuBarItemIndex"),g("menuPageIndex"),g("menuPageItemIndex"),g("menuBarItemIndexSelected")); emu.click("wheel_menu") }, function(){ ok("menu closes",!cluster.menuOpen); emu.key(Qt.Key_M) }, function(){ ok("M key opens the menu",cluster.menuOpen) } ] }
