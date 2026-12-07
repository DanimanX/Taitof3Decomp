/* ROM 0x02EA7C: queue projected entry with zeroed D4 and handler 0x032652 if depth D2 > 0 */
#include "gl_auto.h"

int Gl_02EA7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d6w;
    uint32_t a1;

    push_long(m, r, r->d[6]);                           /* 0x02EA7C move.l d6, -(a7) */
    d6w = rd16(m, a5 - 0x291Au);                        /* 0x02EA7E move.w -$291a(a5), d6 */
    if ((int16_t)d6w >= 0x7F || (int16_t)(uint16_t)r->d[2] <= 0) { /* 0x02EA82..0x02EA8C, 0x02EAC2 (no capture reaches it yet, not counted) */
        r->d[6] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    d6w = (uint16_t)(d6w + 1u);                         /* 0x02EA8E addq.w #$1, d6 */
    wr16(m, a5 - 0x291Au, d6w);                         /* 0x02EA90 move.w d6, -$291a(a5) */

    a1 = rd32(m, a5 - 0x2918u);                         /* 0x02EA94 movea.l -$2918(a5), a1 */
    wr16(m, a1, d6w);                                   /* 0x02EA98 move.w d6, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[2]);                     /* 0x02EA9A move.w d2, (a1)+ */
    a1 += 2u;
    wr32(m, a5 - 0x2918u, a1);                          /* 0x02EA9C move.l a1, -$2918(a5) */

    a1 = rd32(m, a5 - 0x2914u);                         /* 0x02EAA0 movea.l -$2914(a5), a1 */
    wr16(m, a1, 0u);                                    /* 0x02EAA4 clr.w (a1)+ */
    a1 += 2u;
    r->d[4] = 0u;                                       /* 0x02EAA6 moveq #$0, d4 */
    wr16(m, a1, 0u);                                    /* 0x02EAA8 move.w d4, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                     /* 0x02EAAA move.w d3, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                     /* 0x02EAAC move.w d0, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                     /* 0x02EAAE move.w d1, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                     /* 0x02EAB0 move.w d5, (a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                               /* 0x02EAB2 move.l a0, (a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032652u);                           /* 0x02EAB4 move.l #$32652, (a1)+ */
    a1 += 4u;

    r->a[1] = a1;
    wr32(m, a5 - 0x2914u, a1);                          /* 0x02EABA move.l a1, -$2914(a5) */
    r->d[6] = rd32(m, r->a[7]);                         /* 0x02EABE move.l (a7)+, d6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x02EAC0 rts */
    return 0;
}
