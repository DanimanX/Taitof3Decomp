/* ROM 0x01C010: jump-table handler of the enemy physics routine 0x01BEAC —
 * add the per-frame velocity D0 to the 32-bit X position at A6+6, then run
 * the shared epilogue at 0x01C032: if the object's "again" bit 5 of A6+1 is
 * set the enclosing loop repeats (0x01BECA), otherwise d0-d2/a0/a4/a6 are
 * restored from the frame whose movem is on the stack. */
#include "bb_auto.h"

int Bb_01C010(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = r->a[6];

    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[0]); /* 0x01C010 add.l d0,$6(a6) */
    /* 0x01C014 bra.b $1c032 */
    if ((rd8(m, a6 + 1u) & 0x20u) != 0u) {        /* 0x01C032 btst.b #$5,$1(a6) */
        /* 0x01C038 bne.w $1beca: resume the enclosing 0x01BEAC loop; not
         * part of this entry and not reached by the capture. */
        return -1;
    }
    r->d[0] = rd32(m, sp + 0u);                   /* 0x01C03C movem.l (a7)+,d0-d2/a0/a4/a6 */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->a[0] = rd32(m, sp + 12u);
    r->a[4] = rd32(m, sp + 16u);
    r->a[6] = rd32(m, sp + 20u);
    r->a[7] = sp + 24u;                           /* 0x01C040 rts (capture exits here) */
    return 0;
}
