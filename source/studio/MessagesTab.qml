import QtQuick 2.12
import Qt.labs.platform 1.1 as P
import "."
// The car's messages, which slide in from the bottom of the cluster.
Item { id: r; property var all: []; property string query: ""; property int sel: -1; property bool shown: false; property bool onlyEdited: false
    signal message(string text,bool bad)
    readonly property var numbers: JSON.parse(cluster.carNumbers())
    function cause(n){ var l=numbers[n]; return l?"Sent by the car as message ID "+l.map(function(x){ return x[0] }).join(", ")+(l[0][1]<255?"  ·  shown for "+l[0][1]+" s":""):"No car message ID known" }
    property int rev: 0; Connections { target: theme; onChanged: r.rev++ }
    readonly property var changed: { rev; return (JSON.parse(theme.config()).messages)||{} }
    readonly property var list: { var q=query.toLowerCase(), out=[]; for(var i=0;i<all.length;i++){ var t=changed[i]!==undefined?changed[i]:all[i]; if(!t||onlyEdited&&changed[i]===undefined) continue; if(!q||t.toLowerCase().indexOf(q)>=0||String(i)===q||(numbers[i]||[]).some(function(x){ return "id "+x[0]===q })) out.push({n:i,text:t,edited:changed[i]!==undefined}) } return out }
    function pic(n){ return "etc/images/notify/"+("00"+n).slice(-3)+".png" }
    function load(){ var l=JSON.parse(cluster.messages()); if(l.length) all=l }
    function show(n){ sel=n; shown=true; cluster.showMessage(n,0); cluster.showMessage(n,3600000) }
    function hide(){ shown=false; cluster.showMessage(0,0) }
    function put(n,t){ var c=JSON.parse(theme.config()); if(!c.messages) c.messages={}; if(t===null||t===all[n]) delete c.messages[n]; else c.messages[n]=t; if(!Object.keys(c.messages).length) delete c.messages; theme.saveConfig(JSON.stringify(c),t===null?"Reset message":"Edit message",false); cluster.configure(theme.helperConfig()); again.restart() }
    onVisibleChanged: { if(visible) load(); else if(shown) hide() }
    Connections { target: cluster; onLoaded: again.restart() }
    Timer { id: again; interval: 700; onTriggered: { if(r.visible) r.load(); if(r.shown) r.show(r.sel) } }
    P.FileDialog { id: dlg; title: "Choose a picture"; nameFilters: ["Pictures (*.png *.jpg *.jpeg *.bmp *.webp)"]; onAccepted: { var e=theme.replace(r.pic(r.sel),file); r.message(e||"Picture replaced.",!!e) } }
    Column { id: top_; width: parent.width; spacing: 10
        Row { spacing: 8; width: parent.width
            Rectangle { width: parent.width-118; height: 36; radius: 8; color: Ui.bg; Text { x: 11; anchors.verticalCenter: parent.verticalCenter; text: "\uE721"; font.family: Ui.icons; font.pixelSize: 12; color: Ui.muted } TextInput { anchors.fill: parent; anchors.leftMargin: 34; anchors.rightMargin: 8; verticalAlignment: TextInput.AlignVCenter; color: Ui.text; font.family: Ui.font; font.pixelSize: 13; clip: true; selectByMouse: true; onTextChanged: r.query=text; T { visible: !parent.text; anchors.verticalCenter: parent.verticalCenter; color: Ui.muted; text: "Search messages" } } }
            Btn { width: 110; text: "Edited only"; checked: r.onlyEdited; onClicked: r.onlyEdited=!r.onlyEdited } }
        Rectangle { visible: r.sel>=0; width: parent.width; height: ed.height+24; radius: Ui.radius; color: Ui.bg
            Column { id: ed; x: 12; y: 12; width: parent.width-24; spacing: 10
                Row { spacing: 10; width: parent.width
                    Image { width: 48; height: 48; fillMode: Image.PreserveAspectFit; source: r.sel>=0?"image://img/"+r.pic(r.sel)+"?"+theme.revision+"m="+theme.mode:""; sourceSize: Qt.size(96,96) }
                    Rectangle { width: parent.width-58; height: Math.max(48,tx.contentHeight+20); radius: 8; color: Ui.raised
                        TextEdit { id: tx; objectName: "msgText"; anchors.fill: parent; anchors.margins: 10; wrapMode: TextEdit.Wrap; color: Ui.text; font.family: Ui.font; font.pixelSize: 13; selectByMouse: true; text: r.sel>=0?(r.changed[r.sel]!==undefined?r.changed[r.sel]:r.all[r.sel]||""):"" } } }
                Flow { width: parent.width; spacing: 8
                    Btn { objectName: "msgSave"; primary: true; text: "Save text"; onClicked: { var t=tx.text.replace(/\s*\n\s*/g," ").trim().slice(0,160); if(t) r.put(r.sel,t); tx.focus=false } }
                    Btn { text: "Change picture"; onClicked: dlg.open() }
                    Btn { objectName: "msgToggle"; text: r.shown?"Hide":"Show"; onClicked: r.shown?r.hide():r.show(r.sel) }
                    Btn { objectName: "msgReset"; visible: r.changed[r.sel]!==undefined; text: "Reset text"; flat_: true; onClicked: r.put(r.sel,null) } }
                T { width: parent.width; wrapMode: Text.Wrap; font.pixelSize: 11; color: Ui.muted; text: "No. "+r.sel+"  ·  "+r.cause(r.sel)+". An edited text is shown in every language." } } }
        T { color: Ui.muted; text: r.list.length+" messages. Click one to show it on the cluster." } }
    ListView { id: lv; anchors { top: top_.bottom; topMargin: 8; left: parent.left; right: parent.right; bottom: parent.bottom } clip: true; spacing: 4; model: r.list; boundsBehavior: Flickable.StopAtBounds
        delegate: Rectangle { objectName: "msg"+modelData.n; width: lv.width; height: 48; radius: 8; color: r.sel===modelData.n?"#2a4a86":m.containsMouse?Ui.hover:Ui.raised
            Image { x: 8; width: 34; height: 34; anchors.verticalCenter: parent.verticalCenter; asynchronous: true; fillMode: Image.PreserveAspectFit; source: "image://img/"+r.pic(modelData.n)+"?"+theme.revision; sourceSize: Qt.size(68,68) }
            T { x: 52; width: parent.width-64; anchors.verticalCenter: parent.verticalCenter; wrapMode: Text.Wrap; maximumLineCount: 2; font.pixelSize: 12; text: modelData.text; color: modelData.edited?Ui.accent:Ui.text }
            MouseArea { id: m; anchors.fill: parent; hoverEnabled: true; onClicked: r.show(modelData.n) } } } }
