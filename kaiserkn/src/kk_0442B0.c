/* ROM 0x0442B0: initialize object slot A6 with handler 0x0442E6 and region-indexed sprite/position words from 0x04429C..0x0442AF. */
#include "kk_auto.h"

int Kk_0442B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    int16_t d7s = (int16_t)(r->d[7] & 0xFFFFu);
    int16_t d0s;
    uint16_t d0w, d2w, d3w, d5w;

    wr32(m, a6, 0x000442E6u);                                      /* 0x0442B0 move.l #$442e6,(a6) */
    d0s = d7s;                                                     /* 0x0442B6 move.w d7,d0 */
    if (rd16(m, 0x001FFFFEu) != 1u) {                              /* 0x0442B8..0x0442C0 cmpi.w #1,$1ffffe.l ; beq.b $442c4 */
        d0s = (int16_t)(d0s + 2);                                  /* 0x0442C2 addq.w #2,d0 */
    }
    /* 0x0442C0 beq.b $442c4 taken (not counted: impossible, the region word of this ROM is 3) */

    d0w = rd16(m, 0x0004429Cu + (uint32_t)((int32_t)d0s * 2));     /* 0x0442C4 move.w $4429c(pc,d0.w*2),d0 */
    d2w = rd16(m, 0x000442A4u + (uint32_t)((int32_t)d7s * 2));     /* 0x0442C8 move.w $442a4(pc,d7.w*2),d2 */
    d3w = rd16(m, 0x000442A8u + (uint32_t)((int32_t)d7s * 2));     /* 0x0442CC move.w $442a8(pc,d7.w*2),d3 */
    d5w = rd16(m, 0x000442ACu + (uint32_t)((int32_t)d7s * 2));     /* 0x0442D0 move.w $442ac(pc,d7.w*2),d5 */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->d[5] = set_word(r->d[5], d5w);

    wr16(m, a6 + 0x06u, d0w);                                      /* 0x0442D4 movem.w d0/d2-d3/d5,$6(a6) */
    wr16(m, a6 + 0x08u, d2w);
    wr16(m, a6 + 0x0Au, d3w);
    wr16(m, a6 + 0x0Cu, d5w);
    wr16(m, a6 + 0x04u, 0u);                                       /* 0x0442DA clr.w $4(a6) */
    wr8(m, a6 + 0x10u, 0u);                                        /* 0x0442DE sf.b $10(a6) */
    r->a[7] += 4u;                                                 /* 0x0442E2 rts */
    return 0;
}
