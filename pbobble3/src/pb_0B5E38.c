/* ROM 0x0B5E38: clear flags in 0x41F842/0x41F843, reset grid flags via Pb_0B6048, initialize state 2 at 0x41F772, and tail-jump to 0x0A0F26 (or 0x0A1BA0 if mode is 2 or 3). */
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

int Pb_0B5E38(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mode;
    int rc;

    wr8(m, 0x0041F842u, (uint8_t)(rd8(m, 0x0041F842u) & ~0x80u)); /* 0x0B5E38 bclr.b #$7, $41f842.l */
    wr8(m, 0x0041F843u, (uint8_t)(rd8(m, 0x0041F843u) & ~0x80u)); /* 0x0B5E40 bclr.b #$7, $41f843.l */

    push_long(m, r, 0x000B5E4Cu);                   /* 0x0B5E48 bsr.w $b6048 */
    if ((rc = Pb_0B6048(m, r)) < 0) return rc;

    wr16(m, 0x0041F774u, 0u);                       /* 0x0B5E4C clr.w $41f774.l */
    wr32(m, 0x0041F6C0u, 0u);                       /* 0x0B5E52 clr.l $41f6c0.l */
    wr16(m, 0x0041F772u, 2u);                       /* 0x0B5E58 move.w #$2, $41f772.l */

    mode = rd16(m, 0x0041F76Cu);                    /* 0x0B5E6A..0x0B5E7C cmpi.w #$3 / #$2, $41f76c.l */
    if (mode == 3u || mode == 2u) {
        /* 0x0B5E84 jmp $a1ba0.l (no capture reaches it yet, not counted) */
        return -1;
    }

    return sub_0A0F26(m, r);                        /* 0x0B5E7E jmp $a0f26.l */
}
