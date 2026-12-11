/* ROM 0x059806: initialize and run first tick of rotating 5-petal ring enemy at A4. */
#include "gl_auto.h"

/* ROM 0x009E4E: sine table lookup (sign-extended word at 0x009EF6 + (D0.b & 0xFF)*2). */
static int sub_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w = (uint16_t)(r->d[0] & 0x00FFu);                     /* 0x009E52 andi.w #$ff, d0 */
    r->a[0] = 0x00009EF6u;                                          /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009EF6u + (uint32_t)w * 2u); /* 0x009E56..009E5A */
    r->a[7] += 4u;                                                  /* 0x009E5C rts */
    return 0;
}

/* ROM 0x009E5E: cosine table lookup (sign-extended word at 0x009F76 + (D0.b & 0xFF)*2). */
static int sub_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w = (uint16_t)(r->d[0] & 0x00FFu);                     /* 0x009E62 andi.w #$ff, d0 */
    r->a[0] = 0x00009F76u;                                          /* 0x009E5E lea.l $9f76(pc), a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009F76u + (uint32_t)w * 2u); /* 0x009E66..009E6A */
    r->a[7] += 4u;                                                  /* 0x009E6C rts */
    return 0;
}

/* ROM 0x03A8EA: pick nearest active player object into A1 (world-space coords). */
static int sub_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x0008u);                            /* 0x03A8EA movem.l $8(a4), d0-d1 */
    uint32_t d1 = rd32(m, a4 + 0x000Cu);
    r->d[0] = d0;
    r->d[1] = d1;

    uint8_t d4 = rd8(m, a5 - 0x34EEu);                              /* 0x03A8F0 move.b -$34ee(a5), d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4;
    if (d4 == 0u || (d4 & 0x02u) == 0u) {                           /* 0x03A8F4..03A8FA */
        r->a[1] = a5 - 0x34ECu;                                     /* 0x03A92A lea.l -$34ec(a5), a1 */
        r->a[7] += 4u;                                              /* 0x03A92E rts */
        return 0;
    }
    if ((d4 & 0x01u) == 0u) {                                       /* 0x03A8FC..03A900 */
        /* 0x03A930 (no capture reaches it yet, not counted) */
        r->a[1] = a5 - 0x33ECu;
        r->a[7] += 4u;
        return 0;
    }
    push_long(m, r, d1);                                            /* 0x03A902 movem.l d0-d1, -(a7) */
    push_long(m, r, d0);
    r->d[2] = rd32(m, a5 - 0x34E4u);                                /* 0x03A906 movem.l -$34e4(a5), d2-d3 */
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x0003A912u);                                   /* 0x03A90C jsr $b7b6.l */
    if (Gl_00B7B6(m, r) < 0) return -1;
    uint16_t dist0 = (uint16_t)r->d[1];                             /* 0x03A912 move.w d1, d4 */
    r->d[4] = set_word(r->d[4], dist0);

    r->d[0] = rd32(m, r->a[7]);                                     /* 0x03A914 movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[2] = rd32(m, a5 - 0x33E4u);                                /* 0x03A918 movem.l -$33e4(a5), d2-d3 */
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x0003A924u);                                   /* 0x03A91E jsr $b7b6.l */
    if (Gl_00B7B6(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] <= dist0) {                               /* 0x03A924 cmp.w d4, d1 ; bls.b $3a930 */
        r->a[1] = a5 - 0x33ECu;                                     /* 0x03A930 lea.l -$33ec(a5), a1 */
        r->a[7] += 4u;                                              /* 0x03A934 rts */
        return 0;
    }
    r->d[1] = set_word(r->d[1], dist0);                             /* 0x03A928 move.w d4, d1 */
    r->a[1] = a5 - 0x34ECu;                                         /* 0x03A92A lea.l -$34ec(a5), a1 */
    r->a[7] += 4u;                                                  /* 0x03A92E rts */
    return 0;
}

/* ROM 0x059A60: spawn 5 trailing/satellite objects around A4+0x7C target at 0xC0582. */
static int sub_059A60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = rd32(m, a4 + 0x007Cu);                            /* 0x059A60 movea.l $7c(a4), a3 */
    r->a[3] = a3;
    uint16_t d7 = 4u;                                               /* 0x059A64 moveq #$4, d7 */

    for (;;) {
        int16_t d5 = (int16_t)rd16(m, a4 + 0x0078u) >> 2;           /* 0x059A66..059A6A */
        r->d[5] = set_word(r->d[5], (uint16_t)d5);
        uint16_t d6 = rd16(m, 0x00059A56u + (uint32_t)d7 * 2u);     /* 0x059A6C move.w $59a56(pc, d7.w*2), d6 */
        d6 = (d6 & 0xFF00u) | (uint8_t)((d6 & 0xFFu) + rd8(m, a4 + 0x0038u)); /* 0x059A70 add.b $38(a4), d6 */
        r->d[6] = set_word(r->d[6], d6);

        r->d[0] = set_word(r->d[0], d6);                            /* 0x059A74 move.w d6, d0 */
        push_long(m, r, 0x00059A7Cu);                               /* 0x059A76 jsr $9e4e.l */
        if (sub_009E4E(m, r) < 0) return -1;
        int32_t d0s = (int32_t)r->d[0] >> 2;                        /* 0x059A7C asr.l #$2, d0 */
        int32_t d2s = d0s >> 1;                                     /* 0x059A7E..059A80 */
        d0s += d2s;                                                 /* 0x059A82 add.l d2, d0 */
        uint32_t py = (uint32_t)d0s + rd32(m, a3 + 0x000Cu) + 0x1B00u; /* 0x059A84..059A8A */
        r->d[1] = py;
        r->d[2] = (uint32_t)d2s;

        r->d[0] = set_word(r->d[0], d6);                            /* 0x059A90 move.w d6, d0 */
        push_long(m, r, 0x00059A98u);                               /* 0x059A92 jsr $9e5e.l */
        if (sub_009E5E(m, r) < 0) return -1;
        d0s = (int32_t)r->d[0] >> 2;                                /* 0x059A98 asr.l #$2, d0 */
        d2s = d0s >> 1;                                             /* 0x059A9A..059A9C */
        d0s += d2s;                                                 /* 0x059A9E add.l d2, d0 */
        uint32_t px = (uint32_t)d0s + rd32(m, a3 + 0x0008u);        /* 0x059AA0 add.l $8(a3), d0 */

        r->d[0] = px;
        r->d[2] = 0x00001E00u;                                      /* 0x059AA4 move.l #$1e00, d2 */
        r->d[3] = 0x0000000Cu;                                      /* 0x059AAA moveq #$c, d3 */
        r->a[0] = 0x000C0582u;                                      /* 0x059AAC lea.l $c0582.l, a0 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        push_long(m, r, 0x00059AB8u);                               /* 0x059AB2 jsr $29b76.l */
        if (Gl_029B76(m, r) < 0) return -1;

        if (d7 == 0u) {                                             /* 0x059AB8 dbra d7, $59a66 */
            d7 = 0xFFFFu;
            break;
        }
        d7--;
    }
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    r->a[7] += 4u;                                                  /* 0x059ABC rts */
    return 0;
}

int Gl_059806(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x34EFu) == 0u) {                               /* 0x059806 tst.b -$34ef(a5) ; bne.b $59810 */
        /* 0x05980C (no capture reaches it yet, not counted) */
        wr16(m, a4, 0u);
        r->a[7] += 4u;
        return 0;
    }

    wr32(m, a4 + 0x0010u, 0x00001E00u);                             /* 0x059810 move.l #$1e00, $10(a4) */
    uint8_t b43 = rd8(m, a4 + 0x0043u);                             /* 0x059818 move.b $43(a4), d0 */
    wr8(m, a4 + 0x0038u, b43);                                      /* 0x05981C move.b d0, $38(a4) */
    wr32(m, a4 + 0x0018u, 0u);                                      /* 0x059820 clr.l $18(a4) */
    wr32(m, a4 + 0x001Cu, 0u);                                      /* 0x059824 clr.l $1c(a4) */
    wr16(m, a4 + 0x0034u, 0u);                                      /* 0x059828 clr.w $34(a4) */

    uint32_t d0 = (uint32_t)(uint16_t)(rd16(m, a5 - 0x5CF0u) << 4); /* 0x05982C..059832 */
    d0 += 0x0140u;                                                  /* 0x059834 addi.l #$140, d0 */
    wr32(m, a4 + 0x0048u, d0);                                      /* 0x05983A move.l d0, $48(a4) */
    wr32(m, a4 + 0x0004u, 0x00059882u);                             /* 0x05983E move.l #$59882, $4(a4) */
    wr32(m, a4 + 0x0070u, 0x00000100u);                             /* 0x059846 move.l #$100, $70(a4) */
    wr16(m, a4 + 0x0074u, 0x2000u);                                 /* 0x05984E move.w #$2000, $74(a4) */
    wr16(m, a4 + 0x0036u, 0x0600u);                                 /* 0x059854 move.w #$600, $36(a4) */
    wr32(m, a4 + 0x0030u, 0x00001400u);                             /* 0x05985A move.l #$1400, $30(a4) */
    wr16(m, a4 + 0x0078u, 0u);                                      /* 0x059862 clr.w $78(a4) */

    r->d[0] = d0;
    push_long(m, r, 0x0005986Cu);                                   /* 0x059866 jsr $3a8ea.l */
    if (sub_03A8EA(m, r) < 0) return -1;
    wr32(m, a4 + 0x0068u, r->a[1]);                                 /* 0x05986C move.l a1, $68(a4) */
    wr16(m, a4 + 0x0034u, 0x0010u);                                 /* 0x059870 move.w #$10, $34(a4) */
    wr32(m, a4 + 0x001Cu, 0x00000100u);                             /* 0x059876 move.l #$100, $1c(a4) */

    /* 0x05987E jmp $598ae(pc) */
    if (rd16(m, a4 + 0x0074u) != 0u) {                              /* 0x0598AE tst.w $74(a4) ; beq.b $598e2 */
        uint32_t a1 = rd32(m, a4 + 0x0068u);                        /* 0x0598B4 movea.l $68(a4), a1 */
        r->a[1] = a1;
        r->d[0] = rd32(m, a4 + 0x0008u);                            /* 0x0598B8 movem $8/$c/$8(a1)/$c(a1) */
        r->d[1] = rd32(m, a4 + 0x000Cu);
        r->d[2] = rd32(m, a1 + 0x0008u);
        r->d[3] = rd32(m, a1 + 0x000Cu);
        push_long(m, r, 0x000598CEu);                               /* 0x0598C8 jsr $a6c2.l */
        if (Gl_00A6C2(m, r) < 0) return -1;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | (r->d[0] & 0x000000FFu); /* 0x0598CE move.b d0, d2 */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0038u));         /* 0x0598D0 move.w $38(a4), d0 */
        r->d[1] = set_word(r->d[1], 0x0180u);                       /* 0x0598D4 move.w #$180, d1 */
        push_long(m, r, 0x000598DEu);                               /* 0x0598D8 jsr $3a982.l */
        if (Gl_03A982(m, r) < 0) return -1;
        wr16(m, a4 + 0x0038u, (uint16_t)r->d[0]);                   /* 0x0598DE move.w d0, $38(a4) */
    }

    /* 0x0598E2 */
    if ((int32_t)rd32(m, a4 + 0x0048u) > 0x0120) {                  /* 0x0598E2 cmpi.l #$120, $48(a4) ; ble.b $598f0 */
        wr32(m, a4 + 0x0048u, rd32(m, a4 + 0x0048u) - 6u);          /* 0x0598EC subq.l #$6, $48(a4) */
    }
    d0 = rd32(m, a4 + 0x0010u);                                     /* 0x0598F0 move.l $10(a4), d0 */
    if (d0 != 0u) {                                                 /* 0x0598F4 beq.b $59906 */
        uint32_t nd = d0 - 0x0200u;                                 /* 0x0598F6 subi.l #$200, d0 */
        wr32(m, a4 + 0x0010u, nd);                                  /* 0x0598FC move.l d0, $10(a4) */
        if (d0 <= 0x0200u) {                                        /* 0x059900 bhi.b $59906 */
            /* 0x059902 (no capture reaches it yet, not counted) */
            wr32(m, a4 + 0x0010u, 0u);
        }
        d0 = nd;
    }

    /* 0x059906 */
    uint32_t d2 = rd32(m, a4 + 0x0048u);                            /* 0x059906 move.l $48(a4), d2 */
    r->d[2] = d2;
    uint8_t ang = rd8(m, a4 + 0x0038u);                             /* 0x05990A move.b $38(a4), d0 */
    r->d[0] = (d0 & 0xFFFFFF00u) | ang;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | ang;                        /* 0x05990E move.b d0, d1 */
    push_long(m, r, 0x00059916u);                                   /* 0x059910 jsr $9e5e.l */
    if (sub_009E5E(m, r) < 0) return -1;
    int32_t tx = ((int32_t)r->d[0]) >> 8;                           /* 0x059916 asr.l #$8, d0 */
    tx = ((tx & 0xFFFF ? (int16_t)tx : (int16_t)tx) * (int32_t)(int16_t)(uint16_t)d2) >> 6; /* 0x059918..05991A */
    tx = ((int32_t)((uint32_t)tx - rd32(m, a4 + 0x0018u))) >> 4;    /* 0x05991C..059920 */
    wr32(m, a4 + 0x0018u, rd32(m, a4 + 0x0018u) + (uint32_t)tx);    /* 0x059922 add.l d0, $18(a4) */

    r->d[0] = ((uint32_t)tx & 0xFFFFFF00u) | (r->d[1] & 0x000000FFu); /* 0x059926 move.b d1, d0 */
    push_long(m, r, 0x0005992Eu);                                   /* 0x059928 jsr $9e4e.l */
    if (sub_009E4E(m, r) < 0) return -1;
    int32_t ty = ((int32_t)r->d[0]) >> 8;                           /* 0x05992E asr.l #$8, d0 */
    ty = ((int32_t)(int16_t)(uint16_t)ty * (int32_t)(int16_t)(uint16_t)d2) >> 6; /* 0x059930..059932 */
    ty = ((int32_t)((uint32_t)ty - rd32(m, a4 + 0x001Cu))) >> 4;    /* 0x059934..059938 */
    wr32(m, a4 + 0x001Cu, rd32(m, a4 + 0x001Cu) + (uint32_t)ty);    /* 0x05993A add.l d0, $1c(a4) */

    wr32(m, a4 + 0x0008u, rd32(m, a4 + 0x0008u) + rd32(m, a4 + 0x0018u)); /* 0x05993E..059942 */
    d0 = rd32(m, a4 + 0x001Cu);                                     /* 0x059946 move.l $1c(a4), d0 */
    wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + d0);              /* 0x05994A add.l d0, $c(a4) */
    r->d[0] = d0;

    if (rd16(m, a5 - 0x5CE4u) != 0u) {                              /* 0x05994E tst.w -$5ce4(a5) ; beq.b $59958 */
        /* 0x059954 (no capture reaches it yet, not counted) */
        wr16(m, a4, 0u);
        r->a[7] += 4u;
        return 0;
    }

    /* 0x059958 */
    uint16_t w34 = (uint16_t)(rd16(m, a4 + 0x0034u) - rd16(m, a4 + 0x0036u)); /* 0x059958..05995C */
    wr16(m, a4 + 0x0034u, w34);
    int16_t f14 = (int16_t)(rd16(m, a4 + 0x0014u) + 1u);            /* 0x059960 addq.w #$1, $14(a4) */
    wr16(m, a4 + 0x0014u, (uint16_t)f14);
    if (f14 >= 0x18) {                                              /* 0x059964 cmpi.w #$18, $14(a4) ; bmi.b $59970 */
        /* 0x05996C (no capture reaches it yet, not counted) */
        wr16(m, a4 + 0x0014u, 0u);
    }
    r->d[0] = set_word(r->d[0], w34);                               /* 0x059970 move.w $34(a4), d0 */
    wr16(m, a4 + 0x006Cu, w34);                                     /* 0x059974 move.w d0, $6c(a4) */

    uint16_t d7 = 4u;                                               /* 0x059978 moveq #$4, d7 */
    for (;;) {
        int32_t s70 = (int32_t)rd32(m, a4 + 0x0070u);               /* 0x05997A tst.l $70(a4) ; ble.b $5998c */
        if (s70 > 0) {
            uint32_t n70 = (uint32_t)(s70 - 4);                     /* 0x059980 subq.l #$4, $70(a4) */
            wr32(m, a4 + 0x0070u, n70);
            wr32(m, a4 + 0x0030u, rd32(m, a4 + 0x0030u) + n70);     /* 0x059988 add.l d0, $30(a4) */
        }
        d2 = rd32(m, a4 + 0x0030u);                                 /* 0x05998C move.l $30(a4), d2 */
        r->d[2] = d2;
        uint8_t b6c = rd8(m, a4 + 0x006Cu);                         /* 0x059990 move.b $6c(a4), d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b6c;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | b6c;                    /* 0x059994 move.b d0, d1 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        push_long(m, r, 0x0005999Cu);                               /* 0x059996 jsr $9e5e.l */
        if (sub_009E5E(m, r) < 0) return -1;
        int32_t ox = ((int32_t)r->d[0]) >> 8;                       /* 0x05999C asr.l #$8, d0 */
        ox = ((int32_t)(int16_t)(uint16_t)ox * (int32_t)(int16_t)(uint16_t)d2) >> 6; /* 0x05999E..0599A0 */
        uint32_t x60 = (uint32_t)ox + rd32(m, a4 + 0x0008u);        /* 0x0599A2 add.l $8(a4), d0 */
        wr32(m, a4 + 0x0060u, x60);                                 /* 0x0599A6 move.l d0, $60(a4) */

        r->d[0] = ((uint32_t)ox & 0xFFFFFF00u) | (r->d[1] & 0x000000FFu); /* 0x0599AA move.b d1, d0 */
        push_long(m, r, 0x000599B2u);                               /* 0x0599AC jsr $9e4e.l */
        if (sub_009E4E(m, r) < 0) return -1;
        int32_t oy = ((int32_t)r->d[0]) >> 8;                       /* 0x0599B2 asr.l #$8, d0 */
        oy = ((int32_t)(int16_t)(uint16_t)oy * (int32_t)(int16_t)(uint16_t)d2) >> 6; /* 0x0599B4..0599B6 */
        uint32_t y64 = (uint32_t)oy + rd32(m, a4 + 0x000Cu);        /* 0x0599B8 add.l $c(a4), d0 */
        wr32(m, a4 + 0x0064u, y64);                                 /* 0x0599BC move.l d0, $64(a4) */

        r->d[0] = x60;                                              /* 0x0599C0 move.l $60(a4), d0 */
        r->d[1] = y64;                                              /* 0x0599C4 move.l $64(a4), d1 */
        r->d[2] = rd32(m, a4 + 0x0010u);                            /* 0x0599C8 move.l $10(a4), d2 */
        if (r->d[2] > 0u) {                                         /* 0x0599CC bhi.b $59a24 */
            r->d[3] = 0x0000000Cu;                                  /* 0x059A24 moveq #$c, d3 */
            r->d[4] = 0u;                                           /* 0x059A26 moveq #$0, d4 */
            r->d[5] = set_word(r->d[5], (uint16_t)((int16_t)rd16(m, a4 + 0x0014u) >> 2)); /* 0x059A28..059A2C */
            r->a[0] = 0x000C0612u;                                  /* 0x059A2E lea.l $c0612.l, a0 */
            push_long(m, r, 0x00059A3Au);                           /* 0x059A34 jsr $29b76.l */
            if (Gl_029B76(m, r) < 0) return -1;
        } else {
            /* 0x0599CE (no capture reaches it yet, not counted) */
            r->d[3] = 0x0000000Cu;
            r->d[5] = set_word(r->d[5], (uint16_t)((int16_t)rd16(m, a4 + 0x0014u) >> 2));
            r->a[0] = 0x000C0612u;
            push_long(m, r, 0x000599E2u);
            if (Gl_02D784(m, r) < 0) return -1;
            wr16(m, a4 + 0x0024u, (uint16_t)r->d[0]);
            wr16(m, a4 + 0x0026u, (uint16_t)r->d[1]);
            r->d[0] = rd32(m, a4 + 0x0060u);
            r->d[1] = rd32(m, a4 + 0x0064u);
            push_long(m, r, 0x000599F8u);
            if (Gl_0258D8(m, r) < 0) return -1;
        }

        wr16(m, a4 + 0x006Cu, (uint16_t)(rd16(m, a4 + 0x006Cu) + 0x3333u)); /* 0x059A3A addi.w #$3333, $6c(a4) */
        if (d7 == 0u) {                                             /* 0x0599FE / 0x059A40 dbra d7, $5997a */
            d7 = 0xFFFFu;
            break;
        }
        d7--;
    }
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;

    if ((int16_t)rd16(m, a4 + 0x0078u) < 0x14) {                    /* 0x059A44 cmpi.w #$14, $78(a4) ; bpl.b $59a54 */
        push_long(m, r, 0x00059A50u);                               /* 0x059A4C jsr $59a60(pc) */
        if (sub_059A60(m, r) < 0) return -1;
        wr16(m, a4 + 0x0078u, (uint16_t)(rd16(m, a4 + 0x0078u) + 1u)); /* 0x059A50 addq.w #$1, $78(a4) */
    }
    r->a[7] += 4u;                                                  /* 0x059A54 rts */
    return 0;
}
