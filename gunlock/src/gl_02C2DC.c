/* ROM 0x02C2DC: append one record to the ring buffer at A5+0x1D9A (limit
 * 0x40A2A0): count++, word 0, D4/D3/D0/D1/D5, A0 and handler 0x32652. */
#include "gl_auto.h"

int Gl_02C2DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;

    a1 = rd32(m, a5 + 0x1D9Au);                    /* 0x02C2DC movea.l $1d9a(a5),a1 */
    r->a[1] = a1;

    if (a1 >= 0x40A2A0u) {                         /* 0x02C2E0 cmpa.l #$40a2a0,a1 ; bcc */
        r->a[7] += 4u;
        return 0;                                  /* 0x02C360 (no capture reaches it yet, not counted) */
    }

    wr16(m, a5 + 0x1D9Eu, (uint16_t)(rd16(m, a5 + 0x1D9Eu) + 1u)); /* 0x02C2EA addq.w #1,$1d9e(a5) */

    wr16(m, a1, 0u);                               /* 0x02C2EE clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[4]);                /* 0x02C2F0 move.w d4,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                /* 0x02C2F2 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                /* 0x02C2F4 move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                /* 0x02C2F6 move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                /* 0x02C2F8 move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                          /* 0x02C2FA move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032652u);                      /* 0x02C2FC move.l #$32652,(a1)+ */
    a1 += 4u;

    wr32(m, a5 + 0x1D9Au, a1);                     /* 0x02C302 move.l a1,$1d9a(a5) */
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x02C306 rts */
    return 0;
}
