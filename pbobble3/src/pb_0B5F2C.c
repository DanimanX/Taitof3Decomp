/* ROM 0x0B5F2C: advance ready-countdown slot animation (0x41CE00..0x41CE4F) and proceed to playfield frame tick or skip on Start press. */
#include "pb_auto.h"

/* ROM 0x0A81DC: dispatch to P1 (0x0A81E8) or P2 (0x0A829E) state load based on 0x41F85E. */
static int sub_0A81DC(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A81DC..0x0A81E4 */
        return Pb_0A81E8(m, r);
    }
    return Pb_0A829E(m, r);
}

/* ROM 0x0A842A: dispatch to P1 (0x0A8436) or P2 (0x0A8474) state commit based on 0x41F85E. */
static int sub_0A842A(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A842A..0x0A8432 */
        return Pb_0A8436(m, r);
    }
    return Pb_0A8474(m, r);
}

/* ROM 0x0B5DA8: run 1P or 2P/VS playfield frame update and exit. */
static int sub_0B5DA8(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mode = rd16(m, 0x0041F76Cu);           /* 0x0B5DA8..0x0B5DB2 */
    int rc;

    if (mode == 3u || mode == 2u) {                 /* 0x0B5DB0, 0x0B5DBA (no capture reaches it yet, not counted) */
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
        if ((rc = Pb_0AADEC(m, r)) < 0) return rc;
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
    if ((rc = Pb_0AADEC(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x0B5DE6 rts */
    return 0;
}

/* partial 0x0A0F26: state 2 1P frame tick after Start-skip. */
static int sub_0A0F26(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    wr32(m, 0x0041F6C0u, rd32(m, 0x0041F6C0u) + 1u);
    push_long(m, r, 0x000A0F36u);
    if ((rc = sub_0A81DC(m, r)) < 0) return rc;
    push_long(m, r, 0x000A0F3Cu);
    if ((rc = Pb_0AFEA6(m, r)) < 0) return rc;
    if (rd8(m, 0x0040AFE5u) == 1u) {
        return -1;
    }
    push_long(m, r, 0x000A0F42u);
    if ((rc = Pb_0B04CA(m, r)) < 0) return rc;
    push_long(m, r, 0x000A0F48u);
    if ((rc = Pb_0B2362(m, r)) < 0) return rc;
    push_long(m, r, 0x000A0F4Eu);
    if ((rc = Pb_0B06AE(m, r)) < 0) return rc;

    push_long(m, r, r->a[1]);
    r->a[1] = r->a[0];
    push_long(m, r, 0x000A0F5Au);
    if ((rc = Pb_0A8730(m, r)) < 0) return rc;
    r->a[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    push_long(m, r, 0x000A0F64u);
    if ((rc = Pb_0A8F18(m, r)) < 0) return rc;
    push_long(m, r, 0x000A0F6Au);
    if ((rc = Pb_0B462E(m, r)) < 0) return rc;
    push_long(m, r, 0x000A0F70u);
    if ((rc = Pb_0A1018(m, r)) < 0) return rc;

    if ((rd8(m, 0x0041F83Bu) & 0x40u) != 0u || (rd8(m, 0x0041F838u) & 0x01u) != 0u) {
        return -1;
    }

    push_long(m, r, 0x000A1006u);
    if ((rc = sub_0A842A(m, r)) < 0) return rc;
    push_long(m, r, 0x000A100Cu);
    if ((rc = Pb_0AA012(m, r)) < 0) return rc;
    push_long(m, r, 0x000A1012u);
    if ((rc = Pb_0AADEC(m, r)) < 0) return rc;
    push_long(m, r, 0x000A1016u);
    if ((rc = Pb_0A2D66(m, r)) < 0) return rc;

    r->a[7] += 4u;
    return 0;
}

int Pb_0B5F2C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t entry_pc = r->pc;
    uint32_t a0;
    uint16_t d0w, d1w, mode;
    uint8_t d1b;
    int rc;

    if ((rd8(m, 0x00407954u) & 0x10u) != 0u ||      /* 0x0B5F2C..0x0B5F34 */
        (rd8(m, 0x00407958u) & 0x10u) != 0u) {      /* 0x0B5F38..0x0B5F40 */
        a0 = 0x0041CE00u;                           /* 0x0B5FF6 */
        for (d0w = 4u; d0w != 0xFFFFu; d0w--) {     /* 0x0B5FFC..0x0B600C */
            wr16(m, a0 + 4u, 0xFFE0u);              /* 0x0B6000 */
            a0 += 0x10u;                            /* 0x0B6006 */
        }
        r->d[0] = set_word(r->d[0], 0xFFFFu);
        r->a[0] = a0;
        if (rd16(m, 0x0041F76Cu) != 1u) {           /* 0x0B6010..0x0B6018 */
            push_long(m, r, 0x000B601Eu);           /* 0x0B601A bsr.w $b6048 */
            if ((rc = Pb_0B6048(m, r)) < 0) return rc;
        }
        wr8(m, 0x0041F842u, (uint8_t)(rd8(m, 0x0041F842u) | 0x80u)); /* 0x0B601E */
        wr8(m, 0x0041F843u, (uint8_t)(rd8(m, 0x0041F843u) | 0x80u)); /* 0x0B6026 */
        wr16(m, 0x0041F774u, 4u);                   /* 0x0B602E */
        push_word(m, r, 0x003Au);                   /* 0x0B6036 */
        push_long(m, r, 0x000B6040u);               /* 0x0B603A jsr $3c72.l */
        if ((rc = Pb_003C72(m, r)) < 0) return rc;
        r->a[7] += 2u;                              /* 0x0B6040 */

        mode = rd16(m, 0x0041F76Cu);                /* 0x0B6044 bra.w $b5e6a */
        if (mode == 3u || mode == 2u) {
            if (entry_pc == 0x000B5F2Cu) {
                r->pc = 0x000B5E84u;                /* 0x0B5E84 jmp $a1ba0.l (seg exit) */
                return 0;
            }
            return -1;
        }
        return sub_0A0F26(m, r);
    }

    push_long(m, r, 0x000B5F48u);                   /* 0x0B5F44 bsr.w $b608e */
    if ((rc = Pb_0B608E(m, r)) < 0) return rc;

    a0 = 0x0041CE00u;                               /* 0x0B5F48..0x0B5F4E */
    wr16(m, 0x0041F7CAu, 0u);                       /* 0x0B5F58 clr.w $41f7ca.l */
    for (d0w = 4u; d0w != 0xFFFFu; d0w--) {         /* 0x0B5F54..0x0B5F96 */
        uint8_t b1 = rd8(m, a0 + 1u);
        if (b1 != 0u) {                             /* 0x0B5F5E..0x0B5F62 */
            wr8(m, a0 + 1u, (uint8_t)(b1 - 1u));    /* 0x0B5F64 */
            goto L_0B5F90;                          /* 0x0B5F6A */
        } else {
            d1w = rd16(m, a0 + 8u);                 /* 0x0B5F6C move.w $8(a0), d1 */
            /* DATA 0x0B5FB8-0x0B5FF5: 62-byte step table read by 0x0B5F70 move.b $b5fb8(pc, d1.w), d1 (0x80 sentinel at 0x0B5FF4, 0xFF pad at 0x0B5FF5). */
            d1b = rd8(m, 0x000B5FB8u + (uint32_t)(int32_t)(int16_t)d1w); /* 0x0B5F70 */
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
            if (d1b == 0x80u) {                     /* 0x0B5F74..0x0B5F78 */
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u)); /* 0x0B5F7A */
                goto L_0B5F90;                      /* 0x0B5F82 */
            } else {
                d1w = (uint16_t)(int16_t)(int8_t)d1b; /* 0x0B5F84 ext.w d1 */
                r->d[1] = set_word(r->d[1], d1w);
                wr16(m, a0 + 4u, (uint16_t)(rd16(m, a0 + 4u) + d1w)); /* 0x0B5F86 */
                wr16(m, a0 + 8u, (uint16_t)(rd16(m, a0 + 8u) + 1u)); /* 0x0B5F8A */
            }
        }
    L_0B5F90:
        a0 += 0x10u;                                /* 0x0B5F90 */
    }
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->a[0] = a0;

    if (rd16(m, 0x0041F7CAu) == 5u) {               /* 0x0B5F9A..0x0B5FA2 */
        push_word(m, r, 0x003Au);                   /* 0x0B5FA6 */
        push_long(m, r, 0x000B5FB0u);               /* 0x0B5FAA jsr $3c72.l */
        if ((rc = Pb_003C72(m, r)) < 0) return rc;
        r->a[7] += 2u;                              /* 0x0B5FB0 */
        return Pb_0B5EF0(m, r);                     /* 0x0B5FB4 bra.w $b5ef0 */
    }

    return sub_0B5DA8(m, r);                        /* 0x0B5DA8 */
}
