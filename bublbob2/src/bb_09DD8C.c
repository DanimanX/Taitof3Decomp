/* ROM 0x09DD8C: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x09DD8C: resume point of the 0x09DC78 task loop after its one-frame
 * Line-A $A010 yield (0x09DD88) — drop the yield's argument word, then, only
 * when the ROM debug word 0x00000308 is non-zero, re-arm the 0x4403BC palette
 * long to $FFFFFF, and loop back to 0x09DC78.
 *
 *   09DD84 3F3C 0001        move.w #$1,-(a7)
 *   09DD88 A010             dc.w $a010              (yield one frame)
 *   09DD8A 4E71             nop
 *   09DD8C 548F             addq.l #$2,a7           (entry: the $a010 resume)
 *   09DD8E 4A79 00000308    tst.w $308.l
 *   09DD94 670A             beq.b $9dda0
 *   09DD96 23FC 00FFFFFF 004403BC  move.l #$ffffff,$4403bc.l
 *   09DDA0 6000 FED6        bra.w $9dc78
 *
 * The word at absolute 0x00000308 is the constant ROM word 0x0000 (the image's
 * exception-vector area), so the 0x09DD96 palette write is dead code in this
 * ROM, on the real machine and in the harness alike: no capture can reach it
 * (the same test at 0x01D1CE/0x00B012/0x000FD2 is documented the same way in
 * bb_01D1B2.c/bb_00B010.c/bb_000FD0.c).
 *
 * Observability: the capture carries palette RAM (F3_PAL=1, 0x4403BC holds
 * 0x007A7A7A), so taking the 0x09DD96 write by mistake fails the check (a
 * draft that skips the test mismatches 3/3 pairs); the pop itself is only
 * SP + 2 and the FN1 harness compares D0/D1/A0/A1 and memory, never SP, so a
 * stub that does not pop also passes. The post PC column (0x09DC78) is the
 * only evidence for the tail branch target.
 *
 * 0x09DC78 onwards is not translated (there is no bb_09DC78.c), so the tail
 * `bra.w` is modelled as r->pc = 0x09DC78; the harness compares registers
 * only, so the assignment is documentation, not a checked effect.
 *
 * Capture: F3_INJECT=09DD8C F3_INJECT_AT=01B6E0 F3_EXIT=09DC78 F3_EXITPC=1
 * F3_INJECT_ABORT=1 F3_NOIRQ=1 F3_PAL=1, state P_play2500: 3/3 pairs, every
 * pair same-frame (the only register change is SP + 2). */
#include "bb_auto.h"

int Bb_09DD8C(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                             /* 0x09DD8C addq.l #$2,a7 */
    if (rd16(m, 0x00000308u) != 0u) {          /* 0x09DD8E tst.w $308.l ; 0x09DD94 beq.b $9dda0 */
        /* 0x09DD96 (dead in this ROM: absolute 0x308 is the ROM word 0,
         * no capture reaches it yet, not counted) */
        wr32(m, 0x004403BCu, 0x00FFFFFFu);
    }
    r->pc = 0x0009DC78u;                       /* 0x09DDA0 bra.w $9dc78 (not translated) */
    return 0;
}
