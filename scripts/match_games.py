#!/usr/bin/env python3
"""Nearest already-verified routine of ANOTHER port for every function of <game>,
by Jaccard similarity of normalised instruction trigrams (tokens as in
match_funcs.py). Candidates: routines of gunlock, bublbob2 and elvactr that have
their own verified source file <g>/src/<p>_<ADDR>.c. The Taito F3 games share
the same OS/library code, so these are bases to port (other addresses, same logic).
Output <game>/work/match_games.tsv: game_addr size other_game other_addr score
(score >= 0.6 only). Used by scripts/strata_game.py as the port base.
Usage: scripts/match_games.py <game>"""
import os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
game = sys.argv[1]
src = open(f"{ROOT}/scripts/match_funcs.py").read().split("drom = open")[0]
ns = {"__file__": f"{ROOT}/scripts/match_funcs.py"}
argv = sys.argv; sys.argv = [argv[0], game]; exec(src, ns); sys.argv = argv
load, tokens = ns["load"], ns["tokens"]
PFX = {"gunlock": "gl", "bublbob2": "bb", "elvactr": "ea", "kaiserkn": "kk"}


def grams(t):
    return {t[i:i + 3] for i in range(max(1, len(t) - 2))}


cands, inv = {}, {}
for g, p in PFX.items():
    if g == game:
        continue
    rom = open(f"{ROOT}/{g}/work/maincpu.bin", "rb").read()
    fs = load(f"{ROOT}/{g}/work/functions.tsv")
    for a, (n, _) in fs.items():
        if n < 8 or not os.path.exists(f"{ROOT}/{g}/src/{p}_{a:06X}.c"):
            continue
        k = (g, a); gr = grams(tokens(rom, a, n)); cands[k] = gr
        for x in gr:
            inv.setdefault(x, []).append(k)
grom = open(f"{ROOT}/{game}/work/maincpu.bin", "rb").read()
gfs = load(f"{ROOT}/{game}/work/functions.tsv")
rows, tot, hit = [], 0, {0.9: 0, 0.75: 0, 0.6: 0}
for a, (n, _) in sorted(gfs.items()):
    tot += n
    if n < 8:
        continue
    gr = grams(tokens(grom, a, n)); cnt = {}
    for x in gr:
        lst = inv.get(x, ())
        if len(lst) > 400:
            continue
        for k in lst:
            cnt[k] = cnt.get(k, 0) + 1
    best, bs = None, 0.0
    for k, c in cnt.items():
        s = c / (len(gr) + len(cands[k]) - c)
        if s > bs:
            best, bs = k, s
    if best and bs >= 0.6:
        rows.append(f"{a:06X}\t{n}\t{best[0]}\t{best[1]:06X}\t{bs:.2f}")
        for t in hit:
            if bs >= t:
                hit[t] += n
open(f"{ROOT}/{game}/work/match_games.tsv", "w").write(
    "# game_addr\tsize\tother_game\tother_addr\tscore\n" + "\n".join(rows) + "\n")
print(f"{game}: {len(cands)} verified candidates; {tot} code bytes with a relative at "
      + ", ".join(f">={t}: {hit[t] / tot:.1%}" for t in hit))
