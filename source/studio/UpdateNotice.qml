import QtQuick 2.12
import "."
// The version in use, and an offer when GitHub has a newer one.
Row {
    spacing: 8; height: 30
    T { anchors.verticalCenter: parent.verticalCenter; font.pixelSize: 11; color: updater.problem !== "" ? Ui.bad : Ui.muted
        text: updater.problem !== "" ? updater.problem
            : updater.state === "available" ? "Version " + updater.latest + " is available (you have " + updater.version + ")"
            : updater.state === "downloading" ? "Downloading " + updater.latest + "… " + Math.round(updater.progress * 100) + " %"
            : updater.state === "ready" ? updater.latest + " is ready. The app will close to install it."
            : updater.state === "checking" ? "Checking for updates…"
            : updater.state === "current" ? "Version " + updater.version + " · up to date" : "Version " + updater.version }
    Btn { objectName: "updateGo"; anchors.verticalCenter: parent.verticalCenter; implicitHeight: 28; primary: true
        visible: (updater.state === "available" && updater.installable) || updater.state === "ready"
        text: updater.state === "ready" ? "Install now" : "Download"; onClicked: updater.state === "ready" ? updater.install() : updater.download() }
    Btn { objectName: "updateNotes"; anchors.verticalCenter: parent.verticalCenter; implicitHeight: 28; flat_: true
        visible: updater.state === "available" || updater.state === "ready"; text: "What's new"; onClicked: updater.notes() }
    Btn { objectName: "updateCheck"; anchors.verticalCenter: parent.verticalCenter; implicitHeight: 28; flat_: true
        visible: updater.state === "" || updater.state === "current" || updater.state === "failed"; text: updater.state === "" ? "Check for updates" : "Check again"; onClicked: updater.check() }
}
