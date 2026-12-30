/* ROM 0x097A9A: enqueue entry at (a0 + (int16_t)(d0<<2)) with arg2=(d2<<6)+(d3<<2) and arg3=d1.w via Pb_002DC2, preserving D0-D3/A0. */
#include "pb_auto.h"

int Pb_097A9A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d0_w, d1_w, d2_w, d3_w;
    uint32_t d2_l, a0;

    r->a[7] = sp - 20u;                            /* 0x097A9A movem.l d0-d3/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->a[0]);

    d2_w = (uint16_t)((uint16_t)r->d[2] << 6);     /* 0x097A9E lsl.w #$6,d2 */
    d3_w = (uint16_t)((uint16_t)r->d[3] << 2);     /* 0x097AA0 lsl.w #$2,d3 */
    d2_w = (uint16_t)(d2_w + d3_w);                /* 0x097AA2 add.w d3,d2 */
    /* 0x097AA4 andi.w #$ffff,d2 (no-op on value) */
    d2_l = set_word(r->d[2], d2_w);
    r->d[2] = d2_l;
    r->d[3] = set_word(r->d[3], d3_w);

    d0_w = (uint16_t)((uint16_t)r->d[0] << 2);     /* 0x097AA8 lsl.w #$2,d0 */
    r->d[0] = set_word(r->d[0], d0_w);
    a0 = r->a[0] + (uint32_t)(int32_t)(int16_t)d0_w; /* 0x097AAA adda.w d0,a0 */
    r->a[0] = a0;

    d1_w = (uint16_t)r->d[1];
    push_word(m, r, d1_w);                         /* 0x097AAC move.w d1,-(a7) */
    push_word(m, r, 0u);                           /* 0x097AAE clr.w -(a7) */
    push_long(m, r, d2_l);                         /* 0x097AB0 move.l d2,-(a7) */
    push_long(m, r, a0);                           /* 0x097AB2 move.l a0,-(a7) */
    push_long(m, r, 0x00097ABAu);                  /* 0x097AB4 jsr $2dc2.l */
    Pb_002DC2(m, r);
    r->a[7] += 12u;                                /* 0x097ABA lea.l $c(a7),a7 */

    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x097ABE movem.l (a7)+,d0-d3/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                             /* 0x097AC2 rts */
    return 0;
}
