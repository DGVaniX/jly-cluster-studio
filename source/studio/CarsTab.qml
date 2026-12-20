import QtQuick 2.12
import Qt.labs.platform 1.1 as P
import "."
// Cars: change the pictures and name of a car from the factory list, or add a new one based on it.
Item { id: r; property var stock: []; property var cfg: ({}); property string open: ""; property string query: ""; property string inUse: ""; property int model: 0; property bool ownDoors: false; property var pending: null
    signal message(string text,bool bad); signal gallery(var done); signal question(string title,string text,string yes,string no,var done)
    onOpenChanged: ownDoors=false
    readonly property var cars: cfg.cars||[]
    readonly property var entry: cars.filter(function(c){ return c.id===open })[0]||null
    readonly property var base: open===""?null:byModel(entry?(entry.base!==undefined?entry.base:entry.model):Number(open.slice(1)))
    readonly property bool isNew: !!entry&&entry.base!==undefined
    readonly property var colors: entry&&entry.colors?entry.colors:base?base.colors:[]
    readonly property var doors: entry&&entry.doors||({})
    readonly property var list: { var own=cars.filter(function(c){ return c.base!==undefined }).map(function(c){ return {id:c.id,name:c.name,note:"Your car",pic:c.colors.length?c.colors[0].pic||"":""} }); var rest=stock.map(function(s){ var e=cars.filter(function(c){ return c.model===s.model })[0]; return {id:"m"+s.model,name:e&&e.name||s.name,note:e?"Changed":"",pic:pic((e&&e.colors||s.colors)[0],s)} }); return own.concat(rest).filter(function(c){ return c.name.toLowerCase().indexOf(query.toLowerCase())>=0 }) }
    function byModel(m){ return stock.filter(function(s){ return s.model===m })[0]||null }
    function pic(c,s){ if(!c) return ""; if(c.pic!==undefined&&c.orig===undefined) return c.pic; var o=s&&s.colors[c.orig]; return o?o.pic+".png":"" }
    function load(){ cfg=JSON.parse(theme.config()); var l=JSON.parse(cluster.carList()); if(l.length) stock=l; use() }
    function use(){ inUse=cluster.carInUse(); model=cluster.global("vehicleModel")||0 }
    function copy(o){ return JSON.parse(JSON.stringify(o)) }
    function change(label,f){ var c=copy(cfg); if(!c.cars) c.cars=[]; var e=c.cars.filter(function(x){ return x.id===open })[0]; if(!e){ e={id:open,model:base.model,name:base.name,colors:base.colors.map(function(x){ return {name:x.name,orig:x.orig} })}; c.cars.push(e) } f(e,c); cfg=c; theme.saveConfig(JSON.stringify(c),label,true) }
    function add(){ var id=theme.newName("car"), b=byModel(model)||stock[0], c=copy(cfg); if(!c.cars) c.cars=[]; var n=1,name; do { name="My car"+(n>1?" "+n:""); n++ } while(c.cars.some(function(x){ return x.name===name })); c.cars.push({id:id,base:b.model,name:name,colors:b.colors.map(function(x){ return {name:x.name,orig:x.orig} })}); cfg=c; open=id; theme.saveConfig(JSON.stringify(c),"New car",true); show.restart() }
    function showNow(){ if(open==="") return; cluster.chooseCar(isNew?open:"",base.model); use() }
    function choose(job){ pending=job; dialog.open() }
    function take(file){ var j=pending; if(!j) return; pending=null; if(theme.solid(file)) question("Remove the background?","This picture has a solid background, which would show as a box on the cluster.","Remove background","Keep it",function(yes){ finish(j,file,yes) }); else finish(j,file,false) }
    function put(kind,index,file){ pending={kind:kind,index:index}; take(file) }
    function refFor(i){ var c=i>=0?colors[i]:null; return c&&c.orig!==undefined?pic(c,base):base.colors.length?base.colors[0].pic+".png":"" }
    function finish(j,file,cut){ var v; if(j.kind==="color"){ v=theme.addCarPicture(open,file,cut,refFor(j.index)); if(v.error){ message(v.error,true); return } change("Car picture",function(e){ if(j.index<0) e.colors.push({name:"Picture "+(e.colors.length+1),pic:v.path}); else e.colors[j.index]={name:e.colors[j.index].name,pic:v.path} }) }
        else if(j.kind==="base"){ v=theme.addDoorBase(open,file,cut); if(v.error){ message(v.error,true); return } change("Door pictures",function(e){ e.doors={base:v.path} }) }
        else { v=theme.addDoorPart(open,doors.base,file,cut); if(v.error){ message(v.error,true); return } change("Door picture",function(e){ e.doors[j.index]=v.path }) }
        message(v.whole?"Picture added. Only the open door was kept, so doors can be combined.":"Picture added.",false); show.restart() }
    Component.onCompleted: load()
    onVisibleChanged: if(visible) load()
    Connections { target: cluster; onLoaded: later.restart() } Connections { target: theme; onChanged: r.cfg=JSON.parse(theme.config()) }
    Timer { id: later; interval: 700; onTriggered: r.load() } Timer { id: show; interval: 900; onTriggered: r.showNow() }
    P.FileDialog { id: dialog; title: "Choose a picture"; nameFilters: ["Pictures (*.png *.jpg *.jpeg *.bmp *.webp)"]; onAccepted: r.take(file); onRejected: r.pending=null }

    // list
    Item { anchors.fill: parent; visible: r.open===""
        Row { id: top_; width: parent.width; spacing: 8
            Rectangle { width: parent.width-128; height: 36; radius: 8; color: Ui.bg; Text { x: 11; anchors.verticalCenter: parent.verticalCenter; text: "\uE721"; font.family: Ui.icons; font.pixelSize: 12; color: Ui.muted } TextInput { anchors.fill: parent; anchors.leftMargin: 34; anchors.rightMargin: 8; verticalAlignment: TextInput.AlignVCenter; color: Ui.text; font.family: Ui.font; font.pixelSize: 13; clip: true; selectByMouse: true; onTextChanged: r.query=text; T { visible: !parent.text; anchors.verticalCenter: parent.verticalCenter; color: Ui.muted; text: "Search cars" } } }
            Btn { objectName: "newCar"; width: 120; primary: true; icon_: "\uE710"; text: "New car"; onClicked: r.add() } }
        ListView { id: lv; anchors { fill: parent; topMargin: 48 } clip: true; model: r.list; spacing: 6; boundsBehavior: Flickable.StopAtBounds
            delegate: Rectangle { objectName: "car_"+modelData.id; width: lv.width; height: 58; radius: 8; readonly property bool used: r.inUse!==""?modelData.id===r.inUse:modelData.id==="m"+r.model; color: cm.containsMouse?Ui.hover:Ui.raised; border.width: used?2:0; border.color: Ui.accent
                Image { x: 10; width: 96; height: 46; anchors.verticalCenter: parent.verticalCenter; asynchronous: true; fillMode: Image.PreserveAspectFit; source: modelData.pic?"image://img/"+modelData.pic+"?"+theme.revision:""; sourceSize: Qt.size(200,100) }
                Column { x: 120; width: parent.width-150; anchors.verticalCenter: parent.verticalCenter; T { width: parent.width; text: modelData.name; font.weight: Font.DemiBold } T { visible: text!==""; width: parent.width; color: used?Ui.accent:Ui.muted; font.pixelSize: 11; text: [used?"In use":"",modelData.note].filter(Boolean).join("  ·  ") } }
                Text { anchors.right: parent.right; anchors.rightMargin: 12; anchors.verticalCenter: parent.verticalCenter; text: "\uE76C"; font.family: Ui.icons; font.pixelSize: 11; color: Ui.muted }
                MouseArea { id: cm; anchors.fill: parent; hoverEnabled: true; onClicked: r.open=modelData.id } } } }
    // one car
    Flickable { anchors.fill: parent; visible: r.open!==""&&!!r.base; contentHeight: ed.height+20; clip: true; boundsBehavior: Flickable.StopAtBounds
        Column { id: ed; width: parent.width; spacing: 12
            Row { spacing: 8; width: parent.width; Btn { objectName: "carBack"; icon_: "\uE72B"; flat_: true; tip: "All cars"; onClicked: r.open="" } Btn { objectName: "carUse"; text: "Show on cluster"; primary: true; icon_: "\uE7B3"; onClicked: r.showNow() } }
            T { text: "Name in the cluster's car list"; color: Ui.muted }
            Rectangle { width: parent.width; height: 38; radius: 8; color: Ui.bg; TextInput { id: nm; objectName: "carName"; anchors.fill: parent; anchors.margins: 10; color: Ui.text; font.family: Ui.font; font.pixelSize: 14; maximumLength: 28; selectByMouse: true; clip: true; text: r.entry&&r.entry.name||r.base&&r.base.name||""
                    function done(){ var t=text.trim(); if(t&&t!==(r.entry&&r.entry.name||r.base.name)) r.change("Rename car",function(e){ e.name=t }); else text=Qt.binding(function(){ return r.entry&&r.entry.name||r.base&&r.base.name||"" }) } onEditingFinished: { done(); focus=false } } }
            T { visible: r.isNew; text: "Based on"; color: Ui.muted }
            Drop { z: 3; visible: r.isNew; name: "carBase"; width: parent.width; text: r.base?r.base.name:""; items: r.stock.map(function(s){ return s.name }); current: r.stock.indexOf(r.base); onPicked: r.change("Car base",function(e){ var b=r.stock[index]; e.base=b.model; e.colors=e.colors.filter(function(c){ return c.orig===undefined }); if(!e.colors.length) e.colors=b.colors.map(function(x){ return {name:x.name,orig:x.orig} }) }) }
            T { visible: r.isNew; width: parent.width; wrapMode: Text.Wrap; maximumLineCount: 4; font.pixelSize: 12; color: Ui.muted; text: "Choose the model you really drive. The cluster uses it to communicate with the car, so a wrong choice can show wrong values." }
            T { text: "Pictures"; font.weight: Font.DemiBold }
            Repeater { model: r.colors
                Rectangle { width: ed.width; height: 64; radius: 8; color: Ui.bg
                    Image { x: 8; width: 110; height: 50; anchors.verticalCenter: parent.verticalCenter; asynchronous: true; fillMode: Image.PreserveAspectFit; source: "image://img/"+r.pic(modelData,r.base)+"?"+theme.revision; sourceSize: Qt.size(240,110) }
                    TextInput { x: 128; width: parent.width-128-158; anchors.verticalCenter: parent.verticalCenter; text: modelData.name; color: Ui.text; font.family: Ui.font; font.pixelSize: 13; maximumLength: 18; clip: true; selectByMouse: true; onEditingFinished: { var t=text.trim(), i=index; if(t&&t!==modelData.name) r.change("Rename picture",function(e){ e.colors[i].name=t }); focus=false } }
                    Row { anchors.right: parent.right; anchors.rightMargin: 6; anchors.verticalCenter: parent.verticalCenter; spacing: 2; Btn { height: 32; icon_: "\uE740"; flat_: true; visible: (modelData.pic||"").indexOf("/custom/")>0; tip: "Match the size of the original car"; onClicked: { var i=index, v=theme.fitCarPicture(r.open,modelData.pic,r.refFor(-1)); if(v.error) r.message(v.error,true); else r.change("Resize picture",function(e){ e.colors[i].pic=v.path }) } }
                        Btn { objectName: "carPic"+index; height: 32; text: "Replace"; onClicked: r.choose({kind:"color",index:index}) } Btn { height: 32; icon_: "\uE74D"; flat_: true; tip: "Remove"; enabled: r.colors.length>1; onClicked: { var i=index; r.change("Remove picture",function(e){ e.colors.splice(i,1) }) } } }
                    DropArea { anchors.fill: parent; onDropped: { if(drop.hasUrls) r.put("color",index,drop.urls[0]) } } } }
            Btn { objectName: "addPic"; width: parent.width; icon_: "\uE710"; text: "Add your own picture"; tip: "Best is a PNG with a transparent background"; onClicked: r.choose({kind:"color",index:-1}) }
            Btn { objectName: "addBuiltin"; width: parent.width; icon_: "\uE8B9"; text: "Add one of the cluster's pictures"; onClicked: r.gallery(function(path,label){ r.change("Car picture",function(e){ e.colors.push({name:label,pic:path}) }); show.restart() }) }
            T { text: "Open doors"; font.weight: Font.DemiBold }
            T { width: parent.width; wrapMode: Text.Wrap; maximumLineCount: 4; color: Ui.muted; font.pixelSize: 12; text: r.doors.set?"A ready-made 3D set from the cluster's software.":r.doors.base?"Use pictures with the same canvas size as the closed car. Either just the open door, or the whole car with that door open.":"This car uses the cluster's own door diagram. To use your own, start with a picture of the car with everything closed." }
            Seg { width: parent.width; name: "doorSet"; items: ["Standard","Sedan","Coupé","Cabrio","SUV","Own"]; current: r.doors.set?["","sedans","coupes","convertibles","suvs"].indexOf(r.doors.set):r.doors.base||r.ownDoors?5:0
                onPicked: { var s=["","sedans","coupes","convertibles","suvs",""][index]; r.ownDoors=index===5; if(index===5&&(r.doors.base||!r.doors.set)) return; if(index===0&&!r.entry) return; r.change(index===5?"Own door pictures":"Door set",function(e){ if(s) e.doors={set:s}; else delete e.doors }); if(index!==5) show.restart() } }
            Grid { columns: 3; spacing: 8; visible: !!r.doors.base||r.ownDoors
                Slot { objectName: "doorBase"; width: (ed.width-16)/3; label: "All closed"; path: r.doors.base||""; onChosen: r.choose({kind:"base"}); onDropped: r.put("base",0,file); onCleared: r.change("Remove door pictures",function(e){ delete e.doors }) }
                Repeater { model: ["Front left","Front right","Rear left","Rear right","Hood","Trunk"]; Slot { objectName: "doorPic"+index; width: (ed.width-16)/3; locked: !r.doors.base; label: modelData; path: r.doors[index]||""; onChosen: r.choose({kind:"door",index:index}); onDropped: r.put("door",index,file); onCleared: { var i=index; r.change("Remove door picture",function(e){ delete e.doors[i] }) } } } }
            Btn { objectName: "carReset"; visible: !!r.entry; flat_: true; tint: Ui.bad; icon_: r.isNew?"\uE74D":"\uE72C"; text: r.isNew?"Delete this car":"Back to the original"; onClicked: { var id=r.open, n=r.isNew; if(n) r.open=""; var c=r.copy(r.cfg); c.cars=c.cars.filter(function(x){ return x.id!==id }); if(!c.cars.length) delete c.cars; r.cfg=c; theme.saveConfig(JSON.stringify(c),n?"Delete car":"Reset car",true) } } } }
}
