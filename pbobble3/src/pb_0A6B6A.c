/* ROM 0x0A6B6A: round-advance/continue setup; clear flags, call Pb_0A75C4, tick 0x41F7E0 or reset state 0x41F772, and initialize grid/players via 0x0A6C02. */
#include "pb_auto.h"

/* ROM 0x0A81DC: dispatch to Pb_0A81E8 (P1) or Pb_0A829E (P2). */
static int pb_0A81DC_sub(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A81DC..0x0A81E4 */
        return Pb_0A81E8(m, r);
    }
    return Pb_0A829E(m, r);                         /* 0x0A81E4 (no capture reaches it yet, not counted) */
}

/* ROM 0x0A842A: dispatch to Pb_0A8436 (P1) or Pb_0A8474 (P2). */
static int pb_0A842A_sub(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A842A..0x0A8432 */
        return Pb_0A8436(m, r);
    }
    return Pb_0A8474(m, r);                         /* 0x0A8432 (no capture reaches it yet, not counted) */
}

int Pb_0A6B6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp;
    uint32_t a0;
    uint16_t cnt;
    int rc;

    wr8(m, 0x0041F862u, 0u);                        /* 0x0A6B6A clr.b $41f862.l */
    save_sp = r->a[7] - 20u;                        /* 0x0A6B70 movem.l a0-a4, -(a7) */
    r->a[7] = save_sp;
    for (int i = 0; i < 5; i++) {
        wr32(m, save_sp + (uint32_t)(i * 4), r->a[i]);
    }
    push_long(m, r, 0x000A6B78u);                   /* 0x0A6B74 bsr.w $a75c4 */
    if ((rc = Pb_0A75C4(m, r)) < 0) {
        return rc;
    }
    for (int i = 0; i < 5; i++) {                   /* 0x0A6B78 movem.l (a7)+, a0-a4 */
        r->a[i] = rd32(m, save_sp + (uint32_t)(i * 4));
    }
    r->a[7] = save_sp + 20u;

    wr8(m, 0x0041F864u, 1u);                        /* 0x0A6B7C move.b #$1, $41f864.l */
    cnt = rd16(m, 0x0041F7E0u);                     /* 0x0A6B84 tst.w $41f7e0.l */
    if (cnt != 0u) {                                /* 0x0A6B8A beq.b $a6b96 */
        wr16(m, 0x0041F7E0u, (uint16_t)(cnt - 1u)); /* 0x0A6B8C subi.w #$1, $41f7e0.l */
    } else {
        /* 0x0A6B96 (no capture reaches it yet, not counted) */
        wr16(m, 0x0041F772u, 0u);                   /* 0x0A6B96 move.w #$0, $41f772.l */
    }

    /* 0x0A6C02 shared tail with 0x0A6BA0 */
    push_long(m, r, 0x000A6C06u);                   /* 0x0A6C02 bsr.w $a77dc */
    if ((rc = Pb_0A77DC(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x000A6C0Au);                   /* 0x0A6C06 bsr.w $a7776 */
    if ((rc = Pb_0A7776(m, r)) < 0) {
        return rc;
    }

    if (rd8(m, 0x0040AFE4u) == 0u) {                /* 0x0A6C0A..0x0A6C10 */
        if (rd8(m, 0x0041F85Eu) == 1u) {            /* 0x0A6C14..0x0A6C1C */
            a0 = 0x00413410u;                       /* 0x0A6C1E */
            wr16(m, a0 + 0x30u, rd16(m, 0x0041F784u)); /* 0x0A6C24 */
            r->d[0] = rd8(m, 0x0041F858u);          /* 0x0A6C2C..0x0A6C2E */
            wr8(m, a0 + 0x3Fu, (uint8_t)r->d[0]);   /* 0x0A6C34 */
            wr8(m, a0 + 0x15u, 0xFFu);              /* 0x0A6C38 */
            r->a[0] = a0;
            push_long(m, r, 0x000A6C42u);           /* 0x0A6C3E bsr.w $a726a */
            if ((rc = Pb_0A726A(m, r)) < 0) {
                return rc;
            }
            a0 = r->a[0];
            wr32(m, a0 + 0x78u, rd32(m, 0x0041F6B0u)); /* 0x0A6C42 */
            wr16(m, a0 + 0x8Au, 0xFFFFu);           /* 0x0A6C4A */
            wr16(m, a0 + 0x8Cu, 0xFFFFu);           /* 0x0A6C50 */
            wr16(m, 0x0041F774u, 0u);               /* 0x0A6C56 */
            if ((rd16(m, 0x0040B05Cu) == 0u ||
                 (rd8(m, 0x0041F865u) == 0u && rd16(m, 0x0041F76Eu) != 2u)) &&
                rd8(m, 0x0040AFE5u) == 0u) {        /* 0x0A6C5C..0x0A6C7C */
                wr8(m, 0x0041F836u, (uint8_t)(rd8(m, 0x0041F836u) | 0x80u)); /* 0x0A6C7E */
            }
            wr8(m, 0x0041F865u, 1u);                /* 0x0A6C86 */
        } else {                                    /* 0x0A6C90 (no capture reaches it yet, not counted) */
            a0 = 0x00413510u;
            wr16(m, a0 + 0x30u, rd16(m, 0x0041F784u));
            r->d[0] = rd8(m, 0x0041F859u);
            wr8(m, a0 + 0x3Fu, (uint8_t)r->d[0]);
            wr8(m, a0 + 0x15u, 0xFFu);
            r->a[0] = a0;
            push_long(m, r, 0x000A6CB4u);           /* 0x0A6CB0 bsr.w $a726a */
            if ((rc = Pb_0A726A(m, r)) < 0) {
                return rc;
            }
            a0 = r->a[0];
            wr32(m, a0 + 0x78u, rd32(m, 0x0041F6B4u));
            wr16(m, a0 + 0x8Au, 0xFFFFu);
            wr16(m, a0 + 0x8Cu, 0xFFFFu);
            wr16(m, 0x0041F774u, 0u);
            if ((rd16(m, 0x0040B05Cu) == 0u ||
                 (rd8(m, 0x0041F865u) == 0u && rd16(m, 0x0041F76Eu) != 2u)) &&
                rd8(m, 0x0040AFE5u) == 0u) {
                wr8(m, 0x0041F837u, (uint8_t)(rd8(m, 0x0041F837u) | 0x80u));
            }
            wr8(m, 0x0041F865u, 1u);
        }

        if (rd16(m, 0x0041F76Eu) == 2u) {           /* 0x0A6D00 (no capture reaches it yet, not counted) */
            if (rd16(m, 0x0041F772u) != 0x12u) {    /* 0x0A6D0A */
                push_long(m, r, 0x000A6D1Au);       /* 0x0A6D14 jsr $a81dc.l */
                if ((rc = pb_0A81DC_sub(m, r)) < 0) {
                    return rc;
                }
                wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) & 0xFDu)); /* 0x0A6D1A */
                return -1;                          /* 0x0A6D22 jsr $b0c38.l (not in pb_auto.h) */
            }
            push_long(m, r, 0x000A6D5Eu);           /* 0x0A6D58 jsr $a81dc.l */
            if ((rc = pb_0A81DC_sub(m, r)) < 0) {
                return rc;
            }
            push_long(m, r, 0x000A6D62u);           /* 0x0A6D5E bsr.w $a6e52 */
            if ((rc = Pb_0A6E52(m, r)) < 0) {
                return rc;
            }
            push_long(m, r, 0x000A6D68u);           /* 0x0A6D62 jsr $b4d40.l */
            if ((rc = Pb_0B4D40(m, r)) < 0) {
                return rc;
            }
            wr8(m, r->a[0] + 0x3Eu, (uint8_t)r->d[0]); /* 0x0A6D68 */
            push_long(m, r, 0x000A6D72u);           /* 0x0A6D6C jsr $b0784.l */
            if ((rc = Pb_0B0784(m, r)) < 0) {
                return rc;
            }
            push_long(m, r, 0x000A6D78u);           /* 0x0A6D72 jsr $a842a.l */
            if ((rc = pb_0A842A_sub(m, r)) < 0) {
                return rc;
            }
        } else {                                    /* 0x0A6D7A */
            push_long(m, r, 0x000A6D80u);           /* 0x0A6D7A jsr $a81dc.l */
            if ((rc = pb_0A81DC_sub(m, r)) < 0) {
                return rc;
            }
            wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) & 0xFDu)); /* 0x0A6D80 */
            push_long(m, r, 0x000A6D8Eu);           /* 0x0A6D88 jsr $b0e2c.l */
            if ((rc = Pb_0B0E2C(m, r)) < 0) {
                return rc;
            }
            push_long(m, r, 0x000A6D94u);           /* 0x0A6D8E jsr $b4d40.l */
            if ((rc = Pb_0B4D40(m, r)) < 0) {
                return rc;
            }
            wr8(m, r->a[0] + 0x3Eu, (uint8_t)r->d[0]); /* 0x0A6D94 */
            push_long(m, r, 0x000A6D9Eu);           /* 0x0A6D98 jsr $a842a.l */
            if ((rc = pb_0A842A_sub(m, r)) < 0) {
                return rc;
            }
        }
        push_long(m, r, 0x000A6DA4u);               /* 0x0A6D9E jsr $a6e88.l */
        if ((rc = Pb_0A6E88(m, r)) < 0) {
            return rc;
        }
    } else {                                        /* 0x0A6DA8 (no capture reaches it yet, not counted) */
        wr8(m, 0x0041F836u, (uint8_t)(rd8(m, 0x0041F836u) | 0x80u));
        a0 = 0x00413410u;
        wr16(m, a0 + 0x30u, rd16(m, 0x0041F784u));
        r->d[0] = rd8(m, 0x0041F858u);
        wr8(m, a0 + 0x3Fu, (uint8_t)r->d[0]);
        wr8(m, a0 + 0x15u, 0xFFu);
        wr16(m, a0 + 0x8Au, 0xFFFFu);
        wr16(m, a0 + 0x8Cu, 0xFFFFu);
        r->a[0] = a0;

        push_long(m, r, 0x000A6DE2u);
        if ((rc = pb_0A81DC_sub(m, r)) < 0) {
            return rc;
        }
        wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) & 0xFDu));
        push_long(m, r, 0x000A6DF0u);
        if ((rc = Pb_0B0E2C(m, r)) < 0) {
            return rc;
        }
        push_long(m, r, 0x000A6DF6u);
        if ((rc = pb_0A842A_sub(m, r)) < 0) {
            return rc;
        }
        wr16(m, 0x00407990u, 0u);
        wr16(m, 0x00407998u, 0u);
        r->d[0] = set_word(r->d[0], 0u);
        r->d[1] = set_word(r->d[1], 0u);
        return -1;                                  /* 0x0A6E0E jsr $8cc16.l (not in pb_auto.h) */
    }

    wr16(m, 0x0041F772u, 1u);                       /* 0x0A6E44 */
    rc = Pb_0A0C98(m, r);                           /* 0x0A6E4C jmp $a0c98.l */
    if (rc < 0 && rd16(m, 0x0041F772u) == 1u) {
        return Pb_0B5D60(m, r);
    }
    return rc;
}
