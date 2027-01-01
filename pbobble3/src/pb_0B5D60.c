/* ROM 0x0B5D60: dispatch intro/ready banner substate from 0x41F774 or reset to state 2 when 0x40AFE4 is set. */
#include "pb_auto.h"

/* partial 0x0A81DC: select active player object/grid pointers and copy fields into 0x41F680..0x41F857. */
static int sPb_0A81DC(const f3mem_t *m, f3regs_t *r)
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
static int sPb_0A842A(const f3mem_t *m, f3regs_t *r)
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

/* helper 0x0AB078: alternate entry to 0AB07E with X=0xD0 for P2 prompt text. */
static int sPb_0AB078(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w41f772, w41f76c;
    uint8_t b41f84c;

    r->d[1] = set_word(r->d[1], 0x00D0u);           /* 0x0AB078 move.w #$d0, d1 */
    if (rd8(m, 0x0040796Fu) == 0u                   /* 0x0AB082 */
        && rd8(m, 0x0040AFE5u) == 0u
        && rd8(m, 0x0040AFE4u) == 0u
        && rd16(m, 0x0041F772u) != 0x000Au) {
        r->a[7] += 4u;                              /* 0x0AB124 rts */
        return 0;
    }
    r->d[2] = set_word(r->d[2], 0u);                /* 0x0AB0AA move.w #$0, d2 */
    w41f76c = rd16(m, 0x0041F76Cu);
    w41f772 = rd16(m, 0x0041F772u);
    b41f84c = rd8(m, 0x0041F84Cu);
    if (w41f76c == 8u || (w41f772 != 1u && w41f772 != 2u && w41f772 != 0x0Au)) {
        if (w41f76c != 8u && w41f772 == 0x0Au) {
            if ((b41f84c & 0x20u) == 0u) r->a[1] = 0x000AB130u;
            return Pb_0A9C68(m, r);
        }
        if (rd16(m, 0x00405BE0u) != 0u) {
            if ((b41f84c & 0x20u) == 0u) {
                r->a[7] += 4u;
                return 0;
            }
            r->a[1] = 0x000AB13Cu;
            return Pb_0A9C68(m, r);
        }
    }
    if (w41f76c != 8u && w41f772 == 0x0Au) {
        if ((b41f84c & 0x20u) == 0u) r->a[1] = 0x000AB130u;
        return Pb_0A9C68(m, r);
    }
    if ((b41f84c & 0x20u) == 0u) {                  /* 0x0AB0F0 */
        r->a[1] = 0x000AB126u;
    }
    return Pb_0A9C68(m, r);
}

/* partial 0x0AADEC: draw HUD status/prompts for P1 and P2. */
static int sPb_0AADEC(const f3mem_t *m, f3regs_t *r)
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
        r->d[0] = set_word(r->d[0], 0u);
        push_long(m, r, r->a[0]);
        push_long(m, r, 0x000AAEA4u);
        rc = Pb_08D1D2(m, r); if (rc < 0) return rc;
        r->a[1] = r->a[0];
        r->a[0] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->d[0] = r->a[1];
        if (r->a[1] != 0u) {
            push_long(m, r, 0x000AAEB4u);
            rc = Pb_0AB07E(m, r); if (rc < 0) return rc;
        } else {
            push_long(m, r, 0x000AAEBCu);
            rc = Pb_0027E2(m, r); if (rc < 0) return rc;
            r->d[1] = set_word(r->d[1], 0x0008u);
            r->d[2] = set_word(r->d[2], 0u);
            if ((rd8(m, 0x0041F84Cu) & 0x20u) == 0u) {
                r->a[1] = 0x000AB15Au;
            } else if ((uint8_t)r->d[0] != 0u) {
                r->a[1] = 0x000AB068u;
            } else {
                r->a[1] = 0x000AB044u;
            }
            push_long(m, r, 0x000AAEFCu);
            rc = Pb_0A9C68(m, r); if (rc < 0) return rc;
        }
    } else {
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
    }

    if (rd8(m, 0x0040796Au) != 0u) {
        if (rd8(m, 0x0040AFE5u) != 0u || rd8(m, 0x0040AFE4u) != 0u) {
            r->d[0] = set_word(r->d[0], 1u);
            push_long(m, r, r->a[0]);
            push_long(m, r, 0x000AAF92u);
            rc = Pb_08D1D2(m, r); if (rc < 0) return rc;
            r->a[1] = r->a[0];
            r->a[0] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            r->d[0] = r->a[1];
            if (r->a[1] != 0u) {
                push_long(m, r, 0x000AAFA2u);
                rc = sPb_0AB078(m, r); if (rc < 0) return rc;
                r->a[0] = rd32(m, r->a[7] + 0u);
                r->a[1] = rd32(m, r->a[7] + 4u);
                r->a[7] = sp + 4u;
                return 0;
            }
            push_long(m, r, 0x000AAFAAu);
            rc = Pb_0027E2(m, r); if (rc < 0) return rc;
            r->d[1] = set_word(r->d[1], 0x00D0u);
            r->d[2] = set_word(r->d[2], 0u);
            if ((rd8(m, 0x0041F84Cu) & 0x20u) == 0u) {
                r->a[1] = 0x000AB15Au;
            } else if ((uint8_t)r->d[0] != 0u) {
                r->a[1] = 0x000AB068u;
            } else {
                r->a[1] = 0x000AB044u;
            }
            push_long(m, r, 0x000AAFEAu);
            rc = Pb_0A9C68(m, r); if (rc < 0) return rc;
            r->a[0] = rd32(m, r->a[7] + 0u);
            r->a[1] = rd32(m, r->a[7] + 4u);
            r->a[7] = sp + 4u;
            return 0;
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

int Pb_0B5D60(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    uint32_t a0;
    uint16_t mode;
    int rc;

    if (rd8(m, 0x0040AFE4u) != 0u) {                /* 0x0B5D60..0x0B5D66 tst.b $40afe4.l ; bne.w $b5d92 */
        wr16(m, 0x0041F772u, 0u);                   /* 0x0B5D92 move.w #$0, $41f772.l */
        wr32(m, 0x0041F6C0u, 0u);                   /* 0x0B5D9A clr.l $41f6c0.l */
        wr16(m, 0x0041F772u, 2u);                   /* 0x0B5DA0 move.w #$2, $41f772.l */
        mode = rd16(m, 0x0041F76Cu);                /* 0x0B5DA8..0x0B5DBA */
        if (mode == 3u || mode == 2u) {
            push_long(m, r, 0x000B5DEEu);           /* 0x0B5DE8 jsr $a905c.l */
            if ((rc = Pb_0A905C(m, r)) < 0) return rc;
            push_long(m, r, 0x000B5DF4u);           /* 0x0B5DEE jsr $a81e8.l */
            if ((rc = Pb_0A81E8(m, r)) < 0) return rc;
            push_long(m, r, 0x000B5DFAu);           /* 0x0B5DF4 jsr $afea6.l */
            if ((rc = Pb_0AFEA6(m, r)) < 0) return rc;
            push_long(m, r, 0x000B5E00u);           /* 0x0B5DFA jsr $b04ca.l */
            if ((rc = Pb_0B04CA(m, r)) < 0) return rc;
            push_long(m, r, 0x000B5E06u);           /* 0x0B5E00 jsr $a8f18.l */
            if ((rc = Pb_0A8F18(m, r)) < 0) return rc;
            push_long(m, r, 0x000B5E0Cu);           /* 0x0B5E06 jsr $a8436.l */
            if ((rc = Pb_0A8436(m, r)) < 0) return rc;
            push_long(m, r, 0x000B5E12u);           /* 0x0B5E0C jsr $a829e.l */
            if ((rc = Pb_0A829E(m, r)) < 0) return rc;
            push_long(m, r, 0x000B5E18u);           /* 0x0B5E12 jsr $afea6.l */
            if ((rc = Pb_0AFEA6(m, r)) < 0) return rc;
            push_long(m, r, 0x000B5E1Eu);           /* 0x0B5E18 jsr $b04ca.l */
            if ((rc = Pb_0B04CA(m, r)) < 0) return rc;
            push_long(m, r, 0x000B5E24u);           /* 0x0B5E1E jsr $a8f18.l */
            if ((rc = Pb_0A8F18(m, r)) < 0) return rc;
            push_long(m, r, 0x000B5E2Au);           /* 0x0B5E24 jsr $a8474.l */
            if ((rc = Pb_0A8474(m, r)) < 0) return rc;
            push_long(m, r, 0x000B5E30u);           /* 0x0B5E2A jsr $aa012.l */
            if ((rc = Pb_0AA012(m, r)) < 0) return rc;
            push_long(m, r, 0x000B5E36u);           /* 0x0B5E30 jsr $aadec.l */
            if ((rc = Pb_0AADEC(m, r)) < 0) return rc;
            r->a[7] += 4u;                          /* 0x0B5E36 rts */
            return 0;
        }
        push_long(m, r, 0x000B5DC2u);               /* 0x0B5DBC jsr $a81dc.l */
        if ((rc = sPb_0A81DC(m, r)) < 0) return rc;
        push_long(m, r, 0x000B5DC8u);               /* 0x0B5DC2 jsr $afea6.l */
        if ((rc = Pb_0AFEA6(m, r)) < 0) return rc;
        push_long(m, r, 0x000B5DCEu);               /* 0x0B5DC8 jsr $b04ca.l */
        if ((rc = Pb_0B04CA(m, r)) < 0) return rc;
        push_long(m, r, 0x000B5DD4u);               /* 0x0B5DCE jsr $a8f18.l */
        if ((rc = Pb_0A8F18(m, r)) < 0) return rc;
        push_long(m, r, 0x000B5DDAu);               /* 0x0B5DD4 jsr $a842a.l */
        if ((rc = sPb_0A842A(m, r)) < 0) return rc;
        push_long(m, r, 0x000B5DE0u);               /* 0x0B5DDA jsr $aa012.l */
        if ((rc = Pb_0AA012(m, r)) < 0) return rc;
        push_long(m, r, 0x000B5DE6u);               /* 0x0B5DE0 jsr $aadec.l */
        if ((rc = sPb_0AADEC(m, r)) < 0) return rc;
        r->a[7] += 4u;                              /* 0x0B5DE6 rts */
        return 0;
    }

    d0w = rd16(m, 0x0041F774u);                     /* 0x0B5D6A move.w $41f774.l, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 5u) {
        return -1;
    }
    /* DATA 0x0B5D7A-0x0B5D91: 6-entry jump table read by 0x0B5D70 */
    a0 = rd32(m, 0x000B5D7Au + (uint32_t)d0w * 4u); /* 0x0B5D70 movea.l $b5d7a(pc, d0.w*4), a0 */
    r->a[0] = a0;                                   /* 0x0B5D74 nop ; 0x0B5D76 nop */

    switch (d0w) {                                  /* 0x0B5D78 jmp (a0) */
    case 0u:
        return Pb_0B5E8A(m, r);                     /* 0x0B5E8A */
    case 1u:
        return Pb_0B5F2C(m, r);                     /* 0x0B5F2C */
    case 2u:
    case 4u:
        return Pb_0B6226(m, r);                     /* 0x0B6226 */
    case 3u:
    case 5u:
        return Pb_0B5E38(m, r);                     /* 0x0B5E38 */
    default:
        return -1;
    }
}
