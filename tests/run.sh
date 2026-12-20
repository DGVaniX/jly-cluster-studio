#!/bin/bash
# Runs all scenarios in parallel; screenshots and logs go to tests/out
cd "$(dirname "$0")/.."; mkdir -p tests/out; rm -rf tests/out/p-* tests/out/*.png; python -I tests/make.py
run(){ t=$1; shift; timeout 75 emulator/ClusterStudio.exe --profile tests/out/p-$t --log tests/out/$t.log --script tests/$t.qml "$@" >/dev/null 2>&1; echo "$t exit $?"; }
run drive --no-panel & run styles --no-panel & run menubar --no-panel & run alarms --no-panel & run gw --no-panel --data emulator/data-gw & run theme --no-panel --theme tests/out/theme & run theme2 --no-panel --theme tests/out/theme2 & wait
grep -hE '^[WCF] ' tests/out/*.log | sort | uniq -c | sort -rn | cut -c1-200 | head -25
O="$(cygpath -m "$PWD/tests/out")"
powershell -NoProfile -ExecutionPolicy Bypass -File tests/sheet.ps1 "$O" sheet1.png 3 620 285 "style0,style1,style2,style3,style4,style5,style6,style7,style8" &
powershell -NoProfile -ExecutionPolicy Bypass -File tests/sheet.ps1 "$O" sheet2.png 2 900 413 "drive,alarms,menubar,menubar3,gw0,gw7,theme,theme2" & wait
