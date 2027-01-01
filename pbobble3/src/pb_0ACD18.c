/* ROM 0x0ACD18: update and draw all active playfield bubble/effect objects in list A3. */
#include "pb_auto.h"

int Pb_0ACD18(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    r->a[7] -= 20u;                                     /* 0x0ACD18 movem.l a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    wr16(m, 0x0041F7B4u, rd16(m, r->a[0] + 0x1Au));     /* 0x0ACD1C move.w $1a(a0), $41f7b4.l */
    r->a[0] = r->a[3];                                  /* 0x0ACD24 movea.l a3, a0 */
    d0w = rd16(m, 0x0041F7B2u);                         /* 0x0ACD26 move.w $41f7b2.l, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                    /* 0x0ACD2C beq.w $acdc0 */
        d0w = (uint16_t)(d0w - 1u);                     /* 0x0ACD30 subi.w #$1, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        do {
            r->a[7] -= 8u;                              /* 0x0ACD34 movem.l d0/a0, -(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->a[0]);

            if ((rd8(m, r->a[0]) & 0x80u) != 0u) {      /* 0x0ACD38 btst.b #$7, (a0) ; 0x0ACD3C beq.w $acdb2 */
                if (rd8(m, r->a[0] + 2u) != 0x20u) {    /* 0x0ACD40 cmpi.b #$20, $2(a0) ; 0x0ACD46 bne.b $acdae */
                    push_long(m, r, 0x000ACDB2u);       /* 0x0ACDAE bsr.w $ac7ec */
                    if (Pb_0AC7EC(m, r) < 0)
                        return -1;
                } else {
                    uint16_t gm = rd16(m, 0x0041F76Eu); /* 0x0ACD48 cmpi.w #$0, $41f76e.l */

                    if (gm == 0u) {                     /* 0x0ACD50 beq.b $acd9c */
                        goto L_0ACD9C;
                    }
                    if (gm == 1u) {                     /* 0x0ACD52 cmpi.w #$1, $41f76e.l ; 0x0ACD5A beq.b $acd9c */
                        goto L_0ACD9C;
                    }
                    {
                        uint16_t d1w;
                        uint16_t thr;
                        r->d[1] = 0u;                   /* 0x0ACD5C moveq #$0, d1 */
                        d1w = rd8(m, 0x0041F829u);      /* 0x0ACD5E move.b $41f829.l, d1 */
                        d1w = (uint16_t)(d1w - 6u);     /* 0x0ACD64 subi.w #$6, d1 */
                        r->d[1] = (uint32_t)d1w;
                        thr = rd16(m, 0x0041F7E0u);     /* 0x0ACD68 cmp.w $41f7e0.l, d1 */
                        if (d1w == thr) {               /* 0x0ACD6E beq.w $acd80 */
                            goto L_0ACD80;
                        }
                        if (d1w < thr) {                /* 0x0ACD72 bcs.w $acd80 */
                            goto L_0ACD80;
                        }
                        if ((rd8(m, 0x0041F844u) & 0x02u) != 0u) { /* 0x0ACD76 btst.b #$1, $41f844.l ; 0x0ACD7E bne.b $acd9c */
                            goto L_0ACD9C;
                        }
                    }
L_0ACD80:
                    if (rd8(m, r->a[0] + 5u) != 0u) {   /* 0x0ACD80 tst.b $5(a0) ; 0x0ACD84 bne.b $acd9c */
                        goto L_0ACD9C;
                    }
                    wr8(m, r->a[0] + 0u, 0u);           /* 0x0ACD86 clr.b (a0) */
                    wr8(m, r->a[0] + 1u, 0u);           /* 0x0ACD88 clr.b $1(a0) */
                    wr8(m, r->a[0] + 2u, 0u);           /* 0x0ACD8C move.b #$0, $2(a0) */
                    wr8(m, r->a[0] + 6u, 0u);           /* 0x0ACD92 clr.b $6(a0) */
                    wr8(m, r->a[0] + 7u, 0u);           /* 0x0ACD96 clr.b $7(a0) */
                    goto L_0ACDB2;                      /* 0x0ACD9A bra.b $acdb2 */

L_0ACD9C:
                    r->d[2] = set_word(r->d[2], 1u);    /* 0x0ACD9C move.w #$1, d2 */
                    push_long(m, r, 0x000ACDA4u);       /* 0x0ACDA0 bsr.w $aceb6 */
                    if (Pb_0ACEB6(m, r) < 0)
                        return -1;
                    r->d[2] = set_word(r->d[2], 0u);    /* 0x0ACDA4 move.w #$0, d2 */
                    push_long(m, r, 0x000ACDACu);       /* 0x0ACDA8 bsr.w $aceb6 */
                    if (Pb_0ACEB6(m, r) < 0)
                        return -1;
                    goto L_0ACDB2;                      /* 0x0ACDAC bra.b $acdb2 */
                }
            }

L_0ACDB2:
            r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0ACDB2 movem.l (a7)+, d0/a0 */
            r->a[0] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            r->a[0] += 0x10u;                           /* 0x0ACDB6 adda.l #$10, a0 */
            d0w = (uint16_t)(r->d[0] - 1u);             /* 0x0ACDBC dbra d0, $acd34 */
            r->d[0] = set_word(r->d[0], d0w);
        } while (d0w != 0xFFFFu);
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                    /* 0x0ACDC0 movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                      /* 0x0ACDC4 rts */
    return 0;
}
