#!/usr/bin/env python3
"""recap_noirq.py ADDR...: recapture routines whose pairs are all interrupted by
VBlank with an injected call at the main-loop hook 000276 and F3_NOIRQ=1.
Keeps the new capture only if it gives >= 3 observable pairs that an empty
function does not pass; otherwise restores the old one."""
import glob, os, shutil, subprocess, sys
os.chdir(os.path.dirname(os.path.abspath(__file__)) + "/../../..")
sys.path.insert(0, "scripts")
import strata_game as sg
G = sg.Game("kaiserkn"); BK = "kaiserkn/work/ram_prev_noirq"; os.makedirs(BK, exist_ok=True)
for A in sys.argv[1:]:
    a = int(A, 16)
    if G.done(a) or not sg.capture_check(G, a, 3) or sg.capture_check(G, a, 3)[0] not in os.environ.get("KINDS", "unusable").split(","):
        print(A, "skip"); continue
    old = glob.glob(f"kaiserkn/work/ram/fn_{A}_*")
    for f in old: shutil.copy2(f, BK)
    ok = False
    for st in os.environ.get("STATES", "P_play2500,P_play5000,V_vs3000").split(","):
      for irq in os.environ.get("IRQS", "1").split(","):
        subprocess.run(["python3", "kaiserkn/work/tools/inj.py", A, st, "000276", "N=20", "MAXF=200"] + (["F3_NOIRQ=1"] if irq == "1" else []),
                       capture_output=True, text=True, timeout=1200)
        if G.npairs(a) >= 3 and sg.capture_check(G, a, 3) is None:
            ok = True; break
      if ok: break
    if not ok:
        for f in glob.glob(f"kaiserkn/work/ram/fn_{A}_*"): os.remove(f)
        for f in old: shutil.copy2(os.path.join(BK, os.path.basename(f)), f)
    print(A, "strong" if ok else "none", st if ok else "", flush=True)
