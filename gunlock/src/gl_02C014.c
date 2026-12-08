/* ROM 0x02C014: append one record to the ring buffer whose write pointer is at
 * A5+0x138E (limit 0x409894): count++, word 0, byte from the ROM table
 * 0x2EE74+D7, then D4/D3/D0/D1/D5, A0 and the constant 0x3247C. */
#include "gl_auto.h"

int Gl_02C014(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t v;

    a1 = rd32(m, a5 + 0x138Eu);                    /* 0x02C014 movea.l $138e(a5),a1 */

    if (a1 >= 0x409894u) {                         /* 0x02C018 cmpa.l #$409894,a1 ; bcc */
        r->a[7] += 4u;
        return 0;                                  /* 0x02C0DC rts (no capture reaches it yet, not counted) */
    }

    wr16(m, a5 + 0x1392u, (uint16_t)(rd16(m, a5 + 0x1392u) + 1u)); /* 0x02C022 addq.w #1,$1392(a5) */

    wr16(m, a1, 0u);                               /* 0x02C026 clr.w (a1)+ */
    a1 += 2u;

    v = rd8(m, 0x2EE74u + (uint32_t)(int32_t)(int16_t)(r->d[7] & 0xFFFFu)); /* 0x02C028 move.b $2e4a(a16,d7.w),d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | v;

    wr16(m, a1, (uint16_t)r->d[4]);                /* 0x02C02E move.w d4,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                /* 0x02C030 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                /* 0x02C032 move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                /* 0x02C034 move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                /* 0x02C036 move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                          /* 0x02C038 move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x0003247Cu);                      /* 0x02C03A move.l #$3247c,(a1)+ */
    a1 += 4u;

    wr32(m, a5 + 0x138Eu, a1);                     /* 0x02C040 move.l a1,$138e(a5) */
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x02C044 rts */
    return 0;
}
