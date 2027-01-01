/* ROM 0x0B1970: when A0+0x8E is nonzero, flood-fill connected same-color bubble groups from bit-1 seeds on grid A4, keeping groups of size >= 3. */
#include "pb_auto.h"

/* ROM 0x0B4CBE: compute bubble slot pointer A1 in grid A4 at (D1.b, D2.b). */
static int sub_0B4CBE(const f3mem_t *m, f3regs_t *r)
{
    int16_t col = (int16_t)(int8_t)r->d[1];             /* 0x0B4CC2 ext.w d1 */
    int16_t row = (int16_t)(int8_t)r->d[2];             /* 0x0B4CC4 ext.w d2 */
    uint16_t w = rd8(m, 0x0041F828u);                   /* 0x0B4CC6..0x0B4CC8 */
    uint16_t idx;

    push_long(m, r, r->d[5]);                           /* 0x0B4CBE movem.l d5, -(a7) */
    idx = (uint16_t)((uint16_t)((uint16_t)row * w) + (uint16_t)col); /* 0x0B4CCE..0x0B4CD0 */
    idx = (uint16_t)(idx << 4);                         /* 0x0B4CD2 lsl.w #4, d2 */
    r->d[1] = set_word(r->d[1], (uint16_t)col);
    r->d[2] = set_word(r->d[2], idx);
    r->a[1] = r->a[4] + (uint32_t)(int32_t)(int16_t)idx; /* 0x0B4CD4..0x0B4CD6 */
    r->d[5] = rd32(m, r->a[7]);                         /* 0x0B4CD8 movem.l (a7)+, d5 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0B4CDC rts */
    return 0;
}

/* ROM 0x0B1494: look up neighbor cell A2 in direction D0.w around A1, returning type byte in D1.b (0xFF if OOB). */
static int sub_0B1494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t tbl;
    int16_t dir;
    int8_t col, row;

    push_long(m, r, r->a[1]);                           /* 0x0B1494 movem.l d0/d2/a1, -(a7) */
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[0]);

    if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) {          /* 0x0B1498..0x0B14A0 btst.b #$1, $41f838.l ; bne.b $b14ac */
        if ((rd8(m, a1 + 5u) & 0x01u) != 0u) {          /* 0x0B14A2..0x0B14A8 btst.b #$0, $5(a1) ; bne.b $b14bc */
            tbl = 0x000B1500u;                          /* 0x0B14BC lea.l $b1500.l, a2 */
        } else {                                        /* 0x0B14AA bra.b $b14b4 */
            tbl = 0x000B150Cu;                          /* 0x0B14B4 lea.l $b150c.l, a2 */
            goto L_0B14C2;                              /* 0x0B14BA bra.b $b14c2 */
        }
    } else {
        if ((rd8(m, a1 + 5u) & 0x01u) == 0u) {          /* 0x0B14AC..0x0B14B2 btst.b #$0, $5(a1) ; beq.b $b14bc */
            tbl = 0x000B1500u;                          /* 0x0B14BC lea.l $b1500.l, a2 */
        } else {
            tbl = 0x000B150Cu;                          /* 0x0B14B4 lea.l $b150c.l, a2 */
            goto L_0B14C2;                              /* 0x0B14BA bra.b $b14c2 */
        }
    }
L_0B14C2:
    r->a[2] = tbl;

    dir = (int16_t)(int8_t)r->d[0];                     /* 0x0B14C2 ext.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)dir);
    col = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2)) + (int8_t)rd8(m, a1 + 4u)); /* 0x0B14C4..0x0B14CC */
    row = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2 + 1)) + (int8_t)rd8(m, a1 + 5u)); /* 0x0B14C8..0x0B14D0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)col;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)row;

    if ((uint8_t)row >= 0x0Fu) {                        /* 0x0B14D4..0x0B14D8 cmpi.b #$f, d2 ; bcc.b $b14f6 */
        goto L_0B14F6;
    }
    if (row < 0) {                                      /* 0x0B14DA..0x0B14DC tst.b d2 ; bmi.b $b14f6 */
        goto L_0B14F6;
    }
    if (col < 0) {                                      /* 0x0B14DE..0x0B14E0 tst.b d1 ; bmi.b $b14f6 */
        goto L_0B14F6;
    }
    if ((uint8_t)col >= rd8(m, 0x0041F828u)) {          /* 0x0B14E2..0x0B14E8 cmp.b $41f828.l, d1 ; bcc.b $b14f6 */
        goto L_0B14F6;
    }

    push_long(m, r, 0x000B14EEu);                       /* 0x0B14EA bsr.w $b4cbe */
    sub_0B4CBE(m, r);
    r->a[2] = r->a[1];                                  /* 0x0B14EE movea.l a1, a2 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[2] + 2u); /* 0x0B14F0 move.b $2(a2), d1 */
    goto L_0B14FA;                                      /* 0x0B14F4 bra.b $b14fa */

L_0B14F6:
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;          /* 0x0B14F6 move.b #$ff, d1 */

L_0B14FA:
    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0B14FA movem.l (a7)+, d0/d2/a1 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                      /* 0x0B14FE rts */
    return 0;
}

static void expand_neighbor(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, int set_changed)
{
    uint32_t a2;
    uint8_t grp;

    push_long(m, r, ret_pc);                            /* 0x0B1A60, 0x0B1AE4 bsr.w $b1494 */
    sub_0B1494(m, r);
    a2 = r->a[2];
    if ((uint8_t)r->d[1] != rd8(m, 0x0041F84Bu)) {      /* 0x0B1A64..0x0B1A6A, 0x0B1AE8..0x0B1AEE cmp.b $41f84b.l, d1 ; bne */
        return;
    }
    if ((rd8(m, a2 + 1u) & 0x80u) != 0u) {              /* 0x0B1A6C..0x0B1A72, 0x0B1AF0..0x0B1AF6 btst.b #$7, $1(a2) ; bne */
        return;
    }
    if ((rd8(m, a2 + 1u) & 0x40u) != 0u) {              /* 0x0B1A74..0x0B1A7A, 0x0B1AF8..0x0B1AFE btst.b #$6, $1(a2) ; bne */
        return;
    }
    if (set_changed) {
        wr8(m, 0x0041F827u, 1u);                        /* 0x0B1B00 move.b #$1, $41f827.l */
    }
    wr8(m, a2, (uint8_t)(rd8(m, a2) | 0x02u));          /* 0x0B1A7C, 0x0B1B08 bset.b #$1, (a2) */
    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x40u)); /* 0x0B1A80, 0x0B1B0C bset.b #$6, $1(a2) */
    grp = rd8(m, 0x0041F825u);                          /* 0x0B1A86..0x0B1A88, 0x0B1B12..0x0B1B14 moveq #$0, d1 ; move.b $41f825.l, d1 */
    r->d[1] = grp;
    wr8(m, a2 + 3u, grp);                               /* 0x0B1A8E, 0x0B1B1A move.b d1, $3(a2) */
    r->a[2] = 0x0041F78Eu;                              /* 0x0B1A92, 0x0B1B1E lea.l $41f78e.l, a2 */
    wr8(m, 0x0041F78Eu + (uint32_t)grp, (uint8_t)(rd8(m, 0x0041F78Eu + (uint32_t)grp) + 1u)); /* 0x0B1A98, 0x0B1B24 addi.b #$1, (a2, d1.w) */
}

int Pb_0B1970(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t a1;
    uint16_t d0w;
    uint32_t i;

    if (rd8(m, a0 + 0x8Eu) == 0u) {                     /* 0x0B1970..0x0B1974 tst.b $8e(a0) ; beq.w $b1a30 */
        r->a[7] = sp + 4u;                              /* 0x0B1A30 rts */
        return 0;
    }

    r->a[7] = sp - 40u;                                 /* 0x0B1978 movem.l d0-d4/a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->a[0]);
    wr32(m, r->a[7] + 24u, r->a[1]);
    wr32(m, r->a[7] + 28u, r->a[2]);
    wr32(m, r->a[7] + 32u, r->a[3]);
    wr32(m, r->a[7] + 36u, r->a[4]);

    for (i = 0u; i < 8u; i++) {                         /* 0x0B197C..0x0B1990 clear 0x41F78E..0x41F7AD */
        wr32(m, 0x0041F78Eu + i * 4u, 0u);
    }

    a1 = a4;                                            /* 0x0B1992 movea.l a4, a1 */
    d0w = rd16(m, 0x0041F788u);                         /* 0x0B1994 move.w $41f788.l, d0 */
    for (;;) {
        if ((rd8(m, a1) & 0x80u) != 0u) {               /* 0x0B199A..0x0B199E */
            wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & ~0xC0u)); /* 0x0B19A0..0x0B19A6 bclr #7/#6, $1(a1) */
        }
        a1 += 0x10u;                                    /* 0x0B19AC adda.l #$10, a1 */
        d0w = (uint16_t)(d0w - 1u);                     /* 0x0B19B2 dbra d0, $b199a */
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    wr8(m, 0x0041F825u, 1u);                            /* 0x0B19B6 move.b #$1, $41f825.l */

    for (;;) {
        int found = 0;
        a1 = a4;                                        /* 0x0B19BE movea.l a4, a1 */
        d0w = rd16(m, 0x0041F788u);                     /* 0x0B19C0 move.w $41f788.l, d0 */
        for (;;) {
            if ((rd8(m, a1) & 0x80u) == 0u) {           /* 0x0B19C6..0x0B19CA btst.b #$7, (a1) ; beq.b $b19dc */
                goto L_0B19DC;
            }
            if ((rd8(m, a1) & 0x02u) == 0u) {           /* 0x0B19CC..0x0B19D0 btst.b #$1, (a1) ; beq.b $b19dc */
                goto L_0B19DC;
            }
            if ((rd8(m, a1 + 1u) & 0x80u) == 0u) {      /* 0x0B19D2..0x0B19D8 btst.b #$7, $1(a1) ; beq.w $b1a32 */
                found = 1;
                break;
            }
L_0B19DC:
            a1 += 0x10u;                                /* 0x0B19DC adda.l #$10, a1 */
            d0w = (uint16_t)(d0w - 1u);                 /* 0x0B19E2 dbra d0, $b19c6 */
            if (d0w == 0xFFFFu) {
                break;
            }
        }
        if (!found) {
            break;
        }

        {
            uint8_t grp = rd8(m, 0x0041F825u);          /* 0x0B1A32..0x0B1A34 */
            uint16_t dir;
            uint32_t save_sp;

            wr8(m, a1 + 3u, grp);                       /* 0x0B1A3A move.b d1, $3(a1) */
            wr8(m, 0x0041F78Eu + (uint32_t)grp,
                (uint8_t)(rd8(m, 0x0041F78Eu + (uint32_t)grp) + 1u)); /* 0x0B1A3E..0x0B1A44 */
            wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u)); /* 0x0B1A4A bset #$7, $1(a1) */
            wr8(m, 0x0041F84Bu, rd8(m, a1 + 2u));       /* 0x0B1A50 move.b $2(a1), $41f84b.l */

            r->d[0] = set_word(r->d[0], d0w);
            r->d[1] = (uint32_t)grp;
            r->a[1] = a1;
            r->a[2] = 0x0041F78Eu;

            save_sp = r->a[7] - 20u;                    /* 0x0B1A58 movem.l d0-d1/a1-a3, -(a7) */
            r->a[7] = save_sp;
            wr32(m, save_sp + 0u, r->d[0]);
            wr32(m, save_sp + 4u, r->d[1]);
            wr32(m, save_sp + 8u, r->a[1]);
            wr32(m, save_sp + 12u, r->a[2]);
            wr32(m, save_sp + 16u, r->a[3]);

            dir = 5u;                                   /* 0x0B1A5C move.w #$5, d0 */
            r->d[0] = set_word(r->d[0], dir);
            for (;;) {
                expand_neighbor(m, r, 0x000B1A64u, 0);  /* 0x0B1A60..0x0B1A98 */
                dir = (uint16_t)(dir - 1u);             /* 0x0B1A9E dbra d0, $b1a60 */
                r->d[0] = set_word(r->d[0], dir);
                if (dir == 0xFFFFu) {
                    break;
                }
            }

            r->d[0] = rd32(m, save_sp + 0u);            /* 0x0B1AA2 movem.l (a7)+, d0-d1/a1-a3 */
            r->d[1] = rd32(m, save_sp + 4u);
            r->a[1] = rd32(m, save_sp + 8u);
            r->a[2] = rd32(m, save_sp + 12u);
            r->a[3] = rd32(m, save_sp + 16u);
            r->a[7] = save_sp + 20u;

            do {
                wr8(m, 0x0041F827u, 0u);                /* 0x0B1AA6 clr.b $41f827.l */
                a1 = a4;                                /* 0x0B1AAC movea.l a4, a1 */
                d0w = rd16(m, 0x0041F788u);             /* 0x0B1AAE move.w $41f788.l, d0 */
                for (;;) {
                    if ((rd8(m, a1) & 0x80u) == 0u) {   /* 0x0B1AB4..0x0B1AB8 btst.b #$7, (a1) ; beq.w $b1b32 */
                        goto L_0B1B32;
                    }
                    if ((rd8(m, a1 + 1u) & 0x80u) != 0u) { /* 0x0B1ABC..0x0B1AC2 btst.b #$7, $1(a1) ; bne.w $b1b32 */
                        goto L_0B1B32;
                    }
                    if ((rd8(m, a1 + 1u) & 0x40u) != 0u) { /* 0x0B1AC6..0x0B1ACC btst.b #$6, $1(a1) ; beq.w $b1b32 */
                        wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & ~0x40u)); /* 0x0B1AD0 */
                        wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x80u));  /* 0x0B1AD6 */

                        r->d[0] = set_word(r->d[0], d0w);
                        r->a[1] = a1;
                        save_sp = r->a[7] - 20u;        /* 0x0B1ADC movem.l d0-d1/a1-a3, -(a7) */
                        r->a[7] = save_sp;
                        wr32(m, save_sp + 0u, r->d[0]);
                        wr32(m, save_sp + 4u, r->d[1]);
                        wr32(m, save_sp + 8u, r->a[1]);
                        wr32(m, save_sp + 12u, r->a[2]);
                        wr32(m, save_sp + 16u, r->a[3]);

                        dir = 5u;                       /* 0x0B1AE0 move.w #$5, d0 */
                        r->d[0] = set_word(r->d[0], dir);
                        for (;;) {
                            expand_neighbor(m, r, 0x000B1AE8u, 1); /* 0x0B1AE4..0x0B1B24 */
                            dir = (uint16_t)(dir - 1u); /* 0x0B1B2A dbra d0, $b1ae4 */
                            r->d[0] = set_word(r->d[0], dir);
                            if (dir == 0xFFFFu) {
                                break;
                            }
                        }

                        r->d[0] = rd32(m, save_sp + 0u); /* 0x0B1B2E movem.l (a7)+, d0-d1/a1-a3 */
                        r->d[1] = rd32(m, save_sp + 4u);
                        r->a[1] = rd32(m, save_sp + 8u);
                        r->a[2] = rd32(m, save_sp + 12u);
                        r->a[3] = rd32(m, save_sp + 16u);
                        r->a[7] = save_sp + 20u;
                    }
L_0B1B32:
                    a1 += 0x10u;                        /* 0x0B1B32 adda.l #$10, a1 */
                    d0w = (uint16_t)(d0w - 1u);         /* 0x0B1B38 dbra d0, $b1ab4 */
                    if (d0w == 0xFFFFu) {
                        break;
                    }
                }
            } while (rd8(m, 0x0041F827u) != 0u);        /* 0x0B1B3C..0x0B1B42 */

            wr8(m, 0x0041F825u, (uint8_t)(rd8(m, 0x0041F825u) + 1u)); /* 0x0B1B46 addi.b #$1, $41f825.l */
            continue;                                   /* 0x0B1B4E bra.w $b19be */
        }
    }

    a1 = a4;                                            /* 0x0B19E6 movea.l a4, a1 */
    d0w = rd16(m, 0x0041F788u);                         /* 0x0B19E8 move.w $41f788.l, d0 */
    for (;;) {
        if ((rd8(m, a1) & 0x80u) == 0u) {               /* 0x0B19EE..0x0B19F2 btst.b #$7, (a1) ; beq.b $b1a22 */
            goto L_0B1A22;
        }
        if ((rd8(m, a1) & 0x02u) != 0u) {               /* 0x0B19F4..0x0B19F8 btst.b #$1, (a1) ; beq.b $b1a22 */
            uint8_t grp = rd8(m, a1 + 3u);              /* 0x0B19FA..0x0B1A02 */
            uint8_t cnt = rd8(m, 0x0041F78Eu + (uint32_t)grp);
            if (cnt < 3u) {                             /* 0x0B1A06..0x0B1A0C cmpi.b #$3, (a2, d1.w) ; bcc.b */
                wr8(m, a1, (uint8_t)(rd8(m, a1) & ~0x02u)); /* 0x0B1A0E bclr.b #$1, (a1) */
                goto L_0B1A22;                          /* 0x0B1A12 bra.b $b1a22 */
            } else {
                wr8(m, a0 + 0x5Fu, cnt);                /* 0x0B1A14 move.b (a2, d1.w), $5f(a0) */
                wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) | 0x08u)); /* 0x0B1A1A bset #$3, $41f838.l */
            }
        }
L_0B1A22:
        a1 += 0x10u;                                    /* 0x0B1A22 adda.l #$10, a1 */
        d0w = (uint16_t)(d0w - 1u);                     /* 0x0B1A28 dbra d0, $b19ee */
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, sp - 40u);                        /* 0x0B1A2C movem.l (a7)+, d0-d4/a0-a4 */
    r->d[1] = rd32(m, sp - 36u);
    r->d[2] = rd32(m, sp - 32u);
    r->d[3] = rd32(m, sp - 28u);
    r->d[4] = rd32(m, sp - 24u);
    r->a[0] = rd32(m, sp - 20u);
    r->a[1] = rd32(m, sp - 16u);
    r->a[2] = rd32(m, sp - 12u);
    r->a[3] = rd32(m, sp - 8u);
    r->a[4] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                                  /* 0x0B1A30 rts */
    return 0;
}
