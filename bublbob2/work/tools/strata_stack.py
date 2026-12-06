#!/usr/bin/env python3
"""strata_stack.py ADDR... : ask the local Strata model (small, self-contained
prompt: ROM disassembly + current C + failing stack bytes) to fix a bublbob2
translation that fails the stack check; verify each reply with the harness and
retry with the new mismatch output. Drafts: bublbob2/work/drafts/strata_s/.
Prints "ADDR BIT-EXACT|MISMATCH|FAIL detail". Never installs anything.
Env: STRATA_URL (default http://192.168.10.8:8080), STRATA_ALIAS, TRIES (3)."""
import os, re, sys, json, urllib.request
os.chdir(os.path.dirname(os.path.abspath(__file__)) + "/../../..")
sys.path.insert(0, "scripts")
import strata_game as sg

URL = os.environ.get("STRATA_URL", "http://192.168.10.8:8080") + "/v1/chat/completions"
ALIAS = os.environ.get("STRATA_ALIAS", "qwen4-35b-a3b")
TRIES = int(os.environ.get("TRIES", "3"))
G = sg.Game("bublbob2")
DR = "bublbob2/work/drafts/strata_s"
os.makedirs(DR, exist_ok=True)

RULES = """You fix a C translation of a 68000 routine (Bubble Bobble II, Taito F3).
The test runs the C from MAME's captured registers/memory and compares, after
the call, registers D0-D7/A0-A6/SP and ALL memory, INCLUDING the stack bytes
below the entry SP. Every byte the ROM writes on the stack must be written by
the C with the same value at the same address: return addresses pushed by
bsr/jsr (= address of the next instruction), movem.l regs,-(a7) saves (lowest
register at lowest address, D before A), link a6 frames, pea / move -(a7)
arguments, Line-A trap frames (SR word, return PC, vector word).
API: rd8/rd16/rd32/wr8/wr16/wr32(m, addr), push_long(m, r, v), push_word(m, r, w),
r->d[], r->a[], r->a[7] = SP, r->sr. A callee modelled as a static helper must
push its return address before and pop it (r->a[7] += 4) at its rts, and keep
SP balanced. Compute values like the ROM does; never paste expected bytes.
Do not change anything that already matches. Reply with the COMPLETE corrected
C file in one ```c block, nothing else."""


def ask(msgs):
    body = {"model": ALIAS, "messages": msgs, "temperature": 0.2, "max_tokens": 24000,
            "stream": False, "reasoning_effort": "low"}
    req = urllib.request.Request(URL, json.dumps(body).encode(), {"Content-Type": "application/json"})
    with urllib.request.urlopen(req, timeout=1800) as f:
        out = json.load(f)["choices"][0]["message"]["content"] or ""
    return re.sub(r"<think>.*?</think>\s*", "", out, flags=re.S)


def disasm(a):
    p = sg.prompt(G, a) if hasattr(sg, "prompt") else ""
    i = p.find("Disassembly:")
    return p[i:] if i >= 0 else p[-6000:]


def mism(out):
    keep = [l for l in out.splitlines() if " pair " in l or "calls bit-exact" in l]
    return "\n".join(keep[:30])


def one(A, src):
    a = int(A, 16)
    code = open(src).read()
    if len(code) > 40000:
        return "SKIP big file"
    res, out = sg.build_run(G, a, src)
    if res and res[0] == res[1] and res[1] > 0:
        return "BIT-EXACT already"
    msgs = [{"role": "system", "content": RULES},
            {"role": "user", "content": f"Routine 0x{A}.\n\n{disasm(a)}\n\nCurrent C file:\n```c\n{code}\n```\n\n"
                                        f"Harness output (got = C, want = MAME; @addr = memory byte):\n{mism(out)}\n\n"
                                        f"Entry SP of each pair is in the capture; stack bytes are just below it."}]
    best = None
    for t in range(TRIES):
        try:
            rep = ask(msgs)
        except Exception as e:
            return f"FAIL ask {e}"
        m = re.findall(r"```(?:c|C)?\n(.*?)```", rep, re.S)
        if not m:
            msgs += [{"role": "assistant", "content": rep[:2000]},
                     {"role": "user", "content": "Reply with the complete C file in one ```c block."}]
            continue
        c = max(m, key=len)
        d = f"{DR}/bb_{A}.c"
        open(d, "w").write(c)
        res, out = sg.build_run(G, a, d)
        if res and res[0] == res[1] and res[1] > 0:
            return f"BIT-EXACT try {t + 1}"
        best = f"MISMATCH {res}"
        msgs += [{"role": "assistant", "content": f"```c\n{c}\n```"},
                 {"role": "user", "content": f"Still wrong. Harness output:\n{mism(out) or out[-1500:]}\n"
                                             "Fix it and reply with the complete C file."}]
    return best or "FAIL no code"


for A in (x.upper() for x in sys.argv[1:]):
    src = f"bublbob2/src/bb_{A}.c"
    if not os.path.exists(src):
        print(A, "SKIP no own file", flush=True); continue
    print(A, one(A, src), flush=True)
