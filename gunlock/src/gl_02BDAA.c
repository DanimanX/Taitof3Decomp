/* ROM 0x02BDAA: append one record to the ring buffer at A5+0x1D9A (limit
 * 0x40A2A0): count++, word 0, byte from 0x2EE74+D7 into D4.b, then
 * D4/D3/D0/D1/D5, A0 and handler 0x32686. */
#include "gl_auto.h"

int Gl_02BDAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t v;

    a1 = rd32(m, a5 + 0x1D9Au);                    /* 0x02BDAA movea.l $1d9a(a5),a1 */
    r->a[1] = a1;

    if (a1 >= 0x40A2A0u) {                         /* 0x02BDAE cmpa.l #$40a2a0,a1 ; bcc */
        r->a[7] += 4u;
        return 0;                                  /* 0x02BE40 (no capture reaches it yet, not counted) */
    }

    wr16(m, a5 + 0x1D9Eu, (uint16_t)(rd16(m, a5 + 0x1D9Eu) + 1u)); /* 0x02BDB8 addq.w #1,$1d9e(a5) */

    wr16(m, a1, 0u);                               /* 0x02BDBC clr.w (a1)+ */
    a1 += 2u;

    v = rd8(m, 0x2EE74u + (uint32_t)(int32_t)(int16_t)(r->d[7] & 0xFFFFu)); /* 0x02BDBE move.b $30b4(pc,d7.w),d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | v;

    wr16(m, a1, (uint16_t)r->d[4]);                /* 0x02BDC4 move.w d4,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                /* 0x02BDC6 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                /* 0x02BDC8 move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                /* 0x02BDCA move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                /* 0x02BDCC move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                          /* 0x02BDCE move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032686u);                      /* 0x02BDD0 move.l #$32686,(a1)+ */
    a1 += 4u;

    wr32(m, a5 + 0x1D9Au, a1);                     /* 0x02BDD6 move.l a1,$1d9a(a5) */
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x02BDDA rts */
    return 0;
}
