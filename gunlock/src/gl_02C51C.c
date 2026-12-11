/* ROM 0x02C51C: append one record to the ring buffer at A5+0x138E (limit
 * 0x409894): count++, word 0, D4/D3/D0/D1/D5, A0 and handler 0x32446. */
#include "gl_auto.h"

int Gl_02C51C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;

    a1 = rd32(m, a5 + 0x138Eu);                    /* 0x02C51C movea.l $138e(a5),a1 */
    r->a[1] = a1;

    if (a1 >= 0x409894u) {                         /* 0x02C520 cmpa.l #$409894,a1 ; bcc */
        r->a[7] += 4u;
        return 0;                                  /* 0x02C5CC (no capture reaches it yet, not counted) */
    }

    wr16(m, a5 + 0x1392u, (uint16_t)(rd16(m, a5 + 0x1392u) + 1u)); /* 0x02C52A addq.w #1,$1392(a5) */

    wr16(m, a1, 0u);                               /* 0x02C52E clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[4]);                /* 0x02C530 move.w d4,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                /* 0x02C532 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                /* 0x02C534 move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                /* 0x02C536 move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                /* 0x02C538 move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                          /* 0x02C53A move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032446u);                      /* 0x02C53C move.l #$32446,(a1)+ */
    a1 += 4u;

    wr32(m, a5 + 0x138Eu, a1);                     /* 0x02C542 move.l a1,$138e(a5) */
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x02C546 rts */
    return 0;
}
