/* ROM 0x02D884: append one record to the ring buffer at A5-0x0A8A (limit
 * 0x407F7C): count++, X=(D0-A5-0x2968)>>8, Y=D1>>8, then word 0, D4, D3,
 * X, Y, D5, A0 and 0x3257E. If the buffer is full, return 0x7FF/0x7FF in
 * D0/D1 and 0xFFFF in D2 instead. */
#include "gl_auto.h"

int Gl_02D884(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t x, y;

    a1 = rd32(m, a5 - 0x0A8Au);                    /* 0x02D884 movea.l -$0A8A(a5),a1 */

    if (a1 >= 0x407F7Cu) {                         /* 0x02D888 cmpa.l #$407f7c,a1 ; bcc.b */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x07FFu; /* 0x02D8B6 move.w #$7ff,d0 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x07FFu; /* 0x02D8BA move.w #$7ff,d1 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | 0xFFFFu; /* 0x02D8BE move.w #$ffff,d2 */
        r->a[7] += 4u;                             /* 0x02D8C2 rts */
        return 0;
    }

    wr16(m, a5 - 0x0A86u, (uint16_t)(rd16(m, a5 - 0x0A86u) + 1u)); /* 0x02D890 addq.w #1,-$0A86(a5) */

    /* 0x02D894 sub.l -$2968(a5),d0 ; 0x02D898 asr.l #8,d0 */
    {
        int32_t v = (int32_t)(r->d[0] - rd32(m, a5 - 0x2968u)) >> 8;
        x = (uint16_t)v;
        r->d[0] = (uint32_t)v;
    }

    /* 0x02D89A asr.l #8,d1 */
    y = (uint16_t)((int32_t)r->d[1] >> 8);
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);

    wr16(m, a1, 0u);                               /* 0x02D89C clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[4]);                /* 0x02D89E move.w d4,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                /* 0x02D8A0 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, x);                                /* 0x02D8A2 move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, y);                                /* 0x02D8A4 move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                /* 0x02D8A6 move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                          /* 0x02D8A8 move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x0003257Eu);                      /* 0x02D8AA move.l #$3257e,(a1)+ */
    a1 += 4u;

    wr32(m, a5 - 0x0A8Au, a1);                     /* 0x02D8B0 move.l a1,-$0A8A(a5) */
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x02D8B4 rts */
    return 0;
}
