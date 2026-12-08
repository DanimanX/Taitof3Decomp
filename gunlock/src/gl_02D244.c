/* ROM 0x02D244: append one record to the ring buffer at A5-0x1496 (limit
 * 0x407070): count++, X=(D0-A5-0x2968)>>8, Y=D1>>8, then word 0, word 0,
 * D3, X, Y, D5, A0 and 0x32542. If the buffer is full, return 0x7FF/0x7FF
 * in D0/D1 and 0xFFFF in D2 instead. */
#include "gl_auto.h"

int Gl_02D244(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t x, y;

    a1 = rd32(m, a5 - 0x1496u);                    /* 0x02D244 movea.l -$1496(a5),a1 */

    if (a1 >= 0x407070u) {                         /* 0x02D248 cmpa.l #$407070,a1 ; bcc.b */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x07FFu; /* 0x02D276 move.w #$7ff,d0 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x07FFu; /* 0x02D27A move.w #$7ff,d1 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | 0xFFFFu; /* 0x02D27E move.w #$ffff,d2 */
        r->a[7] += 4u;                             /* 0x02D282 rts */
        return 0;
    }

    wr16(m, a5 - 0x1492u, (uint16_t)(rd16(m, a5 - 0x1492u) + 1u)); /* 0x02D250 addq.w #1,-$1492(a5) */

    /* 0x02D254 sub.l -$2968(a5),d0 ; 0x02D258 asr.l #8,d0 */
    {
        int32_t v = (int32_t)(r->d[0] - rd32(m, a5 - 0x2968u)) >> 8;
        x = (uint16_t)v;
        r->d[0] = (uint32_t)v;
    }

    /* 0x02D25A asr.l #8,d1 */
    y = (uint16_t)((int32_t)r->d[1] >> 8);
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);

    wr16(m, a1, 0u);                               /* 0x02D25C clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, 0u);                               /* 0x02D25E clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                /* 0x02D260 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, x);                                /* 0x02D262 move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, y);                                /* 0x02D264 move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                /* 0x02D266 move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                          /* 0x02D268 move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032542u);                      /* 0x02D26A move.l #$32542,(a1)+ */
    a1 += 4u;

    wr32(m, a5 - 0x1496u, a1);                     /* 0x02D270 move.l a1,-$1496(a5) */
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x02D274 rts */
    return 0;
}
