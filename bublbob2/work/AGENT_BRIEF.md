# Brief: translating bublbob2 (Bubble Bobble II, Taito F3, 68EC020) routines to C

Work in /mnt/DISK01/PROCESOS/Taitof3Decomp. Do NOT run git, do NOT edit
anything under bublbob2/src, bublbob2/tests, scripts/ or src/. Do NOT run
`check_ea.py accept`. Only write drafts in `bublbob2/work/drafts/agy/` and
run the check command below. Report at the end, per address: the RESULT line
and anything unclear.

## Per function ADDR (6 hex digits, e.g. 0AB9D8)

1. Disassemble (size in hex from bublbob2/work/functions.tsv column 2, decimal):
   `python3 bublbob2/work/tools/pcrel.py ADDR <size_hex>`
   Also `python3 bublbob2/work/tools/chk.py listing ADDR` shows captured
   register pairs (pre/post) for the function.
2. Write `bublbob2/work/drafts/agy/bb_ADDR.c` defining
   `int Bb_ADDR(const f3mem_t *m, f3regs_t *r)` (see examples below).
3. Check: `python3 bublbob2/work/tools/chk.py check ADDR bublbob2/work/drafts/agy/bb_ADDR.c` (look at the last lines)
   Goal: `RESULT ADDR: (n, n, 0) BIT-EXACT`. Earlier lines show the
   first differing registers/bytes per pair. Iterate until bit-exact.
4. Which branches the captures actually reach:
   `python3 bublbob2/work/tools/cases.py ADDR draft.c "<C expr>" "<exact line of the draft to insert before>"`
   Sub-routines/branches never reached must not carry a `ROM 0x` comment;
   write `0xADDR (no capture reaches it yet, not counted)` instead.

## Conventions

- Memory: rd8/rd16/rd32(m, addr), wr8/wr16/wr32(m, addr, v); registers r->d[0..7],
  r->a[0..7] (a[7] = SP). On entry SP points at the return address; stack args
  start at SP+4. Finish with `r->a[7] += 4u; return 0;` (the rts).
- Every register the routine changes must end with the exact value (word ops
  keep the high word: `r->d[0] = (r->d[0] & 0xFFFF0000u) | w;`; moveq/bfextu set
  the whole long; dbra counters end at 0xFFFF in the low word).
- movem saves/restores: restore saved values at the end. The harness ignores
  the stack window [SP-0x100, SP), so pushes below SP need not be exact, but
  pushes that a callee reads as arguments must be written.
- Calling another routine: `push_long(m, r, <return address>); Bb_XXXXXX(m, r);`
  then pop args (`r->a[7] += n`). Only call functions declared in
  bublbob2/src/bb_auto.h (already translated). If a needed callee is not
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

bublbob2/src/bb_0BD78E.c, bb_01BA24.c, bb_0C101A.c, bb_01B7D2.c, bb_0150E4.c.
Object layout hints: enemies 16 x 0x80 at A5-0x3EB8, players 2 x 0x80 at
A5-0x36B8 (state bytes A5-0x3280+p), bubbles 24 x 0x40 at A5-0x66B8,
effects 44 at A5-0x60B8, items 72 at A5-0x55B8; object +6/+0xA = x/y
16.16, +0x1A/+0x1E previous x/y, block map 36 columns at A5-0xB22.

## Allowed commands (anything else is auto-denied in this headless run)

Only: `python3 bublbob2/work/tools/{chk,pcrel,cases,bytes}.py ...`, `cat`,
`head`, `tail`, `grep`, `ls`, `sed`, `wc`. Never `python3 -c`. For ROM bytes
or tables use `python3 bublbob2/work/tools/bytes.py ADDR LEN_HEX [longs|words]`.
If a command is denied, do not stop: continue with the allowed ones, and keep
going with the next function if one is impossible.
