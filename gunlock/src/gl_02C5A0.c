/* ROM 0x02C5A0: append a display-list record with handler 0x032446 to the buffer at A5+0x31B2 (limit 0x40B6B8). */
#include "gl_auto.h"

int Gl_02C5A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 + 0x31B2u);         /* 0x02C5A0 movea.l $31b2(a5), a1 */

    r->a[1] = a1;
    if (a1 >= 0x0040B6B8u) {                    /* 0x02C5A4..0x02C5AA cmpa.l #$40b6b8, a1 ; bcc */
        /* 0x02C5CC (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a5 + 0x31B6u, (uint16_t)(rd16(m, a5 + 0x31B6u) + 1u)); /* 0x02C5AE addq.w #1, $31b6(a5) */
    wr16(m, a1, 0u);                            /* 0x02C5B2 clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[4]);             /* 0x02C5B4 move.w d4, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);             /* 0x02C5B6 move.w d3, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);             /* 0x02C5B8 move.w d0, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);             /* 0x02C5BA move.w d1, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);             /* 0x02C5BC move.w d5, (a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                       /* 0x02C5BE move.l a0, (a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032446u);                   /* 0x02C5C0 move.l #$32446, (a1)+ */
    a1 += 4u;
    wr32(m, a5 + 0x31B2u, a1);                  /* 0x02C5C6 move.l a1, $31b2(a5) */
    r->a[1] = a1;
    r->a[7] += 4u;                              /* 0x02C5CA rts */
    return 0;
}
