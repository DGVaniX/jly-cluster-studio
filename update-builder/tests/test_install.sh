#!/bin/bash
# Runs the manufacturer's own update.sh against a pretend cluster in a temporary folder.
cd "$(dirname "$0")/.."; R="$(cd .. && pwd)"; W=$(mktemp -d); trap 'rm -rf "$W"' EXIT; ok(){ if eval "$2"; then echo "PASS $1"; else echo "FAIL $1"; BAD=1; fi; }
B="$R/firmware/extracted/nc/JLY_Dash"; S=$W/dev; mkdir -p $S/{mnt/usb/sda1,mnt/temp,private,tmp,usr/bin,usr/share/fonts,etc/mdev} $W/bin
cp -r "$B/etc/." $S/etc/; mkdir -p $S/etc/images; cp -r "$R/emulator/data-cn/etc/images/alarm" $S/etc/images/; mkdir -p $S/etc/images/vehicles/bmw/anim/suvs/x6; cp -r "$R/emulator/data-cn/etc/images/vehicles/bmw/door" $S/etc/images/vehicles/bmw/; cp -r "$R/emulator/data-cn/etc/images/vehicles/bmw/anim/suvs/x6/red" $S/etc/images/vehicles/bmw/anim/suvs/x6/; cp "$R"/emulator/data-cn/fonts/* $S/usr/share/fonts/; echo original > $S/usr/bin/Launcher
for c in killall fbinit sync dos2unix; do printf '#!/bin/bash\necho "%s $*" >> "%s"\n' $c $W/calls > $W/bin/$c; done
printf '#!/bin/bash\nunzip -qo "$@"\n' > $W/bin/unzip-arm; printf '#!/bin/bash\n' > $W/bin/sleep; chmod +x $W/bin/*
# same script, with every system path moved into the pretend cluster
sed -E "s#(^|[[:space:]=\"(>])/(mnt|etc|usr|private|tmp|dev|lib)/#\1$S/\2/#g; s#-C /#-C $S/#; s#rm -rf \\\$list#rm -rf $S\$list#" "$B/etc/mdev/update.sh" > $W/update.sh
printf '#!/bin/bash\necho "screen $1" >> "%s"\n' $W/calls > $S/etc/update.sh; chmod +x $S/etc/update.sh
grep -nE "(^|[[:space:]=\"(>])/(mnt|etc|usr|private|dev)/" $W/update.sh | grep -v "^[0-9]*:#" | grep -v "$S" && { echo "FAIL sandbox leak"; exit 1; }
snap(){ (cd $S; find etc usr -type f ! -path etc/update.sh ! -path etc/qtenv.sh.run -exec md5sum {} + | sort -k2); }
install(){ : > $W/calls; cp "$1" $S/mnt/usb/sda1/JLY_Dash.zip; PATH=$W/bin:$PATH bash $W/update.sh sda1 >$W/log 2>&1; command cat $S/tmp/update.log | tail -1; }
mkdir -p $W/t/etc/images/alarm $W/t/fonts $W/t/T507/common; cp "$R/originals/etc/images/alarm/22.png" $W/t/etc/images/alarm/9.png; cp "$R/originals/etc/images/alarm/22.png" $W/t/etc/images/alarm/new.png
cp "$R/emulator/data-cn/fonts/arial.ttf" $W/t/fonts/impact.ttf; echo 'import QtQuick 2.12; Item{}' > $W/t/T507/common/OutsideTemp.qml
bld(){ python -I build_update.py --theme "$(cygpath -m "$1")" --out "$(cygpath -m $W/out)" --history "$(cygpath -m $W/hist)" --region ${2:-0} > $W/b.log 2>&1 || cat $W/b.log; }
snap > $W/before; bld $W/t
install $W/out/install/JLY_Dash.zip
ok "theme add-on installed" "[ -f $S/etc/theme/libjlytheme.so ] && cmp -s parts/libjlytheme.so $S/etc/theme/libjlytheme.so && grep -q OutsideTemp $S/etc/theme/layouts.txt"
ok "icon and font replaced" "cmp -s $W/t/etc/images/alarm/9.png $S/etc/images/alarm/9.png && cmp -s $W/t/fonts/impact.ttf $S/usr/share/fonts/impact.ttf"
ok "startup file updated" "cmp -s parts/qtenv.sh $S/etc/qtenv.sh"
ok "Launcher untouched" "grep -q original $S/usr/bin/Launcher"
ok "success screen shown" "grep -q 'screen 1' $W/calls"
mkdir -p $W/t2/T507/images/menu/item; cp "$R/originals/T507/images/menu/item/red_h.png" $W/t2/T507/images/menu/item/; bld $W/t2; install $W/out/install/JLY_Dash.zip
ok "second theme puts first theme's icon back" "cmp -s \"$R/originals/etc/images/alarm/9.png\" $S/etc/images/alarm/9.png && [ ! -e $S/etc/images/alarm/new.png ] && [ ! -e $S/etc/theme/layouts.txt ]" 
install $W/out/restore/JLY_Dash.zip; snap > $W/after
# a complete theme from the app, when one is given
if [ -f "$FULL/theme.json" ]; then FULL="$(cd "$FULL" && pwd)"; bld "$FULL"; install $W/out/install/JLY_Dash.zip
  ok "full theme: added layouts, own car and 3D doors installed" "[ -s $S/etc/theme/units.bin ] && ls $S/etc/images/vehicles/custom/car1/*.png >/dev/null && [ -f $S/etc/images/vehicles/bmw/door/coupes/body_without_doors.png ]"
  install $W/out/restore/JLY_Dash.zip; snap > $W/after; fi
ok "restore returns every file to the original" "diff $W/before $W/after"
bld $W/t 1; install $W/out/install/JLY_Dash.zip; snap > $W/after
ok "wrong region is refused and changes nothing" "grep -q 'screen 4' $W/calls && diff $W/before $W/after"
exit $BAD
