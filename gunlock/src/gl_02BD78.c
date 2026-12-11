/* ROM 0x02BD78: append one record to the ring buffer at A5+0x138E (limit
 * 0x409894): count++, word 0, byte from 0x2EE74+D7 into D4.b, then
 * D4/D3/D0/D1/D5, A0 and handler 0x32686. */
#include "gl_auto.h"

int Gl_02BD78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t v;

    a1 = rd32(m, a5 + 0x138Eu);                    /* 0x02BD78 movea.l $138e(a5),a1 */
    r->a[1] = a1;

    if (a1 >= 0x409894u) {                         /* 0x02BD7C cmpa.l #$409894,a1 ; bcc */
        r->a[7] += 4u;
        return 0;                                  /* 0x02BE40 (no capture reaches it yet, not counted) */
    }

    wr16(m, a5 + 0x1392u, (uint16_t)(rd16(m, a5 + 0x1392u) + 1u)); /* 0x02BD86 addq.w #1,$1392(a5) */

    wr16(m, a1, 0u);                               /* 0x02BD8A clr.w (a1)+ */
    a1 += 2u;

    v = rd8(m, 0x2EE74u + (uint32_t)(int32_t)(int16_t)(r->d[7] & 0xFFFFu)); /* 0x02BD8C move.b $30e6(pc,d7.w),d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | v;

    wr16(m, a1, (uint16_t)r->d[4]);                /* 0x02BD92 move.w d4,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                /* 0x02BD94 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                /* 0x02BD96 move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                /* 0x02BD98 move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                /* 0x02BD9A move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                          /* 0x02BD9C move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032686u);                      /* 0x02BD9E move.l #$32686,(a1)+ */
    a1 += 4u;

    wr32(m, a5 + 0x138Eu, a1);                     /* 0x02BDA4 move.l a1,$138e(a5) */
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x02BDA8 rts */
    return 0;
}
