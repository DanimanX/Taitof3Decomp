/* ROM 0x02D184: queue 0x32446 sprite entry into list at -0x1496(A5) */
#include "gl_auto.h"

int Gl_02D184(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 - 0x1496u);                /* 0x02D184 movea.l -$1496(a5), a1 */

    r->a[1] = a1;
    if (a1 >= 0x00407070u) {                            /* 0x02D188 cmpa.l #$407070, a1 ; bcc.b $2d1b6 */
        /* 0x02D1B6 (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a5 - 0x1492u,
         (uint16_t)(rd16(m, a5 - 0x1492u) + 1u));       /* 0x02D190 addq.w #$1, -$1492(a5) */
    r->d[0] -= rd32(m, a5 - 0x2968u);                   /* 0x02D194 sub.l -$2968(a5), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);        /* 0x02D198 asr.l #$8, d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);        /* 0x02D19A asr.l #$8, d1 */

    wr16(m, a1, 0u);                                    /* 0x02D19C clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, 0u);                                    /* 0x02D19E clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                     /* 0x02D1A0 move.w d3, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                     /* 0x02D1A2 move.w d0, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                     /* 0x02D1A4 move.w d1, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                     /* 0x02D1A6 move.w d5, (a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                               /* 0x02D1A8 move.l a0, (a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032446u);                           /* 0x02D1AA move.l #$32446, (a1)+ */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 - 0x1496u, a1);                          /* 0x02D1B0 move.l a1, -$1496(a5) */
    r->a[7] += 4u;                                      /* 0x02D1B4 rts */
    return 0;
}
