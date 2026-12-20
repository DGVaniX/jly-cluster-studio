#!/bin/bash
# Checks what the startup file does when the themed program crashes or is stopped.
cd "$(dirname "$0")/.."; W=$(mktemp -d); trap 'rm -rf "$W"' EXIT; mkdir -p $W/bin $W/etc/theme $W/qt $W/tmp $W/dev; touch $W/etc/theme/libjlytheme.so
for c in killall; do printf '#!/bin/bash\n' > $W/bin/$c; done
printf '#!/bin/bash\n[ -n "$TEST_PRELOAD" ] && { echo themed "$#" >> %s/runs; exit $(cat %s/code); }\necho plain "$#" >> %s/runs\n' $W $W $W > $W/bin/Launcher; chmod +x $W/bin/*
printf 'VENDOR=BMW\nSERIAL=1\nUUID=2\nLANG=0\nSPLASH=0\nREGION=0\nNOLOGO=0\nCUSTOM=J\nMD5=x\n' > $W/etc/model; printf '#!/bin/bash\n' > $W/etc/heartbeat.sh; chmod +x $W/etc/heartbeat.sh
sed -E "s#LD_PRELOAD#TEST_PRELOAD#; s#/tmp/#$W/tmp/#g; s#/usr/local/Qt_5.14.2#$W/qt#; s#/etc/#$W/etc/#g; s#/dev/shm#$W/dev/shm#; s#/sys/inputFocus/write#/dev/null#; s#/dev/zero#/dev/null#" parts/qtenv.sh > $W/q.sh
t(){ echo $1 > $W/code; rm -f $W/runs; (export PATH=$W/bin:$PATH; bash $W/q.sh >/dev/null 2>&1; wait); sleep 1.5; r=$(tr '\n' ' ' < $W/runs); [ "$r" = "$2" ] && echo "PASS $3" || { echo "FAIL $3: $r"; BAD=1; }; }
t 139 "themed 8 plain 8 " "crash falls back to the original"
t 127 "themed 8 plain 8 " "failure to start falls back to the original"
t 143 "themed 8 " "stopped by the updater: not restarted"
t 0 "themed 8 " "normal close: not restarted"
rm $W/etc/theme/libjlytheme.so; t 0 "plain 8 " "no theme installed: original starts"
exit $BAD
