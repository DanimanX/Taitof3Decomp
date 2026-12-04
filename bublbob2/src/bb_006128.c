/* ROM 0x006128: two 2-digit HUD counters (dispatcher 0x00606A case 7).
 * The colour word SP+0x16 goes into the two long fields A5-0x2D6C / A5-0x2D62
 * and the counter word SP+0x18 is rendered as two digit records at 0x0040528C
 * (glyph table 0x00625C); then the colour word SP+0x12 goes into A5-0x2D58 /
 * A5-0x2D4E and SP+0x14 is rendered at 0x004052A0 with the same glyph table.
 * Entered by a jump from 0x00606A, so the 12 bytes the trailing movem pops
 * (the dispatcher's saved d0-d1/a0) sit at the entry SP. */
#include "bb_auto.h"

int Bb_006128(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t cw;

    cw = rd16(m, sp + 0x16u);                          /* 0x006128 move.w $16(a7) */
    wr16(m, a5 - 0x2D6Cu, cw);                         /* 0x006128 */
    wr16(m, a5 - 0x2D62u, cw);                         /* 0x00612E */

    r->d[1] = (uint16_t)rd16(m, sp + 0x18u);           /* 0x006134 moveq #0,d1 ; move.w $18(a7),d1 */
    r->a[7] -= 4u; wr32(m, r->a[7], 0x0040528Cu);      /* 0x00613A move.l #$40528c,-(a7) */
    r->a[7] -= 4u; wr32(m, r->a[7], 0x0000625Cu);      /* 0x006140 move.l #$625c,-(a7) */
    r->a[7] -= 2u; wr16(m, r->a[7], 2u);               /* 0x006146 move.w #2,-(a7) */
    r->a[7] -= 4u; wr32(m, r->a[7], r->d[1]);          /* 0x00614A move.l d1,-(a7) */
    r->a[7] -= 2u; wr16(m, r->a[7], 0u);               /* 0x00614C move.w #0,-(a7) */
    push_long(m, r, 0x00006154u);                      /* 0x006150 bsr.w 0x0062D4 */
    Bb_0062D4_draw(m, r);
    r->a[7] += 16u;                                    /* 0x006154 adda.w #$10,a7 */

    cw = rd16(m, sp + 0x12u);                          /* 0x006158 move.w $12(a7) */
    wr16(m, a5 - 0x2D58u, cw);                         /* 0x006158 */
    wr16(m, a5 - 0x2D4Eu, cw);                         /* 0x00615E */

    r->d[1] = (uint16_t)rd16(m, sp + 0x14u);           /* 0x006164 moveq #0,d1 ; move.w $14(a7),d1 */
    r->a[7] -= 4u; wr32(m, r->a[7], 0x004052A0u);      /* 0x00616A move.l #$4052a0,-(a7) */
    r->a[7] -= 4u; wr32(m, r->a[7], 0x0000625Cu);      /* 0x006170 move.l #$625c,-(a7) */
    r->a[7] -= 2u; wr16(m, r->a[7], 2u);               /* 0x006176 move.w #2,-(a7) */
    r->a[7] -= 4u; wr32(m, r->a[7], r->d[1]);          /* 0x00617A move.l d1,-(a7) */
    r->a[7] -= 2u; wr16(m, r->a[7], 0u);               /* 0x00617C move.w #0,-(a7) */
    push_long(m, r, 0x00006184u);                      /* 0x006180 bsr.w 0x0062D4 */
    Bb_0062D4_draw(m, r);
    r->a[7] += 16u;                                    /* 0x006184 adda.w #$10,a7 */

    r->d[0] = rd32(m, sp + 0u);                        /* 0x006188 movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, sp + 4u);
    r->a[0] = rd32(m, sp + 8u);
    r->a[7] = sp + 0x0Cu;                              /* 0x00618C rts */
    return 0;
}
