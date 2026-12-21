import QtQuick 2.12
import "."
// Moves the car, the door diagram and the warning lights. Everything stays inside the 1920 x 720 screen.
Item { id: a; property real k: 1; property string style: "0"; property var car; property string kind: "car"; property string sel: "car"; property var things: []; property var cfg: ({}); property bool dragging: false; property bool edge: false; property int lock: 0
    signal message(string text,bool bad)
    readonly property var current: things.filter(function(t){ return t.id===sel })[0]||null
    // edits can apply to every drive mode and both light states, or just one of them; the narrower ones win
    property string scopeMode: "all"       // all, eco, comfort, sport
    property string scopeLights: "both"    // both, off, on
    readonly property var scopeKeys: { var k=[], m=scopeMode!=="all"?scopeMode:"", l=scopeLights!=="both"?scopeLights:""; if(l) k.push(l); if(m) k.push(m); if(m&&l) k.push(m+"+"+l); return k }
    function effective(base){ var p=Object.assign({},base||{}), v=p.variants||{}; delete p.variants; scopeKeys.forEach(function(key){ var o=v[key]; if(!o) return; for(var n in o){ if(n==="items"||n==="texts"||n==="lights") p[n]=Object.assign({},p[n],o[n]); else p[n]=o[n] } }); return p }
    readonly property var want: { var p=effective((cfg.pos||{})[style]); if(sel.indexOf("item:")===0) return (p.items||{})[sel.slice(5)]||null; if(sel.indexOf("text:")===0) return (p.texts||{})[sel.slice(5)]||null; return sel.indexOf("light:")===0?(p.lights||{})[sel.slice(6)]||null:p[sel]||null }
    readonly property bool showCar: effective((cfg.pos||{})[style]).showCar!==undefined ? effective((cfg.pos||{})[style]).showCar : things.some(function(t){ return t.id==="car" })
    function load(){ cfg=JSON.parse(theme.config()); poll() }
    // replacing the list rebuilds everything that shows it (and can swallow a click), so only do it for a real change
    function same(p,q){ function r(k,v){ return typeof v==="number"?Math.round(v):v } return JSON.stringify(p,r)===JSON.stringify(q,r) }
    function poll(){ if(!dragging&&visible){ var n=JSON.parse(kind==="any"?cluster.elements():cluster.things()); if(!same(n,things)) things=n } }
    readonly property int hiddenCount: { var i=((cfg.pos||{})[style]||{}).items||{}; return Object.keys(i).filter(function(k){ return i[k].hide }).length }
    function hideItem(){ if(sel.indexOf("item:")!==0) return; var c=copy(cfg), p=slot(c), n=sel.slice(5); if(!p.items) p.items={}; var v=p.items[n]||{dx:0,dy:0,k:1}; v.hide=1; p.items[n]=v; cfg=c; sel=""; save("Hide element") }
    function showHidden(){ var c=copy(cfg), p=slot(c); for(var n in p.items){ var v=p.items[n]; delete v.hide; if(!v.dx&&!v.dy&&v.k===1) delete p.items[n] } cfg=c; cluster.livePositions(JSON.stringify(c.pos)); save("Show hidden elements") }
    function bigger(){ if(current&&current.up) sel=current.up }
    function setRemoved(id,on){ var c=copy(cfg), p=slot(c), n=id.slice(5); if(!p.items) p.items={}; var v=p.items[n]||{dx:0,dy:0,k:1}; if(on) v.hide=1; else delete v.hide; if(!v.hide&&!v.dx&&!v.dy&&v.k===1) delete p.items[n]; else p.items[n]=v; cfg=c; sel=id; cluster.livePositions(JSON.stringify(c.pos)); save(on?"Remove element":"Bring element back"); wait.restart() }
    function pick(t){ kind=t; sel=t==="lights"||t==="texts"||t==="any"?"":t; cluster.showMessage(1,t==="texts"?3600000:0); if(t==="door") car.door(0,true); else if(car.doors[0]) car.door(0,false); wait.restart() }
    function copy(o){ return JSON.parse(JSON.stringify(o)) }
    function slot(c,make){ if(!c.pos) c.pos={}; if(!c.pos[style]) c.pos[style]={}; var b=c.pos[style]; if(!scopeKeys.length) return b; var key=scopeKeys[scopeKeys.length-1]; if(!b.variants) b.variants={}; if(!b.variants[key]) b.variants[key]={}; return b.variants[key] }
    function set(cx,cy,size){ if(!current) return; var t=current, w0=t.w/(want?want.k||1:1), h0=t.h/(want?want.k||1:1), s=Math.max(.3,Math.min(2.5,size)), w=w0*s, h=h0*s
        if(w>1920||h>720){ s=Math.min(1920/w0,720/h0); w=w0*s; h=h0*s }
        var x=Math.max(w/2,Math.min(1920-w/2,cx)), y=Math.max(h/2,Math.min(720-h/2,cy)); edge=Math.abs(x-cx)>.5||Math.abs(y-cy)>.5; if(edge) edgeOff.restart()
        var c=copy(cfg), p=slot(c), v={x:Math.round(x*2)/2,y:Math.round(y*2)/2,k:Math.round(s*100)/100}
        if(sel.indexOf("item:")===0){ var q=want||{dx:0,dy:0,k:1}; if(!p.items) p.items={}; var u={dx:Math.round((q.dx+x-(t.x+t.w/2))*2)/2,dy:Math.round((q.dy+y-(t.y+t.h/2))*2)/2,k:v.k}; if(q.hide) u.hide=1; p.items[sel.slice(5)]=u; v={x:x,y:y,k:v.k} }
        else if(sel.indexOf("text:")===0){ var o=want||{dx:0,dy:0,k:1}; if(!p.texts) p.texts={}; v={dx:Math.round((o.dx+x-(t.x+t.w/2))*2)/2,dy:Math.round((o.dy+y-(t.y+t.h/2))*2)/2,k:v.k}; if(o.hide) v.hide=1; p.texts[sel.slice(5)]=v; v={x:x,y:y,k:v.k} }
        else if(sel.indexOf("light:")===0){ if(!p.lights) p.lights={}; p.lights[sel.slice(6)]=v } else p[sel]=v
        cfg=c; things=things.map(function(q){ return q.id===sel?{id:sel,x:v.x-w/2,y:v.y-h/2,w:w,h:h,up:q.up,label:q.label,hidden:q.hidden}:q }); cluster.livePositions(JSON.stringify(c.pos)) }
    function save(label){ if(JSON.stringify(cfg)===JSON.stringify(JSON.parse(theme.config()))) return; prune(); theme.saveConfig(JSON.stringify(cfg),label,false); cluster.configure(theme.helperConfig()); wait.restart() }
    function prune(){ var c=copy(cfg); function tidy(p){ if(p.lights&&!Object.keys(p.lights).length) delete p.lights; if(p.texts&&!Object.keys(p.texts).length) delete p.texts; if(p.items&&!Object.keys(p.items).length) delete p.items } for(var s in c.pos){ var p=c.pos[s]; tidy(p); for(var key in (p.variants||{})){ tidy(p.variants[key]); if(!Object.keys(p.variants[key]).length) delete p.variants[key] } if(p.variants&&!Object.keys(p.variants).length) delete p.variants; if(!Object.keys(p).length) delete c.pos[s] } if(c.pos&&!Object.keys(c.pos).length) delete c.pos; cfg=c }
    function nudge(x,y){ if(current){ set(current.x+current.w/2+x,current.y+current.h/2+y,want?want.k:1); late.restart() } }
    function reset(all){ var c=copy(cfg), p=slot(c); if(all) delete c.pos[style]; else if(sel.indexOf("item:")===0){ if(p.items) delete p.items[sel.slice(5)] } else if(sel.indexOf("text:")===0){ if(p.texts) delete p.texts[sel.slice(5)] } else if(sel.indexOf("light:")===0){ if(p.lights) delete p.lights[sel.slice(6)] } else delete p[sel]; cfg=c; cluster.livePositions(JSON.stringify(c.pos)); save(all?"Reset positions":"Reset position") }
    function toAll(){ var v=want; if(!v) return; var c=copy(cfg); for(var i of ["0","1","2","3","4","5","6","7","8"].concat(cfg.sixWB?["7b"]:[],(cfg.styles||[]).map(function(x){ return x.id }))){ if(!c.pos[i]) c.pos[i]={}; if(sel.indexOf("item:")===0){ if(!c.pos[i].items) c.pos[i].items={}; c.pos[i].items[sel.slice(5)]=copy(v) } else if(sel.indexOf("text:")===0){ if(!c.pos[i].texts) c.pos[i].texts={}; c.pos[i].texts[sel.slice(5)]=copy(v) } else if(sel.indexOf("light:")===0){ if(!c.pos[i].lights) c.pos[i].lights={}; c.pos[i].lights[sel.slice(6)]=copy(v) } else c.pos[i][sel]=copy(v) } cfg=c; save("Copy position to all styles"); message("Position copied to all styles.",false) }
    readonly property var names: ({speeddial:"Speed dial",rpmdial:"RPM dial",speednum:"Speed number",rpmnum:"RPM number",fuelbar:"Fuel bar",waterbar:"Coolant bar",oilbar:"Oil bar",message:"Message box",clock:"Clock",mode:"Drive mode",range:"Range",gear:"Gear",temp:"Outside temperature",signalleft:"Left signal",signalright:"Right signal",fuelicon:"Fuel icon",oilicon:"Oil icon",fuel:"Fuel gauge",oil:"Oil gauge",info:"Info panel",dock:"Info strip",compass:"Bottom section",rear:"Car from behind",leftinfo:"Speed digits",speed:"Speed digits"})
    function textVisible(on){ var c=copy(cfg), p=slot(c), n=sel.slice(5); if(!p.texts) p.texts={}; var v=p.texts[n]||{dx:0,dy:0,k:1}; if(on) delete v.hide; else v.hide=1; if(!v.hide&&!v.dx&&!v.dy&&v.k===1) delete p.texts[n]; else p.texts[n]=v; cfg=c; save(on?"Show text":"Hide text") }
    function carVisible(on){ var c=copy(cfg); slot(c).showCar=on?1:0; cfg=c; save(on?"Show car":"Hide car") }
    onVisibleChanged: if(visible){ load(); pick(kind) } else { cluster.showMessage(0,0); if(car.doors[0]) car.door(0,false) }
    onStyleChanged: { if(kind==="lights"||kind==="texts"||kind==="any") sel=""; wait.restart() }
    Connections { target: theme; onChanged: if(a.visible&&!a.dragging) a.load() }
    Connections { target: cluster; onLoaded: wait.restart() }
    Timer { id: wait; interval: 450; onTriggered: a.poll() } Timer { interval: 700; running: a.visible; repeat: true; onTriggered: a.poll() } Timer { id: late; interval: 500; onTriggered: a.save("Move") } Timer { id: edgeOff; interval: 500; onTriggered: a.edge=false }
    // the edge of the cluster's screen
    Rectangle { x: -2; y: -2; width: 1920*a.k+4; height: 720*a.k+4; color: "transparent"; border.width: 2; border.color: a.edge?Ui.bad:Ui.accent; Behavior on border.color { ColorAnimation { duration: 120 } } }
    Rectangle { visible: !!a.current&&a.dragging; x: 960*a.k; width: 1; height: 720*a.k; color: "#60ffffff" } Rectangle { visible: !!a.current&&a.dragging; y: 360*a.k; height: 1; width: 1920*a.k; color: "#60ffffff" }
    MouseArea { anchors.fill: parent; onClicked: a.sel=a.kind==="lights"||a.kind==="texts"||a.kind==="any"?"":a.sel }
    Repeater { model: a.things.filter(function(t){ return a.kind==="any"?!t.hidden:a.kind==="lights"?t.id.indexOf("light:")===0:a.kind==="texts"?t.id.indexOf("text:")===0:t.id===a.kind }).slice().sort(function(p,q){ return q.w*q.h-p.w*p.h }).map(function(t){ return t.id })
        Rectangle { id: box; objectName: "thing_"+modelData; readonly property var t: a.things.filter(function(q){ return q.id===modelData })[0]||{x:0,y:0,w:0,h:0}; readonly property bool on: a.sel===modelData; readonly property string n: modelData.slice(6)
            x: t.x*a.k; y: t.y*a.k; width: t.w*a.k; height: t.h*a.k; z: a.kind==="any"?1:on?2:1; color: on?"#304f8cff":ma.containsMouse?"#20ffffff":"transparent"; border.width: on?2:1; border.color: on?Ui.accent:a.kind==="any"?(ma.containsMouse?"white":"transparent"):"#90ffffff"; radius: 3
            Image { visible: a.kind==="lights"; anchors.fill: parent; anchors.margins: 2; fillMode: Image.PreserveAspectFit; source: visible?"image://img/etc/images/alarm/"+box.n+".png?"+theme.revision:""; sourceSize: Qt.size(96,96) }
            Rectangle { visible: (a.kind==="texts"||a.kind==="any")&&(box.on||ma.containsMouse); y: -20; width: tn.width+12; height: 18; radius: 4; color: Ui.accent; T { id: tn; anchors.centerIn: parent; font.pixelSize: 11; color: "white"; text: a.kind==="any"?box.t.label||"":a.names[modelData.slice(5)]||"" } }
            MouseArea { id: ma; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.SizeAllCursor; preventStealing: true; property point from; property point start; property bool moved: false
                onPressed: { var p=mapToItem(a,mouse.x,mouse.y), s=a.current; if(!box.on&&!(a.kind==="any"&&s&&p.x>=s.x*a.k&&p.x<=(s.x+s.w)*a.k&&p.y>=s.y*a.k&&p.y<=(s.y+s.h)*a.k)) a.sel=modelData; var t=a.current||box.t; from=p; start=Qt.point(t.x+t.w/2,t.y+t.h/2); moved=false; a.dragging=true }
                onPositionChanged: if(pressed){ var p=mapToItem(a,mouse.x,mouse.y); if(!moved&&Math.abs(p.x-from.x)+Math.abs(p.y-from.y)<3) return; moved=true; var dx=(p.x-from.x)/a.k, dy=(p.y-from.y)/a.k, sh=mouse.modifiers&Qt.ShiftModifier; if(a.lock===1||a.lock===0&&sh&&Math.abs(dx)>=Math.abs(dy)) dy=0; else if(a.lock===2||sh) dx=0; a.set(start.x+dx,start.y+dy,a.want?a.want.k:1) }
                onReleased: { a.dragging=false; if(moved) a.save("Move"); else a.sel=modelData } onCanceled: a.dragging=false } } }
}
