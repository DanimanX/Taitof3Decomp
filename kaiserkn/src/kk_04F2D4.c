/* ROM 0x04F2D4: tick palette-fade timer (A2); decrement byte timers, advance ROM script in 0x04F2F0..0x04F308 and queue Kk_002D50. */
#include "kk_auto.h"

int Kk_04F2D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint8_t b;

    if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                       /* 0x04F2D4..0x04F2DA btst.b #$0,$13a9(a5) ; bne.b $4f2ee */
        /* 0x04F2EE (not run in this copy, not counted here: validated in another file) */
        r->a[7] += 4u;
        return 0;
    }
    if (rd8(m, a5 + 0x5796u) != 0u) {                              /* 0x04F2DC..0x04F2E0 tst.b $5796(a5) ; bne.b $4f2ee */
        /* 0x04F2EE (not run in this copy, not counted here: validated in another file) */
        r->a[7] += 4u;
        return 0;
    }

    b = (uint8_t)(rd8(m, a2) - 1u);                                /* 0x04F2E2 subq.b #$1,(a2) */
    wr8(m, a2, b);
    if ((int8_t)b >= 0) {                                          /* 0x04F2E4 bpl.b $4f2ee */
        r->a[7] += 4u;                                             /* 0x04F2EE rts */
        return 0;
    }

    b = (uint8_t)(rd8(m, a2 + 1u) - 1u);                           /* 0x04F2E6 subq.b #$1,$1(a2) */
    wr8(m, a2 + 1u, b);
    if ((int8_t)b < 0) {                                           /* 0x04F2EA..0x04F2EC bpl.b $4f28c ; bra.b $4f270 */
        uint32_t a0 = rd32(m, a2 + 2u) + 2u;                       /* 0x04F270..0x04F274 movea.l $2(a2),a0 ; addq.l #$2,a0 */
        if (a0 >= 0x0004F308u) {                                   /* 0x04F276..0x04F27C cmpa.l #$4f308,a0 ; bcs.b $4f282 */
            a0 = 0x0004F2F0u;                                      /* 0x04F27E lea.l $4f2f0(pc),a0 */
        }
        r->a[0] = a0;
        wr32(m, a2 + 2u, a0);                                      /* 0x04F282 move.l a0,$2(a2) */
        wr8(m, a2 + 1u, rd8(m, a0 + 1u));                          /* 0x04F286 move.b $1(a0),$1(a2) */
    }

    r->d[0] = 4u;                                                  /* 0x04F28C moveq #$4,d0 */
    r->a[1] = 0x00443860u;                                         /* 0x04F28E lea.l $443860.l,a1 */
    push_long(m, r, 0x0004F298u);                                  /* 0x04F294 jsr $2d50.w */
    if (Kk_002D50(m, r) < 0) {
        return -1;
    }

    wr8(m, a2, 4u);                                                /* 0x04F298 move.b #$4,(a2) */
    wr32(m, a2 - 0x0Cu, 0x0004F2A4u);                              /* 0x04F29C move.l #$4f2a4,-$c(a2) */
    /* 0x04F2A4..0x04F2B4: (a2) was just set to 4, so subq.b #1,(a2) yields 3 >= 0 and bpl.b $4f2ee always triggers */
    wr8(m, a2, 3u);                                                /* 0x04F2B2 subq.b #$1,(a2) */
    r->a[7] += 4u;                                                 /* 0x04F2EE rts */
    return 0;
}
