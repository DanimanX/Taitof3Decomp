/* ROM 0x02BE0E: append a display-list record with LUT byte 0x02EE74+D7 and handler 0x032686 to A5+0x31B2 (limit 0x40B6B8). */
#include "gl_auto.h"

int Gl_02BE0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 + 0x31B2u);         /* 0x02BE0E movea.l $31b2(a5), a1 */
    uint8_t d4b;

    r->a[1] = a1;
    if (a1 >= 0x0040B6B8u) {                    /* 0x02BE12..0x02BE18 cmpa.l #$40b6b8, a1 ; bcc */
        /* 0x02BE40 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a5 + 0x31B6u, (uint16_t)(rd16(m, a5 + 0x31B6u) + 1u)); /* 0x02BE1C addq.w #1, $31b6(a5) */
    wr16(m, a1, 0u);                            /* 0x02BE20 clr.w (a1)+ */
    a1 += 2u;
    d4b = rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[7]); /* 0x02BE22 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
    wr16(m, a1, (uint16_t)r->d[4]);             /* 0x02BE28 move.w d4, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);             /* 0x02BE2A move.w d3, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);             /* 0x02BE2C move.w d0, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);             /* 0x02BE2E move.w d1, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);             /* 0x02BE30 move.w d5, (a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                       /* 0x02BE32 move.l a0, (a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032686u);                   /* 0x02BE34 move.l #$32686, (a1)+ */
    a1 += 4u;
    wr32(m, a5 + 0x31B2u, a1);                  /* 0x02BE3A move.l a1, $31b2(a5) */
    r->a[1] = a1;
    r->a[7] += 4u;                              /* 0x02BE3E rts */
    return 0;
}
