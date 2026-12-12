# Brief: translating gunlock (Rayforce, Taito F3, 68EC020) routines to C

Work in /mnt/DISK01/PROCESOS/Taitof3Decomp. Do NOT run git, do NOT edit
anything under gunlock/src, gunlock/tests, bublbob2/, scripts/ or src/. Do NOT run
`check_ea.py accept`. Only write drafts in `gunlock/work/drafts/agy/` and
run the check command below. Report at the end, per address: the RESULT line
and anything unclear.

## Per function ADDR (6 hex digits, e.g. 0AB9D8)

1. Disassemble (size in hex from gunlock/work/functions.tsv column 2, decimal):
   `python3 gunlock/work/tools/pcrel.py ADDR <size_hex>`
   Also `python3 gunlock/work/tools/chk.py listing ADDR` shows captured
   register pairs (pre/post) for the function.
2. Write `gunlock/work/drafts/agy/gl_ADDR.c` defining
   `int Gl_ADDR(const f3mem_t *m, f3regs_t *r)` (see examples below).
3. Check: `python3 gunlock/work/tools/chk.py check ADDR gunlock/work/drafts/agy/gl_ADDR.c` (look at the last lines)
   Goal: `RESULT ADDR: (n, n, 0) BIT-EXACT`. Earlier lines show the
   first differing registers/bytes per pair. Iterate until bit-exact.
4. Which branches the captures actually reach:
   `python3 gunlock/work/tools/cases.py ADDR draft.c "<C expr>" "<exact line of the draft to insert before>"`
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
- Calling another routine: `push_long(m, r, <return address>); Gl_XXXXXX(m, r);`
  then pop args (`r->a[7] += n`). Only call functions declared in
  gunlock/src/gl_auto.h (already translated). If a needed callee is not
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
bublbob2/src/bb_0BD78E.c, bb_01BA24.c, bb_0C101A.c, bb_01B7D2.c, bb_0150E4.c.
Rayforce: A5 = 0x408000 (Work RAM 0x400000-0x41FFFF), frame counter 0x402260.
Once gunlock/src has translations, prefer them as examples.

## Allowed commands (anything else is auto-denied in this headless run)

Only: `python3 gunlock/work/tools/{chk,pcrel,cases,bytes}.py ...`, `cat`,
`head`, `tail`, `grep`, `ls`, `sed`, `wc`. Never `python3 -c`. For ROM bytes
or tables use `python3 gunlock/work/tools/bytes.py ADDR LEN_HEX [longs|words]`.
If a command is denied, do not stop: continue with the allowed ones, and keep
going with the next function if one is impossible.

## Translate the whole span

A routine counts as decompiled for its whole functions.tsv size, so translate
every instruction in that range, not only the paths the capture reaches.
Check with `python3 gunlock/work/tools/span_cov.py ADDR draft.c` (wants 100%:
one /* 0xADDR */ comment per instruction, a 0xA..0xB range for repeated
blocks, /* DATA 0xA-0xB: why */ for inline strings/tables inside the range).

## Notes on the last routines (2026-12-12)

- 065090: bytes 0x065090-0x0650AF are a byte table (lea $65090(pc),a0 at
  0x064C80, read with move.b (a0,d5.w)); real code starts at 0x0650B0.
  095686: word table 0x095686-0x0956AF, code from 0x0956B0 (tst.w -$5ce4(a5)).
  04F7D4: long table (lea $4f7d4(pc),a0 ; move.l (a0,d0.w),$68(a4) at 0x04F55C)
  followed by code. Translate the code part, mark the table /* DATA 0x..-0x..: why */.
- 01FF86 is data (now in gunlock/work/not_code.tsv). 020000 starts with the same
  records (200D 63xx 00A8 ...) but 0x0201D6 is code: 0x0202F4 does bra.w $201d6.
  Find where the code starts in the span, translate it, mark the records as DATA.
- 000AAC is the level-2 IRQ handler (vector 0x68): strong capture in
  gunlock/work/ram/fn_000AAC (exits at its two rte, 0x000BB0 and 0x000C12, PC/SR columns).
- 00426A now has a strong injected capture (20 pairs).
