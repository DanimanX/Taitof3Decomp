/* ROM 0x02D904: queue 0x32652 sprite entry into list at -0x0084(A5) */
#include "gl_auto.h"

int Gl_02D904(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 - 0x0084u);                /* 0x02D904 movea.l -$84(a5), a1 */

    r->a[1] = a1;
    if (a1 >= 0x00408982u) {                            /* 0x02D908 cmpa.l #$408982, a1 ; bcc.b $2d936 */
        /* 0x02D936 (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a5 - 0x0080u,
         (uint16_t)(rd16(m, a5 - 0x0080u) + 1u));       /* 0x02D910 addq.w #$1, -$80(a5) */
    r->d[0] -= rd32(m, a5 - 0x2968u);                   /* 0x02D914 sub.l -$2968(a5), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);        /* 0x02D918 asr.l #$8, d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);        /* 0x02D91A asr.l #$8, d1 */

    wr16(m, a1, 0u);                                    /* 0x02D91C clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, 0u);                                    /* 0x02D91E clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                     /* 0x02D920 move.w d3, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                     /* 0x02D922 move.w d0, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                     /* 0x02D924 move.w d1, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                     /* 0x02D926 move.w d5, (a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                               /* 0x02D928 move.l a0, (a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032652u);                           /* 0x02D92A move.l #$32652, (a1)+ */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 - 0x0084u, a1);                          /* 0x02D930 move.l a1, -$84(a5) */
    r->a[7] += 4u;                                      /* 0x02D934 rts */
    return 0;
}
