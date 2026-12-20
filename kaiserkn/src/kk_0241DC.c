/* ROM 0x0241DC: fighter AI/physics loop yielding a frame through helper 0x024688. */
#include "kk_auto.h"

static int sKk_024780(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint16_t d0w = rd16(m, a4 + 2u);                              /* 0x024780 move.w $2(a4),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((d0w & 0x8000u) != 0u) {                                  /* 0x024784 bmi.w $24802 */
        r->a[7] += 4u;                                            /* 0x024802 rts */
        return 0;
    }

    d0w = (uint16_t)(d0w + rd16(m, a2 + 0x16u));                  /* 0x024788 add.w $16(a2),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a2 + 0x18u, d0w);                                     /* 0x02478C move.w d0,$18(a2) */
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 4u));                /* 0x024790 move.w $4(a2),d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a2 + 8u) + rd16(m, a2 + 0x4Cu))); /* 0x024794..0x024798 */
    r->d[4] = (uint32_t)rd16(m, a2 + 0x10u);                      /* 0x02479C..0x02479E moveq #$0,d4 ; move.w $10(a2),d4 */
    {
        uint16_t d5w = (uint16_t)(rd16(m, a2 + 0x12u) | rd16(m, a2 + 0x0Cu)); /* 0x0247A2..0x0247A6 */
        uint16_t d1w = rd16(m, a4 + 4u);                          /* 0x0247AA move.w $4(a4),d1 */
        d5w ^= d1w;                                               /* 0x0247AE eor.w d1,d5 */
        r->d[1] = set_word(r->d[1], d1w);
        r->d[5] = set_word(r->d[5], d5w);
    }
    push_long(m, r, 0x000247B4u);                                 /* 0x0247B0 jsr $3e34.w */
    if (Kk_003E34(m, r) != 0)
        return -1;

    if (rd16(m, a2 + 0x14u) == 0x001Du &&                         /* 0x0247B4..0x0247B8 */
        (int16_t)rd16(m, a2 + 0x58u) > 3 &&                       /* 0x0247BC..0x0247C2 */
        rd8(m, a2 + 1u) != 0u) {                                  /* 0x0247C4..0x0247C8 */
        /* 0x0247CA..0x0247FE (no capture reaches it yet, not counted) */
        return -1;
    }

    r->a[7] += 4u;                                                /* 0x024802 rts */
    return 0;
}

static int sKk_024688(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint16_t d0w, d1w;
    uint32_t d1l, v;

L_024688:
    d0w = (uint16_t)(rd16(m, a2 + 0x62u) + 1u);                   /* 0x024688 addq.w #$1,$62(a2) */
    wr16(m, a2 + 0x62u, d0w);
    r->d[0] = set_word(r->d[0], d0w);                             /* 0x02468C move.w $62(a2),d0 */

L_024690:
    d1w = rd16(m, a4);                                            /* 0x024690 move.w (a4),d1 */
    r->d[1] = set_word(r->d[1], d1w);
    if ((d1w & 0x8000u) != 0u) {                                  /* 0x024692 bpl.b $2469e */
        a4 = rd32(m, a4 + 2u);                                    /* 0x024694 movea.l $2(a4),a4 */
        r->a[4] = a4;
        wr16(m, a2 + 0x62u, 0u);                                  /* 0x024698 clr.w $62(a2) */
        goto L_024688;                                            /* 0x02469C bra.b $24688 */
    }
    if ((int16_t)d0w > (int16_t)d1w) {                            /* 0x02469E cmp.w d1,d0 ; 0x0246A0 ble.b $246b4 */
        if (rd32(m, a4 + 0x0Cu) != 0u) {                          /* 0x0246A2..0x0246A6 */
            a4 += 0x1Au;                                          /* 0x0246A8 lea.l $1a(a4),a4 */
        } else {
            a4 += 0x10u;                                          /* 0x0246AE lea.l $10(a4),a4 */
        }
        r->a[4] = a4;
        goto L_024690;                                            /* 0x0246AC/0x0246B2 bra.b $24690 */
    }

    d1l = rd32(m, a2 + 0x34u);                                    /* 0x0246B4 move.l $34(a2),d1 */
    wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d1l);                     /* 0x0246B8 add.l d1,$4(a2) */
    d1l = rd32(m, a2 + 0x38u);                                    /* 0x0246BC move.l $38(a2),d1 */
    wr32(m, a2 + 0x34u, rd32(m, a2 + 0x34u) + d1l);               /* 0x0246C0 add.l d1,$34(a2) */
    d1l = rd32(m, a2 + 0x3Cu);                                    /* 0x0246C4 move.l $3c(a2),d1 */
    v = rd32(m, a2 + 8u) + d1l;                                   /* 0x0246C8 add.l d1,$8(a2) */
    wr32(m, a2 + 8u, v);
    if ((v & 0x80000000u) != 0u) {                                /* 0x0246CC bpl.b $246d2 */
        wr32(m, a2 + 8u, 0u);                                     /* 0x0246CE clr.l $8(a2) */
    }
    d1l = rd32(m, a2 + 0x40u);                                    /* 0x0246D2 move.l $40(a2),d1 */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x3Cu) + d1l);               /* 0x0246D6 add.l d1,$3c(a2) */
    r->d[1] = d1l;

    if (rd16(m, a2 + 0x14u) == 0x001Du &&                         /* 0x0246DA..0x0246E0 */
        (int16_t)rd16(m, a2 + 0x58u) > 3 &&                       /* 0x0246E2..0x0246E8 */
        rd8(m, a2 + 1u) != 0u) {                                  /* 0x0246EA..0x0246EE */
        /* 0x0246F0..0x02471A (no capture reaches it yet, not counted) */
        return -1;
    }

    push_long(m, r, 0x00024724u);                                 /* 0x024720 jsr $24780(pc) */
    if (sKk_024780(m, r) != 0)
        return -1;

    if (rd32(m, a4 + 0x0Cu) != 0u) {                              /* 0x024724..0x024728 */
        r->a[0] = a4;                                             /* 0x02472A movea.l a4,a0 */
        push_long(m, r, 0x00024732u);                             /* 0x02472C jsr $3c5cc.l */
        if (Kk_03C5CC(m, r) != 0)
            return -1;
    }
    if (rd32(m, a4 + 8u) != 0u) {                                 /* 0x024732..0x024736 */
        r->a[0] = a4;                                             /* 0x024738 movea.l a4,a0 */
        push_long(m, r, 0x00024740u);                             /* 0x02473A jsr $3c546.l */
        if (Kk_03C546(m, r) != 0)
            return -1;
    }

    push_word(m, r, 0x0001u);                                     /* 0x024740 move.w #$1,-(a7) */
    push_long(m, r, 0x00024748u);                                 /* 0x024744 jsr $a86.w */
    r->pc = 0x000A86u;
    return 1;
}

static int sKk_02449E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d0w = rd16(m, a2 + 0x0Cu);                           /* 0x02449E move.w $c(a2),d0 */
    uint16_t d1w = rd16(m, a3 + 0x0Cu);                           /* 0x0244A2 move.w $c(a3),d1 */
    d0w ^= d1w;                                                   /* 0x0244A6 eor.w d1,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    if (d0w == 0u) {                                              /* 0x0244A8 beq.b $244e0 */
        r->a[7] += 4u;                                            /* 0x0244E0 rts */
        return 0;
    }

    r->a[4] = 0x00024BCAu;                                        /* 0x0244B8 lea.l $24bca(pc),a4 */
    wr32(m, a2 + 0x34u, 0u);                                      /* 0x0244BC clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                      /* 0x0244C0 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                      /* 0x0244C4 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                      /* 0x0244C8 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                      /* 0x0244CC clr.w $62(a2) */
    r->d[7] = 5u;                                                 /* 0x0244D0 moveq #$5,d7 */
    push_long(m, r, 0x000244D6u);                                 /* 0x0244D2 jsr $24688(pc) */
    return sKk_024688(m, r);
}

static int sKk_0244AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d0w = rd16(m, a2 + 0x0Cu);                           /* 0x0244AC move.w $c(a2),d0 */
    uint16_t d1w = rd16(m, a3 + 0x0Cu);                           /* 0x0244B0 move.w $c(a3),d1 */
    d0w ^= d1w;                                                   /* 0x0244B4 eor.w d1,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    if (d0w != 0u) {                                              /* 0x0244B6 bne.b $244e0 */
        r->a[7] += 4u;                                            /* 0x0244E0 rts */
        return 0;
    }

    r->a[4] = 0x00024BCAu;                                        /* 0x0244B8 lea.l $24bca(pc),a4 */
    wr32(m, a2 + 0x34u, 0u);                                      /* 0x0244BC clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                      /* 0x0244C0 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                      /* 0x0244C4 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                      /* 0x0244C8 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                      /* 0x0244CC clr.w $62(a2) */
    r->d[7] = 5u;                                                 /* 0x0244D0 moveq #$5,d7 */
    push_long(m, r, 0x000244D6u);                                 /* 0x0244D2 jsr $24688(pc) */
    return sKk_024688(m, r);
}

static int cmp16_s(uint16_t dst, uint16_t src)
{
    uint16_t res = (uint16_t)(dst - src);
    int n = (res & 0x8000u) != 0u;
    int v = (((dst ^ src) & (dst ^ res)) & 0x8000u) != 0u;
    if (res == 0u) return 0;
    return (n != v) ? -1 : 1;
}

int Kk_0241DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d0w, d1w;
    int rc;

    if (rd16(m, a2 + 0x58u) != 0u) {                              /* 0x0241DC..0x0241E0 */
        /* 0x0244E2 (no capture reaches it yet, not counted) */
        return -1;
    }
    if (rd16(m, a3 + 0x58u) == 0x004Au) {                         /* 0x0241E4..0x0241EA */
        /* 0x024640 (no capture reaches it yet, not counted) */
        return -1;
    }

    if (rd32(m, a3 + 0x34u) == 0u) {                              /* 0x0241EE..0x0241F2 */
        d0w = rd16(m, a2 + 4u);                                   /* 0x0241F4 move.w $4(a2),d0 */
        d1w = rd16(m, a3 + 4u);                                   /* 0x0241F8 move.w $4(a3),d1 */
        if ((rd8(m, a3 + 0x0Cu) & 1u) == 0u) {                    /* 0x0241FC..0x024202 btst.b #$0,$c(a3) ; bne.b $24206 */
            uint16_t t = d0w; d0w = d1w; d1w = t;                 /* 0x024204 exg.l d0,d1 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
        }
        d0w = (uint16_t)(d0w - 0x0020u);                          /* 0x024206 subi.w #$20,d0 */
        {
            int c = cmp16_s(d0w, d1w);                            /* 0x02420A sub.w d1,d0 */
            d0w = (uint16_t)(d0w - d1w);
            r->d[0] = set_word(r->d[0], d0w);
            r->d[1] = set_word(r->d[1], d1w);
            if (c < 0) {                                          /* 0x02420C blt.w $24380 */
                goto L_024380;
            }
            if (c > 0) {                                          /* 0x024210 bgt.b $2427a */
                goto L_02427A;
            }
        }
        if (rd8(m, r->a[5] + 0x139Au) == 1u) {                    /* 0x024212..0x024218 */
            /* 0x0245F6 (no capture reaches it yet, not counted) */
            return -1;
        }
        wr16(m, a2 + 0x0Cu, rd16(m, a3 + 0x0Cu));                 /* 0x02421C move.w $c(a3),$c(a2) */
        goto L_02426E;                                            /* 0x024222 bra.b $2426e */
    }

    if ((rd8(m, a3 + 0x0Cu) & 1u) != 0u) {                        /* 0x024224..0x02422A */
        d0w = (uint16_t)(rd16(m, a2 + 4u) - 0x0020u - rd16(m, a3 + 4u)); /* 0x02422C..0x024234 */
        if ((d0w & 0x8000u) != 0u) {                              /* 0x024238 bpl.b $24246 */
            d0w = (uint16_t)(0u - d0w);                           /* 0x02423A neg.w d0 */
            r->d[0] = set_word(r->d[0], d0w);
            if (cmp16_s(d0w, 0x0030u) >= 0) {                     /* 0x02423C..0x024240 */
                goto L_024380;
            }
        } else {
            r->d[0] = set_word(r->d[0], d0w);
            if (cmp16_s(d0w, 0x0030u) >= 0) {                     /* 0x024246..0x02424A */
                goto L_02427A;
            }
        }
    } else {
        d0w = (uint16_t)(rd16(m, a3 + 4u) - 0x0020u - rd16(m, a2 + 4u)); /* 0x02424E..0x024256 */
        if ((d0w & 0x8000u) != 0u) {                              /* 0x02425A bpl.b $24268 */
            d0w = (uint16_t)(0u - d0w);                           /* 0x02425C neg.w d0 */
            r->d[0] = set_word(r->d[0], d0w);
            if (cmp16_s(d0w, 0x0030u) >= 0) {                     /* 0x02425E..0x024262 */
                goto L_024380;
            }
        } else {
            r->d[0] = set_word(r->d[0], d0w);
            if (cmp16_s(d0w, 0x0030u) >= 0) {                     /* 0x024268..0x02426C */
                goto L_02427A;
            }
        }
    }

L_02426E:
    wr16(m, a2 + 0x5Au, 0u);                                      /* 0x02426E clr.w $5a(a2) */
    push_long(m, r, 0x00024276u);                                 /* 0x024272 jsr $24688(pc) */
    rc = sKk_024688(m, r);
    return (rc < 0) ? -1 : 0;

L_02427A:
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, a3 + 0x0Cu);       /* 0x02427A move.b $c(a3),d6 */
    push_long(m, r, r->d[6]);                                     /* 0x02427E movem.l d6,-(a7) */
    push_long(m, r, 0x00024286u);                                 /* 0x024282 jsr $2449e(pc) */
    rc = sKk_02449E(m, r);
    if (rc != 0)
        return (rc < 0) ? -1 : 0;

    r->d[6] = rd32(m, r->a[7]);                                   /* 0x024286 movem.l (a7)+,d6 */
    r->a[7] += 4u;
    r->a[4] = 0x00024B84u;                                        /* 0x02428A lea.l $24b84(pc),a4 */
    wr32(m, a2 + 0x34u, 0x00020000u);                             /* 0x02428E move.l #$20000,$34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                      /* 0x024296 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                      /* 0x02429A clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                      /* 0x02429E clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                      /* 0x0242A2 clr.w $62(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                        /* 0x0242A6..0x0242AC */
        wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));            /* 0x0242AE neg.l $34(a2) */
    }
    if ((r->d[6] & 1u) != 0u) {                                   /* 0x0242B2..0x0242B6 */
        if (rd16(m, a2 + 0x58u) != 0u) return -1;                 /* 0x0242B8..0x0242BC */
        if ((rd8(m, a3 + 0x0Cu) & 1u) == 0u) return -1;           /* 0x0242C0..0x0242C6 */
        d0w = (uint16_t)(rd16(m, a3 + 4u) + 0x0020u);             /* 0x0242CA..0x0242CE */
        r->d[0] = set_word(r->d[0], d0w);
        if (cmp16_s(d0w, rd16(m, a2 + 4u)) >= 0) {                /* 0x0242D2..0x0242D6 */
            d0w = (uint16_t)(d0w - rd16(m, a2 + 4u));             /* 0x024302 */
            r->d[0] = set_word(r->d[0], d0w);
            if (cmp16_s(d0w, 4u) > 0) return -1;                  /* 0x024306..0x02430A */
            d0w = (uint16_t)(rd16(m, a3 + 4u) + 0x0020u);         /* 0x02430E..0x024316 */
            r->d[0] = set_word(r->d[0], d0w);
            wr16(m, a2 + 4u, d0w);
            r->pc = 0x0002418Eu;                                  /* 0x02431A bra.w $2418e */
            return 0;
        }
        d0w = (uint16_t)(d0w - rd16(m, a2 + 4u));                 /* 0x0242DA */
        r->d[0] = set_word(r->d[0], d0w);
        if (cmp16_s(d0w, 0xFFC0u) <= 0) {                         /* 0x0242DE..0x0242E2 */
            if ((rd16(m, a2 + 0x34u) & 0x8000u) == 0u) {          /* 0x0242E4..0x0242E8 */
                wr32(m, a2 + 0x34u, 0x00034000u);                 /* 0x0242EA */
            } else {
                wr32(m, a2 + 0x34u, 0xFFFCC000u);                 /* 0x0242F4 */
            }
        }
        push_long(m, r, 0x00024300u);                             /* 0x0242FC jsr $24688(pc) */
        rc = sKk_024688(m, r);
        return (rc < 0) ? -1 : 0;
    }

    /* 0x02431E */
    if (rd16(m, a2 + 0x58u) != 0u) return -1;                     /* 0x02431E..0x024322 */
    if ((rd8(m, a3 + 0x0Cu) & 1u) != 0u) goto L_024380;           /* 0x024326..0x02432C */
    d0w = (uint16_t)(rd16(m, a3 + 4u) - 0x0020u);                 /* 0x02432E..0x024332 */
    r->d[0] = set_word(r->d[0], d0w);
    if (cmp16_s(d0w, rd16(m, a2 + 4u)) <= 0) {                    /* 0x024336..0x02433A */
        d0w = (uint16_t)(d0w - rd16(m, a2 + 4u));                 /* 0x024364 */
        r->d[0] = set_word(r->d[0], d0w);
        if (cmp16_s(d0w, 0xFFFCu) < 0) goto L_024380;             /* 0x024368..0x02436C */
        d0w = (uint16_t)(rd16(m, a3 + 4u) - 0x0020u);             /* 0x024370..0x024378 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a2 + 4u, d0w);
        r->pc = 0x0002418Eu;                                      /* 0x02437C bra.w $2418e */
        return 0;
    }
    d0w = (uint16_t)(d0w - rd16(m, a2 + 4u));                     /* 0x02433C */
    r->d[0] = set_word(r->d[0], d0w);
    if (cmp16_s(d0w, 0x0040u) >= 0) {                             /* 0x024340..0x024344 */
        if ((rd16(m, a2 + 0x34u) & 0x8000u) == 0u) {              /* 0x024346..0x02434A */
            wr32(m, a2 + 0x34u, 0x00034000u);                     /* 0x02434C */
        } else {
            wr32(m, a2 + 0x34u, 0xFFFCC000u);                     /* 0x024356 */
        }
    }
    push_long(m, r, 0x00024362u);                                 /* 0x02435E jsr $24688(pc) */
    rc = sKk_024688(m, r);
    return (rc < 0) ? -1 : 0;

L_024380:
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, a3 + 0x0Cu);       /* 0x024380 move.b $c(a3),d6 */
    push_long(m, r, r->d[6]);                                     /* 0x024384 movem.l d6,-(a7) */
    push_long(m, r, 0x0002438Cu);                                 /* 0x024388 jsr $244ac(pc) */
    rc = sKk_0244AC(m, r);
    if (rc != 0)
        return (rc < 0) ? -1 : 0;

    r->d[6] = rd32(m, r->a[7]);                                   /* 0x02438C movem.l (a7)+,d6 */
    r->a[7] += 4u;
    r->a[4] = 0x00024B84u;                                        /* 0x024390 lea.l $24b84(pc),a4 */
    wr32(m, a2 + 0x34u, 0x00020000u);                             /* 0x024394 move.l #$20000,$34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                      /* 0x02439C clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                      /* 0x0243A0 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                      /* 0x0243A4 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                      /* 0x0243A8 clr.w $62(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                        /* 0x0243AC..0x0243B2 */
        wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));            /* 0x0243B4 neg.l $34(a2) */
    }
    if ((r->d[6] & 1u) != 0u) {                                   /* 0x0243B8..0x0243BC */
        if (rd16(m, a2 + 0x58u) != 0u) return -1;                 /* 0x0243BE..0x0243C2 */
        if ((rd8(m, a3 + 0x0Cu) & 1u) == 0u) goto L_024486;       /* 0x0243C6..0x0243CC */
        d0w = (uint16_t)(rd16(m, a3 + 4u) + 0x0020u);             /* 0x0243D0..0x0243D4 */
        r->d[0] = set_word(r->d[0], d0w);
        if (cmp16_s(d0w, rd16(m, a2 + 4u)) <= 0) {                /* 0x0243D8..0x0243DC */
            d0w = (uint16_t)(d0w - rd16(m, a2 + 4u));             /* 0x024406 */
            r->d[0] = set_word(r->d[0], d0w);
            if (cmp16_s(d0w, 0xFFFCu) < 0) goto L_02427A;         /* 0x02440A..0x02440E */
            d0w = (uint16_t)(rd16(m, a3 + 4u) + 0x0020u);         /* 0x024412..0x02441A */
            r->d[0] = set_word(r->d[0], d0w);
            wr16(m, a2 + 4u, d0w);
            r->pc = 0x0002418Eu;                                  /* 0x02441E bra.w $2418e */
            return 0;
        }
        d0w = (uint16_t)(d0w - rd16(m, a2 + 4u));                 /* 0x0243DE */
        r->d[0] = set_word(r->d[0], d0w);
        if (cmp16_s(d0w, 0x0040u) >= 0) {                         /* 0x0243E2..0x0243E6 */
            if ((rd16(m, a2 + 0x34u) & 0x8000u) == 0u) {          /* 0x0243E8..0x0243EC */
                wr32(m, a2 + 0x34u, 0x00034000u);                 /* 0x0243EE */
            } else {
                wr32(m, a2 + 0x34u, 0xFFFCC000u);                 /* 0x0243F8 */
            }
        }
        push_long(m, r, 0x00024404u);                             /* 0x024400 jsr $24688(pc) */
        rc = sKk_024688(m, r);
        return (rc < 0) ? -1 : 0;
    }

    if (rd16(m, a2 + 0x58u) != 0u) return -1;                     /* 0x024422..0x024426 */
    if ((rd8(m, a3 + 0x0Cu) & 1u) != 0u) goto L_024486;           /* 0x02442A..0x024430 */
    d0w = (uint16_t)(rd16(m, a3 + 4u) - 0x0020u);                 /* 0x024434..0x024438 */
    r->d[0] = set_word(r->d[0], d0w);
    if (cmp16_s(d0w, rd16(m, a2 + 4u)) >= 0) {                    /* 0x02443C..0x024440 */
        d0w = (uint16_t)(d0w - rd16(m, a2 + 4u));                 /* 0x02446A */
        r->d[0] = set_word(r->d[0], d0w);
        if (cmp16_s(d0w, 4u) > 0) goto L_02427A;                  /* 0x02446E..0x024472 */
        d0w = (uint16_t)(rd16(m, a3 + 4u) - 0x0020u);             /* 0x024476..0x02447E */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a2 + 4u, d0w);
        r->pc = 0x0002418Eu;                                      /* 0x024482 bra.w $2418e */
        return 0;
    }
    d0w = (uint16_t)(d0w - rd16(m, a2 + 4u));                     /* 0x024442 */
    r->d[0] = set_word(r->d[0], d0w);
    if (cmp16_s(d0w, 0xFFC0u) <= 0) {                             /* 0x024446..0x02444A */
        if ((rd16(m, a2 + 0x34u) & 0x8000u) == 0u) {              /* 0x02444C..0x024450 */
            wr32(m, a2 + 0x34u, 0x00034000u);                     /* 0x024452 */
        } else {
            wr32(m, a2 + 0x34u, 0xFFFCC000u);                     /* 0x02445C */
        }
    }
    push_long(m, r, 0x00024468u);                                 /* 0x024464 jsr $24688(pc) */
    rc = sKk_024688(m, r);
    return (rc < 0) ? -1 : 0;

L_024486:
    d0w = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, a3 + 4u));        /* 0x024486..0x02448A */
    if ((d0w & 0x8000u) != 0u) d0w = (uint16_t)(0u - d0w);        /* 0x02448E..0x024490 */
    r->d[0] = set_word(r->d[0], d0w);
    if (cmp16_s(d0w, 0x0020u) <= 0) goto L_024380;                /* 0x024492..0x024496 */
    goto L_02427A;                                                /* 0x02449A bra.w $2427a */
}
