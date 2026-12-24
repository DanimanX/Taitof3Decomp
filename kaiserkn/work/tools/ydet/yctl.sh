#!/usr/bin/env bash
# Positive control of the yield detector, run it after yrun.sh. Known faults must be found in the control build and not in the current sources:
#   0104FA (old source: goes on after sKk_010490), 02E9E4 (old source: loses r->pc);
#   030100 and 030E8E (yield test after Kk_02A96A taken out), run together: both real yields come from the same jsr $a86 in
#   Kk_02A8A2, so a detector that knows only the innermost call reports the first one and is silent about the second.
cd "$(dirname "$0")/../../../.." || exit 1; H=kaiserkn/work/tools/ydet; Y=build/ydet; ok=1; unset ENT NBR YCONV AN LINK
DRAFTS=$H/control/kk_0104FA_old.c,$H/control/kk_02E9E4_old.c,$H/control/kk_030100_bad.c,$H/control/kk_030E8E_bad.c python3 $H/ybuild.py $Y/ctl || exit 1
for b in ctl ydet; do for g in 0104FA 02E9E4 030100,030E8E; do
  o=$($Y/$b 0 1 30 8 $g 2>/dev/null | grep "^YF")
  for f in ${g//,/ }; do n=$(grep -c "Kk 0x$f" <<< "$o"); echo "$b $f: $n findings"
    if [ $b = ctl ]; then [ $n -gt 0 ] || ok=0; else [ $n = 0 ] || ok=0; fi; done; done; done
[ $ok = 1 ] && echo "CONTROL OK" || { echo "CONTROL FAILED"; exit 1; }
