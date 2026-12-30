/* ROM 0x0906AE: pan scene/camera, tick animation cursor, draw map grid + foreground sprites, and transition to 0x0906F6 when timer expires. */
#include "pb_auto.h"

/* ROM 0x090496: integrate camera/scroll velocity (A5+0x2FFE, +0x3002) into foreground and background offsets. */
static int sub_090496(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd32(m, a5 + 0x2FFEu);        /* 0x090496 move.l $2ffe(a5), d0 */
    uint32_t d1 = rd32(m, a5 + 0x3002u);        /* 0x09049A move.l $3002(a5), d1 */

    wr32(m, a5 + 0x2FF6u, rd32(m, a5 + 0x2FF6u) + d0); /* 0x09049E add.l d0, $2ff6(a5) */
    wr32(m, a5 + 0x2FFAu, rd32(m, a5 + 0x2FFAu) + d1); /* 0x0904A2 add.l d1, $2ffa(a5) */
    wr32(m, a5 + 0x3006u, rd32(m, a5 + 0x3006u) - d0); /* 0x0904A6 sub.l d0, $3006(a5) */
    wr32(m, a5 + 0x300Au, rd32(m, a5 + 0x300Au) - d1); /* 0x0904AA sub.l d1, $300a(a5) */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                              /* 0x0904AE rts */
    return 0;
}

/* Emit one optional overlay sprite from table A0 indexed by ($3010(A5) & 8) >> 1. */
static void emit_overlay_sprite(const f3mem_t *m, f3regs_t *r, uint32_t a0,
                                uint16_t d0, uint16_t d1, uint32_t ret_pc)
{
    uint32_t d2 = (r->d[2] & 0xFFFF0000u) | (uint16_t)((rd16(m, r->a[5] + 0x3010u) & 8u) >> 1);
    d2 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d2);
    r->d[2] = d2;
    if (d2 != 0u) {
        push_word(m, r, 0u);
        push_word(m, r, 0x01A1u);
        push_word(m, r, d1);
        push_word(m, r, d0);
        push_word(m, r, 0u);
        push_long(m, r, d2);
        push_long(m, r, ret_pc);
        Pb_002A70(m, r);
        r->a[7] += 14u;
    }
}

/* ROM 0x0904C2: draw base sprite and up to two animated overlay sprites from descriptor A3. */
static int sub_0904C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a0;
    uint16_t d0 = (uint16_t)((uint16_t)r->d[0] - rd16(m, a3)); /* 0x0904C2 sub.w (a3), d0 */
    uint16_t d1 = (uint16_t)((uint16_t)r->d[1] - rd16(m, a3 + 2u)); /* 0x0904C4 sub.w $2(a3), d1 */

    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    push_word(m, r, 0u);                        /* 0x0904C8 move.w #$0, -(a7) */
    push_word(m, r, 0x01A0u);                   /* 0x0904CC move.w #$1a0, -(a7) */
    push_word(m, r, d1);                        /* 0x0904D0 move.w d1, -(a7) */
    push_word(m, r, d0);                        /* 0x0904D2 move.w d0, -(a7) */
    push_word(m, r, 0u);                        /* 0x0904D4 move.w #$0, -(a7) */
    push_long(m, r, rd32(m, a3 + 4u));          /* 0x0904D8 move.l $4(a3), -(a7) */
    push_long(m, r, 0x000904E2u);               /* 0x0904DC jsr $2a70.l */
    Pb_002A70(m, r);
    r->a[7] += 14u;                             /* 0x0904E2 lea.l $e(a7), a7 */

    a0 = a3 + 0x0Cu;                            /* 0x0904E6 lea.l $c(a3), a0 */
    r->a[0] = a0;
    if (rd32(m, a0) != 0u) {                    /* 0x0904EA..0x0904EC tst.l (a0) ; beq.b $9052a */
        r->a[7] -= 8u;                          /* 0x0904EE movem.l d0-d1, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        d0 = (uint16_t)(d0 + rd16(m, a3 + 8u)); /* 0x0904F2 add.w $8(a3), d0 */
        d1 = (uint16_t)(d1 + rd16(m, a3 + 0x0Au)); /* 0x0904F6 add.w $a(a3), d1 */
        r->d[0] = set_word(r->d[0], d0);
        r->d[1] = set_word(r->d[1], d1);
        emit_overlay_sprite(m, r, a0, d0, d1, 0x00090522u); /* 0x0904FA..0x090522 */
        r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x090526 movem.l (a7)+, d0-d1 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        d0 = (uint16_t)r->d[0];
        d1 = (uint16_t)r->d[1];
    }

    a0 = a3 + 0x18u;                            /* 0x09052A lea.l $18(a3), a0 */
    r->a[0] = a0;
    if (rd32(m, a0) != 0u) {                    /* 0x09052E..0x090530 tst.l (a0) ; beq.b $90566 */
        /* 0x090532..0x090562 (no capture reaches it yet, not counted) */
        d0 = (uint16_t)(d0 + rd16(m, a3 + 0x14u));
        d1 = (uint16_t)(d1 + rd16(m, a3 + 0x16u));
        r->d[0] = set_word(r->d[0], d0);
        r->d[1] = set_word(r->d[1], d1);
        emit_overlay_sprite(m, r, a0, d0, d1, 0x00090562u);
    }

    r->a[7] += 4u;                              /* 0x090566 rts */
    return 0;
}

/* ROM 0x0904B0: draw foreground scene sprites for descriptor A4+0x38 at (A5+0x2FF6, A5+0x2FFA). */
static int sub_0904B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[3] = r->a[4] + 0x38u;                  /* 0x0904B0 lea.l $38(a4), a3 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x2FF6u)); /* 0x0904B4 move.w $2ff6(a5), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x2FFAu)); /* 0x0904B8 move.w $2ffa(a5), d1 */
    push_long(m, r, 0x000904C0u);               /* 0x0904BC bsr.w $904c2 */
    sub_0904C2(m, r);
    r->a[7] += 4u;                              /* 0x0904C0 rts */
    return 0;
}

/* ROM 0x0905CA: draw one map/scroll tile sprite at (D2, D3) offset by *(A5+0x3016)->+4. */
static int sub_0905CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t d2 = (uint16_t)r->d[2];
    uint16_t d3 = (uint16_t)r->d[3];

    r->a[7] = sp - 12u;                         /* 0x0905CA movem.l d2-d3/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    a0 = rd32(m, a5 + 0x3016u);                 /* 0x0905CE movea.l $3016(a5), a0 */
    a0 = rd32(m, a0 + 4u);                      /* 0x0905D2 movea.l $4(a0), a0 */
    d2 = (uint16_t)(d2 + rd16(m, a0 + 4u));     /* 0x0905D6 add.w $4(a0), d2 */
    d3 = (uint16_t)(d3 + rd16(m, a0 + 6u));     /* 0x0905DA add.w $6(a0), d3 */

    r->a[0] = a0;
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);

    push_word(m, r, rd16(m, a0 + 8u));          /* 0x0905DE move.w $8(a0), -(a7) */
    push_word(m, r, 0x01A2u);                   /* 0x0905E2 move.w #$1a2, -(a7) */
    push_word(m, r, d3);                        /* 0x0905E6 move.w d3, -(a7) */
    push_word(m, r, d2);                        /* 0x0905E8 move.w d2, -(a7) */
    push_word(m, r, 0u);                        /* 0x0905EA move.w #$0, -(a7) */
    push_long(m, r, rd32(m, a0));               /* 0x0905EE move.l (a0), -(a7) */
    push_long(m, r, 0x000905F6u);               /* 0x0905F0 jsr $2a70.l */
    Pb_002A70(m, r);
    r->a[7] += 14u;                             /* 0x0905F6 lea.l $e(a7), a7 */

    r->d[2] = rd32(m, r->a[7] + 0u);            /* 0x0905FA movem.l (a7)+, d2-d3/a0 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                          /* 0x0905FE rts */
    return 0;
}

/* ROM 0x090568: draw a 7x6 wrapped grid of background map tiles via sub_0905CA. */
static int sub_090568(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d2 = (uint16_t)r->d[2];
    uint16_t d3 = (uint16_t)r->d[3];
    uint16_t d4, d5, d6, d7;

    d5 = 0xFF40u;                               /* 0x090568 move.w #$ff40, d5 */
    d7 = 0x0005u;                               /* 0x09056C move.w #$5, d7 */
    for (;;) {
        d3 = (uint16_t)(d5 + rd16(m, a4 + 0x5Au) + rd16(m, a5 + 0x300Au)); /* 0x090570..0x090576 */
        if ((int16_t)d3 < (int16_t)0xFFB4u) {   /* 0x09057A..0x09057E */
            d3 = (uint16_t)(d3 + 0x0180u);      /* 0x090580 */
        }
        if ((int16_t)d3 > 0x0134) {             /* 0x090584..0x090588 */
            d3 = (uint16_t)(d3 - 0x0180u);      /* 0x09058A */
        }

        d4 = 0xFF20u;                           /* 0x09058E */
        d6 = 0x0006u;                           /* 0x090592 */
        for (;;) {
            d2 = (uint16_t)(d4 + rd16(m, a4 + 0x58u) + rd16(m, a5 + 0x3006u)); /* 0x090596..0x09059C */
            if ((int16_t)d2 < (int16_t)0xFFC0u) { /* 0x0905A0..0x0905A4 */
                d2 = (uint16_t)(d2 + 0x01C0u);  /* 0x0905A6 */
            }
            if ((int16_t)d2 > 0x0180) {         /* 0x0905AA..0x0905AE */
                d2 = (uint16_t)(d2 - 0x01C0u);  /* 0x0905B0 */
            }

            r->d[2] = set_word(r->d[2], d2);
            r->d[3] = set_word(r->d[3], d3);
            r->d[4] = set_word(r->d[4], d4);
            r->d[5] = set_word(r->d[5], d5);
            r->d[6] = set_word(r->d[6], d6);
            r->d[7] = set_word(r->d[7], d7);
            push_long(m, r, 0x000905B8u);       /* 0x0905B4 bsr.w $905ca */
            sub_0905CA(m, r);

            d4 = (uint16_t)(d4 + 0x0040u);      /* 0x0905B8 */
            d6 = (uint16_t)(d6 - 1u);           /* 0x0905BC */
            if (d6 == 0xFFFFu) {
                break;
            }
        }

        d5 = (uint16_t)(d5 + 0x0040u);          /* 0x0905C0 */
        d7 = (uint16_t)(d7 - 1u);               /* 0x0905C4 */
        if (d7 == 0xFFFFu) {
            break;
        }
    }

    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);
    r->d[4] = set_word(r->d[4], d4);
    r->d[5] = set_word(r->d[5], d5);
    r->d[6] = set_word(r->d[6], d6);
    r->d[7] = set_word(r->d[7], d7);
    r->a[7] += 4u;                              /* 0x0905C8 rts */
    return 0;
}

int Pb_0906AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4;
    uint16_t timer;

    push_long(m, r, 0x000906B2u);               /* 0x0906AE bsr.w $90496 */
    sub_090496(m, r);

    a4 = rd32(m, a5 + 0x2FF2u);                 /* 0x0906B2 movea.l $2ff2(a5), a4 */
    a4 = rd32(m, a4);                           /* 0x0906B6 movea.l (a4), a4 */
    r->a[4] = a4;

    push_long(m, r, 0x0040B012u);               /* 0x0906B8 move.l #$40b012, -(a7) */
    push_long(m, r, 0x000906C4u);               /* 0x0906BE jsr $8a436.l */
    Pb_08A436(m, r);
    r->a[7] += 4u;                              /* 0x0906C4 addq.w #$4, a7 */

    push_long(m, r, 0x000906CAu);               /* 0x0906C6 bsr.w $90568 */
    sub_090568(m, r);

    push_long(m, r, 0x000906CEu);               /* 0x0906CA bsr.w $904b0 */
    sub_0904B0(m, r);

    timer = (uint16_t)(rd16(m, a5 + 0x300Eu) - 1u); /* 0x0906CE subq.w #$1, $300e(a5) */
    wr16(m, a5 + 0x300Eu, timer);
    if ((int16_t)timer >= 0) {                  /* 0x0906D2 bpl.b $906a4 */
        wr32(m, a5 + 0x2FEEu, 0x000906AEu);     /* 0x0906A4 move.l #$906ae, $2fee(a5) */
        r->a[7] += 4u;                          /* 0x0906AC rts */
        return 0;
    }

    /* 0x0906D4..0x0906F4 (no capture reaches it yet, not counted) */
    push_word(m, r, rd16(m, a4 + 0x60u));
    push_long(m, r, 0x000906DEu);
    Pb_003C72(m, r);
    r->a[7] += 2u;
    wr16(m, a5 + 0x300Eu, 0x001Fu);
    wr16(m, a5 + 0x3010u, 0u);
    wr32(m, a5 + 0x2FEEu, 0x000906F6u);
    r->a[7] += 4u;
    return 0;
}
