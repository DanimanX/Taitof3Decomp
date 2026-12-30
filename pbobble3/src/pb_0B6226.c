/* ROM 0x0B6226: animate 6 victory/clear bubble objects via Pb_0B608E and trajectory tables, then tail-branch to 0x0B5E62 / 0x0B5E6A. */
#include "pb_auto.h"

/* partial 0x0A81DC: select active player object/grid pointers and copy fields into 0x41F680..0x41F857. */
static int sub_0A81DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;

    if (rd8(m, 0x0041F85Eu) != 1u) {
        /* 0x0A829E..0x0A8348 (no capture reaches it yet, not counted) */
        return -1;
    }
    a0 = 0x00413410u;
    r->a[0] = a0;
    r->a[3] = 0x00415B90u;
    r->a[4] = 0x00413610u;

    wr8(m, 0x0041F831u, rd8(m, 0x00407954u));
    wr8(m, 0x0041F832u, rd8(m, 0x00407955u));
    if (rd8(m, 0x0040AFE4u) != 0u) {
        wr8(m, 0x0041F831u, rd8(m, 0x0040AFE1u));
        wr8(m, 0x0041F832u, rd8(m, 0x0040AFE2u));
    }
    if (rd16(m, 0x0041F76Cu) == 3u && rd8(m, 0x0041F85Eu) == 2u) {
        wr8(m, 0x0041F831u, 0u);
        wr8(m, 0x0041F832u, 0u);
    }

    wr8(m, 0x0041F838u, rd8(m, 0x0041F836u));
    wr8(m, 0x0041F83Bu, rd8(m, 0x0041F839u));
    wr8(m, 0x0041F83Eu, rd8(m, 0x0041F83Cu));
    wr8(m, 0x0041F841u, rd8(m, 0x0041F83Fu));
    wr8(m, 0x0041F844u, rd8(m, 0x0041F842u));
    wr8(m, 0x0041F847u, rd8(m, 0x0041F845u));
    wr8(m, 0x0041F83Eu, (uint8_t)(rd8(m, 0x0041F83Eu) & ~0x80u));
    wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) | 0x01u));

    wr16(m, 0x0041F784u, rd16(m, a0 + 0x30u));
    wr16(m, 0x0041F7B2u, rd16(m, a0 + 0x32u));
    wr16(m, 0x0041F7B8u, rd16(m, a0 + 0x34u));
    wr16(m, 0x0041F7BAu, rd16(m, a0 + 0x36u));
    wr16(m, 0x0041F7B6u, rd16(m, a0 + 0x38u));
    wr32(m, 0x0041F768u, rd32(m, a0 + 0xE0u));
    wr32(m, 0x0041F684u, rd32(m, a0 + 0x40u));
    wr32(m, 0x0041F68Cu, rd32(m, a0 + 0x44u));
    wr32(m, 0x0041F690u, rd32(m, a0 + 0x48u));
    wr8(m, 0x0041F82Eu, rd8(m, a0 + 0x4Cu));
    wr8(m, 0x0041F82Fu, rd8(m, a0 + 0x4Du));
    wr8(m, 0x0041F849u, rd8(m, a0 + 0x4Eu));
    wr8(m, 0x0041F84Au, rd8(m, a0 + 0x4Fu));
    wr32(m, 0x0041F680u, rd32(m, a0 + 0x60u));
    wr16(m, 0x0041F78Cu, rd16(m, a0 + 0x64u));
    wr8(m, 0x0041F824u, rd8(m, a0 + 0x66u));
    wr8(m, 0x0041F82Eu, rd8(m, a0 + 0x67u));
    wr16(m, 0x0041F7AEu, rd16(m, a0 + 0x68u));
    wr16(m, 0x0041F7B0u, rd16(m, a0 + 0x6Au));
    wr8(m, 0x0041F82Au, rd8(m, a0 + 0x6Cu));
    wr8(m, 0x0041F82Bu, rd8(m, a0 + 0x6Du));
    wr8(m, 0x0041F855u, rd8(m, a0 + 0x6Eu));
    wr8(m, 0x0041F849u, rd8(m, a0 + 0x6Fu));
    wr32(m, 0x0041F694u, rd32(m, a0 + 0x70u));
    wr8(m, 0x0041F857u, rd8(m, a0 + 0x74u));
    wr8(m, 0x0041F855u, rd8(m, a0 + 0x75u));
    wr8(m, 0x0041F856u, rd8(m, a0 + 0x76u));
    r->a[7] += 4u;
    return 0;
}

/* partial 0x0A842A: commit staged player fields from 0x41F680..0x41F857 back into object A0. */
static int sub_0A842A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    if (rd8(m, 0x0041F85Eu) == 1u) {
        wr8(m, 0x0041F836u, rd8(m, 0x0041F838u));
        wr8(m, 0x0041F839u, rd8(m, 0x0041F83Bu));
        wr8(m, 0x0041F83Cu, rd8(m, 0x0041F83Eu));
        wr8(m, 0x0041F83Fu, rd8(m, 0x0041F841u));
        wr8(m, 0x0041F842u, rd8(m, 0x0041F844u));
        wr8(m, 0x0041F845u, rd8(m, 0x0041F847u));
    } else {
        return -1;
    }

    wr16(m, a0 + 0x32u, rd16(m, 0x0041F7B2u));
    wr16(m, a0 + 0x34u, rd16(m, 0x0041F7B8u));
    wr16(m, a0 + 0x36u, rd16(m, 0x0041F7BAu));
    wr16(m, a0 + 0x38u, rd16(m, 0x0041F7B6u));
    wr32(m, a0 + 0xE0u, rd32(m, 0x0041F768u));
    wr32(m, a0 + 0x40u, rd32(m, 0x0041F684u));
    wr32(m, a0 + 0x44u, rd32(m, 0x0041F68Cu));
    wr32(m, a0 + 0x48u, rd32(m, 0x0041F690u));
    wr8(m, a0 + 0x4Cu, rd8(m, 0x0041F82Eu));
    wr8(m, a0 + 0x4Du, rd8(m, 0x0041F82Fu));
    wr8(m, a0 + 0x4Eu, rd8(m, 0x0041F849u));
    wr8(m, a0 + 0x4Fu, rd8(m, 0x0041F84Au));
    wr32(m, a0 + 0x60u, rd32(m, 0x0041F680u));
    wr16(m, a0 + 0x64u, rd16(m, 0x0041F78Cu));
    wr8(m, a0 + 0x66u, rd8(m, 0x0041F824u));
    wr8(m, a0 + 0x67u, rd8(m, 0x0041F82Eu));
    wr16(m, a0 + 0x68u, rd16(m, 0x0041F7AEu));
    wr16(m, a0 + 0x6Au, rd16(m, 0x0041F7B0u));
    wr8(m, a0 + 0x6Cu, rd8(m, 0x0041F82Au));
    wr8(m, a0 + 0x6Du, rd8(m, 0x0041F82Bu));
    wr8(m, a0 + 0x6Eu, rd8(m, 0x0041F855u));
    wr8(m, a0 + 0x6Fu, rd8(m, 0x0041F849u));
    wr32(m, a0 + 0x70u, rd32(m, 0x0041F694u));
    wr8(m, a0 + 0x74u, rd8(m, 0x0041F857u));
    wr8(m, a0 + 0x75u, rd8(m, 0x0041F855u));
    wr8(m, a0 + 0x76u, rd8(m, 0x0041F856u));
    r->a[7] += 4u;
    return 0;
}

/* partial 0x0AADEC: draw HUD status/prompts for P1 and P2. */
static int sub_0AADEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    int rc;

    r->a[7] = sp - 8u;
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    if (rd8(m, 0x0040AFE4u) == 0u) {
        if (rd16(m, 0x0041F76Cu) != 2u) {
            push_long(m, r, 0x000AAE18u);
            rc = Pb_0AB1A0(m, r); if (rc < 0) return rc;
        } else {
            return -1;
        }
    }

    if (rd8(m, 0x0040AFE5u) != 0u || rd8(m, 0x0040AFE4u) != 0u) {
        return -1;
    }

    r->d[0] = set_word(r->d[0], 0u);
    push_long(m, r, r->a[0]);
    push_long(m, r, 0x000AAE36u);
    rc = Pb_08D1D2(m, r); if (rc < 0) return rc;
    r->a[1] = r->a[0];
    r->a[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[0] = r->a[1];
    if (r->a[1] != 0u) {
        push_long(m, r, 0x000AAE46u);
        rc = Pb_0AB07E(m, r); if (rc < 0) return rc;
    } else if (rd8(m, 0x0041F85Eu) != 3u && rd8(m, 0x0041F85Eu) != 1u) {
        return -1;
    } else if (rd16(m, 0x0041F772u) == 0x0Au) {
        return -1;
    } else {
        push_long(m, r, 0x000AAEF6u);
        rc = Pb_0AAFF0(m, r); if (rc < 0) return rc;
    }

    if (rd8(m, 0x0040796Au) != 0u) {
        if (rd8(m, 0x0040AFE5u) != 0u || rd8(m, 0x0040AFE4u) != 0u) {
            return -1;
        }
        r->d[0] = set_word(r->d[0], 1u);
        push_long(m, r, r->a[0]);
        push_long(m, r, 0x000AAF24u);
        rc = Pb_08D1D2(m, r); if (rc < 0) return rc;
        r->a[1] = r->a[0];
        r->a[0] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->d[0] = r->a[1];
        if (r->a[1] != 0u) {
            r->d[1] = set_word(r->d[1], 0x00D0u);
            push_long(m, r, 0x000AAF34u);
            if (rd8(m, 0x0040796Fu) == 0u && rd8(m, 0x0040AFE5u) == 0u &&
                rd8(m, 0x0040AFE4u) == 0u && rd16(m, 0x0041F772u) != 0x0Au) {
                r->a[7] += 4u;
            } else {
                r->d[2] = set_word(r->d[2], 0u);
                if (rd16(m, 0x0041F76Cu) == 8u ||
                    (rd16(m, 0x0041F772u) != 1u && rd16(m, 0x0041F772u) != 2u && rd16(m, 0x0041F772u) != 0x0Au)) {
                    return -1;
                }
                if ((rd8(m, 0x0041F84Cu) & 0x20u) == 0u) r->a[1] = 0x000AB126u;
                rc = Pb_0A9C68(m, r); if (rc < 0) return rc;
            }
        } else if (rd8(m, 0x0041F85Eu) != 3u && rd8(m, 0x0041F85Eu) != 2u) {
            if (rd8(m, 0x0040796Fu) != 0u) {
                r->d[0] = set_word(r->d[0], 1u);
                push_long(m, r, r->a[0]);
                push_long(m, r, 0x000AAF92u);
                rc = Pb_08D1D2(m, r); if (rc < 0) return rc;
                r->a[1] = r->a[0];
                r->a[0] = rd32(m, r->a[7]);
                r->a[7] += 4u;
                r->d[0] = r->a[1];
                if (r->a[1] != 0u) {
                    return -1;
                }
                push_long(m, r, 0x000AAFAAu);
                rc = Pb_0027E2(m, r); if (rc < 0) return rc;
                r->d[1] = set_word(r->d[1], 0x00D0u);
                r->d[2] = set_word(r->d[2], 0u);
                if ((uint8_t)r->d[0] != 0u) {
                    r->a[1] = ((rd8(m, 0x0041F84Cu) & 0x20u) != 0u) ? 0x000AB068u : 0x000AB15Au;
                } else {
                    r->a[1] = ((rd8(m, 0x0041F84Cu) & 0x20u) != 0u) ? 0x000AB044u : 0x000AB15Au;
                }
                push_long(m, r, 0x000AAFEAu);
                rc = Pb_0A9C68(m, r); if (rc < 0) return rc;
            }
        } else if (rd16(m, 0x0041F772u) == 0x0Au) {
            return -1;
        } else {
            push_long(m, r, 0x000AAFE4u);
            rc = Pb_0AB164(m, r); if (rc < 0) return rc;
        }
    }

    r->a[0] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;
    return 0;
}

/* partial 0x0A0F26: state 2 frame tick (player select, tick pipeline, commit, HUD). */
static int sub_0A0F26(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    wr32(m, 0x0041F6C0u, rd32(m, 0x0041F6C0u) + 1u); /* 0x0A0F26 addi.l #$1, $41f6c0.l */
    push_long(m, r, 0x000A0F36u);                   /* 0x0A0F30 jsr $a81dc.l */
    rc = sub_0A81DC(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A0F3Cu);                   /* 0x0A0F36 jsr $afea6.l */
    rc = Pb_0AFEA6(m, r); if (rc < 0) return rc;
    if (rd8(m, 0x0040AFE5u) == 1u) {                /* 0x0A0F3C jsr $b5062.l */
        /* 0x0B50BE (no capture reaches it yet, not counted) */
        return -1;
    }
    push_long(m, r, 0x000A0F42u);
    rc = Pb_0B04CA(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A0F48u);                   /* 0x0A0F42 jsr $b2362.l */
    rc = Pb_0B2362(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A0F4Eu);                   /* 0x0A0F48 jsr $b06ae.l */
    rc = Pb_0B06AE(m, r); if (rc < 0) return rc;

    push_long(m, r, r->a[1]);                       /* 0x0A0F4E movem.l a1, -(a7) */
    r->a[1] = r->a[0];                              /* 0x0A0F52 movea.l a0, a1 */
    push_long(m, r, 0x000A0F5Au);                   /* 0x0A0F54 jsr $a8730.l */
    rc = Pb_0A8730(m, r); if (rc < 0) return rc;
    r->a[1] = rd32(m, r->a[7]);                     /* 0x0A0F5A movem.l (a7)+, a1 */
    r->a[7] += 4u;

    push_long(m, r, 0x000A0F64u);                   /* 0x0A0F5E jsr $a8f18.l */
    rc = Pb_0A8F18(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A0F6Au);                   /* 0x0A0F64 jsr $b462e.l */
    rc = Pb_0B462E(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A0F70u);                   /* 0x0A0F6A jsr $a1018.l */
    rc = Pb_0A1018(m, r); if (rc < 0) return rc;

    if ((rd8(m, 0x0041F83Bu) & 0x40u) != 0u || (rd8(m, 0x0041F838u) & 0x01u) != 0u) {
        /* 0x0A0F78..0x0A0FFC (no capture reaches it yet, not counted) */
        return -1;
    }

    push_long(m, r, 0x000A1006u);                   /* 0x0A1000 jsr $a842a.l */
    rc = sub_0A842A(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A100Cu);                   /* 0x0A1006 jsr $aa012.l */
    rc = Pb_0AA012(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A1012u);                   /* 0x0A100C jsr $aadec.l */
    rc = sub_0AADEC(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A1016u);                   /* 0x0A1012 bsr.w $a2d66 */
    rc = Pb_0A2D66(m, r); if (rc < 0) return rc;

    r->a[7] += 4u;                                  /* 0x0A1016 rts */
    return 0;
}

int Pb_0B6226(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint16_t mode;
    int rc;

    push_long(m, r, 0x000B622Au);                   /* 0x0B6226 bsr.w $b608e */
    rc = Pb_0B608E(m, r);
    if (rc < 0) {
        return rc;
    }
    d0 = r->d[0];
    d1 = r->d[1];
    d2 = r->d[2];
    d3 = r->d[3];
    a0 = r->a[0];
    a1 = r->a[1];
    a2 = r->a[2];

    wr16(m, 0x0041F7CAu, 0u);                       /* 0x0B622A clr.w $41f7ca.l */
    a0 = 0x0041CDF0u;                               /* 0x0B6230 lea.l $41cdf0.l, a0 */
    d0 = set_word(d0, 5u);                          /* 0x0B6236 move.w #$5, d0 */
    d1 = set_word(d1, 0u);                          /* 0x0B623A clr.w d1 */

    for (;;) {
        if (rd16(m, a0 + 0x0Cu) == 0xFFFFu) {       /* 0x0B623C..0x0B6242 cmpi.w #$ffff, $c(a0) ; beq.w $b62e0 */
            wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u)); /* 0x0B62E0 addi.w #$1, $41f7ca.l */
            goto next_check;                        /* 0x0B62E8 bra.b $b62f0 */
        }

        if ((uint16_t)d1 == 0u) {                   /* 0x0B6246..0x0B6248 tst.w d1 ; bne.b $b6292 */
            for (;;) {
                uint8_t tbl_b;
                a2 = 0x000B63EAu;                   /* 0x0B624A lea.l $b63ea.l, a2 */
                d2 = rd8(m, a0);                    /* 0x0B6250..0x0B6252 moveq #$0, d2 ; move.b (a0), d2 */
                d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 4)); /* 0x0B6254 lsl.w #$4, d2 */
                a2 += (uint32_t)(int32_t)(int16_t)(uint16_t)d2; /* 0x0B6256 adda.w d2, a2 */
                tbl_b = rd8(m, a2);                 /* 0x0B6258 move.b (a2), d3 */
                d3 = (d3 & 0xFFFFFF00u) | tbl_b;
                if ((int8_t)tbl_b < 0) {            /* 0x0B625A bmi.w $b626e */
                    wr32(m, a0 + 8u, 0u);           /* 0x0B626E clr.l $8(a0) */
                    wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u)); /* 0x0B62E0 addi.w #$1, $41f7ca.l */
                    goto next_check;
                }
                if (tbl_b >= rd8(m, a0 + 1u)) {     /* 0x0B625E..0x0B6262 cmp.b $1(a0), d3 ; bcc.b $b6276 */
                    wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) + 1u)); /* 0x0B6276 addi.b #$1, $1(a0) */
                    wr16(m, a0 + 2u, rd16(m, a2 + 2u)); /* 0x0B627C move.w $2(a2), $2(a0) */
                    wr16(m, a0 + 4u, rd16(m, a2 + 4u)); /* 0x0B6282 move.w $4(a2), $4(a0) */
                    wr32(m, a0 + 8u, rd32(m, a2 + 8u)); /* 0x0B6288 move.l $8(a2), $8(a0) */
                    goto next_check;                /* 0x0B628E bra.w $b62f0 */
                }
                wr8(m, a0, (uint8_t)(rd8(m, a0) + 1u)); /* 0x0B6264 addi.b #$1, (a0) */
                wr8(m, a0 + 1u, 0u);                /* 0x0B6268 clr.b $1(a0) */
            }                                       /* 0x0B626C bra.b $b624a */
        } else {
            /* 0x0B6292..0x0B62EC (no capture reaches it yet, not counted) */
            uint16_t x_val;
            uint16_t y_val;
            int8_t dy;
            int16_t dx;
            d2 = set_word(d2, (uint16_t)((uint16_t)d1 - 1u)); /* 0x0B6292..0x0B6294 */
            a1 = rd32(m, 0x000B6328u + (uint32_t)(int32_t)(int16_t)(uint16_t)d2 * 4u); /* 0x0B6298 movea.l $8e(a16, d2.w * 4), a1 */
            d2 = set_word(d2, rd16(m, a0 + 0x0Cu)); /* 0x0B62A0 move.w $c(a0), d2 */
            dy = (int8_t)rd8(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d2); /* 0x0B62A4 move.b (a1, d2.w), d2 */
            d2 = set_word(d2, (uint16_t)(int16_t)dy); /* 0x0B62A8 ext.w d2 */
            y_val = (uint16_t)(rd16(m, a0 + 4u) + (uint16_t)d2); /* 0x0B62AA add.w d2, $4(a0) */
            wr16(m, a0 + 4u, y_val);
            if (y_val >= 0x00E0u) {                 /* 0x0B62AE..0x0B62B4 cmpi.w #$e0, $4(a0) ; bcs.b $b62be */
                wr16(m, a0 + 0x0Cu, 0xFFFFu);       /* 0x0B62B6 move.w #$ffff, $c(a0) */
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u)); /* 0x0B62E0 */
                goto next_check;
            }
            dx = (int16_t)rd16(m, 0x000B63DEu + (uint32_t)(int32_t)(int16_t)(uint16_t)d1 * 2u); /* 0x0B62BE move.w $11e(a16, d1.w * 2), d2 */
            d2 = set_word(d2, (uint16_t)dx);
            x_val = (uint16_t)(rd16(m, a0 + 2u) + (uint16_t)dx); /* 0x0B62C6 add.w d2, $2(a0) */
            wr16(m, a0 + 2u, x_val);
            if ((int16_t)x_val < 0) {               /* 0x0B62CA bmi.b $b62d6 */
                if (x_val < 0xFFF0u) {              /* 0x0B62D6..0x0B62DC cmpi.w #$fff0, $2(a0) ; bcs.b $b62b6 */
                    wr16(m, a0 + 0x0Cu, 0xFFFFu);   /* 0x0B62B6 */
                    wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u)); /* 0x0B62E0 */
                    goto next_check;
                }
            } else {
                if (x_val >= 0x0140u) {             /* 0x0B62CC..0x0B62D2 cmpi.w #$140, $2(a0) ; bcs.b $b62ea */
                    wr16(m, a0 + 0x0Cu, 0xFFFFu);   /* 0x0B62B6 */
                    wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u)); /* 0x0B62E0 */
                    goto next_check;
                }
            }
            wr16(m, a0 + 0x0Cu, (uint16_t)(rd16(m, a0 + 0x0Cu) + 1u)); /* 0x0B62EA addi.w #$1, $c(a0) */
        }

    next_check:
        if (rd16(m, 0x0041F774u) == 4u) {           /* 0x0B62F0..0x0B62F8 cmpi.w #$4, $41f774.l ; beq.b $b6318 */
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->d[3] = d3;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[2] = a2;
            if (rd16(m, 0x0041F7CAu) == 1u) {       /* 0x0B6318..0x0B6320 cmpi.w #$1, $41f7ca.l ; beq.w $b5e62 */
                goto tail_b5e62;
            }
            goto tail_b5e6a;                        /* 0x0B6324 bra.w $b5e6a */
        }
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u)); /* 0x0B62FA addi.w #$1, d1 */
        a0 += 0x10u;                                /* 0x0B62FE adda.l #$10, a0 */
        {
            uint16_t next_d0 = (uint16_t)((uint16_t)d0 - 1u); /* 0x0B6304 dbra d0, $b623c */
            d0 = set_word(d0, next_d0);
            if (next_d0 == 0xFFFFu) {
                break;
            }
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;

    if (rd16(m, 0x0041F7CAu) < 6u) {                /* 0x0B6308..0x0B6310 (no capture reaches it yet, not counted) */
        goto tail_b5e6a;
    }

tail_b5e62:
    wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0B5E62 addi.w #$1, $41f774.l */

tail_b5e6a:
    mode = rd16(m, 0x0041F76Cu);                    /* 0x0B5E6A..0x0B5E7C cmpi.w #$3 / #$2, $41f76c.l */
    if (mode == 3u || mode == 2u) {
        /* 0x0B5E84 jmp $a1ba0.l (no capture reaches it yet, not counted) */
        return -1;
    }
    return sub_0A0F26(m, r);                        /* 0x0B5E7E jmp $a0f26.l */
}
