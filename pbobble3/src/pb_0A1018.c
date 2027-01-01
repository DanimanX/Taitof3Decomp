/* ROM 0x0A1018: check playfield/grid bubble list at A4 for completion or special conditions, updating flags and clearing/scoring if matched. */
#include "pb_auto.h"

/* 0x0B4CBE (no capture reaches it yet, not counted): compute bubble slot pointer A1 in grid A4 at (D1.b, D2.b). */
static int sub_0B4CBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 4u;
    uint16_t d1 = (uint16_t)(int16_t)(int8_t)(uint8_t)r->d[1]; /* 0x0B4CC2 ext.w d1 */
    uint16_t d2 = (uint16_t)(int16_t)(int8_t)(uint8_t)r->d[2]; /* 0x0B4CC4 ext.w d2 */
    uint32_t d5 = rd8(m, 0x0041F828u);                         /* 0x0B4CC6..0x0B4CC8 */
    uint16_t prod;

    r->a[7] = save_sp;                                         /* 0x0B4CBE movem.l d5, -(a7) */
    wr32(m, save_sp, r->d[5]);

    prod = (uint16_t)((uint16_t)d5 * d2);                      /* 0x0B4CCE mulu.w d5, d2 */
    prod = (uint16_t)(prod + d1);                              /* 0x0B4CD0 add.w d1, d2 */
    prod = (uint16_t)(prod << 4);                              /* 0x0B4CD2 lsl.w #$4, d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | prod;
    r->a[1] = r->a[4] + (uint32_t)(int32_t)(int16_t)prod;      /* 0x0B4CD4..0x0B4CD6 */

    r->d[5] = rd32(m, save_sp);                                /* 0x0B4CD8 movem.l (a7)+, d5 */
    r->a[7] = save_sp + 8u;                                    /* 0x0B4CDC rts */
    return 0;
}

/* 0x0B1494 (no capture reaches it yet, not counted): look up neighbor slot A2 of A1 in direction D0.w, returning its type byte in D1.b (0xFF if out of bounds). */
static int sub_0B1494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 12u;
    uint32_t a1 = r->a[1];
    uint32_t a2;
    int16_t d0 = (int16_t)(r->d[0] & 0xFFFFu);
    uint8_t d1, d2;
    int odd_table;

    r->a[7] = save_sp;                                         /* 0x0B1494 movem.l d0/d2/a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, a1);

    if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) {                 /* 0x0B1498..0x0B14A0 */
        odd_table = (rd8(m, a1 + 5u) & 0x01u) != 0u;           /* 0x0B14A2..0x0B14A8 */
    } else {
        odd_table = (rd8(m, a1 + 5u) & 0x01u) == 0u;           /* 0x0B14AC..0x0B14B2 */
    }
    a2 = odd_table ? 0x000B1500u : 0x000B150Cu;                /* 0x0B14B4..0x0B14BC */
    r->a[2] = a2;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;          /* 0x0B14C2 ext.w d0 */
    d1 = rd8(m, a2 + (uint32_t)(d0 * 2));                      /* 0x0B14C4 move.b (a2, d0.w*2), d1 */
    d2 = rd8(m, a2 + 1u + (uint32_t)(d0 * 2));                 /* 0x0B14C8 move.b $1(a2, d0.w*2), d2 */
    d1 = (uint8_t)(d1 + rd8(m, a1 + 4u));                      /* 0x0B14CC add.b $4(a1), d1 */
    d2 = (uint8_t)(d2 + rd8(m, a1 + 5u));                      /* 0x0B14D0 add.b $5(a1), d2 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;

    if (d2 >= 0x0Fu || (int8_t)d2 < 0 || (int8_t)d1 < 0 || d1 >= rd8(m, 0x0041F828u)) { /* 0x0B14D4..0x0B14E8 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;             /* 0x0B14F6 move.b #$ff, d1 */
    } else {
        push_long(m, r, 0x000B14EEu);                          /* 0x0B14EA bsr.w $b4cbe */
        sub_0B4CBE(m, r);
        r->a[2] = r->a[1];                                     /* 0x0B14EE movea.l a1, a2 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[2] + 2u); /* 0x0B14F0 move.b $2(a2), d1 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                           /* 0x0B14FA movem.l (a7)+, d0/d2/a1 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->a[1] = rd32(m, save_sp + 8u);
    r->a[7] = save_sp + 16u;                                   /* 0x0B14FE rts */
    return 0;
}

/* 0x0B1B6A (no capture reaches it yet, not counted): flood-fill connectivity of bubbles in grid A4. */
static int sub_0B1B6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[4];
    uint16_t d0 = rd16(m, 0x0041F788u);

    r->a[1] = a1;                                              /* 0x0B1B6A movea.l a4, a1 */
    for (;;) {                                                 /* 0x0B1B72..0x0B1B7E */
        wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & 0x7Fu));   /* 0x0B1B72 bclr.b #$7, $1(a1) */
        a1 += 0x10u;                                           /* 0x0B1B78 adda.l #$10, a1 */
        d0--;
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    a1 = r->a[4];                                              /* 0x0B1B82 movea.l a4, a1 */
    d0 = rd16(m, 0x0041F788u);                                 /* 0x0B1B84 move.w $41f788.l, d0 */
    for (;;) {                                                 /* 0x0B1B8A..0x0B1C44 */
        if ((rd8(m, a1) & 0x80u) != 0u) {                      /* 0x0B1B8A btst.b #$7, (a1) */
            uint8_t t = rd8(m, a1 + 2u);
            if (t == 0u || t == 0xFFu) {                       /* 0x0B1B92..0x0B1BA0 */
                wr8(m, a1, 0u);                                /* 0x0B1C38 clr.b (a1) */
                wr8(m, a1 + 1u, 0u);                           /* 0x0B1C3A clr.b $1(a1) */
            } else {
                int set_bit7 = 1;
                if (t == 0x20u) {                              /* 0x0B1BA4 cmpi.b #$20, $2(a1) */
                    int check_neighbors = 1;
                    if (rd16(m, 0x0041F76Eu) == 2u && (rd8(m, 0x0041F844u) & 0x02u) == 0u && rd8(m, a1 + 5u) < 2u) { /* 0x0B1BAE..0x0B1BC8 */
                        check_neighbors = 0;
                        set_bit7 = 0;
                    }
                    if (check_neighbors) {
                        uint32_t save2;
                        uint16_t cnt2 = 5u;
                        wr8(m, 0x0041F826u, 0u);               /* 0x0B1BCC clr.b $41f826.l */
                        wr8(m, 0x0041F827u, 0u);               /* 0x0B1BD2 clr.b $41f827.l */
                        save2 = r->a[7] - 16u;                 /* 0x0B1BD8 movem.l d0/a1-a3, -(a7) */
                        r->a[7] = save2;
                        wr32(m, save2 + 0u, (r->d[0] & 0xFFFF0000u) | d0);
                        wr32(m, save2 + 4u, a1);
                        wr32(m, save2 + 8u, r->a[2]);
                        wr32(m, save2 + 12u, r->a[3]);
                        r->a[1] = a1;
                        for (;;) {                             /* 0x0B1BE0..0x0B1C04 */
                            uint8_t nd1;
                            r->d[0] = (r->d[0] & 0xFFFF0000u) | cnt2;
                            push_long(m, r, 0x000B1BE4u);      /* 0x0B1BE0 bsr.w $b1494 */
                            sub_0B1494(m, r);
                            nd1 = (uint8_t)r->d[1];
                            if (nd1 != 0u && nd1 != 0xFFu) {
                                if (nd1 == 0x20u) {
                                    wr8(m, 0x0041F826u, (uint8_t)(rd8(m, 0x0041F826u) + 1u));
                                } else {
                                    wr8(m, 0x0041F827u, (uint8_t)(rd8(m, 0x0041F827u) + 1u));
                                }
                            }
                            cnt2--;
                            if (cnt2 == 0xFFFFu) {
                                break;
                            }
                        }
                        r->d[0] = rd32(m, save2 + 0u);
                        r->a[1] = rd32(m, save2 + 4u);
                        r->a[2] = rd32(m, save2 + 8u);
                        r->a[3] = rd32(m, save2 + 12u);
                        r->a[7] = save2 + 16u;
                        if (rd8(m, 0x0041F826u) == 0u) {
                            if (rd8(m, 0x0041F827u) == 0u) {
                                wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x10u)); /* 0x0B1C1C bset.b #$4, (a1) */
                            }
                        } else {
                            if (rd8(m, 0x0041F827u) == 0u) {
                                wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x10u)); /* 0x0B1C2A bset.b #$4, (a1) */
                            }
                            set_bit7 = 0;
                        }
                    }
                }
                if (set_bit7) {
                    wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u)); /* 0x0B1C30 bset.b #$7, $1(a1) */
                }
            }
        }
        a1 += 0x10u;                                           /* 0x0B1C3E adda.l #$10, a1 */
        d0--;
        if (d0 == 0xFFFFu) {
            break;
        }
    }

restart_0B1C48:
    a1 = r->a[4];                                              /* 0x0B1C48 movea.l a4, a1 */
    d0 = rd16(m, 0x0041F788u);                                 /* 0x0B1C4A move.w $41f788.l, d0 */
    for (;;) {                                                 /* 0x0B1C50..0x0B1CAA */
        if ((rd8(m, a1) & 0x80u) != 0u && (rd8(m, a1 + 1u) & 0x80u) == 0u && (rd8(m, a1) & 0x10u) == 0u) {
            uint32_t save2;
            uint16_t cnt2 = 5u;
            wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u)); /* 0x0B1C64 bset.b #$7, $1(a1) */
            save2 = r->a[7] - 16u;                             /* 0x0B1C6A movem.l d0/a1-a3, -(a7) */
            r->a[7] = save2;
            wr32(m, save2 + 0u, (r->d[0] & 0xFFFF0000u) | d0);
            wr32(m, save2 + 4u, a1);
            wr32(m, save2 + 8u, r->a[2]);
            wr32(m, save2 + 12u, r->a[3]);
            r->a[1] = a1;
            for (;;) {                                         /* 0x0B1C72..0x0B1C9A */
                uint8_t nd1;
                r->d[0] = (r->d[0] & 0xFFFF0000u) | cnt2;
                push_long(m, r, 0x000B1C76u);                  /* 0x0B1C72 bsr.w $b1494 */
                sub_0B1494(m, r);
                nd1 = (uint8_t)r->d[1];
                if (nd1 != 0u && nd1 != 0xFFu && nd1 == 0x20u) {
                    if ((rd8(m, r->a[2] + 1u) & 0x80u) == 0u && (rd8(m, r->a[2]) & 0x10u) != 0u) {
                        wr8(m, r->a[2], (uint8_t)(rd8(m, r->a[2]) & 0xEFu)); /* 0x0B1C96 bclr.b #$4, (a2) */
                    }
                }
                cnt2--;
                if (cnt2 == 0xFFFFu) {
                    break;
                }
            }
            r->d[0] = rd32(m, save2 + 0u);
            r->a[1] = rd32(m, save2 + 4u);
            r->a[2] = rd32(m, save2 + 8u);
            r->a[3] = rd32(m, save2 + 12u);
            r->a[7] = save2 + 16u;
            goto restart_0B1C48;                               /* 0x0B1CA2 bra.b $b1c48 */
        }
        a1 += 0x10u;                                           /* 0x0B1CA4 adda.l #$10, a1 */
        d0--;
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[1] = a1;
    r->a[7] += 4u;                                             /* 0x0B1CAE rts */
    return 0;
}

/* 0x0B1B52 (no capture reaches it yet, not counted): in 1P mode ($41F76C == 1), run connectivity flood-fill 0B1B6A. */
static int sub_0B1B52(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x0041F76Cu) == 1u) {                          /* 0x0B1B52..0x0B1B5A */
        uint32_t save_sp = r->a[7] - 36u;
        r->a[7] = save_sp;                                     /* 0x0B1B5C movem.l d0-d3/a0-a4, -(a7) */
        wr32(m, save_sp + 0u, r->d[0]);
        wr32(m, save_sp + 4u, r->d[1]);
        wr32(m, save_sp + 8u, r->d[2]);
        wr32(m, save_sp + 12u, r->d[3]);
        wr32(m, save_sp + 16u, r->a[0]);
        wr32(m, save_sp + 20u, r->a[1]);
        wr32(m, save_sp + 24u, r->a[2]);
        wr32(m, save_sp + 28u, r->a[3]);
        wr32(m, save_sp + 32u, r->a[4]);
        push_long(m, r, 0x000B1B64u);                          /* 0x0B1B60 bsr.w $b1b6a */
        sub_0B1B6A(m, r);
        r->d[0] = rd32(m, save_sp + 0u);                       /* 0x0B1B64 movem.l (a7)+, d0-d3/a0-a4 */
        r->d[1] = rd32(m, save_sp + 4u);
        r->d[2] = rd32(m, save_sp + 8u);
        r->d[3] = rd32(m, save_sp + 12u);
        r->a[0] = rd32(m, save_sp + 16u);
        r->a[1] = rd32(m, save_sp + 20u);
        r->a[2] = rd32(m, save_sp + 24u);
        r->a[3] = rd32(m, save_sp + 28u);
        r->a[4] = rd32(m, save_sp + 32u);
        r->a[7] = save_sp + 36u;
    }
    r->a[7] += 4u;                                             /* 0x0B1B68 rts */
    return 0;
}

/* 0x0B206C (no capture reaches it yet, not counted): move popped/dropped bubble slot A1 to drop list at $41F768 and clear A1. */
static int sub_0B206C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 4u;
    uint32_t a1 = r->a[1];
    uint32_t a2 = rd32(m, 0x0041F768u);                        /* 0x0B2070 movea.l $41f768.l, a2 */

    r->a[7] = save_sp;                                         /* 0x0B206C movem.l d4, -(a7) */
    wr32(m, save_sp, r->d[4]);
    r->a[2] = a2;

    wr32(m, a2 + 0u, rd32(m, a1 + 0u));                        /* 0x0B2076..0x0B2084 */
    wr32(m, a2 + 4u, rd32(m, a1 + 4u));
    wr32(m, a2 + 8u, rd32(m, a1 + 8u));
    wr32(m, a2 + 12u, rd32(m, a1 + 12u));
    wr8(m, a2 + 6u, 0u);                                       /* 0x0B208A..0x0B2096 */
    wr8(m, a2 + 7u, 0u);
    wr8(m, a2 + 4u, 0u);
    wr8(m, a2 + 5u, 0u);

    if ((rd8(m, a1) & 0x10u) != 0u) {                          /* 0x0B209A btst.b #$4, (a1) */
        if (rd8(m, a1 + 2u) < 9u) {                            /* 0x0B20A0 cmpi.b #$9, $2(a1) ; bcc.b */
            wr8(m, a2 + 4u, rd8(m, a2 + 8u));                  /* 0x0B20A8 move.b $8(a2), $4(a2) */
            wr8(m, a2 + 8u, 0u);                               /* 0x0B20AE clr.b $8(a2) */
        }
        if (rd8(m, a1 + 2u) == 0x20u) {                        /* 0x0B20B2 cmpi.b #$20, $2(a1) */
            int set_ff = 0;
            uint8_t row = rd8(m, a1 + 5u);
            if (row == 0u) {                                   /* 0x0B20BA tst.b $5(a1) */
                set_ff = 1;
            } else {
                int check_zero;
                if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) {     /* 0x0B20C0 */
                    check_zero = (row & 0x01u) != 0u;
                } else {
                    check_zero = (row & 0x01u) == 0u;
                }
                if (check_zero) {
                    if (rd8(m, a1 + 4u) == 0u) {               /* 0x0B20EE tst.b $4(a1) */
                        set_ff = 1;
                    } else {
                        uint8_t d4 = (uint8_t)(rd8(m, 0x0041F828u) - 1u);
                        r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4;
                        if (d4 == rd8(m, a1 + 4u)) {
                            set_ff = 1;
                        }
                    }
                } else {
                    uint8_t d4 = (uint8_t)(rd8(m, 0x0041F828u) - 1u);
                    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4;
                    if (d4 == rd8(m, a1 + 4u)) {
                        set_ff = 1;
                    }
                }
            }
            wr8(m, a1 + 2u, set_ff ? 0xFFu : 0x00u);           /* 0x0B2104..0x0B210C */
        } else {
            wr8(m, a1 + 2u, 0x00u);                            /* 0x0B210C */
        }
    } else {
        wr8(m, a1 + 2u, 0x00u);                                /* 0x0B210C */
    }

    if ((rd8(m, a1) & 0x10u) != 0u) {                          /* 0x0B2112..0x0B213C */
        wr8(m, 0x0041F867u, (uint8_t)(rd8(m, 0x0041F867u) | 0x01u));
    } else if ((rd8(m, a1) & 0x20u) != 0u) {
        wr8(m, 0x0041F867u, (uint8_t)(rd8(m, 0x0041F867u) | 0x02u));
    } else if ((rd8(m, a1) & 0x08u) != 0u) {
        wr8(m, 0x0041F867u, (uint8_t)(rd8(m, 0x0041F867u) | 0x04u));
    }

    wr8(m, a1 + 0u, 0u);                                       /* 0x0B2144..0x0B214A */
    wr8(m, a1 + 1u, 0u);
    wr8(m, a1 + 2u, 0u);

    r->d[4] = rd32(m, save_sp);                                /* 0x0B214E movem.l (a7)+, d4 */
    r->a[7] = save_sp + 4u;
    wr16(m, 0x0041F7B2u, (uint16_t)(rd16(m, 0x0041F7B2u) + 1u)); /* 0x0B2152 addi.w #$1, $41f7b2.l */
    wr32(m, 0x0041F768u, rd32(m, 0x0041F768u) + 0x10u);        /* 0x0B215A addi.l #$10, $41f768.l */
    r->a[7] += 4u;                                             /* 0x0B2164 rts */
    return 0;
}

/* 0x0B1F9C (no capture reaches it yet, not counted): pop/drop all bit-4 marked bubbles in grid A4. */
static int sub_0B1F9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0 = rd16(m, 0x0041F788u);
    uint32_t d1 = (uint32_t)d0 << 4;
    uint32_t a1 = r->a[4] + (uint32_t)(int32_t)(int16_t)(uint16_t)d1;

    wr8(m, a0 + 0x5Eu, (uint8_t)((rd8(m, a0 + 0x5Eu) + 1u) & 0x07u)); /* 0x0B1F9C..0x0B1FA2 */
    d1 = 0u;                                                   /* 0x0B1FB8 moveq #$0, d1 */

    for (;;) {                                                 /* 0x0B1FBA..0x0B200A */
        if ((rd8(m, a1) & 0x80u) != 0u && (rd8(m, a1) & 0x10u) != 0u) {
            uint32_t save_d1 = r->a[7] - 4u;
            uint32_t a2;
            uint8_t d3, d2b;
            r->a[7] = save_d1;                                 /* 0x0B1FC8 movem.l d1, -(a7) */
            wr32(m, save_d1, d1);
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            r->d[1] = d1;
            r->a[1] = a1;
            push_long(m, r, 0x000B1FD0u);                      /* 0x0B1FCC bsr.w $b206c */
            sub_0B206C(m, r);
            d1 = rd32(m, save_d1);                             /* 0x0B1FD0 movem.l (a7)+, d1 */
            r->a[7] = save_d1 + 4u;
            a2 = r->a[2];
            wr8(m, a2 + 3u, (uint8_t)d1);                      /* 0x0B1FD4 move.b d1, $3(a2) */
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 + 2u);     /* 0x0B1FD8 addq.w #$2, d1 */
            d3 = (uint8_t)(rd8(m, a0 + 0x5Eu) + 1u);           /* 0x0B1FDA..0x0B1FDE */
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3;
            wr8(m, a2 + 5u, d3);                               /* 0x0B1FE2 move.b d3, $5(a2) */
            if (rd8(m, a2 + 2u) != 0x20u) {                    /* 0x0B1FE6..0x0B1FEC */
                wr16(m, a0 + 0x3Cu, (uint16_t)(rd16(m, a0 + 0x3Cu) + 1u)); /* 0x0B1FEE addq.w #$1, $3c(a0) */
            }
            d2b = (uint8_t)(((uint16_t)d1 >> 8) & 0x0Fu);      /* 0x0B1FF8..0x0B1FFC */
            r->d[2] = (r->d[2] & 0xFFFF0000u) | d2b;
            wr8(m, a2 + 1u, (uint8_t)((rd8(m, a2 + 1u) & 0xF0u) | d2b)); /* 0x0B1FF2..0x0B2000 */
        }
        a1 -= 0x10u;                                           /* 0x0B2004 suba.l #$10, a1 */
        d0--;
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = d1;
    r->a[1] = a1;
    r->a[7] += 4u;                                             /* 0x0B200E rts */
    return 0;
}

int Pb_0A1018(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint32_t a0 = r->a[0];
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t a1;
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1;

    r->a[7] = save_sp;                                         /* 0x0A1018 movem.l a0-a4, -(a7) */
    wr32(m, save_sp + 0u, a0);
    wr32(m, save_sp + 4u, r->a[1]);
    wr32(m, save_sp + 8u, r->a[2]);
    wr32(m, save_sp + 12u, a3);
    wr32(m, save_sp + 16u, a4);

    if (rd16(m, 0x0041F76Eu) == 2u) {                          /* 0x0A101C 0x0A1024 */
        if ((rd8(m, 0x0041F844u) & 0x02u) == 0u) {             /* 0x0A1026 0x0A102E */
            uint32_t v = rd8(m, 0x0041F829u);                  /* 0x0A1030 0x0A1032 */
            uint16_t w = (uint16_t)(v - 7u);                   /* 0x0A1038 subi.w #$7, d0 */
            uint16_t thresh = rd16(m, 0x0041F7E0u);            /* 0x0A103C cmp.w $41f7e0.l, d0 */
            r->d[0] = (uint32_t)w;
            if (w != thresh) {                                 /* 0x0A1042 beq.b $a1048 */
                if (w >= thresh) {                             /* 0x0A1044 bcc.w $a110e */
                    goto exit_0A110E;
                }
            }
        }
    }

    d1 = 0u;                                                   /* 0x0A1048 clr.w d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u);
    r->d[2] = (r->d[2] & 0xFFFF0000u);                         /* 0x0A104A clr.w d2 */
    a1 = a4;                                                   /* 0x0A104C movea.l a4, a1 */
    d0 = rd16(m, 0x0041F788u);                                 /* 0x0A104E move.w $41f788.l, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 == 0u) {                                            /* 0x0A1054 beq.w $a110e */
        goto exit_0A110E;
    }

    for (;;) {
        if ((rd8(m, a1) & 0x80u) != 0u) {                      /* 0x0A1058 0x0A105C */
            uint8_t t = rd8(m, a1 + 2u);
            if (rd16(m, 0x0041F76Eu) == 2u) {                  /* 0x0A105E 0x0A1066 */
                if ((rd8(m, 0x0041F844u) & 0x02u) == 0u) {     /* 0x0A1068 0x0A1070 */
                    if (t == 0x20u) {                          /* 0x0A1072 0x0A1078 */
                        goto inc_d1_0A1082;
                    }
                }
            }
            if (t == 0x23u) {                                  /* 0x0A107A 0x0A1080 */
inc_d1_0A1082:
                d1++;                                          /* 0x0A1082 addi.w #$1, d1 */
                goto next_slot_0A1092;                         /* 0x0A1086 bra.b $a1092 */
            }
            if (t != 0x20u) {                                  /* 0x0A1088 0x0A108E */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
                r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
                goto clear_flag_0A1114;
            }
        }
next_slot_0A1092:
        a1 += 0x10u;                                           /* 0x0A1092 adda.l #$10, a1 */
        d0--;
        if (d0 == 0xFFFFu) {                                   /* 0x0A1098 dbra d0, $a1058 */
            break;
        }
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[1] = a1;

    if ((rd8(m, 0x0041F844u) & 0x02u) == 0u) {                 /* 0x0A109C 0x0A10A4 */
        if (rd16(m, 0x0041F76Eu) == 2u) {                      /* 0x0A10A8 0x0A10B0 */
            wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) | 0x02u)); /* 0x0A10B4 bset.b #$1, $41f844.l */
            push_long(m, r, 0x000A10C2u);                      /* 0x0A10BC jsr $b1b52.l */
            sub_0B1B52(m, r);
            push_long(m, r, 0x000A10C8u);                      /* 0x0A10C2 jsr $b1f9c.l */
            sub_0B1F9C(m, r);
            goto clear_flag_0A1114;                            /* 0x0A10C8 bra.w $a1114 */
        }
    }

    wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) | 0x02u)); /* 0x0A10CC bset.b #$1, $41f841.l */
    if ((rd8(m, a0) & 0x08u) == 0u) {                          /* 0x0A10D4 0x0A10D8 */
        if (rd8(m, a0 + 2u) != 0x22u) {                        /* 0x0A10DA 0x0A10E0 */
            wr8(m, a0 + 0u, 0u);                               /* 0x0A10E2 clr.b (a0) */
            wr8(m, a0 + 1u, 0u);                               /* 0x0A10E4 clr.b $1(a0) */
        }
    }

    a1 = a3;                                                   /* 0x0A10E8 movea.l a3, a1 */
    d0 = rd16(m, 0x0041F7B2u);                                 /* 0x0A10EA move.w $41f7b2.l, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 != 0u) {                                            /* 0x0A10F0 beq.b $a1106 */
        d0--;                                                  /* 0x0A10F2 subi.w #$1, d0 */
        for (;;) {
            if ((rd8(m, a1) & 0x80u) != 0u) {                  /* 0x0A10F6 */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
                goto exit_0A110E;                              /* 0x0A10FA bne.b $a110e */
            }
            a1 += 0x10u;                                       /* 0x0A10FC adda.l #$10, a1 */
            d0--;
            if (d0 == 0xFFFFu) {                               /* 0x0A1102 dbra d0, $a10f6 */
                break;
            }
        }
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    }
    wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) | 0x40u)); /* 0x0A1106 bset.b #$6, $41f83b.l */
    goto exit_0A110E;

clear_flag_0A1114:
    wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) & 0xFDu)); /* 0x0A1114 bclr.b #$1, $41f841.l */
    goto exit_0A110E;                                          /* 0x0A111C bra.b $a110e */

exit_0A110E:
    r->a[0] = rd32(m, save_sp + 0u);                           /* 0x0A110E movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[3] = rd32(m, save_sp + 12u);
    r->a[4] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                                         /* 0x0A1112 rts */
    return 0;
}
