/* ROM 0x0B5EF0: increment intro substate 0x41F774 and run playfield frame update at 0x0B5DA8. */
#include "pb_auto.h"

/* ROM 0x0A81DC: dispatch to P1 (0x0A81E8) or P2 (0x0A829E) state load based on 0x41F85E. */
static int sub_0A81DC(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A81DC..0x0A81E4 */
        return Pb_0A81E8(m, r);
    }
    /* 0x0A81E4 bne.w $a829e (no capture reaches it yet, not counted) */
    return Pb_0A829E(m, r);
}

/* ROM 0x0A842A: dispatch to P1 (0x0A8436) or P2 (0x0A8474) state commit based on 0x41F85E. */
static int sub_0A842A(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A842A..0x0A8432 */
        return Pb_0A8436(m, r);
    }
    /* 0x0A8432 bne.w $a8474 (no capture reaches it yet, not counted) */
    return Pb_0A8474(m, r);
}

/* partial 0x0AADEC: draw HUD status/prompts for P1 and P2 when 0x40AFE4 == 0 (delegates to Pb_0AADEC otherwise). */
static int sPb_0AADEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    int rc;

    if (rd8(m, 0x0040AFE4u) != 0u) {
        return Pb_0AADEC(m, r);
    }

    r->a[7] = sp - 8u;
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    if (rd16(m, 0x0041F76Cu) != 2u) {
        push_long(m, r, 0x000AAE18u);
        rc = Pb_0AB1A0(m, r); if (rc < 0) return rc;
    } else {
        if (rd8(m, 0x0040AFE5u) == 0u) {
            return -1;
        }
        push_long(m, r, 0x000AAE18u);
        rc = Pb_0ABAA4(m, r); if (rc < 0) return rc;
    }

    if (rd8(m, 0x0040AFE5u) != 0u) {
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
        if (rd8(m, 0x0040AFE5u) != 0u) {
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

int Pb_0B5EF0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mode;
    int rc;

    wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0B5EF0 addi.w #$1, $41f774.l */

    /* 0x0B5EF8 bra.w $b5da8 */
    mode = rd16(m, 0x0041F76Cu);                    /* 0x0B5DA8..0x0B5DB2 */
    if (mode == 3u || mode == 2u) {                 /* 0x0B5DE8..0x0B5E36 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x000B5DEEu);               /* 0x0B5DE8 jsr $a905c.l */
        if ((rc = Pb_0A905C(m, r)) < 0) return rc;
        push_long(m, r, 0x000B5DF4u);               /* 0x0B5DEE jsr $a81e8.l */
        if ((rc = Pb_0A81E8(m, r)) < 0) return rc;
        push_long(m, r, 0x000B5DFAu);               /* 0x0B5DF4 jsr $afea6.l */
        if ((rc = Pb_0AFEA6(m, r)) < 0) return rc;
        push_long(m, r, 0x000B5E00u);               /* 0x0B5DFA jsr $b04ca.l */
        if ((rc = Pb_0B04CA(m, r)) < 0) return rc;
        push_long(m, r, 0x000B5E06u);               /* 0x0B5E00 jsr $a8f18.l */
        if ((rc = Pb_0A8F18(m, r)) < 0) return rc;
        push_long(m, r, 0x000B5E0Cu);               /* 0x0B5E06 jsr $a8436.l */
        if ((rc = Pb_0A8436(m, r)) < 0) return rc;
        push_long(m, r, 0x000B5E12u);               /* 0x0B5E0C jsr $a829e.l */
        if ((rc = Pb_0A829E(m, r)) < 0) return rc;
        push_long(m, r, 0x000B5E18u);               /* 0x0B5E12 jsr $afea6.l */
        if ((rc = Pb_0AFEA6(m, r)) < 0) return rc;
        push_long(m, r, 0x000B5E1Eu);               /* 0x0B5E18 jsr $b04ca.l */
        if ((rc = Pb_0B04CA(m, r)) < 0) return rc;
        push_long(m, r, 0x000B5E24u);               /* 0x0B5E1E jsr $a8f18.l */
        if ((rc = Pb_0A8F18(m, r)) < 0) return rc;
        push_long(m, r, 0x000B5E2Au);               /* 0x0B5E24 jsr $a8474.l */
        if ((rc = Pb_0A8474(m, r)) < 0) return rc;
        push_long(m, r, 0x000B5E30u);               /* 0x0B5E2A jsr $aa012.l */
        if ((rc = Pb_0AA012(m, r)) < 0) return rc;
        push_long(m, r, 0x000B5E36u);               /* 0x0B5E30 jsr $aadec.l */
        if ((rc = sPb_0AADEC(m, r)) < 0) return rc;
        r->a[7] += 4u;                              /* 0x0B5E36 rts */
        return 0;
    }

    push_long(m, r, 0x000B5DC2u);                   /* 0x0B5DBC jsr $a81dc.l */
    if ((rc = sub_0A81DC(m, r)) < 0) return rc;
    push_long(m, r, 0x000B5DC8u);                   /* 0x0B5DC2 jsr $afea6.l */
    if ((rc = Pb_0AFEA6(m, r)) < 0) return rc;
    push_long(m, r, 0x000B5DCEu);                   /* 0x0B5DC8 jsr $b04ca.l */
    if ((rc = Pb_0B04CA(m, r)) < 0) return rc;
    push_long(m, r, 0x000B5DD4u);                   /* 0x0B5DCE jsr $a8f18.l */
    if ((rc = Pb_0A8F18(m, r)) < 0) return rc;
    push_long(m, r, 0x000B5DDAu);                   /* 0x0B5DD4 jsr $a842a.l */
    if ((rc = sub_0A842A(m, r)) < 0) return rc;
    push_long(m, r, 0x000B5DE0u);                   /* 0x0B5DDA jsr $aa012.l */
    if ((rc = Pb_0AA012(m, r)) < 0) return rc;
    push_long(m, r, 0x000B5DE6u);                   /* 0x0B5DE0 jsr $aadec.l */
    if ((rc = sPb_0AADEC(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x0B5DE6 rts */
    return 0;
}
