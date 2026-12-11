/* ROM 0x02E930: append tail fields (D2, D5, A0, 0x32686) to render cursor A1 and save to A5-0x2914 */
#include "gl_auto.h"

int Gl_02E930(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];

    wr16(m, a1, (uint16_t)r->d[2]);                     /* 0x02E930 move.w d2, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                     /* 0x02E932 move.w d5, (a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                               /* 0x02E934 move.l a0, (a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032686u);                           /* 0x02E936 move.l #$32686, (a1)+ */
    a1 += 4u;

    r->a[1] = a1;
    wr32(m, r->a[5] - 0x2914u, a1);                     /* 0x02E93C move.l a1, -$2914(a5) */
    r->a[7] += 4u;                                      /* 0x02E940 rts */
    return 0;
}
