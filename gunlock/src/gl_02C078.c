/* ROM 0x02C078: append one record to the ring buffer whose write pointer is at
 * A5+0x27A6 (limit 0x40ACAC): count++, word 0, byte from the ROM table
 * 0x2EE74+D7, then D4/D3/D0/D1/D5, A0 and the constant 0x3247C. */
#include "gl_auto.h"

int Gl_02C078(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t v;

    a1 = rd32(m, a5 + 0x27A6u);                    /* 0x02C078 movea.l $27a6(a5),a1 */

    if (a1 >= 0x40ACACu) {                         /* 0x02C07C cmpa.l #$40acac,a1 ; bcc */
        r->a[7] += 4u;
        return 0;                                  /* 0x02C0DC rts (no capture reaches it yet, not counted) */
    }

    wr16(m, a5 + 0x27AAu, (uint16_t)(rd16(m, a5 + 0x27AAu) + 1u)); /* 0x02C086 addq.w #1,$27aa(a5) */

    wr16(m, a1, 0u);                               /* 0x02C08A clr.w (a1)+ */
    a1 += 2u;

    v = rd8(m, 0x2EE74u + (uint32_t)(int32_t)(int16_t)(r->d[7] & 0xFFFFu)); /* 0x02C08C move.b $2de6(a16,d7.w),d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | v;

    wr16(m, a1, (uint16_t)r->d[4]);                /* 0x02C092 move.w d4,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                /* 0x02C094 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                /* 0x02C096 move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                /* 0x02C098 move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                /* 0x02C09A move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                          /* 0x02C09C move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x0003247Cu);                      /* 0x02C09E move.l #$3247c,(a1)+ */
    a1 += 4u;

    wr32(m, a5 + 0x27A6u, a1);                     /* 0x02C0A4 move.l a1,$27a6(a5) */
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x02C0A8 rts */
    return 0;
}
