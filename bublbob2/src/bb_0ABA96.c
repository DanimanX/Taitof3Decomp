/* ROM 0x0ABA96: configure spawned item A4 as state 0x15 (palette 0xDA if A5+0x6CF1
 * >= 1), hit box 0x1717, timer 0x384, value 5, and assign sprite/animation via
 * 0x0ABBA6 (calls 0x0ABE70 -> 0x0431AE if A3[d0*8] != 0, else sprite d2). */
#include "bb_auto.h"

/* 0x0ABE70 (no capture reaches it yet, not counted) */
static void h_0ABE70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t d2 = (int16_t)(uint16_t)r->d[2];

    wr32(m, a4 + 0x38u, rd32(m, 0x000AA418u + (int32_t)d2 * 4)); /* 0x0ABE70 */
    wr16(m, a4 + 0x3Eu, 0xFFFFu);              /* 0x0ABE78 */
    wr16(m, a4 + 0x3Cu, 0u);                   /* 0x0ABE7E */
    wr8(m, a4 + 0x25u, (uint8_t)(rd8(m, a4 + 0x25u) | 0x08u)); /* 0x0ABE82 */
    r->a[7] -= 4u; wr32(m, r->a[7], a4);       /* 0x0ABE88 pea (a4) */
    push_long(m, r, 0x000ABE90u);              /* 0x0ABE8A jsr 0x0431AE */
    Bb_0431AE(m, r);
    r->a[7] += 4u;                             /* 0x0ABE90 */
    r->a[7] += 4u;                             /* 0x0ABE94 rts */
}

int Bb_0ABA96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a3 = r->a[3];
    int16_t d0 = (int16_t)(uint16_t)r->d[0];

    wr8(m, a4, (uint8_t)(rd8(m, a4) & ~0x04u)); /* 0x0ABA96 bclr #2,(a4) */
    if ((int8_t)rd8(m, a5 + 0x6CF1u) >= 1) {   /* 0x0ABA9A cmpi.b #1,$6cf1(a5) ; blt */
        wr8(m, a4, (uint8_t)(rd8(m, a4) | 0x04u)); /* 0x0ABAA2 bset #2,(a4) */
        wr8(m, a4 + 0x0Eu, 0xDAu);             /* 0x0ABAA6 */
    }
    wr8(m, a4 + 0x24u, 0x15u);                 /* 0x0ABAAC */
    wr16(m, a4 + 0x2Cu, 5u);                   /* 0x0ABAB2 */
    wr16(m, a4 + 0x18u, 0x1717u);              /* 0x0ABAB8 */
    wr16(m, a4 + 0x26u, 0x0384u);              /* 0x0ABABE */
    if (rd16(m, a3 + (int32_t)d0 * 8) != 0u) { /* 0x0ABBA6 tst.w (a3,d0.w*8) */
        push_long(m, r, 0x000ABBB0u);          /* 0x0ABBAC bsr.w 0x0ABE70 */
        h_0ABE70(m, r);
    } else {
        wr16(m, a4 + 4u, (uint16_t)r->d[2]);   /* 0x0ABBB2 */
    }
    r->a[7] += 4u;                             /* 0x0ABBB6 rts */
    return 0;
}
