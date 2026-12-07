/* ROM 0x02D844: queue 0x32542 sprite entry into list at -0x0A8A(A5) */
#include "gl_auto.h"

int Gl_02D844(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 - 0x0A8Au);                /* 0x02D844 movea.l -$a8a(a5), a1 */

    r->a[1] = a1;
    if (a1 >= 0x00407F7Cu) {                            /* 0x02D848 cmpa.l #$407f7c, a1 ; bcc.b $2d876 */
        /* 0x02D876 (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a5 - 0x0A86u,
         (uint16_t)(rd16(m, a5 - 0x0A86u) + 1u));       /* 0x02D850 addq.w #$1, -$a86(a5) */
    r->d[0] -= rd32(m, a5 - 0x2968u);                   /* 0x02D854 sub.l -$2968(a5), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);        /* 0x02D858 asr.l #$8, d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);        /* 0x02D85A asr.l #$8, d1 */

    wr16(m, a1, 0u);                                    /* 0x02D85C clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, 0u);                                    /* 0x02D85E clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                     /* 0x02D860 move.w d3, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                     /* 0x02D862 move.w d0, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                     /* 0x02D864 move.w d1, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                     /* 0x02D866 move.w d5, (a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                               /* 0x02D868 move.l a0, (a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032542u);                           /* 0x02D86A move.l #$32542, (a1)+ */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 - 0x0A8Au, a1);                          /* 0x02D870 move.l a1, -$a8a(a5) */
    r->a[7] += 4u;                                      /* 0x02D874 rts */
    return 0;
}
