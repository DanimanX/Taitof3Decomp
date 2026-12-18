/* ROM 0x05E04C: compute 4*sin(D0.b) into A5+0x67B6 and 4*cos(D0.b) into A5+0x67B2, preserving D0-D5/A0-A4. */
#include "kk_auto.h"

int Kk_05E04C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, d1;

    r->a[7] = sp - 44u;                                            /* 0x05E04C movem.l d0-d5/a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->a[0]);
    wr32(m, r->a[7] + 28u, r->a[1]);
    wr32(m, r->a[7] + 32u, r->a[2]);
    wr32(m, r->a[7] + 36u, r->a[3]);
    wr32(m, r->a[7] + 40u, r->a[4]);

    d0 = set_word(r->d[0], (uint16_t)(r->d[0] & 0x00FFu));         /* 0x05E050 andi.w #$ff, d0 */
    d1 = set_word(r->d[1], (uint16_t)d0);                          /* 0x05E054 move.w d0, d1 */
    r->d[0] = d0;
    r->d[1] = d1;

    push_long(m, r, 0x0005E05Cu);                                  /* 0x05E056 jsr $6fc8e.l */
    if (Kk_06FC8E(m, r) < 0) {
        return -1;
    }
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];            /* 0x05E05C ext.l d0 */
    d0 <<= 2;                                                      /* 0x05E05E lsl.l #$2, d0 */
    r->d[0] = d0;
    wr32(m, a5 + 0x67B6u, d0);                                     /* 0x05E060 move.l d0, $67b6(a5) */

    r->d[0] = r->d[1];                                             /* 0x05E064 move.l d1, d0 */
    push_long(m, r, 0x0005E06Cu);                                  /* 0x05E066 jsr $6fc8a.l */
    if (Kk_06FC8A(m, r) < 0) {
        return -1;
    }
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];            /* 0x05E06C ext.l d0 */
    d0 <<= 2;                                                      /* 0x05E06E lsl.l #$2, d0 */
    r->d[0] = d0;
    wr32(m, a5 + 0x67B2u, d0);                                     /* 0x05E070 move.l d0, $67b2(a5) */

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x05E074 movem.l (a7)+, d0-d5/a0-a4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[1] = rd32(m, r->a[7] + 28u);
    r->a[2] = rd32(m, r->a[7] + 32u);
    r->a[3] = rd32(m, r->a[7] + 36u);
    r->a[4] = rd32(m, r->a[7] + 40u);
    r->a[7] = sp + 4u;                                             /* 0x05E078 rts */
    return 0;
}
