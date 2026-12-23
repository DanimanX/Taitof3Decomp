/* ROM 0x04F268: initialize palette-fade script pointer A2+2 to 0x04F2F0, step script, queue Kk_002D50 fade task, and transition A2-0xC to Kk_04F2A4. */
#include "kk_auto.h"

int Kk_04F268(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0;

    wr32(m, a2 + 2u, 0x0004F2F0u);                                 /* 0x04F268 move.l #$4f2f0,$2(a2) */
    a0 = rd32(m, a2 + 2u) + 2u;                                    /* 0x04F270..0x04F274 movea.l $2(a2),a0 ; addq.l #$2,a0 */
    if (a0 >= 0x0004F308u) {                                       /* 0x04F276..0x04F27C cmpa.l #$4f308,a0 ; bcs.b $4f282 */
        /* 0x04F27E (not run in this copy, not counted here: validated in another file) */
        a0 = 0x0004F2F0u;                                          /* 0x04F27E lea.l $4f2f0(pc),a0 */
    }
    r->a[0] = a0;
    wr32(m, a2 + 2u, a0);                                          /* 0x04F282 move.l a0,$2(a2) */
    wr8(m, a2 + 1u, rd8(m, a0 + 1u));                              /* 0x04F286 move.b $1(a0),$1(a2) */

    r->d[0] = 4u;                                                  /* 0x04F28C moveq #$4,d0 */
    r->a[1] = 0x00443860u;                                         /* 0x04F28E lea.l $443860.l,a1 */
    push_long(m, r, 0x0004F298u);                                  /* 0x04F294 jsr $2d50.w */
    if (Kk_002D50(m, r) < 0) {
        return -1;
    }

    wr8(m, a2, 4u);                                                /* 0x04F298 move.b #$4,(a2) */
    wr32(m, a2 - 0x0Cu, 0x0004F2A4u);                              /* 0x04F29C move.l #$4f2a4,-$c(a2) */
    return Kk_04F2A4(m, r);                                        /* fall through to 0x04F2A4 */
}
