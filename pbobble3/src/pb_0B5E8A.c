/* ROM 0x0B5E8A: initialize "READY GO!" banner objects in 0x41CDF0, play sound 0x39, advance intro substate and tick state 1. */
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

int Pb_0B5E8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, a1;
    uint16_t d0w, d1w;
    uint8_t d1b;
    int rc;

    wr16(m, 0x0041F7FEu, 0u);                       /* 0x0B5E8A clr.w $41f7fe.l */
    if (rd16(m, 0x0041F76Cu) != 1u) {               /* 0x0B5E90..0x0B5E98 */
        /* 0x0B5E9A..0x0B5EAC (no capture reaches it yet, not counted) */
        return -1;
    }

    a0 = 0x0041CDF0u;                               /* 0x0B5EB2 */
    a1 = 0x000B5EFCu;                               /* 0x0B5EB8 */
    for (d0w = 5u; d0w != 0xFFFFu; d0w--) {         /* 0x0B5EBE..0x0B5ED2 */
        wr16(m, a0 + 0u, rd16(m, a1 + 0u));
        wr16(m, a0 + 2u, rd16(m, a1 + 2u));
        wr16(m, a0 + 4u, rd16(m, a1 + 4u));
        wr16(m, a0 + 6u, rd16(m, a1 + 6u));
        wr16(m, a0 + 8u, 0u);
        wr16(m, a0 + 10u, 0u);
        wr16(m, a0 + 12u, 0u);
        wr16(m, a0 + 14u, 0u);
        a0 += 16u;
        a1 += 8u;
    }
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->a[0] = a0;
    r->a[1] = a1;

    push_word(m, r, 0x0039u);                       /* 0x0B5ED6 */
    push_long(m, r, 0x000B5EE0u);                   /* 0x0B5EDA jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x0B5EE0 */

    wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0B5EE4 */

    /* 0x0B5EEC bra.w $b5d60 */
    if (rd8(m, 0x0040AFE4u) != 0u) {                /* 0x0B5D60..0x0B5D66 (no capture reaches it yet, not counted) */
        return -1;
    }
    d0w = rd16(m, 0x0041F774u);                     /* 0x0B5D6A */
    r->d[0] = set_word(r->d[0], d0w);
    a0 = rd32(m, 0x000B5D7Au + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x0B5D70 */
    r->a[0] = a0;
    if (d0w != 1u) {
        return -1;
    }

    /* 0x0B5F2C */
    if ((rd8(m, 0x00407954u) & 0x10u) != 0u || (rd8(m, 0x00407958u) & 0x10u) != 0u) {
        /* 0x0B5FF6 (no capture reaches it yet, not counted) */
        return -1;
    }
    push_long(m, r, 0x000B5F48u);                   /* 0x0B5F44 bsr.w $b608e */
    if ((rc = Pb_0B608E(m, r)) < 0) return rc;

    a0 = 0x0041CE00u;                               /* 0x0B5F48..0x0B5F4E */
    wr16(m, 0x0041F7CAu, 0u);                       /* 0x0B5F58 */
    for (d0w = 4u; d0w != 0xFFFFu; d0w--) {         /* 0x0B5F5E..0x0B5F96 */
        uint8_t b1 = rd8(m, a0 + 1u);
        if (b1 != 0u) {
            wr8(m, a0 + 1u, (uint8_t)(b1 - 1u));    /* 0x0B5F64 */
        } else {
            d1w = rd16(m, a0 + 8u);                 /* 0x0B5F6C */
            d1b = rd8(m, 0x000B5FB8u + (uint32_t)(int32_t)(int16_t)d1w); /* 0x0B5F70 */
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
            if (d1b == 0x80u) {                     /* 0x0B5F74..0x0B5F78 */
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u)); /* 0x0B5F7A */
            } else {
                d1w = (uint16_t)(int16_t)(int8_t)d1b; /* 0x0B5F84 */
                r->d[1] = set_word(r->d[1], d1w);
                wr16(m, a0 + 4u, (uint16_t)(rd16(m, a0 + 4u) + d1w)); /* 0x0B5F86 */
                wr16(m, a0 + 8u, (uint16_t)(rd16(m, a0 + 8u) + 1u)); /* 0x0B5F8A */
            }
        }
        a0 += 0x10u;                                /* 0x0B5F90 */
    }
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->a[0] = a0;

    if (rd16(m, 0x0041F7CAu) == 5u) {               /* 0x0B5F9A..0x0B5FA2 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x0B5DA8 */
    if (rd16(m, 0x0041F76Cu) == 3u || rd16(m, 0x0041F76Cu) == 2u) {
        /* 0x0B5DE8 (no capture reaches it yet, not counted) */
        return -1;
    }
    push_long(m, r, 0x000B5DC2u);                   /* 0x0B5DBC jsr $a81dc.l */
    if ((rc = sPb_0A81DC(m, r)) < 0) return rc;
    push_long(m, r, 0x000B5DC8u);                   /* 0x0B5DC2 jsr $afea6.l */
    if ((rc = Pb_0AFEA6(m, r)) < 0) return rc;
    push_long(m, r, 0x000B5DCEu);                   /* 0x0B5DC8 jsr $b04ca.l */
    if ((rc = Pb_0B04CA(m, r)) < 0) return rc;
    push_long(m, r, 0x000B5DD4u);                   /* 0x0B5DCE jsr $a8f18.l */
    if ((rc = Pb_0A8F18(m, r)) < 0) return rc;
    push_long(m, r, 0x000B5DDAu);                   /* 0x0B5DD4 jsr $a842a.l */
    if ((rc = sPb_0A842A(m, r)) < 0) return rc;
    push_long(m, r, 0x000B5DE0u);                   /* 0x0B5DDA jsr $aa012.l */
    if ((rc = Pb_0AA012(m, r)) < 0) return rc;
    push_long(m, r, 0x000B5DE6u);                   /* 0x0B5DE0 jsr $aadec.l */
    if ((rc = sPb_0AADEC(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x0B5DE6 rts */
    return 0;
}
