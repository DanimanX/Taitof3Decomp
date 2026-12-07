/* ROM 0x02DA84: queue 0x32446 sprite entry into list at -0x0084(A5) */
#include "gl_auto.h"

int Gl_02DA84(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 - 0x0084u);                /* 0x02DA84 movea.l -$84(a5), a1 */

    r->a[1] = a1;
    if (a1 >= 0x00408982u) {                            /* 0x02DA88 cmpa.l #$408982, a1 ; bcc.b $2dab6 */
        /* 0x02DAB6 (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a5 - 0x0080u,
         (uint16_t)(rd16(m, a5 - 0x0080u) + 1u));       /* 0x02DA90 addq.w #$1, -$80(a5) */
    r->d[0] -= rd32(m, a5 - 0x2968u);                   /* 0x02DA94 sub.l -$2968(a5), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);        /* 0x02DA98 asr.l #$8, d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);        /* 0x02DA9A asr.l #$8, d1 */

    wr16(m, a1, 0u);                                    /* 0x02DA9C clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, 0u);                                    /* 0x02DA9E clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                     /* 0x02DAA0 move.w d3, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                     /* 0x02DAA2 move.w d0, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                     /* 0x02DAA4 move.w d1, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                     /* 0x02DAA6 move.w d5, (a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                               /* 0x02DAA8 move.l a0, (a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032446u);                           /* 0x02DAAA move.l #$32446, (a1)+ */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 - 0x0084u, a1);                          /* 0x02DAB0 move.l a1, -$84(a5) */
    r->a[7] += 4u;                                      /* 0x02DAB4 rts */
    return 0;
}
