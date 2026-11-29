/* ROM 0x004610: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x004610: a two-byte thunk, `bra.b 0x461A`, into the shared bare `rts`
 * at 0x461A (Ghidra: thunk_FUN_0000461a, size 2). It is the D0 == 2 arm of the
 * rectangle-classify query that starts at 0x0045E2:
 *
 *   0045E2  move.w $46(A4),D0 ; move.w $4A(A4),D1
 *   0045EA  tst.w $AC(A4) ; beq -> 0045F4      (+0xAC flip word picks the edge)
 *   0045F0  addq.w #8,D0 ; bra 0045F8          0045F4 addi.w #-8,D0
 *   0045F8  jsr 0x0BD546                       Rect probe: 7000/7001/7002
 *   0045FE  blt.w 004612                       (negative -> 004612: D0 = -1)
 *   004602  beq.w 004618                       (0 = free -> 004618: clr.w D0)
 *   004606  cmpi.w #2,D0
 *   00460A  beq.b 004610        -> THIS ARM (probe answered 2: inner rectangle)
 *   00460C  bra.w 00461A        (1: outer rectangle only, keeps D0 = 1)
 *   004610  bra.b 00461A
 *   004612  move.w #-1,D0 ; bra 00461A
 *   004618  clr.w D0
 *   00461A  rts
 *
 * 0x0BD546 exits with `movem.l (SP)+,D2/A1 ; moveq #2,D0 ; rts` (0x0BD59E)
 * when the point is inside the second rectangle, so D0 is already 2 and every
 * other register is restored. The two instructions in this function therefore
 * change NOTHING observable except the return-address pop: no register, no Work
 * RAM, sprite or gfx byte. The caller then falls through its own rts with D0=2.
 *
 * It has exactly one code reference: the beq.b at 0x460A (a decode from every
 * even ROM offset finds no other branch/jump/pea/lea/jsr naming 0x004610, and
 * 0x4610 is not any jsr/bsr operand). The longs 0x00004610 at ROM 0x44572 and
 * 0x44622 sit in the data block at 0x44300-0x44700 whose entries are 0x000045xx
 * values (0x45C0, 0x45C1, 0x45C2, 0x45C3, 0x45B5, 0x4603, 0x460D ...), several
 * of which fall in the MIDDLE of the 0x45B2-0x45E2 instructions; it is a data
 * table, not a pointer table, so the value is not a second entry point.
 *
 * Note for the verifier: because the body's whole effect is the pop, this
 * translation is operationally identical to check_ea.py's empty stub
 * (`r->a[7] += 4u`), so null_passes() is true and no input can change that --
 * same limitation as recipe 000400 (the two-byte `rte`). */
#include "ea_auto.h"

int Ea_004610(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];     /* entry SP = return address pushed by the caller */

    (void)m;
    r->a[7] = sp + 4u;         /* 0x004610 bra.b 0x461A ; 0x00461A rts pops the PC */
    return 0;
}
