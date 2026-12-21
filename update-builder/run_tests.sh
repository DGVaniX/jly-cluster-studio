#!/bin/bash
# All update tests, in parallel: install/restore with the manufacturer's script, crash fallback, ARM add-on
cd "$(dirname "$0")"; O=../tests/out/upd; mkdir -p $O/x
T="${1:-../tests/out/theme}"; rm -rf $O/x; mkdir -p $O/x
python -I build_update.py --theme "$T" --out $O --history $O/hist.txt | cut -c1-160 || exit 1
unzip -qo -P 'jly@2025' $O/install/JLY_Dash.zip -d $O/x
FULL="$T" bash tests/test_install.sh > $O/1.txt 2>&1 & bash tests/test_startup.sh > $O/2.txt 2>&1 & ../tools/venv/Scripts/python tests/test_addon.py $O/x/JLY_Dash/etc/theme/theme.rcc $(ls $O/x/JLY_Dash/etc/theme/units.bin 2>/dev/null) > $O/3.txt 2>&1 & wait
cat $O/[123].txt | grep -E 'PASS|FAIL|Error'; echo "$(cat $O/[123].txt | grep -c PASS) passed, $(cat $O/[123].txt | grep -cE 'FAIL|Error') failed"
