/* ROM 0x02C334: append a 20-byte sprite render entry (0, D4, D3, D0, D1, D5, A0, 0x032652) at *(A5+0x31B2) if < 0x40B6B8, advancing cursor and count *(A5+0x31B6). */
#include "gl_auto.h"

int Gl_02C334(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 + 0x31B2u);         /* 0x02C334 movea.l $31b2(a5), a1 */

    if (a1 < 0x0040B6B8u) {                     /* 0x02C338..0x02C33E cmpa.l #$40b6b8, a1; bcc.w */
        wr16(m, a5 + 0x31B6u,
             (uint16_t)(rd16(m, a5 + 0x31B6u) + 1u)); /* 0x02C342 addq.w #1, $31b6(a5) */
        wr16(m, a1, 0u);                        /* 0x02C346 clr.w (a1)+ */
        a1 += 2u;
        wr16(m, a1, (uint16_t)r->d[4]);         /* 0x02C348 move.w d4, (a1)+ */
        a1 += 2u;
        wr16(m, a1, (uint16_t)r->d[3]);         /* 0x02C34A move.w d3, (a1)+ */
        a1 += 2u;
        wr16(m, a1, (uint16_t)r->d[0]);         /* 0x02C34C move.w d0, (a1)+ */
        a1 += 2u;
        wr16(m, a1, (uint16_t)r->d[1]);         /* 0x02C34E move.w d1, (a1)+ */
        a1 += 2u;
        wr16(m, a1, (uint16_t)r->d[5]);         /* 0x02C350 move.w d5, (a1)+ */
        a1 += 2u;
        wr32(m, a1, r->a[0]);                   /* 0x02C352 move.l a0, (a1)+ */
        a1 += 4u;
        wr32(m, a1, 0x00032652u);               /* 0x02C354 move.l #$32652, (a1)+ */
        a1 += 4u;
        wr32(m, a5 + 0x31B2u, a1);              /* 0x02C35A move.l a1, $31b2(a5) */
    } else {
        /* 0x02C360 (no capture reaches it yet, not counted) */
    }

    r->a[1] = a1;
    r->a[7] += 4u;                              /* 0x02C35E rts */
    return 0;
}
