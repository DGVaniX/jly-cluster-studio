import QtQuick 2.12
import QtQuick.Templates 2.12 as C
import "."
C.ToolTip { id: t; property bool shown: false; visible: shown; delay: 500; y: parent.height+6; x: (parent.width-width)/2; margins: 6; padding: 8
    implicitWidth: contentItem.implicitWidth+16; implicitHeight: contentItem.implicitHeight+12
    background: Rectangle { color: "#2c323e"; radius: 6 } contentItem: T { text: t.text; font.pixelSize: 12 } }
