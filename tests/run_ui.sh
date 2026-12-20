#!/bin/bash
# Clicks through the app. Results: tests/out/ui-*.log and screenshots
cd "$(dirname "$0")/.."; mkdir -p tests/out; rm -f tests/out/ui-*.log; for t in ${@:-menu theme car layout}; do ( rm -rf tests/out/p-ui-$t tests/out/th-$t; timeout 75 emulator/ClusterStudio.exe --profile tests/out/p-ui-$t --themes tests/out/th-$t --script tests/ui/${t%%-*}.qml $([[ $t == start* ]] && echo --start) > tests/out/ui-$t.log 2>&1; echo "$t exit $?" ) & done
# plays the part of an outside editor for the layout test
L=tests/out/ui-layout.log; F=tests/out/th-layout/My\ theme/T507/common/OutsideTemp.qml; until_(){ for i in $(seq 110); do grep -q "$1" $L 2>/dev/null && return 0; sleep .2; done; return 1; }
case " ${*:-layout} " in *" layout "*) sleep 1; until_ EDIT1 && { mkdir -p "$(dirname "$F")"; printf 'import QtQuick 2.12\nText { text: "EDITED"; color: "lime"; font.pixelSize: 30 }\n' > "$F"; }; until_ EDIT2 && printf 'import QtQuick 2.12\nText { text: oops( }\n' > "$F"; until_ EDIT3 && rm -f "$F";; esac
wait
grep -hE 'PASS|FAIL|TEST|^[WC] |idx' tests/out/ui-*.log | grep -vE 'iCCP|Failed to get image|e60-black' | cut -c1-240 | sort | uniq -c | sort -k2
