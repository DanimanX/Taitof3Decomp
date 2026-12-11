/* ROM 0x02C574: append one record to the ring buffer at A5+0x27A6 (limit
 * 0x40ACAC): count++, word 0, D4/D3/D0/D1/D5, A0 and handler 0x32446. */
#include "gl_auto.h"

int Gl_02C574(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;

    a1 = rd32(m, a5 + 0x27A6u);                    /* 0x02C574 movea.l $27a6(a5),a1 */
    r->a[1] = a1;

    if (a1 >= 0x40ACACu) {                         /* 0x02C578 cmpa.l #$40acac,a1 ; bcc */
        r->a[7] += 4u;
        return 0;                                  /* 0x02C5CC (no capture reaches it yet, not counted) */
    }

    wr16(m, a5 + 0x27AAu, (uint16_t)(rd16(m, a5 + 0x27AAu) + 1u)); /* 0x02C582 addq.w #1,$27aa(a5) */

    wr16(m, a1, 0u);                               /* 0x02C586 clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[4]);                /* 0x02C588 move.w d4,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                /* 0x02C58A move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                /* 0x02C58C move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                /* 0x02C58E move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                /* 0x02C590 move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                          /* 0x02C592 move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032446u);                      /* 0x02C594 move.l #$32446,(a1)+ */
    a1 += 4u;

    wr32(m, a5 + 0x27A6u, a1);                     /* 0x02C59A move.l a1,$27a6(a5) */
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x02C59E rts */
    return 0;
}
