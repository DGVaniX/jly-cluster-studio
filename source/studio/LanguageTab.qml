import QtQuick 2.12
import "."
// All texts of the cluster. Edit a language, add a new one, and see each text where it appears.
Item { id: r; property var names: []; property int index: 1; property string id: ""; property var texts: []; property var cfg: ({}); property string query: ""; property string group: "All"; property string sel: ""; property var places: null; property var states: []; property int at: -1; property string wanted: ""; property bool looking: false
    signal message(string text,bool bad); signal outline(var rect)
    readonly property var added: cfg.languages||[]
    readonly property var mine: { if(id){ var l=added.filter(function(x){ return x.id===id })[0]; return l&&l.texts||{} } return (cfg.texts||{})[index]||{} }
    readonly property var entry: texts.filter(function(x){ return x.k===sel })[0]||null
    readonly property var list: { var q=query.toLowerCase(); return texts.filter(function(x){ var d=x.k.indexOf("Dialog.")===0, a=x.k.indexOf("Alarm.")===0; if(group==="Messages"&&!d||group==="Lights"&&!a||group==="Menus"&&(d||a)||group==="Edited"&&mine[x.k]===undefined) return false; return !q||x.en.toLowerCase().indexOf(q)>=0||value(x).toLowerCase().indexOf(q)>=0 }) }
    function value(x){ return mine[x.k]!==undefined?mine[x.k]:x.t||x.en }
    function copy(o){ return JSON.parse(JSON.stringify(o)) }
    function load(){ cfg=JSON.parse(theme.config()); var l=JSON.parse(cluster.languages()); if(!l.names||!l.names.length) return; names=l.names; id=l.lang; index=l.lang?1:l.now; texts=JSON.parse(cluster.textList(index)) }
    function pick(i){ if(i<names.length) cluster.chooseLanguage(i,""); else cluster.chooseLanguage(1,added[i-names.length].id); places=null; again.restart() }
    function save(c,label){ cfg=c; theme.saveConfig(JSON.stringify(c),label,false); cluster.configure(theme.helperConfig()) }
    function put(k,t){ var c=copy(cfg),o; if(id) o=c.languages.filter(function(x){ return x.id===id })[0].texts; else { if(!c.texts) c.texts={}; if(!c.texts[index]) c.texts[index]={}; o=c.texts[index] } var x=texts.filter(function(y){ return y.k===k })[0]; if(t===null||t===(x.t||x.en)) delete o[k]; else o[k]=t
        if(c.texts){ if(c.texts[index]&&!Object.keys(c.texts[index]).length) delete c.texts[index]; if(!Object.keys(c.texts).length) delete c.texts } save(c,"Edit text") }
    function add(name){ var c=copy(cfg), n=theme.newName("lang"); if(!c.languages) c.languages=[]; c.languages.push({id:n,name:name,texts:{}}); save(c,"New language"); cluster.chooseLanguage(1,n); places=null; again.restart() }
    function removeLanguage(){ var c=copy(cfg); c.languages=c.languages.filter(function(x){ return x.id!==id }); if(!c.languages.length) delete c.languages; cluster.chooseLanguage(1,""); save(c,"Remove language"); again.restart() }
    // ---- finding where a text appears: look through the cluster's pages once
    function go(s){ var G=function(n,v){ if(cluster.global(n)!==v) cluster.setGlobal(n,v) }; if(s.info!==undefined){ close(); G("rightInfoIndex",s.info); return } G("menuBarIndex",1); G("menuBarItemIndexSelected",s.tab); G("menuBarItemIndex",s.item===undefined?0:1); if(s.item!==undefined) G("menuPageItemIndex",s.item); G("menuPageIndex",s.item===undefined?0:1) }
    function close(){ ["menuPageIndex","menuSubPageIndex","menuBarItemIndex","menuBarItemIndexSelected","menuBarIndex"].forEach(function(n){ cluster.setGlobal(n,0) }) }
    function look(){ var l=[],i,t; for(i=0;i<9;i++) l.push({info:i}); for(t=0;t<5;t++){ l.push({tab:t}); for(i=0;i<8;i++) l.push({tab:t,item:i}) } states=l; places={}; at=0; looking=true; cluster.setGlobal("menuPageTimerStop",1); go(l[0]); step.restart() }
    Timer { id: step; interval: 260; onTriggered: { var seen=JSON.parse(cluster.visibleTexts()), p=r.places; seen.forEach(function(s){ var k=s.t.trim(); if(p[k]===undefined) p[k]=r.at }); r.places=p; if(++r.at<r.states.length){ r.go(r.states[r.at]); restart() } else { r.looking=false; r.close(); cluster.setGlobal("menuPageTimerStop",0); if(r.wanted) r.show(r.wanted) } } }
    function show(k){ wanted=k; var m=/^Dialog\.mNotify0*(\d+)$/.exec(k); if(m){ close(); cluster.showMessage(Number(m[1]),0); cluster.showMessage(Number(m[1]),6000); found.restart(); return } if(!places){ look(); return }
        var x=texts.filter(function(y){ return y.k===k })[0], t=value(x).trim(), s=places[t]; if(s===undefined) for(var q in places) if(t.length>3&&q.indexOf(t)>=0){ s=places[q]; break }
        if(s===undefined){ wanted=""; message("This text only appears in special situations, so it can't be shown here.",true); return } go(states[s]); found.restart() }
    Timer { id: found; interval: 600; onTriggered: { var x=r.texts.filter(function(y){ return y.k===r.wanted })[0]; if(!x) return; var t=r.value(x).trim(), l=JSON.parse(cluster.visibleTexts()), h=l.filter(function(s){ return s.t.trim()===t })[0]||l.filter(function(s){ return s.t.indexOf(t)>=0 })[0]; if(h) r.outline(h.r); r.wanted="" } }
    onVisibleChanged: if(visible) load(); else if(looking){ step.stop(); looking=false; places=null; close() }
    Connections { target: theme; onChanged: r.cfg=JSON.parse(theme.config()) } Connections { target: cluster; onLoaded: { r.places=null; again.restart() } }
    Timer { id: again; interval: 600; onTriggered: if(r.visible) r.load() }
    Column { id: head; width: parent.width; spacing: 10
        Row { spacing: 8; width: parent.width; z: 3
            Drop { id: dl; name: "lang"; width: parent.width-(r.id?176:130); icon_: "\uE774"; text: r.id?(r.added.filter(function(x){ return x.id===r.id })[0]||{name:""}).name:r.names[r.index]||""; items: r.names.concat(r.added.map(function(x){ return x.name })); current: r.id?r.names.length+r.added.map(function(x){ return x.id }).indexOf(r.id):r.index; onPicked: r.pick(index) }
            Btn { objectName: "newLang"; width: 122; primary: true; icon_: "\uE710"; text: "Language"; tip: "Add a language. It starts with the English texts."; onClicked: { nameRow.visible=!nameRow.visible; if(nameRow.visible) ln.forceActiveFocus() } }
            Btn { visible: r.id!==""; icon_: "\uE74D"; flat_: true; tip: "Remove this language"; onClicked: r.removeLanguage() } }
        Row { id: nameRow; visible: false; spacing: 8; width: parent.width
            Rectangle { width: parent.width-90; height: 36; radius: 8; color: Ui.bg; TextInput { id: ln; objectName: "langName"; anchors.fill: parent; anchors.margins: 9; color: Ui.text; font.family: Ui.font; font.pixelSize: 13; maximumLength: 24; clip: true; selectByMouse: true; onAccepted: addL.clicked(); T { visible: !parent.text; color: Ui.muted; text: "Name of the language" } } }
            Btn { id: addL; objectName: "langAdd"; width: 82; text: "Add"; enabled: ln.text.trim()!==""; onClicked: { r.add(ln.text.trim()); ln.text=""; nameRow.visible=false } } }
        Rectangle { width: parent.width; height: 36; radius: 8; color: Ui.bg; Text { x: 11; anchors.verticalCenter: parent.verticalCenter; text: "\uE721"; font.family: Ui.icons; font.pixelSize: 12; color: Ui.muted } TextInput { objectName: "langSearch"; anchors.fill: parent; anchors.leftMargin: 34; anchors.rightMargin: 8; verticalAlignment: TextInput.AlignVCenter; color: Ui.text; font.family: Ui.font; font.pixelSize: 13; clip: true; selectByMouse: true; onTextChanged: r.query=text; T { visible: !parent.text; anchors.verticalCenter: parent.verticalCenter; color: Ui.muted; text: "Search texts" } } }
        Seg { width: parent.width; name: "textGroup"; items: ["All","Menus","Messages","Lights","Edited"]; current: items.indexOf(r.group); onPicked: r.group=items[index] }
        Rectangle { visible: !!r.entry; width: parent.width; height: ed.height+24; radius: Ui.radius; color: Ui.bg
            Column { id: ed; x: 12; y: 12; width: parent.width-24; spacing: 8
                T { width: parent.width; wrapMode: Text.Wrap; maximumLineCount: 3; font.pixelSize: 12; color: Ui.muted; text: r.entry?"English: "+r.entry.en:"" }
                Rectangle { width: parent.width; height: Math.max(38,tx.contentHeight+20); radius: 8; color: Ui.raised; TextEdit { id: tx; objectName: "langText"; anchors.fill: parent; anchors.margins: 10; wrapMode: TextEdit.Wrap; color: Ui.text; font.family: Ui.font; font.pixelSize: 14; selectByMouse: true; text: r.entry?r.value(r.entry):"" } }
                Row { spacing: 8
                    Btn { objectName: "langSave"; primary: true; text: "Save"; onClicked: { var t=tx.text.replace(/\s*\n\s*/g," ").trim(), k=r.sel; if(t){ r.put(k,t); r.places=null; tx.focus=false } } }
                    Btn { objectName: "langShow"; icon_: "\uE7B3"; text: r.looking?"Looking "+Math.round(100*r.at/Math.max(1,r.states.length))+"%":"Show on cluster"; enabled: !r.looking; onClicked: r.show(r.sel) }
                    Btn { visible: r.mine[r.sel]!==undefined; text: "Reset"; flat_: true; onClicked: r.put(r.sel,null) } } } }
        T { color: Ui.muted; text: r.list.length+" texts"+(Object.keys(r.mine).length?"  ·  "+Object.keys(r.mine).length+" edited":"") } }
    ListView { id: lv; anchors { top: head.bottom; topMargin: 8; left: parent.left; right: parent.right; bottom: parent.bottom } clip: true; spacing: 4; model: r.list; boundsBehavior: Flickable.StopAtBounds
        delegate: Rectangle { objectName: "text_"+modelData.k; width: lv.width; height: 46; radius: 8; color: r.sel===modelData.k?"#2a4a86":m.containsMouse?Ui.hover:Ui.raised
            T { x: 12; y: 6; width: parent.width-24; text: r.value(modelData); color: r.mine[modelData.k]!==undefined?Ui.accent:Ui.text } T { x: 12; y: 25; width: parent.width-24; font.pixelSize: 11; color: Ui.muted; text: modelData.en }
            MouseArea { id: m; anchors.fill: parent; hoverEnabled: true; onClicked: r.sel=modelData.k } } } }
