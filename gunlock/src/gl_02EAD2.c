/* ROM 0x02EAD2: queue projected entry with D4 and handler 0x032686 if depth D2 > 0 */
#include "gl_auto.h"

int Gl_02EAD2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d6w;
    uint32_t a1;

    push_long(m, r, r->d[6]);                           /* 0x02EAD2 move.l d6, -(a7) */
    d6w = rd16(m, a5 - 0x291Au);                        /* 0x02EAD4 move.w -$291a(a5), d6 */
    if ((int16_t)d6w >= 0x7F || (int16_t)(uint16_t)r->d[2] <= 0) { /* 0x02EAD8..0x02EAE2, 0x02EB16 (no capture reaches it yet, not counted) */
        r->d[6] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    d6w = (uint16_t)(d6w + 1u);                         /* 0x02EAE4 addq.w #$1, d6 */
    wr16(m, a5 - 0x291Au, d6w);                         /* 0x02EAE6 move.w d6, -$291a(a5) */

    a1 = rd32(m, a5 - 0x2918u);                         /* 0x02EAEA movea.l -$2918(a5), a1 */
    wr16(m, a1, d6w);                                   /* 0x02EAEE move.w d6, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[2]);                     /* 0x02EAF0 move.w d2, (a1)+ */
    a1 += 2u;
    wr32(m, a5 - 0x2918u, a1);                          /* 0x02EAF2 move.l a1, -$2918(a5) */

    a1 = rd32(m, a5 - 0x2914u);                         /* 0x02EAF6 movea.l -$2914(a5), a1 */
    wr16(m, a1, 0u);                                    /* 0x02EAFA clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[4]);                     /* 0x02EAFC move.w d4, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                     /* 0x02EAFE move.w d3, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                     /* 0x02EB00 move.w d0, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                     /* 0x02EB02 move.w d1, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                     /* 0x02EB04 move.w d5, (a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                               /* 0x02EB06 move.l a0, (a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032686u);                           /* 0x02EB08 move.l #$32686, (a1)+ */
    a1 += 4u;

    r->a[1] = a1;
    wr32(m, a5 - 0x2914u, a1);                          /* 0x02EB0E move.l a1, -$2914(a5) */
    r->d[6] = rd32(m, r->a[7]);                         /* 0x02EB12 move.l (a7)+, d6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x02EB14 rts */
    return 0;
}
