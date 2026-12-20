/* ROM 0x023D8C: compare D0.w against -3 and dispatch to 0x023B3A or 0x023C1C (object follow/chase task yielding inside 0x024688 via 0x000A86). */
#include "kk_auto.h"

/* ROM 0x024688 up to its jsr $A86 at 0x024744: advance anim script A4, integrate motion, draw, emit hit/hurt boxes, and yield 1 frame. */
static int sKk_024688_yield(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint16_t d0w, d1w;
    uint32_t d1, y;

L_024688:
    d0w = (uint16_t)(rd16(m, a2 + 0x62u) + 1u);                    /* 0x024688 addq.w #$1, $62(a2) */
    wr16(m, a2 + 0x62u, d0w);                                      /* 0x02468C move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], d0w);
L_024690:
    d1w = rd16(m, a4);                                             /* 0x024690 move.w (a4), d1 */
    r->d[1] = set_word(r->d[1], d1w);
    if ((int16_t)d1w < 0) {                                        /* 0x024692 bpl.b $2469e */
        a4 = rd32(m, a4 + 2u);                                     /* 0x024694 movea.l $2(a4), a4 */
        r->a[4] = a4;
        wr16(m, a2 + 0x62u, 0u);                                   /* 0x024698 clr.w $62(a2) */
        goto L_024688;                                             /* 0x02469C bra.b $24688 */
    }
    if ((int16_t)d0w > (int16_t)d1w) {                             /* 0x02469E..0x0246A0 cmp.w d1, d0 ; ble.b $246b4 */
        if (rd32(m, a4 + 0x0Cu) != 0u) {                           /* 0x0246A2..0x0246A6 */
            a4 += 0x1Au;                                           /* 0x0246A8 lea.l $1a(a4), a4 */
        } else {
            a4 += 0x10u;                                           /* 0x0246AE lea.l $10(a4), a4 */
        }
        r->a[4] = a4;
        goto L_024690;
    }

    r->a[4] = a4;
    d1 = rd32(m, a2 + 0x34u);                                      /* 0x0246B4 move.l $34(a2), d1 */
    wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d1);                       /* 0x0246B8 add.l d1, $4(a2) */
    d1 = rd32(m, a2 + 0x38u);                                      /* 0x0246BC move.l $38(a2), d1 */
    wr32(m, a2 + 0x34u, rd32(m, a2 + 0x34u) + d1);                 /* 0x0246C0 add.l d1, $34(a2) */
    d1 = rd32(m, a2 + 0x3Cu);                                      /* 0x0246C4 move.l $3c(a2), d1 */
    y = rd32(m, a2 + 8u) + d1;                                     /* 0x0246C8 add.l d1, $8(a2) */
    wr32(m, a2 + 8u, y);
    if ((int32_t)y < 0) {                                          /* 0x0246CC bpl.b $246d2 */
        wr32(m, a2 + 8u, 0u);                                      /* 0x0246CE clr.l $8(a2) */
    }
    d1 = rd32(m, a2 + 0x40u);                                      /* 0x0246D2 move.l $40(a2), d1 */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x3Cu) + d1);                 /* 0x0246D6 add.l d1, $3c(a2) */
    r->d[1] = d1;

    if (rd16(m, a2 + 0x14u) == 0x001Du &&                          /* 0x0246DA..0x0246E0 (no capture reaches it yet, not counted) */
        (int16_t)rd16(m, a2 + 0x58u) > 3 &&
        rd8(m, a2 + 1u) != 0u) {
        wr16(m, a2 + 0x4Au, rd16(m, a2 + 0x48u));
        wr16(m, a2 + 0x48u, rd16(m, a2 + 0x46u));
        wr16(m, a2 + 0x46u, rd16(m, a2 + 0x44u));
        wr16(m, a2 + 0x44u, rd16(m, a2 + 4u));
        wr16(m, a2 + 0x2Au, rd16(m, a2 + 0x28u));
        wr16(m, a2 + 0x28u, rd16(m, a2 + 0x26u));
        wr16(m, a2 + 0x26u, rd16(m, a2 + 0x24u));
        wr16(m, a2 + 0x24u, rd16(m, a2 + 8u));
    }

    push_long(m, r, 0x00024724u);                                  /* 0x024720 jsr $24780(pc) */
    if (Kk_024780(m, r) < 0) {
        return -1;
    }
    if (rd32(m, r->a[4] + 0x0Cu) != 0u) {                          /* 0x024724..0x024728 (no capture reaches it yet, not counted) */
        r->a[0] = r->a[4];
        push_long(m, r, 0x00024732u);
        if (Kk_03C5CC(m, r) < 0) {
            return -1;
        }
    }
    if (rd32(m, r->a[4] + 8u) != 0u) {                             /* 0x024732..0x024736 (no capture reaches it yet, not counted) */
        r->a[0] = r->a[4];
        push_long(m, r, 0x00024740u);
        if (Kk_03C546(m, r) < 0) {
            return -1;
        }
    }
    push_word(m, r, 0x0001u);                                      /* 0x024740 move.w #$1, -(a7) */
    push_long(m, r, 0x00024748u);                                  /* 0x024744 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

int Kk_023D8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    uint32_t ret_f8a, ret_688;

    /* 0x023D8C..0x023D94 cmpi.w #$fffd, d0 ; bge.w $23b3a ; bra.w $23c1c */
    if ((int16_t)r->d[0] >= -3) {
        goto L_023B3A;
    }
    goto L_023C1C;

L_023B3A:
    r->a[4] = 0x0002483Au;                                         /* 0x023B3A lea.l $2483a(pc), a4 */
    wr16(m, a2 + 4u, rd16(m, a3 + 4u));                            /* 0x023B3E move.w $4(a3), $4(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x023B44 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x023B48 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x023B4C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x023B50 clr.l $40(a2) */
    wr16(m, a2 + 0x10u, 0x0008u);                                  /* 0x023B54 move.w #$8, $10(a2) */
    wr16(m, a2 + 0x0Cu, rd16(m, a3 + 0x0Cu));                      /* 0x023B5A move.w $c(a3), $c(a2) */

    if (rd8(m, a5 + 0x139Au) == 1u) {                              /* 0x023B60..0x023B66 */
        d0w = (uint16_t)(rd16(m, a3 + 8u) + 0x0070u);              /* 0x023B68..0x023B6C */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], rd16(m, a2 + 8u));             /* 0x023B70 move.w $8(a2), d1 */
        if ((int16_t)r->d[1] <= (int16_t)d0w &&                    /* 0x023B74..0x023B76 */
            (int16_t)rd16(m, a3 + 0x60u) < 0) {                    /* 0x023B78..0x023B7C */
            return -1;                                             /* 0x023F22 (no capture reaches it yet, not counted) */
        }
    }
    if (rd16(m, a2 + 0x58u) != 0u) {                               /* 0x023B80..0x023B84 */
        return -1;                                                 /* 0x023D98 (no capture reaches it yet, not counted) */
    }
    if (rd32(m, a3 + 0x34u) == 0u) {                               /* 0x023B88..0x023B8C */
        uint32_t d0 = set_word(r->d[0], rd16(m, a2 + 4u));         /* 0x023B8E */
        uint32_t d1 = set_word(r->d[1], rd16(m, a3 + 4u));         /* 0x023B92 */
        if ((rd8(m, a2 + 0x0Cu) & 1u) == 0u) {                     /* 0x023B96..0x023B9C */
            uint32_t tmp = d0; d0 = d1; d1 = tmp;                  /* 0x023B9E exg.l d0, d1 */
        }
        d0w = (uint16_t)((uint16_t)d0 - (uint16_t)d1);             /* 0x023BA0 sub.w d1, d0 */
        r->d[0] = set_word(d0, d0w);
        r->d[1] = d1;
        if ((int16_t)d0w < 0) {                                    /* 0x023BA2 blt.w $23cde */
            return -1;                                             /* 0x023CDE (no capture reaches it yet, not counted) */
        }
        if ((int16_t)d0w > 0) {                                    /* 0x023BA6 bgt.b $23c1c */
            goto L_023C1C;
        }
        wr16(m, a2 + 0x0Cu, rd16(m, a3 + 0x0Cu));                  /* 0x023BA8 move.w $c(a3), $c(a2) */
    } else {
        uint32_t prev_a3 = rd32(m, a3 + 0x6Cu);                    /* 0x023BB0..0x023BB4 */
        d0w = (uint16_t)(rd16(m, a3 + 4u) - rd16(m, prev_a3 + 4u));
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w < 0) {                                    /* 0x023BBC bmi.b $23be8 */
            d0w = (uint16_t)(rd16(m, a3 + 4u) - rd16(m, a2 + 4u)); /* 0x023BE8..0x023BEC */
            if ((int16_t)d0w < 0) {                                /* 0x023BF0 bpl.b $23c04 */
                wr8(m, a2 + 0x0Cu, rd8(m, a2 + 0x0Cu) & (uint8_t)~1u); /* 0x023BF2 */
                d0w = (uint16_t)(-(int16_t)d0w);                   /* 0x023BF8 neg.w d0 */
                r->d[0] = set_word(r->d[0], d0w);
                if ((int16_t)d0w >= 0x20) {                        /* 0x023BFA..0x023BFE */
                    return -1;                                     /* 0x023CDE (no capture reaches it yet, not counted) */
                }
            } else {
                wr8(m, a2 + 0x0Cu, rd8(m, a2 + 0x0Cu) & (uint8_t)~1u); /* 0x023C04 */
                r->d[0] = set_word(r->d[0], d0w);
                if ((int16_t)d0w >= 0x20) {                        /* 0x023C0A..0x023C0E */
                    goto L_023C1C;
                }
            }
        } else {
            d0w = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, a3 + 4u)); /* 0x023BBE..0x023BC2 */
            if ((int16_t)d0w < 0) {                                /* 0x023BC6 bpl.b $23bda */
                wr8(m, a2 + 0x0Cu, rd8(m, a2 + 0x0Cu) | 1u);       /* 0x023BC8 */
                d0w = (uint16_t)(-(int16_t)d0w);                   /* 0x023BCE neg.w d0 */
                r->d[0] = set_word(r->d[0], d0w);
                if ((int16_t)d0w >= 0x20) {                        /* 0x023BD0..0x023BD4 */
                    return -1;                                     /* 0x023CDE (no capture reaches it yet, not counted) */
                }
            } else {
                wr8(m, a2 + 0x0Cu, rd8(m, a2 + 0x0Cu) | 1u);       /* 0x023BDA */
                r->d[0] = set_word(r->d[0], d0w);
                if ((int16_t)d0w >= 0x20) {                        /* 0x023BE0..0x023BE4 */
                    goto L_023C1C;
                }
            }
        }
    }
    ret_f8a = 0x00023C14u;                                         /* 0x023C10 jsr $23f8a(pc) */
    ret_688 = 0x00023C18u;                                         /* 0x023C14 jsr $24688(pc) */
    goto L_call_and_yield;

L_023C1C:
    r->a[4] = 0x0002483Au;                                         /* 0x023C1C lea.l $2483a(pc), a4 */
    wr32(m, a2 + 0x34u, 0x00020000u);                              /* 0x023C20 move.l #$20000, $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x023C28 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x023C2C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x023C30 clr.l $40(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                         /* 0x023C34..0x023C3A */
        wr32(m, a2 + 0x34u, (uint32_t)(-(int32_t)rd32(m, a2 + 0x34u))); /* 0x023C3C neg.l $34(a2) */
    }
    d0w = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, a3 + 4u));         /* 0x023C40..0x023C44 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w < 0) {                                        /* 0x023C48 bmi.b $23c94 */
        if (rd16(m, a2 + 0x58u) != 0u) {                           /* 0x023C94..0x023C98 */
            return -1;                                             /* 0x023D98 (no capture reaches it yet, not counted) */
        }
        d0w = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, a3 + 4u));     /* 0x023C9C..0x023CA0 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w > 0) {                                    /* 0x023CA4 bgt.b $23cd2 */
            if ((int16_t)d0w <= 4) {                               /* 0x023CD2..0x023CD6 */
                goto L_023B3A;
            }
            return -1;                                             /* 0x023CDE (no capture reaches it yet, not counted) */
        }
        if ((int16_t)d0w <= -0x40) {                               /* 0x023CA6..0x023CAA cmpi.w #$ffc0, d0 ; bgt.b $23cc8 */
            r->a[4] = 0x000248A0u;                                 /* 0x023CAC lea.l $248a0(pc), a4 */
            if ((int16_t)rd16(m, a2 + 0x34u) < 0) {                /* 0x023CB0..0x023CB4 */
                wr32(m, a2 + 0x34u, 0xFFFCC000u);                  /* 0x023CC0 move.l #$fffcc000, $34(a2) */
            } else {
                wr32(m, a2 + 0x34u, 0x00034000u);                  /* 0x023CB6 move.l #$34000, $34(a2) */
            }
        }
        ret_f8a = 0x00023CCCu;                                     /* 0x023CC8 jsr $23f8a(pc) */
        ret_688 = 0x00023CD0u;                                     /* 0x023CCC jsr $24688(pc) */
        goto L_call_and_yield;
    }

    if (rd16(m, a2 + 0x58u) != 0u) {                               /* 0x023C4A..0x023C4E */
        return -1;                                                 /* 0x023D98 (no capture reaches it yet, not counted) */
    }
    d0w = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, a3 + 4u));         /* 0x023C52..0x023C56 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w < 0) {                                        /* 0x023C5A blt.b $23c88 */
        if ((int16_t)d0w >= -4) {                                  /* 0x023C88..0x023C8C */
            goto L_023B3A;
        }
        return -1;                                                 /* 0x023CDE (no capture reaches it yet, not counted) */
    }
    if ((int16_t)d0w >= 0x40) {                                    /* 0x023C5C..0x023C60 cmpi.w #$40, d0 ; blt.b $23c7e */
        r->a[4] = 0x000248A0u;                                     /* 0x023C62 lea.l $248a0(pc), a4 */
        if ((int16_t)rd16(m, a2 + 0x34u) < 0) {                    /* 0x023C66..0x023C6A */
            wr32(m, a2 + 0x34u, 0xFFFCC000u);                      /* 0x023C76 move.l #$fffcc000, $34(a2) */
        } else {
            wr32(m, a2 + 0x34u, 0x00034000u);                      /* 0x023C6C move.l #$34000, $34(a2) */
        }
    }
    ret_f8a = 0x00023C82u;                                         /* 0x023C7E jsr $23f8a(pc) */
    ret_688 = 0x00023C86u;                                         /* 0x023C82 jsr $24688(pc) */

L_call_and_yield:
    {
        uint32_t d0_hi = r->d[0] & 0xFFFF0000u;
        int16_t dy = (int16_t)(rd16(m, a3 + 8u) + 0x0070u - rd16(m, a2 + 8u));
        push_long(m, r, ret_f8a);
        if (Kk_023F8A(m, r) < 0) {
            return -1;
        }
        /* ROM 0x023F8A preserves D0 high word on dy != 0 (.w ops only); work around kk_023F8A.c clearing it. */
        if (dy != 0) {
            r->d[0] = d0_hi | (r->d[0] & 0x0000FFFFu);
        }
    }
    push_long(m, r, ret_688);
    return sKk_024688_yield(m, r);
}
