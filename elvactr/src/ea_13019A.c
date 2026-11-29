/* ROM 0x13019A: paced palette-fade step. A5+0x34D2 counts frames down to 0;
 * then the ROM walks the 6-byte records starting at the pointer kept in
 * A5+0x34D4, ramping the three colour planes at 0x6247D0 / 0x6255D0 /
 * 0x62B3D0 between two endpoints (A5+0x34D0 holds the base attribute word,
 * its bit 6 flips for negative step counts):
 *
 *   13019E  if --w[$34d2] > 0 -> rts (registers restored)
 *   1301A6  w[$34d2] = 2 ; a0 = long[$34d4] ; skip the 6-byte records while
 *           their first word is non-negative ; long[$34d4] = a0 + 2
 *   1301D4  d4 = w(--a0) ; -1 ends ; negative -> negate and toggle d7 bit 6
 *   1301EE  d0 = w(--a0) ; d1 = w(--a0) ; d1 -= d0 ; d0 = (-d0)<<16 ;
 *           d0 = divs.l d0/d4 -> a4 (the per-step increment)
 *   130206  d6 = 0xcf0000 - (d1<<16) ; d5 = 0xcf0000 + (d1<<16)
 *   130216  loop: build the two plane words from swap(d5)/swap(d6) and store
 *           them at --a1 / --a2 with d7 at --a3, then d6 += a4, d5 -= a4
 *   130256  back to 1301D4 for the next record
 */
#include "ea_auto.h"

int Ea_13019A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t d0 = 0u, d1 = 0u, d2 = 0u, d3 = 0u;
    uint32_t d4 = 0u, d5 = 0u, d6 = 0u, d7 = 0u;
    uint32_t a0, a1, a2, a3, a4;

    /* 0x13019E subq.w #1,$34d2(a5) ; 0x1301A2 bgt.w $13025a */
    {
        uint16_t t = (uint16_t)(rd16(m, a5 + 0x34D2u) - 1u);

        wr16(m, a5 + 0x34D2u, t);
        if ((int16_t)t > 0)
            goto out;
    }

    wr16(m, a5 + 0x34D2u, 2u);                        /* 0x1301A6 */
    a0 = rd32(m, a5 + 0x34D4u);                       /* 0x1301AC */
    a1 = 0x006247D0u;                                 /* 0x1301B0 */
    a2 = 0x006255D0u;                                 /* 0x1301B6 */
    a3 = 0x0062B3D0u;                                 /* 0x1301BC */

    /* 0x1301C2 tst.w (a0) ; bmi.b $1301cc ; 0x1301C8 addq.w #6,a0 */
    while ((int16_t)rd16(m, a0) >= 0)
        a0 += 6u;

    d0 = a0 + 2u;                                     /* 0x1301CC/0x1301CE */
    wr32(m, a5 + 0x34D4u, d0);                        /* 0x1301D0 */
    d7 = (uint32_t)rd16(m, a5 + 0x34D0u);             /* 0x1301D4 */

    for (;;) {
        int16_t cnt;
        int32_t quot;

        a0 -= 2u;                                     /* 0x1301D8 move.w -(a0),d4 */
        cnt = (int16_t)rd16(m, a0);
        if (cnt == -1)                                /* 0x1301DA/0x1301DE beq */
            break;
        if (cnt < 0) {                                /* 0x1301E2 bpl */
            cnt = (int16_t)(0u - (uint16_t)cnt);      /* 0x1301E6 neg.w */
            d7 ^= 0x40u;                              /* 0x1301E8 eori.w #$40 */
        }
        d4 = (uint32_t)(int32_t)cnt;                  /* 0x1301EC ext.l */

        a0 -= 2u;                                     /* 0x1301EE */
        d0 = (uint32_t)(uint16_t)rd16(m, a0);
        a0 -= 2u;                                     /* 0x1301F0 */
        d1 = (uint32_t)(uint16_t)rd16(m, a0);

        d1 = (d1 & 0xFFFF0000u) |                       /* 0x1301F2 sub.w d0,d1 */
             (uint16_t)((uint16_t)d1 - (uint16_t)d0);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d0); /* 0x1301F4 */
        d0 = (d0 << 16) & 0xFFFF0000u;                  /* 0x1301F6/0x1301F8 */
        quot = (int32_t)d0 / (int32_t)d4;               /* 0x1301FA divs.l d4,d0 */
        a4 = (uint32_t)quot;                            /* 0x1301FE movea.l d0,a4 */
        d4 = (d4 & 0xFFFF0000u) |                       /* 0x130200 subq.w #1,d4 */
             (uint16_t)((uint16_t)d4 - 1u);
        d1 = (d1 << 16) & 0xFFFF0000u;                  /* 0x130202/0x130204 */

        d6 = 0x00CF0000u;                               /* 0x130206 */
        d5 = 0x00CF0000u;                               /* 0x13020C */
        d6 -= d1;                                       /* 0x130212 */
        d5 += d1;                                       /* 0x130214 */

        for (;;) {                                      /* 0x130216 */
            d1 = d5;                                    /* 0x130216 move.l d5,d1 */
            d1 = (d1 << 16) | (d1 >> 16);               /* 0x130218 swap d1 */
            if ((uint16_t)d1 >= 0x016Fu)                /* 0x13021A bcs */
                d1 = (d1 & 0xFFFF0000u) | 0x01C0u;      /* 0x130222 */

            d0 = (d0 & 0xFFFF0000u) | (uint16_t)d1;     /* 0x130226 move.w d1,d0 */
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 << 5);
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 << 8);
            d0 = (d0 & 0xFFFF0000u) | ((uint16_t)d0 & 0x2000u); /* 0x13022C */
            d1 = (d1 & 0xFFFF0000u) | ((uint16_t)d1 & 0xFF00u); /* 0x130230 */

            d2 = d6;                                    /* 0x130234 move.l d6,d2 */
            d2 = (d2 << 16) | (d2 >> 16);               /* 0x130236 swap d2 */
            d3 = (d3 & 0xFFFF0000u) | (uint16_t)d2;     /* 0x130238 move.w d2,d3 */
            d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 << 4);
            d2 = (d2 & 0xFFFF0000u) | ((uint16_t)d2 & 0x1000u); /* 0x13023C */
            d3 = (d3 & 0xFFFF0000u) | ((uint16_t)d3 & 0x00FFu); /* 0x130240 */
            d0 = (d0 & 0xFFFF0000u) | ((uint16_t)d0 | (uint16_t)d2); /* 0x130244 */
            d1 = (d1 & 0xFFFF0000u) | ((uint16_t)d1 | (uint16_t)d3); /* 0x130246 */

            a1 -= 2u;                                   /* 0x130248 move.w d0,-(a1) */
            wr16(m, a1, (uint16_t)d0);
            a2 -= 2u;                                   /* 0x13024A */
            wr16(m, a2, (uint16_t)d1);
            a3 -= 2u;                                   /* 0x13024C */
            wr16(m, a3, (uint16_t)d7);

            d6 += a4;                                   /* 0x13024E add.l a4,d6 */
            d5 -= a4;                                   /* 0x130250 sub.l a4,d5 */

            d4 = (d4 & 0xFFFF0000u) |                   /* 0x130252 dbra d4 */
                 (uint16_t)((uint16_t)d4 - 1u);
            if ((uint16_t)d4 == 0xFFFFu)
                break;
        }
        /* 0x130256 bra.w $1301d4: next record */
    }

out:
    /* 0x13025A movem.l (a7)+,d0-d7/a0-a4 ; 0x13025E rts */
    (void)d0; (void)d1; (void)d2; (void)d3; (void)d4;
    (void)d5; (void)d6; (void)d7;
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
    r->a[7] = sp + 4u;
    return 0;
}
