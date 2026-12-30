/* ROM 0x0A6FF0: initialize round/stage state, bubble grids, player structs, BGM, palettes, and run state 1 handler. */
#include "pb_auto.h"

/* ROM 0x000F1E: advance LCG RNG at A5-0x250A and return swapped value in D0. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;              /* 0x000F1E move.l -$250a(a5), d0 */
    uint32_t d0 = (uint32_t)((int32_t)rd32(m, addr) * 7) + 5u; /* 0x000F22..0x000F2A */

    wr32(m, addr, d0);                              /* 0x000F2C move.l d0, -$250a(a5) */
    r->d[0] = (d0 >> 16) | (d0 << 16);              /* 0x000F30 swap d0 */
    r->a[7] += 4u;                                  /* 0x000F32 rts */
    return 0;
}

/* ROM 0x0B2B10: pre-generate 256-entry bubble queue at 0x41CCB0 from active colors in 0x41CDB0. */
static int sub_0B2B10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 40u;
    uint16_t d1w;
    uint32_t a0;
    int rc;

    r->a[7] = save_sp;                              /* 0x0B2B10 movem.l d0-d4/a0-a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);
    wr32(m, save_sp + 32u, r->a[3]);
    wr32(m, save_sp + 36u, r->a[4]);

    r->a[4] = 0x00413610u;                          /* 0x0B2B14 lea.l $413610.l, a4 */
    r->a[3] = 0x00413410u;                          /* 0x0B2B1A lea.l $413410.l, a3 */
    a0 = 0x0041CCB0u;                               /* 0x0B2B20 lea.l $41ccb0.l, a0 */
    d1w = 0x00FFu;                                  /* 0x0B2B26 move.w #$ff, d1 */
    r->a[0] = a0;
    r->d[1] = set_word(r->d[1], d1w);

    for (;;) {
        uint32_t inner_sp = r->a[7] - 8u;
        uint8_t col;

        r->a[7] = inner_sp;                         /* 0x0B2B2A movem.l d1/a0, -(a7) */
        wr32(m, inner_sp + 0u, r->d[1]);
        wr32(m, inner_sp + 4u, a0);

        push_long(m, r, 0x000B2B32u);               /* 0x0B2B2E bsr.w $b4d9c */
        if ((rc = Pb_0B4D9C(m, r)) < 0) return rc;
        wr8(m, 0x00413410u + 0x1Cu, (uint8_t)r->d[0]); /* 0x0B2B32 move.b d0, $1c(a3) */

        r->a[1] = 0x0041CDB0u;                      /* 0x0B2B36 lea.l $41cdb0.l, a1 */
        if (rd32(m, 0x0041CDB0u) == 0u && rd32(m, 0x0041CDB4u) == 0u) { /* 0x0B2B3C..0x0B2B44 */
            /* 0x0B2B46 (no capture reaches it yet, not counted) */
            col = 3u;                               /* 0x0B2B46 move.b #$3, d0 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | col;
        } else {
            uint16_t idx;
            for (;;) {
                push_long(m, r, 0x000B2B52u);       /* 0x0B2B4C jsr $b4c5a.l */
                if ((rc = Pb_0B4C5A(m, r)) < 0) return rc;
                idx = (uint16_t)(r->d[0] & 0x0007u); /* 0x0B2B52 andi.w #$7, d0 */
                r->d[0] = set_word(r->d[0], idx);
                r->a[1] = 0x0041CDB0u;              /* 0x0B2B56 lea.l $41cdb0.l, a1 */
                if (rd8(m, 0x0041CDB0u + idx) != 0u) { /* 0x0B2B5C..0x0B2B60 tst.b (a1, d0.w) ; beq.b $b2b4c */
                    break;
                }
            }
            col = (uint8_t)((idx & 0xFFu) + 1u);    /* 0x0B2B62 addi.b #$1, d0 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | col;
        }

        r->d[1] = rd32(m, inner_sp + 0u);           /* 0x0B2B66 movem.l (a7)+, d1/a0 */
        a0 = rd32(m, inner_sp + 4u);
        r->a[7] = inner_sp + 8u;

        wr8(m, a0++, col);                          /* 0x0B2B6A move.b d0, (a0)+ */
        wr8(m, 0x00413410u + 0x11u, col);           /* 0x0B2B6C move.b d0, $11(a3) */
        r->a[0] = a0;

        d1w = (uint16_t)r->d[1];
        d1w = (uint16_t)(d1w - 1u);
        r->d[1] = set_word(r->d[1], d1w);
        if (d1w == 0xFFFFu) break;                  /* 0x0B2B70 dbra d1, $b2b2a */
    }

    wr8(m, 0x00413410u + 0x11u, 0u);                /* 0x0B2B74 clr.b $11(a3) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0B2B78 movem.l (a7)+, d0-d4/a0-a4 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[3] = rd32(m, save_sp + 32u);
    r->a[4] = rd32(m, save_sp + 36u);
    r->a[7] = sp + 4u;                              /* 0x0B2B7C rts */
    return 0;
}

int Pb_0A6FF0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w;
    uint8_t b;
    int rc;

    b = (uint8_t)(rd8(m, 0x0041F852u) + rd8(m, 0x0041F853u)); /* 0x0A6FF0..0x0A6FF6 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    wr16(m, 0x0041F810u, (uint16_t)r->d[0]);        /* 0x0A6FFC move.w d0, $41f810.l */
    w = rd16(m, 0x0041F812u);                       /* 0x0A7002 move.w $41f812.l, d0 */
    r->d[0] = set_word(r->d[0], w);
    w = (uint16_t)((rd16(m, 0x0041F810u) + w) & 0x000Fu); /* 0x0A7008..0x0A700E */
    wr16(m, 0x0041F810u, w);

    if (rd8(m, 0x0040AFE5u) != 0u) {                /* 0x0A7016..0x0A701C tst.b $40afe5.l ; beq.b $a703e */
        /* 0x0A701E (no capture reaches it yet, not counted) */
        push_long(m, r, 0x000A7024u);               /* 0x0A701E jsr $b4c5a.l */
        if ((rc = Pb_0B4C5A(m, r)) < 0) return rc;
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));
        wr8(m, 0x0041F858u, (uint8_t)r->d[0]);
        push_long(m, r, 0x000A7034u);               /* 0x0A702E jsr $b4c5a.l */
        if ((rc = Pb_0B4C5A(m, r)) < 0) return rc;
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));
        wr8(m, 0x0041F859u, (uint8_t)r->d[0]);
    }

    wr8(m, 0x0041F863u, 0u);                        /* 0x0A703E clr.b $41f863.l */
    wr8(m, 0x0041F862u, 0u);                        /* 0x0A7044 clr.b $41f862.l */
    push_long(m, r, 0x000A7050u);                   /* 0x0A704A jsr $b4c5a.l */
    if ((rc = Pb_0B4C5A(m, r)) < 0) return rc;
    wr32(m, 0x0041F750u, r->d[0]);                  /* 0x0A7050 move.l d0, $41f750.l */
    wr32(m, 0x0041F754u, r->d[0]);                  /* 0x0A7056 move.l d0, $41f754.l */
    wr16(m, 0x0041F772u, 1u);                       /* 0x0A705C move.w #$1, $41f772.l */

    r->a[7] -= 20u;                                 /* 0x0A7064 movem.l a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);
    push_long(m, r, 0x000A706Cu);                   /* 0x0A7068 bsr.w $a75c4 */
    if ((rc = Pb_0A75C4(m, r)) < 0) return rc;
    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0A706C movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;

    push_long(m, r, 0x000A7074u);                   /* 0x0A7070 bsr.w $a77dc */
    if ((rc = Pb_0A77DC(m, r)) < 0) return rc;
    push_long(m, r, 0x000A707Au);                   /* 0x0A7074 jsr $b2b10.l */
    if ((rc = sub_0B2B10(m, r)) < 0) return rc;
    push_long(m, r, 0x000A707Eu);                   /* 0x0A707A bsr.w $a8126 */
    if ((rc = Pb_0A8126(m, r)) < 0) return rc;
    push_long(m, r, 0x000A7082u);                   /* 0x0A707E bsr.w $a7776 */
    if ((rc = Pb_0A7776(m, r)) < 0) return rc;

    /* 0x0A7082..0x0A70B3: initialize P1 struct 0x413410 */
    wr16(m, 0x00413440u, 0x0010u);
    b = rd8(m, 0x0041F858u);
    wr8(m, 0x0041344Fu, b);
    wr32(m, 0x00413488u, rd32(m, 0x0041F6B0u));
    wr8(m, 0x00413425u, 0xFFu);
    wr16(m, 0x0041349Au, 0xFFFFu);
    wr16(m, 0x0041349Cu, 0xFFFFu);

    /* 0x0A70B4..0x0A70E5: initialize P2 struct 0x413510 */
    r->a[0] = 0x00413510u;
    wr16(m, 0x00413540u, 0x00A0u);
    b = rd8(m, 0x0041F859u);
    r->d[0] = (uint32_t)b;
    wr8(m, 0x0041354Fu, b);
    wr32(m, 0x00413588u, rd32(m, 0x0041F6B4u));
    wr8(m, 0x00413525u, 0xFFu);
    wr16(m, 0x0041359Au, 0xFFFFu);
    wr16(m, 0x0041359Cu, 0xFFFFu);

    if (rd8(m, 0x0040AFE5u) == 0u && rd16(m, 0x0040B05Cu) == 0u) { /* 0x0A70E6..0x0A70F4 */
        uint8_t mode = rd8(m, 0x0041F85Eu);         /* 0x0A70F6..0x0A7112 */
        if (mode == 1u) {
            wr8(m, 0x0041F836u, rd8(m, 0x0041F836u) | 0x80u); /* 0x0A7126 */
        } else if (mode == 2u) {
            /* 0x0A7130 (no capture reaches it yet, not counted) */
            wr8(m, 0x0041F837u, rd8(m, 0x0041F837u) | 0x80u); /* 0x0A7130 */
        } else if (mode == 3u) {
            /* 0x0A7114 (no capture reaches it yet, not counted) */
            wr8(m, 0x0041F836u, rd8(m, 0x0041F836u) | 0x80u); /* 0x0A7114 */
            wr8(m, 0x0041F837u, rd8(m, 0x0041F837u) | 0x80u); /* 0x0A711C */
        }
    }

    push_long(m, r, 0x000A713Cu);                   /* 0x0A7138 bsr.w $a757e */
    if ((rc = Pb_0A757E(m, r)) < 0) return rc;

    if (rd16(m, 0x0041F76Cu) == 3u) {               /* 0x0A713C..0x0A7144 */
        /* 0x0A7146 (no capture reaches it yet, not counted) */
        b = (rd8(m, 0x0041F85Eu) == 1u) ? rd8(m, 0x0041F859u) : rd8(m, 0x0041F858u);
    } else {
        push_long(m, r, 0x000A7158u);               /* 0x0A7152 jsr $f1e.l */
        sub_000F1E(m, r);
        b = ((r->d[0] & 1u) == 0u) ? rd8(m, 0x0041F859u) : rd8(m, 0x0041F858u); /* 0x0A7158..0x0A716A */
    }
    r->d[0] = (uint32_t)b;

    push_long(m, r, 0x000A7174u);                   /* 0x0A7170 bsr.w $a71bc */
    if ((rc = Pb_0A71BC(m, r)) < 0) return rc;
    push_long(m, r, 0x000A7178u);                   /* 0x0A7174 bsr.w $a7348 */
    if ((rc = Pb_0A7348(m, r)) < 0) return rc;

    push_long(m, r, 0x000A717Eu);                   /* 0x0A7178 jsr $a81e8.l */
    if ((rc = Pb_0A81E8(m, r)) < 0) return rc;
    push_long(m, r, 0x000A7184u);                   /* 0x0A717E jsr $b0e2c.l */
    if ((rc = Pb_0B0E2C(m, r)) < 0) return rc;
    push_long(m, r, 0x000A718Au);                   /* 0x0A7184 jsr $b4d40.l */
    if ((rc = Pb_0B4D40(m, r)) < 0) return rc;
    wr8(m, r->a[0] + 0x3Eu, (uint8_t)r->d[0]);      /* 0x0A718A move.b d0, $3e(a0) */
    push_long(m, r, 0x000A7194u);                   /* 0x0A718E jsr $a8436.l */
    if ((rc = Pb_0A8436(m, r)) < 0) return rc;

    push_long(m, r, 0x000A719Au);                   /* 0x0A7194 jsr $a829e.l */
    if ((rc = Pb_0A829E(m, r)) < 0) return rc;
    push_long(m, r, 0x000A71A0u);                   /* 0x0A719A jsr $b0e2c.l */
    if ((rc = Pb_0B0E2C(m, r)) < 0) return rc;
    push_long(m, r, 0x000A71A6u);                   /* 0x0A71A0 jsr $b4d40.l */
    if ((rc = Pb_0B4D40(m, r)) < 0) return rc;
    wr8(m, r->a[0] + 0x3Eu, (uint8_t)r->d[0]);      /* 0x0A71A6 move.b d0, $3e(a0) */
    push_long(m, r, 0x000A71B0u);                   /* 0x0A71AA jsr $a8474.l */
    if ((rc = Pb_0A8474(m, r)) < 0) return rc;

    wr16(m, 0x0041F774u, 0u);                       /* 0x0A71B0 clr.w $41f774.l */

    /* 0x0A71B6 jmp $a1ab6.l (0x41F772 == 1 -> 0x000B5D60) */
    w = rd16(m, 0x0041F772u);
    r->d[0] = set_word(r->d[0], w);
    if (w == 1u) {
        r->a[1] = 0x000B5D60u;
        return Pb_0B5D60(m, r);
    }
    return Pb_0A1AB6(m, r);
}
