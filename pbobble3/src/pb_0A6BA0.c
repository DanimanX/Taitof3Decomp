/* ROM 0x0A6BA0: start/initialize round state, bubble grid, player objects, and transition to gameplay loop Pb_0A0C98. */
#include "pb_auto.h"

/* partial 0x0A81DC: dispatch to Pb_0A81E8 (player 1) or Pb_0A829E (player 2). */
static int pb_0A81DC_sub(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A81DC..0x0A81E4 */
        return Pb_0A81E8(m, r);
    }
    return Pb_0A829E(m, r);                         /* 0x0A81E4 (no capture reaches it yet, not counted) */
}

/* partial 0x0A842A: dispatch to Pb_0A8436 (player 1) or Pb_0A8474 (player 2). */
static int pb_0A842A_sub(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A842A..0x0A8432 */
        return Pb_0A8436(m, r);
    }
    return Pb_0A8474(m, r);                         /* 0x0A8432 (no capture reaches it yet, not counted) */
}

/* 0x0B0C38 (no capture reaches it yet, not counted) */
static int pb_0B0C38_sub(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t a1, a2;
    uint32_t d0, d1;

    wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) ^ 0x02u)); /* 0x0B0C38 */
    wr16(m, a0 + 0x1Au, 0u);                        /* 0x0B0C40 */
    wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) & 0x3Fu)); /* 0x0B0C44..0x0B0C4C */
    wr8(m, a0 + 0x16u, 0u);                         /* 0x0B0C54 */
    wr8(m, a0 + 0x17u, 0u);                         /* 0x0B0C58 */

    a1 = a4;                                        /* 0x0B0C5C */
    d0 = set_word(r->d[0], rd16(m, 0x0041F788u));   /* 0x0B0C5E */
    d1 = (uint16_t)d0;                              /* 0x0B0C64..0x0B0C66 */
    d1 = set_word(d1, (uint16_t)(d1 << 4));         /* 0x0B0C68 */
    a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)d1; /* 0x0B0C6A */
    a2 = a1;                                        /* 0x0B0C6C */
    d1 = rd8(m, 0x0041F828u);                       /* 0x0B0C6E..0x0B0C70 */
    d1 = set_word(d1, (uint16_t)(d1 << 4));         /* 0x0B0C76 */
    a2 += (uint32_t)(int32_t)(int16_t)(uint16_t)d1; /* 0x0B0C78 */

    do {                                            /* 0x0B0C7A..0x0B0DF6 */
        uint8_t cols_m1 = (uint8_t)(rd8(m, 0x0041F828u) - 1u);
        uint16_t mode = rd16(m, 0x0041F76Eu);
        uint8_t row = rd8(m, a1 + 5u);

        d1 = (d1 & 0xFFFFFF00u) | cols_m1;
        if (row == 0u) {
            if (mode == 2u && ((rd8(m, 0x0041F838u) & 0x02u) != 0u || rd8(m, a1 + 4u) != cols_m1)) {
                wr8(m, a1 + 0u, 0x80u);
                wr8(m, a1 + 2u, 0x20u);
                wr8(m, a2 + 2u, 0x00u);
                wr8(m, a2 + 0u, 0x00u);
                wr8(m, a2 + 1u, 0x00u);
                goto shift_x;
            }
            wr32(m, a2 + 0u, rd32(m, a1 + 0u));
            wr16(m, a2 + 6u, rd16(m, a1 + 6u));
            wr32(m, a2 + 8u, rd32(m, a1 + 8u));
            if (rd8(m, a2 + 2u) == 0xFFu) {
                wr8(m, a2 + 2u, 0x00u);
            }
            if (rd8(m, a1 + 5u) != 0u) {
                wr8(m, a1 + 2u, 0x00u);
                wr8(m, a1 + 0u, 0x00u);
                wr8(m, a1 + 1u, 0x00u);
            } else if (mode == 1u || mode == 0u) {
                wr8(m, a1 + 2u, 0xFFu);
                wr8(m, a1 + 0u, 0x00u);
                wr8(m, a1 + 1u, 0x00u);
            } else {
                wr8(m, a1 + 2u, 0x20u);
                wr8(m, a1 + 0u, 0x80u);
                wr8(m, a1 + 1u, 0x00u);
            }
        } else {
            wr32(m, a2 + 0u, rd32(m, a1 + 0u));
            wr16(m, a2 + 6u, rd16(m, a1 + 6u));
            wr32(m, a2 + 8u, rd32(m, a1 + 8u));
            if (rd8(m, a2 + 2u) == 0xFFu) {
                wr8(m, a2 + 2u, 0x00u);
            }
            if (rd8(m, a1 + 5u) != 0u) {
                wr8(m, a1 + 2u, 0x00u);
            } else if (mode == 1u || mode == 0u) {
                wr8(m, a1 + 2u, 0xFFu);
                wr8(m, a1 + 0u, 0x00u);
            } else {
                wr8(m, a1 + 2u, 0x20u);
                wr8(m, a1 + 0u, 0x80u);
            }
        }

    shift_x:
        {
            uint8_t parity = rd8(m, a2 + 5u) & 0x01u;
            uint8_t flag = rd8(m, 0x0041F838u) & 0x02u;
            int need_check = (flag == 0u) ? (parity == 0u) : (parity != 0u);
            if (need_check) {
                if (rd8(m, a2 + 4u) == cols_m1) {
                    wr8(m, a2 + 2u, 0xFFu);
                    wr8(m, a2 + 0u, 0x00u);
                }
            } else {
                if ((rd8(m, a2 + 4u) == 0u || rd8(m, a2 + 4u) == cols_m1) && rd8(m, a2 + 2u) != 0x20u) {
                    wr8(m, a2 + 2u, 0xFFu);
                    wr8(m, a2 + 0u, 0x00u);
                }
            }

            if ((flag == 0u) ? (parity != 0u) : (parity == 0u)) {
                wr16(m, a2 + 12u, (uint16_t)(rd16(m, a2 + 12u) - 8u));
            } else {
                wr16(m, a2 + 12u, (uint16_t)(rd16(m, a2 + 12u) + 8u));
            }
        }
        a1 -= 0x10u;
        a2 -= 0x10u;
        d0 = set_word(d0, (uint16_t)(d0 - 1u));
    } while ((uint16_t)d0 != 0xFFFFu);

    a1 = a4;
    d0 = set_word(d0, (uint16_t)(rd8(m, 0x0041F828u) - 1u));
    do {
        if ((rd8(m, 0x0041F838u) & 0x02u) != 0u) {
            wr16(m, a1 + 12u, (uint16_t)(rd16(m, a1 + 12u) - 8u));
        } else {
            wr16(m, a1 + 12u, (uint16_t)(rd16(m, a1 + 12u) + 8u));
        }
        a1 += 0x10u;
        d0 = set_word(d0, (uint16_t)(d0 - 1u));
    } while ((uint16_t)d0 != 0xFFFFu);

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;
    return 0;
}

/* 0x08CC16 (no capture reaches it yet, not counted) */
static int pb_08CC16_sub(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 4u;
    int rc;

    r->a[7] = save_sp;
    wr32(m, save_sp, r->a[0]);
    r->a[0] = 0x000BA306u;
    push_long(m, r, 0x0008CC24u);
    rc = Pb_08CC2A(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[0] = rd32(m, save_sp);
    r->a[7] = save_sp + 8u;
    return 0;
}

/* 0x08CC02 (no capture reaches it yet, not counted) */
static int pb_08CC02_sub(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 4u;
    int rc;

    r->a[7] = save_sp;
    wr32(m, save_sp, r->a[0]);
    r->a[0] = 0x000B9CAEu;
    push_long(m, r, 0x0008CC10u);
    rc = Pb_08CC2A(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[0] = rd32(m, save_sp);
    r->a[7] = save_sp + 8u;
    return 0;
}

/* 0x08C658 (no capture reaches it yet, not counted) */
static int pb_08C658_sub(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 4u;
    uint16_t idx = (uint16_t)r->d[0] & 0x0003u;
    int rc;

    r->a[7] = save_sp;
    wr32(m, save_sp, r->d[0]);
    r->d[0] = set_word(r->d[0], idx);
    push_long(m, r, 0x0008C666u);
    switch (idx) {
    case 0u:
        rc = Pb_08C67E(m, r);
        break;
    case 1u:
        rc = Pb_08C6C4(m, r);
        break;
    case 2u:
        rc = Pb_08C6E4(m, r);
        break;
    default:
        return -1;
    }
    if (rc < 0) {
        return rc;
    }
    r->d[0] = rd32(m, save_sp);
    r->a[7] = save_sp + 8u;
    return 0;
}

/* 0x003F14 (no capture reaches it yet, not counted) */
static int pb_003F14_sub(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t save_sp = r->a[7] - 32u;
    uint32_t a1 = 0x00C00000u;
    uint32_t a2;
    uint16_t d1w, d2w, d3w;
    uint8_t d4b;
    int rc;

    r->a[7] = save_sp;
    for (int i = 0; i < 5; i++) {
        wr32(m, save_sp + (uint32_t)(i * 4), r->d[i]);
    }
    for (int i = 0; i < 3; i++) {
        wr32(m, save_sp + 20u + (uint32_t)(i * 4), r->a[i]);
    }

    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    d3w = 0u;
    d2w = 0x007Fu;
    do {
        a2 = a5 - 0x1B54u;
        d4b = rd8(m, a2 + (uint32_t)(int32_t)(int16_t)d3w);
        if (d4b != 0u) {
            wr8(m, a2 + (uint32_t)(int32_t)(int16_t)d3w, 0u);
            a2 = a5 - 0x1AD4u;
            wr16(m, a2 + 0u, 0x0486u);
            wr8(m, a2 + 2u, d4b);
            wr8(m, a2 + 3u, 0u);
            r->a[2] = a2 + 4u;
            r->d[0] = 0u;
            r->d[1] = set_word(r->d[1], d1w);
            r->d[2] = d2w;
            r->d[3] = d3w;
            r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
            r->a[1] = a1;
            push_long(m, r, 0x00003F4Au);
            rc = Pb_003C32(m, r);
            if (rc < 0) {
                return rc;
            }
            a2 = a5 - 0x1AD4u;
            wr16(m, a2 + 0u, 0x0382u);
            wr8(m, a2 + 2u, d4b);
            r->a[2] = a2 + 3u;
            push_long(m, r, 0x00003F58u);
            rc = Pb_003C32(m, r);
            if (rc < 0) {
                return rc;
            }
        }
        d3w = (uint16_t)(d3w + 1u);
        d2w = (uint16_t)(d2w - 1u);
    } while (d2w != 0xFFFFu);

    d2w = 1u;
    for (int outer = 0; outer < 3; outer++) {
        for (d3w = 1u; d3w <= 8u; d3w++) {
            uint16_t idx = (uint16_t)(((uint16_t)(d2w - 1u) << 3));
            uint8_t val;
            idx = (uint16_t)((idx & 0xFF00u) | (uint8_t)((uint8_t)idx + (uint8_t)d3w));
            a2 = a5 + (uint32_t)(int32_t)(int16_t)0xFB5Fu + (uint32_t)(int32_t)(int16_t)idx;
            val = rd8(m, a2);
            if (val != 0u) {
                a2 = a5 - 0x1AD4u;
                wr16(m, a2 + 0u, 0x058Fu);
                wr8(m, a2 + 2u, (uint8_t)d2w);
                wr8(m, a2 + 3u, (uint8_t)d3w);
                wr8(m, a2 + 4u, val);
                r->a[2] = a2 + 5u;
                r->d[0] = (r->d[0] & 0xFFFF0000u) | val;
                r->d[1] = set_word(r->d[1], d1w);
                r->d[2] = set_word(r->d[2], d2w);
                r->d[3] = set_word(r->d[3], d3w);
                push_long(m, r, 0x00003F90u);
                rc = Pb_003C32(m, r);
                if (rc < 0) {
                    return rc;
                }
            }
        }
        d2w = (uint16_t)(d2w + 1u);
    }

    wr16(m, a1 + 0x480u, (uint16_t)(d1w + d1w));
    for (int i = 0; i < 5; i++) {
        r->d[i] = rd32(m, save_sp + (uint32_t)(i * 4));
    }
    for (int i = 0; i < 3; i++) {
        r->a[i] = rd32(m, save_sp + 20u + (uint32_t)(i * 4));
    }
    r->a[7] = save_sp + 36u;
    return 0;
}

int Pb_0A6BA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp;
    uint32_t a0;
    int rc;

    if (rd8(m, 0x0040AFE5u) != 0u) {                /* 0x0A6BA0..0x0A6BA6 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x000A6BAEu);               /* 0x0A6BA8 jsr $b4c5a.l */
        rc = Pb_0B4C5A(m, r);
        if (rc < 0) {
            return rc;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] & 0x0007u); /* 0x0A6BAE andi.w #$7, d0 */
        wr8(m, 0x0041F858u, (uint8_t)r->d[0]);      /* 0x0A6BB2 move.b d0, $41f858.l */

        push_long(m, r, 0x000A6BBEu);               /* 0x0A6BB8 jsr $b4c5a.l */
        rc = Pb_0B4C5A(m, r);
        if (rc < 0) {
            return rc;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] & 0x0007u); /* 0x0A6BBE andi.w #$7, d0 */
        wr8(m, 0x0041F859u, (uint8_t)r->d[0]);      /* 0x0A6BC2 move.b d0, $41f859.l */
    }

    wr8(m, 0x0041F85Fu, rd8(m, 0x0041F85Eu));       /* 0x0A6BC8 */
    wr8(m, 0x0040AFCAu, 0u);                        /* 0x0A6BD2 */
    wr8(m, 0x0041F863u, 0u);                        /* 0x0A6BD8 */
    wr8(m, 0x0041F864u, 0u);                        /* 0x0A6BDE */
    wr8(m, 0x0041F862u, 0u);                        /* 0x0A6BE4 */

    save_sp = r->a[7] - 20u;                        /* 0x0A6BEA movem.l a0-a4, -(a7) */
    r->a[7] = save_sp;
    for (int i = 0; i < 5; i++) {
        wr32(m, save_sp + (uint32_t)(i * 4), r->a[i]);
    }
    push_long(m, r, 0x000A6BF2u);                   /* 0x0A6BEE bsr.w $a75c4 */
    rc = Pb_0A75C4(m, r);
    if (rc < 0) {
        return rc;
    }
    for (int i = 0; i < 5; i++) {                   /* 0x0A6BF2 movem.l (a7)+, a0-a4 */
        r->a[i] = rd32(m, save_sp + (uint32_t)(i * 4));
    }
    r->a[7] = save_sp + 20u;

    wr16(m, 0x0041F7DEu, 0u);                       /* 0x0A6BF6 */
    wr16(m, 0x0041F7E0u, 0u);                       /* 0x0A6BFC */

    push_long(m, r, 0x000A6C06u);                   /* 0x0A6C02 bsr.w $a77dc */
    rc = Pb_0A77DC(m, r);
    if (rc < 0) {
        return rc;
    }
    push_long(m, r, 0x000A6C0Au);                   /* 0x0A6C06 bsr.w $a7776 */
    rc = Pb_0A7776(m, r);
    if (rc < 0) {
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
            rc = Pb_0A726A(m, r);
            if (rc < 0) {
                return rc;
            }
            a0 = r->a[0];
            wr32(m, a0 + 0x78u, rd32(m, 0x0041F6B0u)); /* 0x0A6C42 */
            wr16(m, a0 + 0x8Au, 0xFFFFu);           /* 0x0A6C4A */
            wr16(m, a0 + 0x8Cu, 0xFFFFu);           /* 0x0A6C50 */
            wr16(m, 0x0041F774u, 0u);               /* 0x0A6C56 */
            if ((rd16(m, 0x0040B05Cu) == 0u ||      /* 0x0A6C5C..0x0A6C7C */
                 (rd8(m, 0x0041F865u) == 0u && rd16(m, 0x0041F76Eu) != 2u)) &&
                rd8(m, 0x0040AFE5u) == 0u) {
                wr8(m, 0x0041F836u, (uint8_t)(rd8(m, 0x0041F836u) | 0x80u)); /* 0x0A6C7E */
            }
            wr8(m, 0x0041F865u, 1u);                /* 0x0A6C86 */
        } else {                                    /* 0x0A6C90..0x0A6CF8 (no capture reaches it yet, not counted) */
            a0 = 0x00413510u;                       /* 0x0A6C90 */
            wr16(m, a0 + 0x30u, rd16(m, 0x0041F784u)); /* 0x0A6C96 */
            r->d[0] = rd8(m, 0x0041F859u);          /* 0x0A6C9E..0x0A6CA0 */
            wr8(m, a0 + 0x3Fu, (uint8_t)r->d[0]);   /* 0x0A6CA6 */
            wr8(m, a0 + 0x15u, 0xFFu);              /* 0x0A6CAA */
            r->a[0] = a0;
            push_long(m, r, 0x000A6CB4u);           /* 0x0A6CB0 bsr.w $a726a */
            rc = Pb_0A726A(m, r);
            if (rc < 0) {
                return rc;
            }
            a0 = r->a[0];
            wr32(m, a0 + 0x78u, rd32(m, 0x0041F6B4u)); /* 0x0A6CB4 */
            wr16(m, a0 + 0x8Au, 0xFFFFu);           /* 0x0A6CBC */
            wr16(m, a0 + 0x8Cu, 0xFFFFu);           /* 0x0A6CC2 */
            wr16(m, 0x0041F774u, 0u);               /* 0x0A6CC8 */
            if ((rd16(m, 0x0040B05Cu) == 0u ||      /* 0x0A6CCE..0x0A6CEE */
                 (rd8(m, 0x0041F865u) == 0u && rd16(m, 0x0041F76Eu) != 2u)) &&
                rd8(m, 0x0040AFE5u) == 0u) {
                wr8(m, 0x0041F837u, (uint8_t)(rd8(m, 0x0041F837u) | 0x80u)); /* 0x0A6CF0 */
            }
            wr8(m, 0x0041F865u, 1u);                /* 0x0A6CF8 */
        }

        if (rd16(m, 0x0041F76Eu) == 2u) {           /* 0x0A6D00 (no capture reaches it yet, not counted) */
            if (rd16(m, 0x0041F772u) != 0x12u) {    /* 0x0A6D0A */
                push_long(m, r, 0x000A6D1Au);
                rc = pb_0A81DC_sub(m, r);
                if (rc < 0) {
                    return rc;
                }
                wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) & 0xFDu));
                push_long(m, r, 0x000A6D28u);
                rc = pb_0B0C38_sub(m, r);
                if (rc < 0) {
                    return rc;
                }
                push_long(m, r, 0x000A6D2Eu);
                rc = Pb_0B0FCE(m, r);
                if (rc < 0) {
                    return rc;
                }
                push_long(m, r, 0x000A6D34u);
                rc = Pb_0B0A14(m, r);
                if (rc < 0) {
                    return rc;
                }
                if (rd8(m, 0x0041F864u) != 0u) {
                    push_long(m, r, 0x000A6D40u);
                    rc = Pb_0A6E52(m, r);
                    if (rc < 0) {
                        return rc;
                    }
                }
                push_long(m, r, 0x000A6D46u);
                rc = Pb_0B4D40(m, r);
                if (rc < 0) {
                    return rc;
                }
                wr8(m, r->a[0] + 0x3Eu, (uint8_t)r->d[0]);
                push_long(m, r, 0x000A6D50u);
                rc = Pb_0B0784(m, r);
                if (rc < 0) {
                    return rc;
                }
                push_long(m, r, 0x000A6D56u);
                rc = pb_0A842A_sub(m, r);
                if (rc < 0) {
                    return rc;
                }
            } else {                                /* 0x0A6D58 */
                push_long(m, r, 0x000A6D5Eu);
                rc = pb_0A81DC_sub(m, r);
                if (rc < 0) {
                    return rc;
                }
                push_long(m, r, 0x000A6D62u);
                rc = Pb_0A6E52(m, r);
                if (rc < 0) {
                    return rc;
                }
                push_long(m, r, 0x000A6D68u);
                rc = Pb_0B4D40(m, r);
                if (rc < 0) {
                    return rc;
                }
                wr8(m, r->a[0] + 0x3Eu, (uint8_t)r->d[0]);
                push_long(m, r, 0x000A6D72u);
                rc = Pb_0B0784(m, r);
                if (rc < 0) {
                    return rc;
                }
                push_long(m, r, 0x000A6D78u);
                rc = pb_0A842A_sub(m, r);
                if (rc < 0) {
                    return rc;
                }
            }
        } else {                                    /* 0x0A6D7A */
            push_long(m, r, 0x000A6D80u);           /* 0x0A6D7A jsr $a81dc.l */
            rc = pb_0A81DC_sub(m, r);
            if (rc < 0) {
                return rc;
            }
            wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) & 0xFDu)); /* 0x0A6D80 */
            push_long(m, r, 0x000A6D8Eu);           /* 0x0A6D88 jsr $b0e2c.l */
            rc = Pb_0B0E2C(m, r);
            if (rc < 0) {
                return rc;
            }
            push_long(m, r, 0x000A6D94u);           /* 0x0A6D8E jsr $b4d40.l */
            rc = Pb_0B4D40(m, r);
            if (rc < 0) {
                return rc;
            }
            wr8(m, r->a[0] + 0x3Eu, (uint8_t)r->d[0]); /* 0x0A6D94 */
            push_long(m, r, 0x000A6D9Eu);           /* 0x0A6D98 jsr $a842a.l */
            rc = pb_0A842A_sub(m, r);
            if (rc < 0) {
                return rc;
            }
        }
        push_long(m, r, 0x000A6DA4u);               /* 0x0A6D9E jsr $a6e88.l */
        rc = Pb_0A6E88(m, r);
        if (rc < 0) {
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
        rc = pb_0A81DC_sub(m, r);
        if (rc < 0) {
            return rc;
        }
        wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) & 0xFDu));
        push_long(m, r, 0x000A6DF0u);
        rc = Pb_0B0E2C(m, r);
        if (rc < 0) {
            return rc;
        }
        push_long(m, r, 0x000A6DF6u);
        rc = pb_0A842A_sub(m, r);
        if (rc < 0) {
            return rc;
        }
        wr16(m, 0x00407990u, 0u);
        wr16(m, 0x00407998u, 0u);
        r->d[0] = set_word(r->d[0], 0u);
        r->d[1] = set_word(r->d[1], 0u);
        push_long(m, r, 0x000A6E14u);
        rc = pb_08CC16_sub(m, r);
        if (rc < 0) {
            return rc;
        }
        push_long(m, r, 0x000A6E1Au);
        rc = pb_08CC02_sub(m, r);
        if (rc < 0) {
            return rc;
        }
        push_long(m, r, 0x000A6E20u);
        rc = Pb_08CD7C(m, r);
        if (rc < 0) {
            return rc;
        }
        push_long(m, r, 0x000A6E26u);
        rc = Pb_08CDAA(m, r);
        if (rc < 0) {
            return rc;
        }
        r->d[0] = set_word(r->d[0], 0u);
        push_long(m, r, 0x000A6E30u);
        rc = pb_08C658_sub(m, r);
        if (rc < 0) {
            return rc;
        }
        wr32(m, r->a[0] + 0x78u, rd32(m, 0x0041F6B0u));
        wr16(m, 0x0041F774u, 0u);
        push_long(m, r, 0x000A6E44u);
        rc = pb_003F14_sub(m, r);
        if (rc < 0) {
            return rc;
        }
    }

    wr16(m, 0x0041F772u, 1u);                       /* 0x0A6E44 */
    rc = Pb_0A0C98(m, r);                           /* 0x0A6E4C jmp $a0c98.l */
    if (rc < 0 && rd16(m, 0x0041F772u) == 1u) {
        return Pb_0B5D60(m, r);
    }
    return rc;
}
