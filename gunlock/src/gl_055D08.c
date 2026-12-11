/* ROM 0x055D08: count down boss phase timer $DE(A4), set up sprite animations via 0x002CCA, and tail-jump to 0x05720C. */
#include "gl_auto.h"

/* 0x03A3B8 (no capture reaches it yet, not counted): allocate an enemy/effect slot in 0x414208/0x418A08 and init type D3.w. */
static int sub_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7;

    push_long(m, r, r->d[7]);                                      /* 0x03A3B8 move.l d7, -(a7) */
    uint8_t tog = (uint8_t)(~rd8(m, a5 + 0x6209u));                 /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, tog);
    if ((int8_t)tog >= 0) {                                         /* 0x03A3BE bmi.b $3a3de */
        a1 = 0x00414208u;                                           /* 0x03A3C0 lea.l $414208.l, a1 */
        d7 = 0x002Fu;                                               /* 0x03A3C6 move.w #$2f, d7 */
        for (;;) {
            if (rd16(m, a1) == 0u) break;                           /* 0x03A3CA tst.w (a1) ; beq.b $3a3fc */
            a1 += 0x0180u;                                          /* 0x03A3CE lea.l $180(a1), a1 */
            if (d7 == 0u) {                                         /* 0x03A3D2 dbra d7, $3a3ca */
                r->d[7] = rd32(m, r->a[7]);
                r->a[7] += 4u;
                r->a[1] = 0u;
                r->a[7] += 4u;
                return 0;
            }
            d7--;
        }
    } else {
        a1 = 0x00418A08u;
        d7 = 0x002Fu;
        for (;;) {
            a1 -= 0x0180u;
            if (rd16(m, a1) == 0u) break;
            if (d7 == 0u) {
                r->d[7] = rd32(m, r->a[7]);
                r->a[7] += 4u;
                r->a[1] = 0u;
                r->a[7] += 4u;
                return 0;
            }
            d7--;
        }
    }

    uint16_t d3 = (uint16_t)r->d[3];                                /* 0x03A3FC */
    wr16(m, a1, d3);                                                /* 0x03A3FC move.w d3, (a1) */
    wr32(m, a1 + 0x0004u, rd32(m, 0x0003904Cu + (uint32_t)(int16_t)d3 * 4u)); /* 0x03A3FE */
    wr32(m, a1 + 0x0008u, r->d[0]);                                 /* 0x03A406 movem.l d0-d2, $8(a1) */
    wr32(m, a1 + 0x000Cu, r->d[1]);
    wr32(m, a1 + 0x0010u, r->d[2]);
    wr32(m, a1 + 0x0040u, r->d[4]);                                 /* 0x03A40C move.l d4, $40(a1) */
    wr32(m, a1 + 0x003Cu, 0u);                                      /* 0x03A410 clr.l $3c(a1) */
    wr16(m, a1 + 0x0034u, 0u);                                      /* 0x03A414 clr.w $34(a1) */
    wr16(m, a1 + 0x003Au, 0u);                                      /* 0x03A418 clr.w $3a(a1) */
    wr16(m, a1 + 0x0024u, 0x07FFu);                                 /* 0x03A41C move.w #$7ff, $24(a1) */
    wr16(m, a1 + 0x0026u, 0x07FFu);                                 /* 0x03A422 move.w #$7ff, $26(a1) */

    r->a[1] = a1;
    r->d[7] = rd32(m, r->a[7]);                                     /* 0x03A428 move.l (a7)+, d7 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                  /* 0x03A42C rts */
    return 0;
}

/* 0x03BBAA (no capture reaches it yet, not counted): spawn child object type 0x0B linked to parent A4. */
static int sub_03BBAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    r->d[4] = rd32(m, a4 + 0x0046u);                                /* 0x03BBAA move.l $46(a4), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                 /* 0x03BBAE move.w d0, d4 */
    r->d[3] = 0x0000000Bu;                                          /* 0x03BBB0 moveq #$b, d3 */
    push_long(m, r, 0x0003BBB8u);                                   /* 0x03BBB2 jsr $3a3b8.l */
    if (sub_03A3B8(m, r) < 0) return -1;
    if (r->a[1] != 0u) {                                            /* 0x03BBB8 beq.b $3bbc6 */
        wr32(m, r->a[1] + 0x0064u, r->a[0]);                        /* 0x03BBBA move.l a0, $64(a1) */
        r->a[0] = a4 + 0x0008u;                                     /* 0x03BBBE lea.l $8(a4), a0 */
        wr32(m, r->a[1] + 0x0060u, r->a[0]);                        /* 0x03BBC2 move.l a0, $60(a1) */
    }
    r->a[7] += 4u;                                                  /* 0x03BBC6 rts */
    return 0;
}

/* ROM 0x025676: jsr 0x256AA ; bra.w 0x25930 (0x25930 does the rts). */
static int sGl_025676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0002567Au);
    if (Gl_0256AA(m, r) < 0) return -1;
    return Gl_025930(m, r);
}

/* ROM 0x058620: left-wing player-shot hit check across 3 hitboxes. */
static int sub_058620(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a2, x, y, d0, d1, d6, d7;
    uint16_t cnt;

    d0 = (r->d[0] & 0xFFFFFF00u) | (uint32_t)rd8(m, a4 + 0x00C5u); /* 0x058620 move.b $c5(a4),d0 */
    r->d[0] = d0;
    if ((uint8_t)d0 == 0u) {                                        /* 0x058624 bne.b $5863c */
        a2 = 0x000585C0u;
        d7 = 2u;
        d6 = 0u;
        wr16(m, a4 + 0x02DCu, 0x023Fu);
        wr8(m, a4 + 0x02DEu, 0x01u);
    } else {
        a2 = 0x000585F0u;
        d7 = 2u;
        d6 = 0u;
        wr16(m, a4 + 0x02DCu, 0u);
        wr8(m, a4 + 0x02DEu, 0x02u);
    }
    r->a[2] = a2;
    r->d[6] = d6;
    r->d[7] = d7;

    for (;;) {
        r->d[2] = rd32(m, a2);                                      /* 0x05864E movem.l (a2)+,d2-d5 */
        r->d[3] = rd32(m, a2 + 4u);
        r->d[4] = rd32(m, a2 + 8u);
        r->d[5] = rd32(m, a2 + 12u);
        a2 += 16u;
        r->a[2] = a2;
        x = rd32(m, a4 + 0x0008u);
        y = rd32(m, a4 + 0x000Cu);
        r->d[2] += x;
        r->d[3] += x;
        r->d[4] += y;
        r->d[5] += y;
        push_long(m, r, 0x00058668u);                               /* 0x058662 jsr $25676.l */
        if (sGl_025676(m, r) < 0) return -1;

        d1 = r->d[1];
        d0 = (r->d[0] & 0xFFFF0000u) | (d1 & 0x0000FFFFu);
        d1 = (d1 & 0xFFFF0000u) | (d1 & 0x0000C000u);
        d0 = (d0 & 0xFFFF0000u) | (d0 & 0x00003FFFu);
        d6 = r->d[6] + d0;
        d6 = (d6 & 0xFFFF0000u) | (d6 & 0x00003FFFu);
        d6 = (d6 << 16) | (d6 >> 16);
        d6 = (d6 & 0xFFFF0000u) | ((d6 | d1) & 0x0000FFFFu);
        d6 = (d6 << 16) | (d6 >> 16);
        r->d[1] = d1;
        r->d[6] = d6;
        cnt = (uint16_t)((uint16_t)d7 - 1u);                        /* 0x05867E dbra d7,$5864e */
        d7 = (d7 & 0xFFFF0000u) | (uint32_t)cnt;
        r->d[7] = d7;
        if (cnt != 0xFFFFu)
            continue;
        break;
    }

    d0 = set_word(r->d[0], (uint16_t)d6);                           /* 0x058682 move.w d6,d0 */
    r->d[0] = d0;
    if ((uint16_t)d6 != 0u) {                                       /* 0x058684 beq.w $58716 */
        int16_t hp = (int16_t)(rd16(m, a4 + 0x007Au) - (uint16_t)d0); /* 0x058688 sub.w d0, $7a(a4) */
        wr16(m, a4 + 0x007Au, (uint16_t)hp);
        if (hp < 0) {                                               /* 0x05868C bmi.b $586c2 */
            wr8(m, a4 + 0x00C5u, 2u);                               /* 0x0586C2 move.b #$2, $c5(a4) */
            if (rd8(m, a4 + 0x0122u) == 0u) {                       /* 0x0586C8 tst.b $122(a4) ; bne */
                wr16(m, a4 + 0x02B4u, 0u);
                wr8(m, a4 + 0x02B6u, 0u);
                wr32(m, a4 + 0x0004u, 0x00056E6Au);
            }
            goto L_586DE;
        }
        uint16_t thresh = rd16(m, a4 + 0x02DCu);
        uint16_t rem = (uint16_t)((uint16_t)hp - thresh);
        r->d[0] = set_word(r->d[0], rem);                           /* 0x05868E..058692 */
        if ((uint16_t)hp > thresh) {                                /* 0x058696 bhi.b $5870a */
            goto L_5870A;
        }
        wr8(m, a4 + 0x00C5u, rd8(m, a4 + 0x02DEu));                 /* 0x058698 */
        r->d[0] = 0u;                                               /* 0x05869E */
        r->a[0] = 0x000591D0u;                                      /* 0x0586A0 */
        push_long(m, r, 0x000586AAu);                               /* 0x0586A4 jsr $3bbaa.l */
        if (sub_03BBAA(m, r) < 0) return -1;
        if (rd8(m, a4 + 0x0122u) == 0u) {
            wr16(m, a4 + 0x02B4u, 0u);
            wr8(m, a4 + 0x02B6u, 0u);
            wr32(m, a4 + 0x0004u, 0x00056E6Au);
        }
    L_586DE:
        d6 = (d6 << 16) | (d6 >> 16);                               /* 0x0586DE swap d6 */
        r->d[6] = d6;
        r->d[1] = set_word(r->d[1], (uint16_t)d6);                  /* 0x0586E0 move.w d6, d1 */
        r->d[0] = ((int16_t)rd16(m, a4 + 0x007Au) < 0) ? 0x5000u : 0x2000u; /* 0x0586E2..0586EE */
        push_long(m, r, 0x000586FAu);                               /* 0x0586F4 jsr $1f24.l */
        if (Gl_001F24(m, r) < 0) return -1;
        wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 5u)); /* 0x0586FA */
        r->d[0] = 0u;                                               /* 0x0586FE */
        r->a[0] = 0x00059172u;                                      /* 0x058700 */
        push_long(m, r, 0x0005870Au);                               /* 0x058704 jsr $3bbaa.l */
        if (sub_03BBAA(m, r) < 0) return -1;
    L_5870A:
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0082u));         /* 0x05870A move.w $82(a4), d0 */
        if ((int16_t)r->d[0] < 0) {                                 /* 0x05870E bpl.b $58716 */
            r->d[0] = 1u;                                           /* 0x058710 moveq #$1, d0 */
            wr16(m, a4 + 0x0082u, 1u);                              /* 0x058712 move.w d0, $82(a4) */
        }
    }

    r->a[7] = sp + 4u;                                              /* 0x058716 rts */
    return 0;
}

/* 0x05838E (no capture reaches it yet, not counted) */
static int sub_05838E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 5u));
    r->d[0] = 0x00005000u;
    push_long(m, r, 0x0005839Eu);
    if (Gl_001F24(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);
    r->a[0] = 0x000583F6u;
    push_long(m, r, 0x000583AAu);
    if (sub_03BBAA(m, r) < 0) return -1;
    wr16(m, a4 + 0x02B4u, 0u);
    wr8(m, a4 + 0x02B6u, 0u);
    if (rd8(m, a4 + 0x0122u) == 0u) {
        wr32(m, a4 + 0x0004u, 0x00056E6Au);
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x05720C: shared boss render & collision tick */
static int sub_05720C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    uint8_t b274 = (uint8_t)(rd8(m, a4 + 0x0274u) + 1u);            /* 0x05720C addq.b #$1, $274(a4) */
    wr8(m, a4 + 0x0274u, b274);
    uint16_t d0 = ((b274 & 1u) != 0u) ? 0x00A2u : 0x009Eu;          /* 0x057210..05721C */
    wr16(m, a4 + 0x0276u, d0);                                      /* 0x057220 move.w d0, $276(a4) */
    r->d[0] = set_word(r->d[0], d0);

    if (rd8(m, a4 + 0x010Cu) != 0u) {                               /* 0x057224 tst.b $10c(a4) ; beq.b $57282 */
        r->a[0] = 0x00055684u;
        uint16_t diff = (uint16_t)(0x1A3Fu - rd16(m, a4 + 0x0036u));
        uint32_t d2 = diff;
        if (diff != 0u) {
            if ((int16_t)diff < 0x00E0) {
                d2 = 0u;
            } else {
                uint16_t q = (uint16_t)(d2 / 0x00E0u);
                int16_t sq = (int16_t)q >> 1;
                d2 = (uint32_t)(sq & 0x001F);
                if ((int16_t)d2 >= 0x13) d2 = 0x13u;
                d2 = (uint32_t)(uint16_t)((uint16_t)d2 << 4);
            }
            uint32_t a0 = 0x00055684u + d2;
            wr32(m, a4 + 0x0294u, a0);
            r->a[0] = a0;
            r->d[1] = 5u;
            r->d[0] = set_word(r->d[0], 0x6784u);
            push_long(m, r, 0x0005726Cu);
            if (Gl_002C50(m, r) < 0) return -1;
            a0 = 0x000557C4u + d2;
            wr32(m, a4 + 0x0298u, a0);
            r->a[0] = a0;
            r->d[1] = 5u;
            r->d[0] = set_word(r->d[0], 0x6884u);
            push_long(m, r, 0x00057282u);
            if (Gl_002C50(m, r) < 0) return -1;
        }
    }

    /* 0x057282 */
    int16_t z10 = (int16_t)(((int32_t)rd32(m, a4 + 0x0010u) >> 8) + 0x0100); /* 0x057288..057294 */
    int32_t d1s = 0x00012000 / z10;                                 /* 0x057298 divs.w d0, d1 */
    int16_t d4 = (int16_t)(0x0100 - (int16_t)d1s);                  /* 0x05729A..05729E */
    if (d4 < 0) d4 = 0;                                             /* 0x0572A0..0572A2 */
    wr16(m, a4 + 0x0044u, (uint16_t)d4);                            /* 0x0572A4 move.w d4, $44(a4) */
    r->d[4] = set_word(r->d[4], (uint16_t)d4);

    int32_t px = (int32_t)(rd32(m, a4 + 0x0008u) - rd32(m, a5 - 0x2968u)); /* 0x0572A8..0572BA */
    int32_t py = (int32_t)rd32(m, a4 + 0x000Cu);
    int16_t z2 = (int16_t)(((int32_t)rd32(m, a4 + 0x0010u) >> 8) + 0x0100);
    int16_t sx = (int16_t)(px / z2);                                /* 0x0572BE divs.w d2, d0 */
    int16_t sy = (int16_t)(py / z2);                                /* 0x0572C0 divs.w d2, d1 */
    wr16(m, a4 + 0x0024u, (uint16_t)sx);                            /* 0x0572C2 move.w d0, $24(a4) */
    wr16(m, a4 + 0x0026u, (uint16_t)sy);                            /* 0x0572C6 move.w d1, $26(a4) */

    r->d[0] = ((uint32_t)(uint16_t)(px % z2) << 16) | (uint16_t)sx;
    r->d[1] = ((uint32_t)(uint16_t)(py % z2) << 16) | (uint16_t)sy;
    r->d[2] = rd32(m, a4 + 0x0010u);                                /* 0x0572CA move.l $10(a4), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));             /* 0x0572CE move.w $46(a4), d3 */
    r->d[5] = 0u;                                                   /* 0x0572D2 moveq #$0, d5 */
    r->a[0] = 0x000C1CCEu;                                          /* 0x0572D4 lea.l $c1cce.l, a0 */
    push_long(m, r, 0x000572E0u);                                   /* 0x0572DA jsr $29a60.l */
    if (Gl_029A60(m, r) < 0) return -1;

    if (rd8(m, a4 + 0x0062u) != 0u) {                               /* 0x0572E0 tst.b $62(a4) ; beq.w $5736c */
        /* 0x0572E8 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x05736C */
    if (rd8(m, a4 + 0x00C7u) == 0u) {                               /* 0x05736C tst.b $c7(a4) ; bne.w $5745e */
        int killed = 0;
        if (rd8(m, a4 + 0x0062u) == 0u && rd8(m, a4 + 0x0118u) == 0u) { /* 0x057374..05737E */
            r->a[0] = a4 + 0x00B4u;                                 /* 0x057380 lea.l $b4(a4), a0 */
            push_long(m, r, 0x0005738Au);                           /* 0x057384 jsr $307f8.l */
            if (Gl_0307F8(m, r) < 0) return -1;
            uint16_t hit = (uint16_t)r->d[1] & 0x3FFFu;             /* 0x05738A..05738C */
            r->d[0] = set_word(r->d[0], hit);
            if (hit != 0u) {                                        /* 0x057390 beq.b $573be */
                int16_t hp = (int16_t)(rd16(m, a4 + 0x009Au) - hit); /* 0x057392 sub.w d0, $9a(a4) */
                wr16(m, a4 + 0x009Au, (uint16_t)hp);
                if (hp < 0) {                                       /* 0x057396 bpl.b $573b2 */
                    r->d[5] = 1u;                                   /* 0x057398 moveq #$1, d5 */
                    push_long(m, r, 0x0005739Eu);                   /* 0x05739A jsr $5838e(pc) */
                    if (sub_05838E(m, r) < 0) return -1;
                    r->a[0] = a4 + 0x00B4u;                         /* 0x05739E lea.l $b4(a4), a0 */
                    push_long(m, r, 0x000573A8u);                   /* 0x0573A2 jsr $30884.l */
                    if (Gl_030884(m, r) < 0) return -1;
                    wr8(m, a4 + 0x00C7u, 1u);                       /* 0x0573A8 move.b #$1, $c7(a4) */
                    killed = 1;                                     /* 0x0573AE jmp $5745e(pc) */
                } else {
                    if ((int16_t)rd16(m, a4 + 0x0092u) < 0)         /* 0x0573B2 tst.w $92(a4) ; bpl */
                        wr16(m, a4 + 0x0092u, 1u);                  /* 0x0573B8 move.w #$1, $92(a4) */
                }
            }
        }
        if (!killed) {
            r->d[5] = 0u;                                           /* 0x0573BE moveq #$0, d5 */
            uint16_t d3 = rd16(m, a4 + 0x0046u);                    /* 0x0573C0 move.w $46(a4), d3 */
            if (rd16(m, a5 - 0x5CE4u) == 0u) {                      /* 0x0573C4 tst.w -$5ce4(a5) ; bne */
                int16_t w92 = (int16_t)rd16(m, a4 + 0x0092u);       /* 0x0573CA move.w $92(a4), d0 */
                if (w92 >= 0) {                                     /* 0x0573CE bmi.b $573da */
                    w92--;                                          /* 0x0573D0 subq.w #$1, d0 */
                    wr16(m, a4 + 0x0092u, (uint16_t)w92);           /* 0x0573D2 move.w d0, $92(a4) */
                    if (w92 >= 0) d3 = 2u;                          /* 0x0573D6..0573D8 */
                }
            }
            r->d[3] = set_word(r->d[3], d3);
            if (rd32(m, a4 + 0x0010u) == 0u) {                      /* 0x0573DA tst.l $10(a4) ; bne.b $57408 */
                r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x0024u) - 0x18u)); /* 0x0573E0..0573E4 */
                r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x0026u) - 8u)); /* 0x0573E8..0573EC */
                r->d[2] = rd32(m, a4 + 0x0010u) - 0x200u;           /* 0x0573EE..0573F2 */
                r->d[4] = set_word(r->d[4], 0u);                    /* 0x0573F8 clr.w d4 */
                r->a[0] = 0x000C22E6u;                              /* 0x0573FA lea.l $c22e6.l, a0 */
                push_long(m, r, 0x00057406u);                       /* 0x057400 jsr $29a0e.l */
                if (Gl_029A0E(m, r) < 0) return -1;
            } else {
                r->d[6] = 5u;                                       /* 0x057408 moveq #$5, d6 */
                r->d[7] = 0u;                                       /* 0x05740A moveq #$0, d7 */
                r->a[0] = 0x000C22E6u;                              /* 0x05740C lea.l $c22e6.l, a0 */
                push_long(m, r, 0x00057416u);                       /* 0x057412 jsr $57aaa(pc) */
                if (Gl_057AAA(m, r) < 0) return -1;
            }
            if (rd8(m, a4 + 0x0118u) == 0u && rd16(m, a5 - 0x5CE4u) == 0u && rd8(m, a4 + 0x0062u) == 0u) { /* 0x057416..057428 */
                r->d[2] = ((uint32_t)rd16(m, a4 + 0x009Au) << 16) | 4u; /* 0x05742A..057430 */
                r->d[3] = 4u;                                       /* 0x057434 moveq #$4, d3 */
                r->d[5] = rd32(m, a4 + 0x0008u) - 0x1B00u;          /* 0x057436..05743A */
                r->d[6] = rd32(m, a4 + 0x000Cu) - 0x0900u;          /* 0x057440..057444 */
                r->d[7] = rd32(m, a4 + 0x0010u) - 0x0200u;          /* 0x05744A..05744E */
                r->a[0] = a4 + 0x00B4u;                             /* 0x057454 lea.l $b4(a4), a0 */
                push_long(m, r, 0x0005745Eu);                       /* 0x057458 jsr $30446.l */
                if (Gl_030446(m, r) < 0) return -1;
            }
        }
    }

    /* 0x05745E */
    if (rd8(m, a4 + 0x00C6u) == 0u) {                               /* 0x05745E tst.b $c6(a4) ; bne.w $5754e */
        int killed = 0;
        if (rd8(m, a4 + 0x0062u) == 0u && rd8(m, a4 + 0x0118u) == 0u) { /* 0x057466..057470 */
            r->a[0] = a4 + 0x00B8u;                                 /* 0x057472 lea.l $b8(a4), a0 */
            push_long(m, r, 0x0005747Cu);                           /* 0x057476 jsr $307f8.l */
            if (Gl_0307F8(m, r) < 0) return -1;
            uint16_t hit = (uint16_t)r->d[1] & 0x3FFFu;             /* 0x05747C..05747E */
            r->d[0] = set_word(r->d[0], hit);
            if (hit != 0u) {                                        /* 0x057482 beq.b $574b0 */
                int16_t hp = (int16_t)(rd16(m, a4 + 0x0098u) - hit); /* 0x057484 sub.w d0, $98(a4) */
                wr16(m, a4 + 0x0098u, (uint16_t)hp);
                if (hp < 0) {                                       /* 0x057488 bpl.b $574a4 */
                    r->d[5] = 0u;                                   /* 0x05748A moveq #$0, d5 */
                    push_long(m, r, 0x00057490u);                   /* 0x05748C jsr $5838e(pc) */
                    if (sub_05838E(m, r) < 0) return -1;
                    r->a[0] = a4 + 0x00B8u;                         /* 0x057490 lea.l $b8(a4), a0 */
                    push_long(m, r, 0x0005749Au);                   /* 0x057494 jsr $30884.l */
                    if (Gl_030884(m, r) < 0) return -1;
                    wr8(m, a4 + 0x00C6u, 1u);                       /* 0x05749A move.b #$1, $c6(a4) */
                    killed = 1;                                     /* 0x0574A0 jmp $5754e(pc) */
                } else {
                    if ((int16_t)rd16(m, a4 + 0x0090u) < 0)         /* 0x0574A4 tst.w $90(a4) ; bpl */
                        wr16(m, a4 + 0x0090u, 1u);                  /* 0x0574AA move.w #$1, $90(a4) */
                }
            }
        }
        if (!killed) {
            r->d[5] = 0u;                                           /* 0x0574B0 moveq #$0, d5 */
            uint16_t d3 = rd16(m, a4 + 0x0046u);                    /* 0x0574B2 move.w $46(a4), d3 */
            if (rd16(m, a5 - 0x5CE4u) == 0u) {                      /* 0x0574B6 tst.w -$5ce4(a5) ; bne */
                int16_t w90 = (int16_t)rd16(m, a4 + 0x0090u);       /* 0x0574BC move.w $90(a4), d0 */
                if (w90 >= 0) {                                     /* 0x0574C0 bmi.b $574cc */
                    w90--;                                          /* 0x0574C2 subq.w #$1, d0 */
                    wr16(m, a4 + 0x0090u, (uint16_t)w90);           /* 0x0574C4 move.w d0, $90(a4) */
                    if (w90 >= 0) d3 = 2u;                          /* 0x0574C8..0574CA */
                }
            }
            r->d[3] = set_word(r->d[3], d3);
            if (rd32(m, a4 + 0x0010u) == 0u) {                      /* 0x0574CC tst.l $10(a4) ; bne.b $574fa */
                r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x0024u) + 0x18u)); /* 0x0574D2..0574D6 */
                r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x0026u) - 8u)); /* 0x0574DA..0574DE */
                r->d[2] = rd32(m, a4 + 0x0010u) - 0x200u;           /* 0x0574E0..0574E4 */
                r->d[4] = set_word(r->d[4], 0u);                    /* 0x0574EA clr.w d4 */
                r->a[0] = 0x000C22ECu;                              /* 0x0574EC lea.l $c22ec.l, a0 */
                push_long(m, r, 0x000574F8u);                       /* 0x0574F2 jsr $29a0e.l */
                if (Gl_029A0E(m, r) < 0) return -1;
            } else {
                r->d[6] = 6u;                                       /* 0x0574FA moveq #$6, d6 */
                r->d[7] = 0u;                                       /* 0x0574FC moveq #$0, d7 */
                r->a[0] = 0x000C22ECu;                              /* 0x0574FE lea.l $c22ec.l, a0 */
                push_long(m, r, 0x00057508u);                       /* 0x057504 jsr $57aaa(pc) */
                if (Gl_057AAA(m, r) < 0) return -1;
            }
            if (rd8(m, a4 + 0x0118u) == 0u && rd16(m, a5 - 0x5CE4u) == 0u && rd8(m, a4 + 0x0062u) == 0u) { /* 0x057508..057518 */
                r->d[2] = ((uint32_t)rd16(m, a4 + 0x0098u) << 16) | 4u; /* 0x05751A..057520 */
                r->d[3] = 4u;                                       /* 0x057524 moveq #$4, d3 */
                r->d[5] = rd32(m, a4 + 0x0008u) + 0x1B00u;          /* 0x057526..05752A */
                r->d[6] = rd32(m, a4 + 0x000Cu) - 0x0900u;          /* 0x057530..057534 */
                r->d[7] = rd32(m, a4 + 0x0010u) - 0x0200u;          /* 0x05753A..05753E */
                r->a[0] = a4 + 0x00B8u;                             /* 0x057544 lea.l $b8(a4), a0 */
                push_long(m, r, 0x0005754Eu);                       /* 0x057548 jsr $30446.l */
                if (Gl_030446(m, r) < 0) return -1;
            }
        }
    }

    /* 0x05754E */
    if (rd8(m, a4 + 0x0062u) != 0u) {                               /* 0x05754E tst.b $62(a4) ; beq.w $5767c */
        return -1;
    }

    /* 0x05767C */
    if (rd8(m, a4 + 0x00C5u) != 2u) {                               /* 0x05767C cmpi.b #$2, $c5(a4) ; beq.w $576d2 */
        uint16_t d3 = rd16(m, a4 + 0x0046u);
        if (rd16(m, a5 - 0x5CE4u) == 0u && rd8(m, a4 + 0x0062u) == 0u) {
            if (rd8(m, a4 + 0x0118u) == 0u && rd32(m, a4 + 0x0010u) <= 0x2000u) {
                push_long(m, r, 0x000576AAu);               /* 0x0576A6 jsr $58620(pc) */
                if (sub_058620(m, r) < 0) return -1;
            }
            int16_t w82 = (int16_t)rd16(m, a4 + 0x0082u);
            if (w82 >= 0) {
                w82--;
                wr16(m, a4 + 0x0082u, (uint16_t)w82);
                if (w82 >= 0) d3 = 2u;
            }
        }
        r->d[3] = set_word(r->d[3], d3);
        r->d[5] = (uint32_t)rd8(m, a4 + 0x00C5u);
        r->d[6] = 8u;
        r->d[7] = 1u;
        r->a[0] = 0x000C22F2u;
        push_long(m, r, 0x000576D2u);
        if (Gl_057B56(m, r) < 0) return -1;
    }

    /* 0x0576D2 */
    if (rd8(m, a4 + 0x00C4u) != 2u) {                               /* 0x0576D2 cmpi.b #$2, $c4(a4) ; beq.w $57728 */
        uint16_t d3 = rd16(m, a4 + 0x0046u);
        if (rd16(m, a5 - 0x5CE4u) == 0u && rd8(m, a4 + 0x0062u) == 0u) {
            if (rd8(m, a4 + 0x0118u) == 0u && rd32(m, a4 + 0x0010u) <= 0x2000u) {
                push_long(m, r, 0x00057700u);               /* 0x0576FC jsr $58778(pc) */
                if (Gl_058778(m, r) < 0) return -1;
            }
            int16_t w80 = (int16_t)rd16(m, a4 + 0x0080u);
            if (w80 >= 0) {
                w80--;
                wr16(m, a4 + 0x0080u, (uint16_t)w80);
                if (w80 >= 0) d3 = 2u;
            }
        }
        r->d[3] = set_word(r->d[3], d3);
        r->d[5] = (uint32_t)rd8(m, a4 + 0x00C4u);
        r->d[6] = 9u;
        r->d[7] = 1u;
        r->a[0] = 0x000C22FEu;
        push_long(m, r, 0x00057728u);
        if (Gl_057B56(m, r) < 0) return -1;
    }

    /* 0x057728 */
    uint16_t d3 = rd16(m, a4 + 0x02BAu);                            /* 0x057728 move.w $2ba(a4), d3 */
    r->d[3] = set_word(r->d[3], d3);
    if (rd8(m, a4 + 0x0118u) == 0u) {                               /* 0x05772C tst.b $118(a4) ; bne.b $57772 */
        r->a[0] = a4 + 0x00C0u;                                     /* 0x057732 lea.l $c0(a4), a0 */
        push_long(m, r, 0x0005773Cu);                               /* 0x057736 jsr $307f8.l */
        if (Gl_0307F8(m, r) < 0) return -1;
        uint16_t hit = (uint16_t)r->d[1] & 0x3FFFu;                 /* 0x05773C..05773E */
        r->d[0] = set_word(r->d[0], hit);
        if (hit != 0u) {                                            /* 0x057742 beq.b $57760 */
            if ((int16_t)rd16(m, a4 + 0x0066u) > 0 && rd8(m, a4 + 0x0122u) == 0u) {
                wr16(m, a4 + 0x0066u, (uint16_t)(rd16(m, a4 + 0x0066u) - hit));
            }
            if ((int16_t)rd16(m, a4 + 0x0064u) < 0) {
                wr16(m, a4 + 0x0064u, 1u);
            }
        }
        /* 0x057760 */
        d3 = rd16(m, a4 + 0x02BAu);                                 /* 0x057760 move.w $2ba(a4), d3 */
        int16_t w64 = (int16_t)rd16(m, a4 + 0x0064u);               /* 0x057764 tst.w $64(a4) */
        if (w64 >= 0) {
            w64--;
            wr16(m, a4 + 0x0064u, (uint16_t)w64);
            if (w64 >= 0) d3 = 2u;
        }
        r->d[3] = set_word(r->d[3], d3);
    }

    /* 0x057772 */
    int16_t d5 = (int16_t)(((int16_t)rd16(m, a4 + 0x00B2u) >> 7) + 2) & 3; /* 0x057772..05777A */
    r->d[5] = set_word(r->d[5], (uint16_t)d5);
    r->d[7] = 1u;                                                   /* 0x05777E moveq #$1, d7 */
    r->d[6] = 0x0Au;                                                /* 0x057780 moveq #$a, d6 */
    r->a[0] = 0x000C230Au;                                          /* 0x057782 lea.l $c230a.l, a0 */
    push_long(m, r, 0x0005778Cu);                                   /* 0x057788 jsr $57aaa(pc) */
    if (Gl_057AAA(m, r) < 0) return -1;

    if (rd8(m, a4 + 0x0118u) == 0u && rd16(m, a5 - 0x5CE4u) == 0u && rd8(m, a4 + 0x00AEu) == 0u) {
        r->d[5] = rd32(m, a4 + 0x0008u);
        r->d[6] = rd32(m, a4 + 0x000Cu) + 0x1B00u;
        uint32_t d7 = rd32(m, a4 + 0x0010u);
        r->d[7] = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 - 0x0100u);
        r->d[2] = ((uint32_t)rd16(m, a4 + 0x0066u) << 16) | 4u;
        r->d[3] = 4u;
        r->a[0] = a4 + 0x00C0u;
        push_long(m, r, 0x000577CCu);
        if (Gl_030446(m, r) < 0) return -1;
    }

    if (rd8(m, a4 + 0x006Au) == 0u) {                               /* 0x0577CC tst.b $6a(a4) ; bne.w $57a78 */
        int32_t x0 = (int32_t)(rd32(m, a4 + 0x0008u) - rd32(m, a5 - 0x2968u)); /* 0x0577D4..0577F2 */
        int32_t y0 = (int32_t)(rd32(m, a4 + 0x000Cu) + 0x1000u);
        int16_t z_a = (int16_t)(((int32_t)(rd32(m, a4 + 0x0010u) + 0x1400u) >> 8) + 0x0100);
        wr16(m, a4 + 0x013Cu, (uint16_t)(int16_t)(x0 / z_a));       /* 0x0577FA */
        wr16(m, a4 + 0x013Eu, (uint16_t)(int16_t)(y0 / z_a));       /* 0x0577FE */

        int16_t z_b = (int16_t)(((int32_t)(rd32(m, a4 + 0x0010u) + 0x1F00u) >> 8) + 0x0100);
        wr16(m, a4 + 0x0140u, (uint16_t)(int16_t)(x0 / z_b));       /* 0x057828 */
        wr16(m, a4 + 0x0142u, (uint16_t)(int16_t)(y0 / z_b));       /* 0x05782C */

        int16_t d6w = (int16_t)(((int16_t)(0x0100 - (int16_t)rd16(m, a4 + 0x0044u)) * 0x30) >> 8); /* 0x057830..05783C */
        r->d[6] = set_word(r->d[6], (uint16_t)d6w);
        wr8(m, a4 + 0x0119u, ((rd16(m, a4 + 0x00B0u) & 0x07F8u) == 0u) ? 0xFFu : 0u); /* 0x05783E..057846 */

        uint16_t step = (rd8(m, a4 + 0x0118u) == 0u) ? rd16(m, a4 + 0x0120u) : 0u; /* 0x05784A..057852 */
        uint16_t b0 = (uint16_t)(rd16(m, a4 + 0x00B0u) + step) & 0x07FFu; /* 0x057856..05785A */
        wr16(m, a4 + 0x00B0u, b0);
        uint16_t b2 = (uint16_t)(rd16(m, a4 + 0x00B2u) - (uint16_t)(step * 2u)) & 0x07FFu; /* 0x057860..057866 */
        wr16(m, a4 + 0x00B2u, b2);

        uint16_t d7w = 0u;                                          /* 0x05786C moveq #$0, d7 */
        uint32_t a3 = a4 + 0x0160u;                                 /* 0x05786E lea.l $160(a4), a3 */
        r->d[7] = 0u;
        r->a[3] = a3;
        while ((int16_t)d7w < 0x0400) {                             /* 0x057872..057A74 */
            uint16_t ang_b0 = rd16(m, a4 + 0x00B0u);
            uint16_t ang_b2 = rd16(m, a4 + 0x00B2u);

            int16_t s5 = (int16_t)((((int16_t)ang_b0 >> 4) & 0x7F) >> 4);
            s5 += ((int16_t)d7w >> 4) & 0x38;
            wr16(m, a3, (uint16_t)s5);                              /* 0x05788C move.w d5, (a3) */

            r->d[0] = set_word(r->d[0], (uint16_t)((((int16_t)ang_b0 >> 4) + (int16_t)d7w) & 0x03FF));
            push_long(m, r, 0x000578A0u);
            if (Gl_00A3F6(m, r) < 0) return -1;
            uint16_t sy_a = (uint16_t)((((int16_t)((int32_t)r->d[0] >> 6) * (int32_t)d6w) >> 8) + (int16_t)rd16(m, a4 + 0x013Eu));

            r->d[0] = set_word(r->d[0], (uint16_t)((((int16_t)ang_b0 >> 4) + (int16_t)d7w) & 0x03FF));
            push_long(m, r, 0x000578BEu);
            if (Gl_00A454(m, r) < 0) return -1;
            uint16_t sx_a = (uint16_t)((((int16_t)((int32_t)r->d[0] >> 6) * (int32_t)d6w) >> 8) + (int16_t)rd16(m, a4 + 0x013Cu));

            r->d[0] = set_word(r->d[0], sx_a);
            r->d[1] = set_word(r->d[1], sy_a);
            r->d[2] = rd32(m, a4 + 0x0010u) + 0x1400u;
            r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));
            r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x0044u));
            r->d[5] = set_word(r->d[5], (uint16_t)s5);
            r->a[0] = 0x000C1CE6u;
            push_long(m, r, a3);                                    /* 0x0578DC movem.l d6-d7/a3, -(a7) */
            push_long(m, r, r->d[7]);
            push_long(m, r, r->d[6]);
            push_long(m, r, 0x000578E6u);                           /* 0x0578E0 jsr $29a60.l */
            if (Gl_029A60(m, r) < 0) return -1;
            r->d[6] = rd32(m, r->a[7] + 0u);                        /* 0x0578E6 movem.l (a7)+, d6-d7/a3 */
            r->d[7] = rd32(m, r->a[7] + 4u);
            a3 = rd32(m, r->a[7] + 8u);
            r->a[3] = a3;
            r->a[7] += 12u;

            if (rd8(m, a4 + 0x0062u) != 0u) {                       /* 0x0578EA tst.b $62(a4) ; beq.w $57968 */
                return -1;
            }

            /* 0x057968 */
            int16_t s5_b = (int16_t)((((int16_t)ang_b2 >> 4) & 0x7F) >> 4);
            s5_b += ((int16_t)d7w >> 4) & 0x38;
            wr16(m, a3 + 0x0080u, (uint16_t)s5_b);                  /* 0x057982 move.w d5, $80(a3) */

            r->d[0] = set_word(r->d[0], (uint16_t)((((int16_t)ang_b2 >> 4) + (int16_t)d7w) & 0x03FF));
            push_long(m, r, 0x00057998u);
            if (Gl_00A3F6(m, r) < 0) return -1;
            uint16_t sy_b = (uint16_t)((((int16_t)((int32_t)r->d[0] >> 6) * (int32_t)d6w) >> 8) + (int16_t)rd16(m, a4 + 0x0142u));

            r->d[0] = set_word(r->d[0], (uint16_t)((((int16_t)ang_b2 >> 4) + (int16_t)d7w) & 0x03FF));
            push_long(m, r, 0x000579B6u);
            if (Gl_00A454(m, r) < 0) return -1;
            uint16_t sx_b = (uint16_t)((((int16_t)((int32_t)r->d[0] >> 6) * (int32_t)d6w) >> 8) + (int16_t)rd16(m, a4 + 0x0140u));

            r->d[0] = set_word(r->d[0], sx_b);
            r->d[1] = set_word(r->d[1], sy_b);
            r->d[2] = rd32(m, a4 + 0x0010u) + 0x1F00u;
            r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));
            r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x0044u));
            r->d[5] = set_word(r->d[5], (uint16_t)s5_b);
            r->a[0] = 0x000C1E66u;
            push_long(m, r, a3);                                    /* 0x0579D4 movem.l d6-d7/a3, -(a7) */
            push_long(m, r, r->d[7]);
            push_long(m, r, r->d[6]);
            push_long(m, r, 0x000579DEu);                           /* 0x0579D8 jsr $29a60.l */
            if (Gl_029A60(m, r) < 0) return -1;
            r->d[6] = rd32(m, r->a[7] + 0u);                        /* 0x0579DE movem.l (a7)+, d6-d7/a3 */
            r->d[7] = rd32(m, r->a[7] + 4u);
            a3 = rd32(m, r->a[7] + 8u);
            r->a[3] = a3;
            r->a[7] += 12u;

            if (rd8(m, a4 + 0x0062u) != 0u) {                       /* 0x0579E2 tst.b $62(a4) ; beq.w $57a66 */
                return -1;
            }

            d7w = (uint16_t)(d7w + 0x80u);                          /* 0x057A66 addi.w #$80, d7 */
            r->d[7] = set_word(r->d[7], d7w);
            a3 += 0x10u;                                            /* 0x057A6A adda.l #$10, a3 */
            r->a[3] = a3;
        }
    }

    /* 0x057A78 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));             /* 0x057A78 move.w $46(a4), d3 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0044u);       /* 0x057A7C move.b $44(a4), d4 */
    r->d[5] = 0u;                                                   /* 0x057A80 moveq #$0, d5 */
    r->d[7] = 1u;                                                   /* 0x057A82 moveq #$1, d7 */
    r->d[6] = 0x0Bu;                                                /* 0x057A84 moveq #$b, d6 */
    r->a[0] = 0x000C1CD4u;                                          /* 0x057A86 lea.l $c1cd4.l, a0 */
    push_long(m, r, 0x00057A90u);                                   /* 0x057A8C jsr $57b56(pc) */
    if (Gl_057B56(m, r) < 0) return -1;

    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));             /* 0x057A90 move.w $46(a4), d3 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0044u);       /* 0x057A94 move.b $44(a4), d4 */
    r->d[5] = 0u;                                                   /* 0x057A98 moveq #$0, d5 */
    r->d[7] = 1u;                                                   /* 0x057A9A moveq #$1, d7 */
    r->d[6] = 0x0Bu;                                                /* 0x057A9C moveq #$b, d6 */
    r->a[0] = 0x000C1CDAu;                                          /* 0x057A9E lea.l $c1cda.l, a0 */
    push_long(m, r, 0x00057AA8u);                                   /* 0x057AA4 jsr $57b56(pc) */
    if (Gl_057B56(m, r) < 0) return -1;

    r->a[7] += 4u;                                                  /* 0x057AA8 rts */
    return 0;
}

int Gl_055D08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t de = (uint16_t)(rd16(m, a4 + 0x00DEu) - 1u);           /* 0x055D08 subq.w #$1, $de(a4) */
    wr16(m, a4 + 0x00DEu, de);
    if (de == 0u) {                                                 /* 0x055D0C bhi.b $55d22 */
        wr8(m, a4 + 0x0118u, 0u);                                   /* 0x055D0E sf.b $118(a4) */
        wr32(m, a4 + 0x0134u, 0x000000A0u);                         /* 0x055D12 move.l #$a0, $134(a4) */
        wr32(m, a4 + 0x0004u, 0x00055D5Cu);                         /* 0x055D1A move.l #$55d5c, $4(a4) */
    }

    r->d[2] = 8u;                                                   /* 0x055D22 moveq #$8, d2 */
    r->d[1] = 0x0Eu;                                                /* 0x055D24 moveq #$e, d1 */
    r->d[0] = set_word(r->d[0], 0x6684u);                           /* 0x055D26 move.w #$6684, d0 */
    r->a[0] = 0x00055C8Au;                                          /* 0x055D2A lea.l $55c8a(pc), a0 */
    push_long(m, r, 0x00055D34u);                                   /* 0x055D2E jsr $2cca.l */
    if (Gl_002CCA(m, r) < 0) return -1;

    r->d[2] = 8u;                                                   /* 0x055D34 moveq #$8, d2 */
    r->d[1] = 0x0Eu;                                                /* 0x055D36 moveq #$e, d1 */
    r->d[0] = set_word(r->d[0], 0x66C4u);                           /* 0x055D38 move.w #$66c4, d0 */
    r->a[0] = 0x00055CA8u;                                          /* 0x055D3C lea.l $55ca8(pc), a0 */
    push_long(m, r, 0x00055D46u);                                   /* 0x055D40 jsr $2cca.l */
    if (Gl_002CCA(m, r) < 0) return -1;

    r->d[2] = 8u;                                                   /* 0x055D46 moveq #$8, d2 */
    r->d[1] = 0x0Eu;                                                /* 0x055D48 moveq #$e, d1 */
    r->a[0] = 0x00055666u;                                          /* 0x055D4A lea.l $55666(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x6984u);                           /* 0x055D4E move.w #$6984, d0 */
    push_long(m, r, 0x00055D58u);                                   /* 0x055D52 jsr $2cca.l */
    if (Gl_002CCA(m, r) < 0) return -1;

    return sub_05720C(m, r);                                        /* 0x055D58 jmp $5720c(pc) */
}
