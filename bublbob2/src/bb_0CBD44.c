/* ROM 0x0CBD44: aim boss velocity (+0x68/+0x6C) at center (0xA0, 0x70),
 * advance state +0x67, and switch animation (+0x26/+0x2A = 0xCB214).
 * Stack fix: 0x0BDC16's movem.l d0-d4/a0-a2 save is written before the call. */
#include "bb_auto.h"

int Bb_0CBD44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d0w;
    uint32_t d1;

    wr8(m, a6, (uint8_t)(rd8(m, a6) | 4u));    /* 0x0CBD44 bset #2,(a6) */
    r->d[0] = 0u;                              /* 0x0CBD48 moveq #0,d0 */
    r->a[7] -= 4u; wr32(m, r->a[7], 0x00A00000u); /* 0x0CBD4A */
    r->a[7] -= 4u; wr32(m, r->a[7], 0x00700000u); /* 0x0CBD50 */
    r->a[7] -= 4u; wr32(m, r->a[7], rd32(m, a6 + 6u)); /* 0x0CBD56 */
    r->a[7] -= 4u; wr32(m, r->a[7], rd32(m, a6 + 0x0Au)); /* 0x0CBD5A */
    r->a[7] -= 2u; wr16(m, r->a[7], 0u);       /* 0x0CBD5E */
    r->a[7] -= 4u; wr32(m, r->a[7], 0u);       /* 0x0CBD62 */
    push_long(m, r, 0x000CBD6Eu);              /* 0x0CBD68 jsr 0x0BDC16 */
    wr32(m, r->a[7] - 32u, r->d[0]);           /* 0x0BDC16 movem.l d0-d4/a0-a2,-(a7) */
    wr32(m, r->a[7] - 28u, r->d[1]);
    wr32(m, r->a[7] - 24u, r->d[2]);
    wr32(m, r->a[7] - 20u, r->d[3]);
    wr32(m, r->a[7] - 16u, r->d[4]);
    wr32(m, r->a[7] - 12u, r->a[0]);
    wr32(m, r->a[7] -  8u, r->a[1]);
    wr32(m, r->a[7] -  4u, r->a[2]);
    if (Bb_0BDC16(m, r) < 0)
        return -1;
    d0w = rd16(m, r->a[7] + 4u);               /* 0x0CBD6E move.w 4(a7),d0 */
    d1 = rd32(m, r->a[7]);                     /* 0x0CBD72 move.l (a7),d1 */
    r->a[7] += 0x16u;                          /* 0x0CBD74 adda.w #$16,a7 */
    d0w = (uint16_t)((d0w >> 8) & 0xFFu);      /* 0x0CBD78-0x0CBD7A */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    r->d[1] = d1;

    r->a[7] -= 2u; wr16(m, r->a[7], d0w);      /* 0x0CBD7E */
    r->a[7] -= 2u; wr16(m, r->a[7], 0x0020u);  /* 0x0CBD80 */
    r->a[7] -= 4u; wr32(m, r->a[7], 0u);       /* 0x0CBD84 */
    r->a[7] -= 4u; wr32(m, r->a[7], 0u);       /* 0x0CBD8A */
    push_long(m, r, 0x000CBD96u);              /* 0x0CBD90 jsr 0x0BDD3E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    wr32(m, a6 + 0x68u, rd32(m, r->a[7] + 4u)); /* 0x0CBD96 */
    wr32(m, a6 + 0x6Cu, rd32(m, r->a[7]));     /* 0x0CBD9C */
    r->a[7] += 0x0Cu;                          /* 0x0CBDA0 adda.w #$c,a7 */
    wr8(m, a6 + 0x67u, (uint8_t)(rd8(m, a6 + 0x67u) + 1u)); /* 0x0CBDA4 */
    wr32(m, a6 + 0x26u, 0x000CB214u);          /* 0x0CBDA8 */
    wr32(m, a6 + 0x2Au, 0x000CB214u);          /* 0x0CBDB0 */
    wr16(m, a6 + 0x2Eu, 0u);                   /* 0x0CBDB8 */
    r->a[7] += 4u;                             /* 0x0CBDBC rts */
    return 0;
}
