import QtQuick 2.12
Timer { interval: 3500; running: true; onTriggered: { emu.grab("tests/out/ui1.png"); emu.quit() } }
