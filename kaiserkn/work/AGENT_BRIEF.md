# Brief: translating kaiserkn (Kaiser Knuckle, Taito F3, 68EC020) routines to C

Work in /mnt/DISK01/PROCESOS/Taitof3Decomp. Do NOT run git, do NOT edit
anything under kaiserkn/src, kaiserkn/tests, gunlock/, bublbob2/, scripts/ or src/. Do NOT run
`check_ea.py accept`. Only write drafts in `kaiserkn/work/drafts/agy/` and
run the check command below. Report at the end, per address: the RESULT line
and anything unclear.

## Per function ADDR (6 hex digits, e.g. 0AB9D8)

1. Disassemble (size in hex from kaiserkn/work/functions.tsv column 2, decimal):
   `python3 kaiserkn/work/tools/pcrel.py ADDR <size_hex>`
   Also `python3 kaiserkn/work/tools/chk.py listing ADDR` shows captured
   register pairs (pre/post) for the function.
2. Write `kaiserkn/work/drafts/agy/kk_ADDR.c` defining
   `int Kk_ADDR(const f3mem_t *m, f3regs_t *r)` (see examples below).
3. Check: `python3 kaiserkn/work/tools/chk.py check ADDR kaiserkn/work/drafts/agy/kk_ADDR.c` (look at the last lines)
   Goal: `RESULT ADDR: (n, n, 0) BIT-EXACT`. Earlier lines show the
   first differing registers/bytes per pair. Iterate until bit-exact.
4. Which branches the captures actually reach:
   `python3 kaiserkn/work/tools/cases.py ADDR draft.c "<C expr>" "<exact line of the draft to insert before>"`
   Sub-routines/branches never reached must not carry a `ROM 0x` comment;
   write `0xADDR (no capture reaches it yet, not counted)` instead.

## Conventions

- Memory: rd8/rd16/rd32(m, addr), wr8/wr16/wr32(m, addr, v); registers r->d[0..7],
  r->a[0..7] (a[7] = SP). On entry SP points at the return address; stack args
  start at SP+4. Finish with `r->a[7] += 4u; return 0;` (the rts).
- Every register the routine changes must end with the exact value (word ops
  keep the high word: `r->d[0] = (r->d[0] & 0xFFFF0000u) | w;`; moveq/bfextu set
  the whole long; dbra counters end at 0xFFFF in the low word).
- The harness compares D0-D7, A0-A6, SP, all memory AND the stack bytes below
  the entry SP: every byte the ROM pushes must be written with the same value
  at the same address (bsr/jsr return addresses = address of the next
  instruction, movem.l regs,-(a7) saves with the lowest register at the
  lowest address and D before A, link frames, pea/move -(a7) arguments).
  Use push_long(m, r, v) / push_word(m, r, w); a callee modelled as a static
  helper pushes its return address and pops it at its rts.
- Calling another routine: `push_long(m, r, <return address>); Kk_XXXXXX(m, r);`
  then pop args (`r->a[7] += n`). Only call functions declared in
  kaiserkn/src/kk_auto.h (already translated). If a needed callee is not
  translated, `return -1;` at that point (counts as "undecompiled", not a fail)
  and say so in the report.
- Every translated instruction gets an address comment: `/* 0x0BD7C0 ... */`.
  The header comment starts `/* ROM 0xADDR: <what it does> */`; internal
  sub-routines that are separate functions in functions.tsv get their own
  `/* ROM 0xSUB: ... */` header (only if captures reach them).
- Flags: `cmpi.w #k,x ; bmi` = N flag of the 16-bit result (x-k)&0x8000, not a
  signed compare. bgt/blt/ble/bge are signed (include overflow). tst.l/bmi =
  bit 31. Carry-returning routines: set/clear `r->sr` bit 0.
- Capstone pitfalls: it omits the index scale in brief extension words: decode
  the ext word yourself (bits 15-12 register, bit 11 long index, bits 10-9
  scale 1/2/4/8, bit 8 = full format). It can misalign after inline data
  tables; dump bytes with python if code looks odd. `movem.w` restores
  sign-extended. bfextu/bfins offsets count from the MSB.
- Input ports 0x4A0000.. are not captured (harness reads 0): skip such routines.
- Line-A opcodes (dc.w $a0xx) are system calls: skip routines using them.

## Examples (read them first)

Style examples from another F3 game already done (same harness):
gunlock/src/gl_0308B8.c, gl_04732E.c, gl_046D44.c, gl_047110.c, and
bublbob2/src/bb_0BD78E.c, bb_01BA24.c, bb_01B7D2.c.
Kaiser Knuckle: A5 = 0x410000 (NOT 0x408000 as in the other games; Work RAM
0x400000-0x41FFFF), frame counter 0x40810E. The main loop at 0x000252 runs once
per frame; 0x000276 (jsr $75a) is a good per-frame injection hook.
Once kaiserkn/src has translations, prefer them as examples.

## Allowed commands (anything else is auto-denied in this headless run)

Only: `python3 kaiserkn/work/tools/{chk,pcrel,cases,bytes}.py ...`, `cat`,
`head`, `tail`, `grep`, `ls`, `sed`, `wc`. Never `python3 -c`. For ROM bytes
or tables use `python3 kaiserkn/work/tools/bytes.py ADDR LEN_HEX [longs|words]`.
If a command is denied, do not stop: continue with the allowed ones, and keep
going with the next function if one is impossible.

## Removing files

Never delete files under kaiserkn/work/ram (captures are the repo's tests), and
never use rm with wildcards or -r.
