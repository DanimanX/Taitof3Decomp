/* ROM 0x0060DE: 2-digit HUD counter case of the dispatcher 0x00606A (selector
 * 5/6). d0 picks the record buffer from the long table 0x00610C (scale 4);
 * the colour word SP+0x12 is stored into four records of that buffer
 * (-0xC, -2, +8, +0x12) and the counter word SP+0x14 is rendered as two digit
 * records through 0x0062D4 with the glyph table 0x006234.
 * Entered by a jump from 0x00606A, so the 12 bytes the trailing movem pops
 * (saved d0-d1/a0 of the dispatcher) sit at the entry SP; the rts pops SP+0xC. */
#include "bb_auto.h"

int Bb_0060DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t cw;

    a0 = rd32(m, 0x0000610Cu + 4u * r->d[0]);          /* 0x0060DE movea.l $610c(pc,d0.l*4),a0 */
    cw = rd16(m, sp + 0x12u);                          /* 0x0060E2 move.w $12(a7) */
    wr16(m, a0 - 0x0Cu, cw);                           /* 0x0060E2 */
    wr16(m, a0 - 0x02u, cw);                           /* 0x0060E8 */
    wr16(m, a0 + 0x08u, cw);                           /* 0x0060EE */
    wr16(m, a0 + 0x12u, cw);                           /* 0x0060F4 */

    r->d[1] = (uint16_t)rd16(m, sp + 0x14u);           /* 0x0060FA moveq #0,d1 ; move.w $14(a7),d1 */

    r->a[7] -= 4u; wr32(m, r->a[7], a0);               /* 0x006100 pea.l (a0) */
    r->a[7] -= 4u; wr32(m, r->a[7], 0x00006234u);      /* 0x006102 move.l #$6234,-(a7) */
    r->a[7] -= 2u; wr16(m, r->a[7], 2u);               /* 0x006108 move.w #2,-(a7) */
    r->a[7] -= 4u; wr32(m, r->a[7], r->d[1]);          /* 0x00610C move.l d1,-(a7) */
    r->a[7] -= 2u; wr16(m, r->a[7], 0u);               /* 0x00610E move.w #0,-(a7) */
    push_long(m, r, 0x00006116u);                      /* 0x006112 bsr.w 0x0062D4 */
    Bb_0062D4_draw(m, r);
    r->a[7] += 16u;                                    /* 0x006116 adda.w #$10,a7 */

    r->d[0] = rd32(m, sp + 0u);                        /* 0x00611A movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, sp + 4u);
    r->a[0] = rd32(m, sp + 8u);
    r->a[7] = sp + 0x0Cu;                              /* 0x00611E rts */
    return 0;
}
