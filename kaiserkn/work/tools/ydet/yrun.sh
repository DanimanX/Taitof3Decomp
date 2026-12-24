#!/usr/bin/env bash
# Yield detector of kaiserkn: finds callers that go on after a callee yielded (r->pc == 0x000A86).
#
#   bash kaiserkn/work/tools/ydet/yrun.sh      about 10 minutes, 4 processes; all output in build/ydet/. The last line is "0 findings" and
#                                              the exit code is 0 when every finding is explained in known.tsv; otherwise 1.
#   bash kaiserkn/work/tools/ydet/yctl.sh      positive control (known faults must be found); run it after yrun.sh
#
# How: the C is compiled with entry/exit hooks. At each call of a function that may yield, one run makes the callee "yield"
# (r->pc = 0xA86); the caller must then return 0 at once with the registers untouched. Real yields are watched too. When a yield
# passes a caller, the next caller out is under test, so a fault far from the yield is reported at its own call.
#   pass 1: every routine on its own captures, plain and perturbed.
#   pass 2: routines with sites not reached yet, entered at each resume address, on the states of the 30 nearest captures.
# build/ydet/sum.txt: class, kind (G goes on, C r->pc lost, D registers changed, R result not 0), caller, source line, callee, capture.
#   class: real; forced; result-1 (right only if the helper says "yielded" with 1); old-66DE (Kk_0066DE returned -1 at its wait and the
#   caller has to do the yield); untried (never reached).
# A site never reached counts as a finding when its source shows no yield test and known.tsv has no "unseen" line for it.
# Not found: missing resume entries. NOBUILD=1 skips the build. aarch64 only (ydet.h saves x19..x28 around the hook).
cd "$(dirname "$0")/../../../.." || exit 1; H=kaiserkn/work/tools/ydet; Y=build/ydet; mkdir -p $Y; unset ENT NBR YCONV AN LINK ALL DRAFTS
[ -n "$NOBUILD" ] || python3 $H/ybuild.py || exit 1
go() { for p in 0 1 2 3; do ( $Y/ydet $p 4 $1 $2 2>/dev/null </dev/null | grep "^Y[FATR]\|^END" > $Y/$3_$p.txt ) & done; wait; }
rm -f $Y/ydet.conv; for p in 0 1 2 3; do : > $Y/runb_$p.txt; done
go 4 8 pre; python3 $H/yconv.py $Y/ydet $Y/pre_?.txt || exit 1; export YCONV=$Y/ydet.conv; go 12 8 run
python3 $H/ysum.py $Y/ydet 4 > /dev/null; python3 $H/yent.py $Y/sum.txt $Y/ent.txt || exit 1
ENT=$Y/ent.txt NBR=30 go 60 3 runb
python3 $H/ysum.py $Y/ydet 8
