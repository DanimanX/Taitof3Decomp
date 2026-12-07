/* ROM 0x02CF44: queue 0x32542 sprite entry into list at -0x199C(A5) */
#include "gl_auto.h"

int Gl_02CF44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 - 0x199Cu);                /* 0x02CF44 movea.l -$199c(a5), a1 */

    r->a[1] = a1;
    if (a1 >= 0x00406B6Au) {                            /* 0x02CF48 cmpa.l #$406b6a, a1 ; bcc.b $2cf76 */
        /* 0x02CF76 (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a5 - 0x1998u,
         (uint16_t)(rd16(m, a5 - 0x1998u) + 1u));       /* 0x02CF50 addq.w #$1, -$1998(a5) */
    r->d[0] -= rd32(m, a5 - 0x2968u);                   /* 0x02CF54 sub.l -$2968(a5), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);        /* 0x02CF58 asr.l #$8, d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);        /* 0x02CF5A asr.l #$8, d1 */

    wr16(m, a1, 0u);                                    /* 0x02CF5C clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, 0u);                                    /* 0x02CF5E clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                     /* 0x02CF60 move.w d3, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                     /* 0x02CF62 move.w d0, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                     /* 0x02CF64 move.w d1, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                     /* 0x02CF66 move.w d5, (a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                               /* 0x02CF68 move.l a0, (a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032542u);                           /* 0x02CF6A move.l #$32542, (a1)+ */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 - 0x199Cu, a1);                          /* 0x02CF70 move.l a1, -$199c(a5) */
    r->a[7] += 4u;                                      /* 0x02CF74 rts */
    return 0;
}
