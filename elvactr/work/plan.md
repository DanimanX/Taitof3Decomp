# elvactr plan (goal: 100% decompiled and verified, set 2026-11-28 evening; was 50%. Strata + codewhale + codex)

Metric: make coverage-elvactr (code bytes of elvactr/work/functions.tsv, 1600 functions, 172,914 B).
50% = 86,457 B. 70% of the bytes are in functions <= 400 B (Strata), 31% in 52 functions > 400 B
(codewhale / codex).

Scratchpad S=/tmp/claude-1000/-PROCESOS-Taitof3Decomp/337f8171-ed62-4db5-b4f1-08ab5208c52a/scratchpad
Push: temp GIT_ASKPASS script printing ~/.token.bak, deleted after. Commits end with
"Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>". Kill by PID only.

## Running (13:15)
- Capture batch: scripts/capture_game.sh over elvactr/work/capture_todo.txt (1164 executed entries),
  6 parallel, log elvactr/work/capture_log.tsv ("ADDR state pairs=N"; "-" = no pairs).
- Strata loop: scripts/strata_game_loop.sh elvactr 40, PID in $S/ea_strata.pid,
  log elvactr/work/strata_loop.log, results elvactr/work/strata_results.tsv.
  Accepted files land in elvactr/src/ea_<ADDR>.c + ea_auto.h + elvactr/tests/fn_auto.inc.

## Every check (hourly)
1. make -s test-elvactr must PASS; commit new elvactr/src/ea_*.c, ea_auto.h, elvactr/tests/fn_auto.inc,
   elvactr/work/strata_results.tsv; make coverage-elvactr; commit README.md + elvactr/docs; push.
2. Capture batch finished -> second pass on the "-" rows with CAP_STATES="P_play5000 P_play7000
   A_attract2400 A_attract4000 P_play2500" CAP_MAXF=3000. Still nothing -> injected captures
   (F3_INJECT, as dariusg recipes) later.
3. Large captured routines (> 400 B) -> codewhale / codex lanes in worktrees (wt_EA1, wt_EA2):
   give them the FN1 build command from scripts/strata_game.py build_run, one routine per file,
   accepted only bit-exact + strong (empty function fails).
   Running (14:30): codewhale cw1/cw2/cw3 (PIDs 143982-4) on the 15 captured routines > 400 B,
   drafts in elvactr/work/drafts/ea_<A>.c, logs drafts/cw{1,2,3}.log. Accept the BIT-EXACT ones with
   `scripts/check_ea.py accept <A> elvactr/work/drafts/ea_<A>.c` (refuses weak captures), then make test-elvactr.
   15:00: 5 accepted (0C6C18 refused: weak). cw4-6 (PIDs 303255/303530/303672) on 24 mid routines
   150-400 B (list elvactr/work/drafts/mid.txt). codewhale >> Strata in throughput: keep feeding lanes
   from captured, untried routines sorted by size.
   Second capture pass running -> elvactr/work/capture_log2.tsv (651 rows).
4. Strata loop idle -> relaunch with --retries 2 on its "fail" rows once.
5. Weak rows -> recapture with other states before giving up.

## 16:10
- Second capture pass done: 441/651 captured; 210 still without pairs (elvactr/work/capture_todo3.txt) -> injection.
- Lanes cw1-6 finished. Wave 3: cw7-12 (PIDs 784920 785157 785523 785716 785819 786153) on 60 routines
  (elvactr/work/drafts/wave3.txt, largest first; 409 captured untried routines = 64,678 B remain).
- Each check: accept loop over elvactr/work/drafts/ea_*.c with scripts/check_ea.py accept, then refill lanes.

## 17:10
- 63/1600 (11.8%). Wave 4: cw13-20 on 80 routines (drafts/wave4.txt). Refill: python3 scripts/ea_pick.py 80 > drafts/waveN.txt; bash scripts/ea_lanes.sh <n> drafts/waveN.txt

## 18:10
- DeepSeek balance exhausted (codewhale wave 4 died at start). Lanes now codex: LANE=codex bash scripts/ea_lanes.sh <n> drafts/waveN.txt. Wave 5: cw21-24 (40 routines, drafts/wave5.txt).

## 18:40
- DeepSeek credits back: wave 7 codewhale cw33-38 (60 routines); codex wave 6 cw25-32 (80) still running.
- ea_pick.py now skips every routine listed in drafts/wave*.txt; args: N [lo hi] size bounds.
- Strata as a codewhale agent (--profile strata --max-turns 8) failed: hit the 64K output limit without a tool call. Strata stays as the one-shot loop (strata_game_loop.sh, 15 accepted / 82).

## 19:45
- 149/1600 (19.1%). Wave 8 codex cw39-46 (80). Captured pool nearly used up (413 left, 25.7 KB): 50% needs injected captures for uncaptured routines (next step, dariusg F3_INJECT recipes).

## 20:50
- 169/1600 (19.9%). Injection: scripts/inject_game.sh (hooks = once-per-frame routines on different task stacks), batch over elvactr/work/inject_todo.txt (557) -> elvactr/work/inject_log.tsv (6 parallel, MAXF 60). Trial 3/6 strong. ea_pick.py must also read inject_log.tsv once it fills.
- Wave 9 codewhale cw47-50, wave 10 codex cw51-54.

## 21:55
- 208/1600 (21.6%). Injection batch done: 430/557 with pairs (inject_log.tsv). Waves 11 codewhale cw55-60, 12 codex cw61-66 (60 each). Accept with scripts/ea_accept_all.sh (run in background; >10 min).

## Toward 100% (after the captured pool is used)
- Failed drafts (MISMATCH): second wave with the other lane (codewhale <-> codex), prompt includes the last mismatch.
- Weak / pairs<=1 / uncaptured (127 of the injection batch): other INJ_HOOKS and INJ_STATE (A_attract*, P_select),
  then F3_INJECT_REGS/STACK recipes written by codewhale from the callers' disassembly (dariusg recipes15-18).
- Never-returning code / task bodies: F3_INJECT_ABORT + F3_EXIT; TRAP/IRQ handlers: F3_INJECT_EXC.
- One-instruction routines: single_insn check against ROM bytes (as dariusg work/single_insn.tsv).
- Helpers run inside the passing suite: gcov credit (elvactr/work/gcov_exec.tsv).

## 22:40
- 253/1600 (29.7%). codewhale wave 13 cw67-74 (80). Codex rate-limited until 22:41: one-shot cron 22:47 launches wave 14. Injection retry from A_attract1000 over the 127 weak/uncaptured -> inject_log2.tsv. Refused (weak) drafts accumulate in elvactr/work/weak_refused.txt (recapture these).

## 00:00
- 337/1600 (35.1%). Codex out of quota until 2026-12-04 08:45: codewhale only (wave 15 cw81-88). Injection retry from A_attract1000 gave 2/127: remaining need F3_INJECT_REGS recipes.

## 00:50
- Recipe lanes (scripts/ea_recipe_lanes.sh): rc1-3 on the 24 largest of elvactr/work/recipe_todo.txt (426 routines, 58 KB need recipes). Their captures land in work/ram directly; drafts in drafts/ -> ea_accept_all.sh picks them up.
- check builds now link cached objects (build/ea_obj): 13 s -> 0.2 s.
- codewhale wave 16 cw89-96.

## 01:55
- 531/1600 (53.3% decompiled, 50.3% verified). DeepSeek balance exhausted again (rc1-3, wave 16 partly). Codex out until 12-04. Only Strata loop runs. 5 recipes in elvactr/work/recipes.

## 02:55
- gcov credit: scripts/gcov_elvactr.sh -> elvactr/work/gcov_exec.tsv (run after accepts, before coverage). 532/1600, 53.3% decompiled / 53.0% verified. DeepSeek still out; Strata only.

## 04:10
- Strata loop restarted: MAX=2000 RETRIES=3 (PID in $S/ea_strata.pid); prompt now includes failed agent drafts (drafts/ea_<A>.c) as a starting point.

## 05:20
- DeepSeek credits back. cw97-102 new (wave17, 60), cw103-106 retry of the 40 largest failed drafts (drafts/retry1.txt; prompt now carries the old draft), rc4-6 recipes (rwave2 = recipe_todo lines 25-48). rwave1 routines without drafts were released: redo them in a later recipe wave.

## 07:00
- Strata model: Qwen3.6-35B-A3B failed large routines (17063E: compile errors after 25 min). Switched to dense Qwen3.6-27B Q3_K_M (unsloth, 13.6 GB; UD-Q4_K_XL 17.6 GB does not fit 16 GB VRAM: RustingStrata offloads only MoE experts). Start: RS_MODEL=~/models/gguf/Qwen3.6-27B-Q3_K_M.gguf RS_ALIAS=qwen3.6-27b RS_CTX=65536 strata-local start. strata_game.py alias via STRATA_ALIAS (default qwen3.6-27b). Old 35B file kept; to go back: strata-local stop; strata-local start; STRATA_ALIAS=qwen3.6-35b-a3b.

## 08:30
- 27B Q3_K_M verdict: 17063E still COMPILE ERROR after 46 min, and 0A88C2/0B08CA (8 B) failed at ~20 min each (34 tok/s with thinking). Back to the 35B-A3B (default strata-local start). Model file kept in ~/models/gguf.
- 862/1600, 73.6%.

## 10:30
- DeepSeek back. Captured pool empty. rc22-29 recipes (rwave6, 64 of 197 left), cw134-138 retry3 (49 failed drafts), rc30-32 recipes for weak-refused (rweak1a, 24 of 47).

## 11:00 cost cuts (DeepSeek cost is ~99% input tokens)
- ea_lanes.sh: one fresh session per routine, max 5 checks, agents told not to explore other files; check_ea mismatch dump 700 chars (CHECK_TAIL).
- Order: Strata first for < 150 B; weak captures go to recipe lanes, never to draft retries. Top up DeepSeek 20-30 USD at once.

## 13:55 UTC cost (subtask on the DeepSeek price table)
- Output (69% of it reasoning) ~53% of cost, cache reads 30%, cache misses 17%. Peak (2x): Mon-Fri 01-04 and 06-10 UTC.
- Lanes now wait for off-peak (scripts/deepseek_offpeak_wait.sh, codewhale only).
- A/B on reasoning: cw143-144 default (abA.txt), cw145-146 CW_PROFILE=lowthink (abB.txt, profile in ~/.codewhale/config.toml). Compare accepted counts and cost next check; if low is not worse, use CW_PROFILE=lowthink for all lanes.

## 10:55 A/B reasoning effort
- 20 solved routines (120-500 B) re-translated from scratch: lowthink (0BEB9A 0C44CA 0BDB38 173E34 004E38 005DC4 0A56A4 13019A 0A7F5A 0BC0BA) vs auto (006670 0D0D0E 0C9A9A 0A4B32 0C1BDC 13190C 0C24D4 15A10C 15ADEA 0BF87A), runner $S/ab/run.sh, results $S/ab/{lowthink,auto}/results.txt (addr, seconds, RESULT). Compare hit rate + session cost (~/.codewhale/sessions cost per session newer than $S/ab/start). Adopt CW_PROFILE=lowthink as default if hit rate is about equal.

## 14:30 UTC
- A/B on 20 failed drafts: auto 9/10, lowthink 10/10 accepted -> lanes default to --profile lowthink (CW_PROFILE=<profile> to override). 1034/1600, 79.4%.

## 15:35 UTC
- 1158/1600, 81.0%. Found 109 routines (14.6 KB) assigned to waves whose lanes died (quota) without drafts, plus small ones Strata failed: wave24 (291) on cw155-179; 58 Strata-weak to recipe lanes rc50-55 (rweak2).
- Remaining after that: ~33 failed drafts with capture, ~46 weak, ~10 uncaptured.

## 16:30 UTC
- 1359/1600, 86.5%. DeepSeek balance out again mid wave24: 101 routines never attempted -> elvactr/work/drafts/pending_quota.txt (relaunch with PER=12 bash scripts/ea_lanes.sh <n> drafts/pending_quota.txt when credits return).

## agy lanes (user, 2026-11-29): LANE=agy (Claude Sonnet 5.5 (Medium), --sandbox, no auto mode on this account). Wave 25: 100 pending_quota routines on cw201-210.

## agy quota (2026-11-29 14:05 UTC): Sonnet/GPT-OSS third-party quota resets in ~143 h, Gemini individual quota in ~91 h. 87 routines back in drafts/pending_quota.txt. Only Strata runs until DeepSeek credits return (codex 12-04).

## 17:00 UTC Sun: DeepSeek recharged. cw211-221 pending_quota (87), cw222-230 retry5 (53 failed drafts, 6.6 KB), rc56-68 rwave8 (104 weak/uncaptured, 10.3 KB). That is everything left.

## 18:45 UTC
- 1551/1600, 95.6%. 23 one-instruction / rts / bra-to-rts / constant-load routines with weak captures accepted after hand review vs ROM bytes (check_ea.py accept-reviewed; header says so).
- Last mile with CW_PROFILE=hithink (profile reasoning_effort=high): cw231-242 retry6 (36), rc69-75 rwave9 (13 weak/uncaptured).

## 19:40 UTC
- 1563/1600, 96.3%. 37 left (6.4 KB). Many had (0,0,0): every pair crosses a frame and test_fn skipped them. test_fn now tests pairs when ALL pairs advance the frame by exactly 1 (routine itself or VBlank-side); long boot loops interrupted by IRQ (005C88, 005CDA, 005D7C, 005DA6: VRAM clears) still fail -> need IRQ replay or segment captures (F3_EXIT inside the loop).

## 20:45 UTC
- 1565/1600, 96.5%. Most of the rest are multi-frame task routines (frame advance 2-17 per call, TRAP #5 yields). Segment pipeline: elvactr/work/SEGMENT_HOWTO.md, scripts/ea_seg_lanes.sh (sg1-11, hithink, list elvactr/work/seg_routines.txt), SEG=1 check/accept (FN1_SEG -> SEGREGS, inc line SEGREGS); ea_accept_all.sh sets SEG=1 for routines in seg_routines.txt.

## Strata stopped by the user (2026-11-29 ~21:20 UTC): 118 accepted / 423 tries, 3.8 KB (2.2%). Do not relaunch the loop in hourly checks.

## DONE 2026-11-29 ~23:00 UTC: 100% decompiled, 100% verified (1597 functions; 0x146000/0x146026/0x146027 are data, elvactr/work/not_code.tsv).
