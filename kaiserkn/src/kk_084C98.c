/* ROM 0x084C98: update boss/stage-object effect step (calls 0x05C6D8/0x056CE4, draws layered sprites via 0x003E3C, and triggers sound via 0x096D0A). */
#include "kk_auto.h"

/* ROM 0x096C5C: copy a length-prefixed packet from A5+0x76A2 into DPRAM ring A1+D1.w. */
static void sKk_096C5C(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
                       uint32_t a1, uint16_t *d1_w)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = a5 + 0x76A2u;                                    /* 0x096C5C lea.l $76a2(a5),a2 */
    uint16_t cnt;

    push_long(m, r, ret_pc);
    cnt = (uint16_t)rd8(m, a2);                                    /* 0x096C62 move.b (a2)+,d0 */
    a2 += 1u;
    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(*d1_w), (uint8_t)cnt);/* 0x096C64 move.b d0,(a1,d1.w) */
    cnt = (uint16_t)(cnt - 1u);                                    /* 0x096C68 subq.w #$1,d0 */
    for (;;) {
        *d1_w = (uint16_t)((*d1_w + 1u) & 0x03FFu);                /* 0x096C70..0x096C72 */
        if (cnt == 0u) {                                           /* 0x096C76 dbra d0,$96c6c */
            break;
        }
        cnt -= 1u;
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(*d1_w), rd8(m, a2)); /* 0x096C6C move.b (a2)+,(a1,d1.w) */
        a2 += 1u;
    }
    r->a[7] += 4u;                                                 /* 0x096C7A rts */
}

/* ROM 0x096D0A: play/enqueue sound effect from A5+0x761C table by word arg. */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp;
    int16_t arg_id;
    uint32_t a1, a0, a2;
    uint16_t d1_w, disp;
    uint8_t kind;

    if ((rd8(m, a5 + 0x1398u) & 0x80u) == 0u) {                    /* 0x096D0A..0x096D0E */
        if ((rd8(m, a5 + 0x3156u) & 0x40u) == 0u) {                /* 0x096D10..0x096D16 */
            /* 0x096D18 (no capture reaches it yet, not counted) */
            r->a[7] += 4u;
            return 0;
        }
    }
    if (rd8(m, a5 + 0x13C6u) != 0u) {                              /* 0x096D1A..0x096D1E */
        /* 0x096D20 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    sp = r->a[7];
    r->a[7] = sp - 24u;                                            /* 0x096D22 movem.l d0-d2/a0-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);

    if (rd8(m, a5 + 0x7620u) != 0u) {                              /* 0x096D26..0x096D2A */
        goto done;
    }
    arg_id = (int16_t)rd16(m, r->a[7] + 0x1Cu);                    /* 0x096D2C move.w $1c(a7),d0 */
    if (arg_id < 0 || arg_id > (int16_t)rd16(m, 0x0010DCB8u)) {    /* 0x096D30..0x096D3A */
        goto done;
    }

    a1 = 0x00C00000u;                                              /* 0x096D3C lea.l $c00000.l,a1 */
    d1_w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);                 /* 0x096D42..0x096D46 */
    a0 = rd32(m, a5 + 0x761Cu);                                    /* 0x096D48 movea.l $761c(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)arg_id * 4));            /* 0x096D4C movea.l (a0,d0.w*4),a0 */
    kind = rd8(m, a0);                                             /* 0x096D52 move.b (a0)+,d0 */
    a0 += 1u;
    disp = rd16(m, 0x00096D6Cu + (uint32_t)kind * 2u);             /* 0x096D54 move.w $96d6c(pc,d0.w*2),d0 */

    push_long(m, r, 0x00096D60u);                                  /* 0x096D5C jsr $96d6c(pc,d0.w) */
    switch ((uint32_t)(0x00096D6Cu + (int32_t)(int16_t)disp)) {
    case 0x00096E2Cu: {
        uint16_t idx = (uint16_t)((((uint16_t)rd8(m, a0) - 1u) << 3) & 0xFFFFu);
        uint8_t lo = (uint8_t)((idx & 0xFFu) + rd8(m, a0 + 2u));
        int16_t sidx = (int16_t)((idx & 0xFF00u) | lo);
        uint32_t ptr_t = a5 + 0x7C0Eu + (uint32_t)(sidx * 2);
        uint32_t ptr_v = a5 + 0x7BFFu + (uint32_t)sidx;
        int16_t dur;

        push_long(m, r, ptr_t);
        push_long(m, r, ptr_v);
        if (rd16(m, ptr_t) != 0u) {
            uint8_t val = rd8(m, ptr_v);
            if (val != 0u) {
                a2 = a5 + 0x76A2u;
                wr16(m, a2, 0x058Fu);
                wr8(m, a2 + 2u, rd8(m, a0));
                wr8(m, a2 + 3u, rd8(m, a0 + 2u));
                wr8(m, a2 + 4u, val);
                sKk_096C5C(m, r, 0x00096E6Au, a1, &d1_w);
            }
        }
        a2 = a5 + 0x76A2u;
        wr16(m, a2, 0x068Du);
        wr8(m, a2 + 2u, rd8(m, a0));
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));
        wr8(m, a2 + 4u, rd8(m, a0 + 3u));
        wr8(m, a2 + 5u, rd8(m, a0 + 4u));
        sKk_096C5C(m, r, 0x00096E84u, a1, &d1_w);

        a2 = a5 + 0x76A2u;
        wr16(m, a2, 0x068Eu);
        wr8(m, a2 + 2u, rd8(m, a0));
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));
        wr8(m, a2 + 4u, rd8(m, a0 + 5u));
        wr8(m, a2 + 5u, rd8(m, a0 + 1u));
        sKk_096C5C(m, r, 0x00096E9Eu, a1, &d1_w);

        a2 = rd32(m, r->a[7]);
        r->a[7] += 4u;
        wr8(m, a2, rd8(m, a0 + 5u));
        a2 = rd32(m, r->a[7]);
        r->a[7] += 4u;
        dur = (int16_t)(int8_t)rd8(m, a0 + 6u);
        if (dur >= 0) {
            if (dur == 0) {
                dur = 1;
            }
            dur = (int16_t)(dur * 0x3C);
        }
        wr16(m, a2, (uint16_t)dur);
        break;
    }
    default:
        /* 0x096D76 / 0x096DE8 / 0x096EBC / 0x096ED2 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return -1;
    }
    r->a[7] += 4u;

    d1_w = (uint16_t)(d1_w + d1_w);                                /* 0x096D60 add.w d1,d1 */
    wr16(m, a1 + 0x0480u, d1_w);                                   /* 0x096D62 move.w d1,$480(a1) */

done:
    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x096D66 movem.l (a7)+,d0-d2/a0-a2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;                                             /* 0x096D6A rts */
    return 0;
}

/* ROM 0x05C496: advance active typewriter text slots in table 0x05C688 (D0 >= 0 tick mode). */
static int sKk_05C496(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d0w;
    uint32_t a1;

    r->a[7] = sp - 16u;                                            /* 0x05C496 movem.l a0-a3, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);

    if ((int32_t)r->d[0] < 0) {                                    /* 0x05C49A..0x05C49C tst.l d0 ; bmi.w $5c512 */
        uint32_t a2;
        if (d1w == 0x1010u) {                                      /* 0x05C512..0x05C516 */
            if ((int16_t)(r->d[0] & 0xFFFFu) < 0) {                /* 0x05C51A..0x05C51C */
                a2 = 0x0005C674u;                                  /* 0x05C53E lea.l $5c674(pc),a2 */
            } else {
                a2 = 0x0005C67Fu;                                  /* 0x05C546 lea.l $5c67f(pc),a2 */
            }
        } else {
            if ((int16_t)(r->d[0] & 0xFFFFu) < 0) {                /* 0x05C524..0x05C526 */
                a2 = 0x0005C662u;                                  /* 0x05C52E lea.l $5c662(pc),a2 */
            } else {
                a2 = 0x0005C66Bu;                                  /* 0x05C536 lea.l $5c66b(pc),a2 */
            }
        }
        /* 0x05C54E */
        uint16_t idx = (uint16_t)((r->d[0] & 0xFFu) << 2);         /* 0x05C54E..0x05C554 */
        a1 = rd32(m, 0x0005C688u + idx);                           /* 0x05C556..0x05C55C */
        wr8(m, a1, 1u);                                            /* 0x05C560 move.b #$1,(a1) */
        wr32(m, a1 + 8u, r->a[0]);                                 /* 0x05C564 move.l a0,$8(a1) */
        wr32(m, a1 + 4u, a2);                                      /* 0x05C568 move.l a2,$4(a1) */
        r->d[0] = set_word(r->d[0], idx);
        r->a[0] = rd32(m, r->a[7] + 0u);                           /* 0x05C4A4 movem.l (a7)+,a0-a3 */
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[2] = rd32(m, r->a[7] + 8u);
        r->a[3] = rd32(m, r->a[7] + 12u);
        r->a[7] = sp + 4u;                                         /* 0x05C4A8 rts */
        return 0;
    }

    a1 = 0x0005C688u;                                              /* 0x05C4AA lea.l $5c688(pc), a1 */
    if (d1w == 0x1010u) {                                          /* 0x05C4AE..0x05C4B2 cmpi.w #$1010, d1 ; bne.w $5c4be */
        d0w = 0x0009u;                                             /* 0x05C4B6 move.w #$9, d0 */
    } else {
        d0w = 0x0013u;                                             /* 0x05C4BE move.w #$13, d0 */
    }

    for (;;) {
        uint32_t a0 = rd32(m, a1);                                 /* 0x05C4C2 movea.l (a1), a0 */

        if (rd32(m, a0) != 0u) {                                   /* 0x05C4C4..0x05C4C6 tst.l (a0) ; beq.w $5c4fe */
            if ((int8_t)rd8(m, a0) < 1) {                          /* 0x05C4CA..0x05C4CE cmpi.b #$1, (a0) ; blt.w $5c4fc */
                wr8(m, a0, (uint8_t)(rd8(m, a0) + 1u));            /* 0x05C4FC addq.b #$1, (a0) */
            } else {
                uint32_t a2 = rd32(m, a0 + 4u);                    /* 0x05C4D2 movea.l $4(a0), a2 */
                uint32_t a3 = rd32(m, a0 + 8u);                    /* 0x05C4D6 movea.l $8(a0), a3 */

                if (d1w == 0x1010u) {                              /* 0x05C4DA..0x05C4DE cmpi.w #$1010, d1 ; bne.w $5c4e8 */
                    wr8(m, a3, rd8(m, a2));                        /* 0x05C4E2 move.b (a2), (a3) */
                } else {
                    wr8(m, a3 + 1u, rd8(m, a2));                   /* 0x05C4E8 move.b (a2), $1(a3) */
                }
                a2 += 1u;                                          /* 0x05C4EC addq.w #$1, a2 */
                if (rd8(m, a2) == 0u) {                            /* 0x05C4EE..0x05C4F0 tst.b (a2) ; beq.w $5c508 */
                    wr32(m, a0, 0u);                               /* 0x05C508 move.l #$0, (a0) */
                } else {
                    wr32(m, a0 + 4u, a2);                          /* 0x05C4F4 move.l a2, $4(a0) */
                    wr8(m, a0, 1u);                                /* 0x05C4F8..0x05C4FC move.b #$0, (a0) ; addq.b #$1, (a0) */
                }
            }
        }
        a1 += 4u;                                                  /* 0x05C4FE addq.w #$4, a1 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x05C500 dbra d0, $5c4c2 */
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = rd32(m, r->a[7] + 0u);                               /* 0x05C4A4 movem.l (a7)+, a0-a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                             /* 0x05C4A8 rts */
    return 0;
}

/* ROM 0x05C3F8 / 0x05C360: wipe message box rows when ROM word 0x1FFFFE != 1. */
static int sKk_05C3F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if (rd16(m, 0x001FFFFEu) == 1u) {                              /* 0x05C3F8 cmpi.w #$1,$1ffffe.l / 0x05C400 bne.w $5c360 */
        /* 0x05C404 (no capture reaches it yet, not counted) */
        return -1;
    }
    uint32_t sp = r->a[7];
    r->a[7] = sp - 20u;                                            /* 0x05C360 movem.l d1-d2/a0-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);

    uint32_t a0 = a5 + 0x672Au;                                    /* 0x05C374/0x05C388 lea.l $672a(a5),a0 */
    r->a[0] = a0;
    if ((int16_t)(r->d[0] & 0xFFFFu) < 0) {                        /* 0x05C364..0x05C366 */
        wr16(m, a0, 0u);                                           /* 0x05C378 move.w #$0,(a0) */
        wr32(m, a0 + 4u, 0x0005C67Fu);                             /* 0x05C37C..0x05C380 */
    }
    if ((int32_t)rd32(m, a0) >= 0) {                               /* 0x05C38C tst.l (a0) / 0x05C38E bmi.b $5c36e */
        uint16_t d0w = rd16(m, a0);                                /* 0x05C390 move.w (a0),d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 4u) {                                           /* 0x05C392..0x05C396 */
            uint32_t d2 = 0u;
            uint32_t a2 = 0u;
            for (int row = 5; row >= 0; row--) {                   /* 0x05C39C..0x05C3BC */
                uint32_t a1 = 0x0061C442u - (uint32_t)(int32_t)(int16_t)d2;
                a2 = rd32(m, a0 + 4u);
                for (int col = 0x27; col >= 0; col--) {            /* 0x05C3A8..0x05C3B4 */
                    wr8(m, a1, rd8(m, a2));
                    a1 -= 2u;
                }
                d2 += 0x80u;
            }
            wr16(m, a0, 0u);                                       /* 0x05C3C0 */
            a2 += 1u;                                              /* 0x05C3C4 */
            if (rd8(m, a2) == 0u) {                                /* 0x05C3C6..0x05C3C8 */
                wr32(m, a0, 0xFFFFFFFFu);                          /* 0x05C3DA */
                r->d[0] = set_word(r->d[0], 0xFFFFu);              /* 0x05C3E0 */
                goto out;
            }
            wr32(m, a0 + 4u, a2);                                  /* 0x05C3CC */
        }
        wr16(m, a0, (uint16_t)(rd16(m, a0) + 1u));                 /* 0x05C3D0 addq.w #$1,(a0) */
        r->d[0] = set_word(r->d[0], 0u);                           /* 0x05C3D2 move.w #$0,d0 */
    }
out:
    r->d[1] = rd32(m, r->a[7] + 0u);                               /* 0x05C36E movem.l (a7)+,d1-d2/a0-a2 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                                             /* 0x05C372 rts */
    return 0;
}

/* ROM 0x05C6D8 / 0x056CE4: update message/typewriter display when ROM word 0x1FFFFE != 1. */
static int sKk_05C6D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if (rd16(m, 0x001FFFFEu) == 1u) {                              /* 0x05C6D8 cmpi.w #$1,$1ffffe.l / 0x05C6E0 bne.w $56ce4 */
        /* 0x05C6E4 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x056CE4 movem.l d1-d4/a0-a3,-(a7) */
    uint32_t sp = r->a[7];
    r->a[7] = sp - 32u;
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->d[3]);
    wr32(m, r->a[7] + 12u, r->d[4]);
    wr32(m, r->a[7] + 16u, r->a[0]);
    wr32(m, r->a[7] + 20u, r->a[1]);
    wr32(m, r->a[7] + 24u, r->a[2]);
    wr32(m, r->a[7] + 28u, r->a[3]);

    if ((int16_t)(r->d[0] & 0xFFFFu) < 0) {                        /* 0x056CE8 tst.w d0 / 0x056CEA bmi.w $56e58 */
        /* 0x056E58 (no capture reaches it yet, not counted) */
        return -1;
    }

    uint32_t a0 = a5 + 0x670Eu;                                    /* 0x056D0A lea.l $670e(a5),a0 */
    r->a[0] = a0;
    if ((int32_t)rd32(m, a0) < 0) {                                /* 0x056D0E tst.l (a0) / 0x056D10 bmi.w $56df8 */
        /* 0x056DF8 */
        wr32(m, a0, 0xFFFFFFFFu);                                  /* 0x056DF8 move.l #$ffffffff,(a0) */
        r->d[0] = set_word(r->d[0], 0xFFFFu);                      /* 0x056DFE move.w #$ffff,d0 */
        goto epilogue;
    }
    r->d[0] = 0u;                                                  /* 0x056D14 moveq #$0,d0 */
    r->d[1] = 0u;                                                  /* 0x056D16 moveq #$0,d1 */
    int16_t thresh = (rd16(m, a5 - 0x1E96u) != 0u) ? 1 : 2;        /* 0x056D18..0x056D2A */
    if ((int16_t)rd16(m, a0 + 4u) >= thresh) {                     /* 0x056D1E/0x056D2A cmpi.w */
        /* 0x056D36 */
        for (;;) {
            uint32_t a2 = rd32(m, a0);                             /* 0x056D36 movea.l (a0),a2 */
            uint8_t ch = rd8(m, a2);                               /* 0x056D38 tst.b (a2) */
            if (ch == 0u) {                                        /* 0x056D3A beq.w $56dbc */
                /* 0x056DBC */
                uint32_t np = a2 + 1u;                             /* 0x056DBC addq.l #$1,(a0) */
                wr32(m, a0, np);
                if (rd8(m, np) == 0u) {                            /* 0x056DC0..0x056DC2 */
                    r->a[1] = np;
                    r->a[2] = a2;
                    wr32(m, a0, 0xFFFFFFFFu);                      /* 0x056DF8 */
                    r->d[0] = set_word(r->d[0], 0xFFFFu);          /* 0x056DFE */
                    goto epilogue;
                }
                uint16_t row = rd16(m, a0 + 0x0Cu);                /* 0x056DC6 move.w $c(a0),d0 */
                uint16_t off = 0u;
                do {                                               /* 0x056DCC..0x056DD0 */
                    off = (uint16_t)(off + 0x80u);
                    row = (uint16_t)(row - 1u);
                } while (row != 0xFFFFu);
                uint32_t a1 = 0x0061C442u - (uint32_t)(int32_t)(int16_t)off; /* 0x056DD4..0x056DDA */
                wr16(m, a0 + 0x0Cu, (uint16_t)(rd16(m, a0 + 0x0Cu) + 1u));   /* 0x056DDC */
                if ((int16_t)rd16(m, a0 + 0x0Cu) >= 6) {           /* 0x056DE0..0x056DE6 */
                    /* 0x056E06 (no capture reaches it yet, not counted) */
                    return -1;
                }
                wr32(m, a0 + 8u, a1);                              /* 0x056DEA */
                wr16(m, a0 + 4u, 0u);                              /* 0x056DEE */
                continue;                                          /* 0x056DF4 bra.w $56d36 */
            }
            if (ch == 0x25u) {                                     /* 0x056D42..0x056D46 */
                ch = 0x27u;                                        /* 0x056D48 */
            }
            uint16_t d0w = (uint16_t)((rd16(m, a0 + 6u) & 0xFF00u) + (uint16_t)ch); /* 0x056D4C..0x056D54 */
            uint32_t a1 = rd32(m, a0 + 8u);                        /* 0x056D56 movea.l $8(a0),a1 */
            wr16(m, a1, d0w);                                      /* 0x056D5A move.w d0,(a1) */
            wr32(m, a0 + 0x12u, rd32(m, a0 + 0x12u) + 1u);         /* 0x056D5C addq.l #$1,$12(a0) */
            a1 -= 2u;                                              /* 0x056D60 subq.l #$2,a1 */
            wr32(m, a0 + 8u, a1);                                  /* 0x056D62 move.l a1,$8(a0) */
            wr32(m, a0, a2 + 1u);                                  /* 0x056D66 addq.l #$1,(a0) */
            wr16(m, a0 + 4u, 0u);                                  /* 0x056D72 move.w #$0,$4(a0) */

            push_long(m, r, a0);                                   /* 0x056D78 movem.l a0,-(a7) */
            r->d[0] = 0x80008000u;                                 /* 0x056D7C move.l #$80008000,d0 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0 + 0x0Eu);/* 0x056D82 move.b $e(a0),d0 */
            r->d[1] = set_word(r->d[1], 0x1010u);                  /* 0x056D86 move.w #$1010,d1 */
            r->a[0] = a1 + 2u;                                     /* 0x056D8A..0x056D8C */
            push_long(m, r, 0x00056D94u);                          /* 0x056D8E jsr $5c496.l */
            if (sKk_05C496(m, r) < 0) {
                return -1;
            }
            a0 = rd32(m, r->a[7]);                                 /* 0x056D94 movem.l (a7)+,a0 */
            r->a[7] += 4u;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[2] = a2;
            uint8_t slot = (uint8_t)(rd8(m, a0 + 0x0Eu) + 1u);     /* 0x056D96 addq.b #$1,$e(a0) */
            if (slot == 0x0Au) {                                   /* 0x056D9A..0x056DA0 */
                slot = 0u;                                         /* 0x056DA4 */
            }
            wr8(m, a0 + 0x0Eu, slot);
            break;
        }
    }

    /* 0x056DAA */
    wr16(m, a0 + 4u, (uint16_t)(rd16(m, a0 + 4u) + 1u));           /* 0x056DAA addq.w #$1,$4(a0) */
    uint32_t a3 = rd32(m, a0 + 0x12u);                             /* 0x056DAE movea.l $12(a0),a3 */
    r->a[3] = a3;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)rd8(m, a3);      /* 0x056DB2 move.b (a3),d0 / 0x056DB4 andi.w #$ff,d0 */

epilogue:
    /* 0x056CF2 */
    push_long(m, r, r->d[0]);                                      /* 0x056CF2 movem.l d0,-(a7) */
    r->d[0] = 0u;                                                  /* 0x056CF6 moveq #$0,d0 */
    r->d[1] = set_word(r->d[1], 0x1010u);                          /* 0x056CF8 move.w #$1010,d1 */
    push_long(m, r, 0x00056D00u);                                  /* 0x056CFC jsr $5c496(pc) */
    if (sKk_05C496(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x056D00 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7] + 0u);                               /* 0x056D04 movem.l (a7)+,d1-d4/a0-a3 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->d[4] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[1] = rd32(m, r->a[7] + 20u);
    r->a[2] = rd32(m, r->a[7] + 24u);
    r->a[3] = rd32(m, r->a[7] + 28u);
    r->a[7] = sp + 4u;                                             /* 0x056D08 rts */
    return 0;
}

/* ROM 0x0024D6: clear the text layer and its attribute rows. */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                          /* 0x0024D6 lea.l $610000.l, a0 */
    r->d[1] = 0x00001000u;                                          /* 0x0024DC move.l #$1000, d1 */
    push_long(m, r, 0x000024E8u);                                   /* 0x0024E2 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A000u;                                          /* 0x0024E8 lea.l $62a000.l, a0 */
    r->d[1] = 0x00000200u;                                          /* 0x0024EE move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                           /* 0x0024F4 move.w #$3f, d0 */
    return Kk_001FC6(m, r);                                         /* 0x0024F8 jmp $1fc6.l */
}

int Kk_084C98(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];

    /* $10(a2) holds the handler of the effect: 0x084C98, 0x084CBC or 0x084CE6 */
    switch (r->pc) {
    case 0x00084CBCu: goto L_084CBC;
    case 0x00084CE6u: goto L_084CE6;
    default: break;
    }

    r->d[0] = 0u;                                                  /* 0x084C98 moveq #$0,d0 */
    push_long(m, r, 0x00084CA0u);                                  /* 0x084C9A jsr $5c6d8.l */
    if (sKk_05C6D8(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(r->d[0] & 0xFFFFu) < 0) {                        /* 0x084CA0 tst.w d0 / 0x084CA2 bpl.w $84d3e */
        r->d[0] = set_word(r->d[0], 0xFF00u);                      /* 0x084CA6 move.w #$ff00,d0 */
        push_long(m, r, 0x00084CB0u);                              /* 0x084CAA jsr $5c3f8.l */
        if (sKk_05C3F8(m, r) < 0) {
            return -1;
        }
        wr32(m, a2 + 0x10u, 0x00084CBCu);                          /* 0x084CB0 move.l #$84cbc,$10(a2) ; 0x084CB8 bra.w $84d3e */
    }
    goto L_084D3E;

L_084CBC:
    if (rd16(m, a2 + 0x14u) != 0u) {                               /* 0x084CBC..0x084CC0 tst.w $14(a2) ; beq.b $84cca */
        wr16(m, a2 + 0x14u, (uint16_t)(rd16(m, a2 + 0x14u) - 1u)); /* 0x084CC2..0x084CC6 subq.w #$1,$14(a2) ; bra.w $84d3e */
        goto L_084D3E;
    }
    r->d[0] = 0u;                                                  /* 0x084CCA moveq #$0,d0 */
    push_long(m, r, 0x00084CD2u);                                  /* 0x084CCC jsr $5c3f8.l */
    if (sKk_05C3F8(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(r->d[0] & 0xFFFFu) >= 0) {                       /* 0x084CD2..0x084CD4 tst.w d0 ; bpl.b $84d3e */
        goto L_084D3E;
    }
    push_long(m, r, 0x00084CDCu);                                  /* 0x084CD6 jsr $24d6.l */
    if (sKk_0024D6(m, r) < 0) {
        return -1;
    }
    wr32(m, a2 + 0x10u, 0x00084CE6u);                              /* 0x084CDC..0x084CE4 move.l #$84ce6,$10(a2) ; bra.b $84d3e */
    goto L_084D3E;

L_084CE6:
    wr16(m, a2 + 0x0Eu, 0x000Fu);                                  /* 0x084CE6 move.w #$f,$e(a2) */
    r->a[0] = 0x0062B000u + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u); /* 0x084CEC..0x084CF2 lea.l $62b000.l,a0 ; adda.w -$7ef8(a5),a0 */
    r->d[0] = 0xB00CB00Cu;                                         /* 0x084CF6 move.l #$b00cb00c,d0 */
    for (int i = 0; i < 0x70; i++) {                               /* 0x084CFC move.w #$6f,d7 */
        wr32(m, r->a[0], r->d[0]);                                 /* 0x084D00..0x084D02 move.l d0,(a0)+ ; dbra d7,$84d00 */
        r->a[0] += 4u;
    }
    r->d[7] = set_word(r->d[7], 0xFFFFu);
    wr32(m, a5 - 0x7EE4u, 0u);                                     /* 0x084D06 clr.l -$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, 0u);                                     /* 0x084D0A clr.l -$7eec(a5) */
    push_word(m, r, 0xC4E8u);                                      /* 0x084D0E move.w #$c4e8,-(a7) */
    push_long(m, r, 0x00610750u);                                  /* 0x084D12 pea.l $610750.l */
    push_long(m, r, 0x0010A472u);                                  /* 0x084D18 pea.l $10a472.l */
    push_long(m, r, 0x00084D24u);                                  /* 0x084D1E jsr $3fbe.l */
    if (Kk_003FBE(m, r) < 0) {
        return -1;
    }
    r->a[7] += 10u;                                                /* 0x084D24 lea.l $a(a7),a7 */
    wr16(m, a2 + 0x14u, 0x0019u);                                  /* 0x084D28 move.w #$19,$14(a2) */
    wr32(m, a2 - 0x0Cu, 0x00084912u);                              /* 0x084D2E move.l #$84912,-$c(a2) */
    wr32(m, a2 + 0x10u, 0x00084BF2u);                              /* 0x084D36 move.l #$84bf2,$10(a2) */

L_084D3E:;
    uint16_t idx = (uint16_t)(rd16(m, a2 + 0x0Cu) & 3u);           /* 0x084D3E moveq #$3,d0 / 0x084D40 and.w $c(a2),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00084DC2u + (uint32_t)idx * 2u); /* 0x084D44 move.w $7c(a16,d0.w*2),d0 */
    uint16_t d2w = (uint16_t)(0x0150u - rd16(m, a5 - 0x7EC4u));    /* 0x084D4A move.w #$150,d2 / 0x084D4E sub.w -$7ec4(a5),d2 */
    uint16_t d3w = (uint16_t)(0x0100u - rd16(m, a5 - 0x7ECCu));    /* 0x084D52 move.w #$100,d3 / 0x084D56 sub.w -$7ecc(a5),d3 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = 0x0000FFFAu;                                         /* 0x084D5A move.l #$fffa,d4 */
    r->d[5] = set_word(r->d[5], 0x03F8u);                          /* 0x084D60 move.w #$3f8,d5 */
    push_long(m, r, 0x00084D6Au);                                  /* 0x084D64 jsr $3e3c.l */
    Kk_003E3C(m, r);

    r->d[0] = set_word(r->d[0], 0x1078u);                          /* 0x084D6A move.w #$1078,d0 */
    int16_t d6w = (int16_t)(rd16(m, a2 + 0x0Cu) & 0x3Fu);          /* 0x084D6E moveq #$3f,d6 / 0x084D70 and.w $c(a2),d6 */
    d6w = (int16_t)(d6w >> 1);                                     /* 0x084D74 asr.w #$1,d6 */
    uint16_t d7w = (uint16_t)(r->d[3] & 0xFFFFu);                  /* 0x084D76 move.w d3,d7 */
    r->d[7] = set_word(r->d[7], d7w);
    r->d[4] = 0x0000FFFBu;                                         /* 0x084D78 move.l #$fffb,d4 */
    r->d[5] = set_word(r->d[5], 0x03FAu);                          /* 0x084D7E move.w #$3fa,d5 */
    do {
        r->d[3] = set_word(r->d[3], (uint16_t)(d7w + (uint16_t)d6w)); /* 0x084D82 move.w d7,d3 / 0x084D84 add.w d6,d3 */
        push_long(m, r, 0x00084D8Cu);                              /* 0x084D86 jsr $3e3c.l */
        Kk_003E3C(m, r);
        d6w = (int16_t)(d6w + 0x0020);                             /* 0x084D8C addi.w #$20,d6 */
    } while ((uint16_t)d6w < 0x0050u);                             /* 0x084D90 cmpi.w #$50,d6 / 0x084D94 bcs.b $84d82 */
    r->d[6] = (uint32_t)(uint16_t)d6w;                             /* d6 upper word cleared by moveq #$3f,d6 */

    if (rd32(m, a2 + 0x10u) != 0x00084BF2u) {                      /* 0x084D96 cmpi.l #$84bf2,$10(a2) / 0x084D9E beq.b $84dc0 */
        if ((rd16(m, a2 + 0x0Cu) & 7u) == 0u) {                    /* 0x084DA0 moveq #$7,d0 / 0x084DA2 and.w $c(a2),d0 / 0x084DA6 bne.b $84dc0 */
            uint32_t sidx = (uint32_t)(rd8(m, a5 + 0x5E9Au) & 7u); /* 0x084DA8 moveq #$7,d0 / 0x084DAA and.b $5e9a(a5),d0 */
            uint16_t snd = rd16(m, 0x00084E0Au + sidx * 2u);       /* 0x084DAE move.w $5a(a16,d0.w*2),d0 */
            r->d[0] = (uint32_t)snd;
            if (snd != 0u) {                                       /* 0x084DB4 beq.b $84dc0 */
                push_word(m, r, snd);                              /* 0x084DB6 move.w d0,-(a7) */
                push_long(m, r, 0x00084DBEu);                      /* 0x084DB8 jsr $96d0a.l */
                if (sKk_096D0A(m, r) < 0) {
                    return -1;
                }
                r->a[7] += 2u;                                     /* 0x084DBE addq.l #$2,a7 */
            }
        }
    }

    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x084DC0 rts */
    return 0;
}
