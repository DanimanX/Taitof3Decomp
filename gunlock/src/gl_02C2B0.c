/* ROM 0x02C2B0: append one record to the ring buffer at A5+0x138E (limit
 * 0x409894): count++, word 0, D4/D3/D0/D1/D5, A0 and handler 0x32652. */
#include "gl_auto.h"

int Gl_02C2B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;

    a1 = rd32(m, a5 + 0x138Eu);                    /* 0x02C2B0 movea.l $138e(a5),a1 */
    r->a[1] = a1;

    if (a1 >= 0x409894u) {                         /* 0x02C2B4 cmpa.l #$409894,a1 ; bcc */
        r->a[7] += 4u;
        return 0;                                  /* 0x02C360 (no capture reaches it yet, not counted) */
    }

    wr16(m, a5 + 0x1392u, (uint16_t)(rd16(m, a5 + 0x1392u) + 1u)); /* 0x02C2BE addq.w #1,$1392(a5) */

    wr16(m, a1, 0u);                               /* 0x02C2C2 clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[4]);                /* 0x02C2C4 move.w d4,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                /* 0x02C2C6 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                /* 0x02C2C8 move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                /* 0x02C2CA move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                /* 0x02C2CC move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                          /* 0x02C2CE move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032652u);                      /* 0x02C2D0 move.l #$32652,(a1)+ */
    a1 += 4u;

    wr32(m, a5 + 0x138Eu, a1);                     /* 0x02C2D6 move.l a1,$138e(a5) */
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x02C2DA rts */
    return 0;
}
