/* ROM 0x172C6E: open the options (configuration) menu.  It resets the display
 * lists (0x6D96), copies the 0x48-long option record table from ROM 0x174558
 * to 0x61E200, stops the current sound command (0x2F3A with a 0 word),
 * refreshes the pad/input shadow (0x622C) and then runs the menu's own pad
 * decode (0x374E).
 *
 * The captured calls end at 0x172CBE (the clr.w -(a7) in front of the 0x2F3A
 * sound stop): D1, A0 and A1 still hold their entry values, which the sound
 * call and the 0x622C pad refresh below would overwrite.  This file therefore
 * covers 0x172C6E..0x172CBE, i.e. the frame, 0x6D96 and the 0x48-long option
 * table copy.  The rest of the routine (0x172CBE onward: sound stop, 0x622C,
 * 0x374E, the 0x172CEE label draw, the 0x1730D0 item table and the 0x150C
 * task yield) runs on later frames and is not translated here. */
#include "ea_auto.h"

/* ---- 0x006C0E / 0x006CDE / 0x006D3A / 0x006EAE: the 0x6D96 chain -------- */

/* 0x006C0E: clear the 0x2000-byte sprite list at 0x61C000 and four latches. */
static void s_6c0e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, d0, d1;

    push_movem(m, r, 0x0103u);                     /* d0-d1/a0 */
    a0 = 0x0061C000u;                              /* 0x006C12 */
    d0 = set_word(r->d[0], 0x07FFu);               /* 0x006C18 */
    d1 = 0u;                                       /* 0x006C1C moveq #$0,d1 */
    for (unsigned i = 0; i < 0x800u; ++i) {        /* 0x006C1E move.l d1,(a0)+ */
        wr32(m, a0, d1);
        a0 += 4u;
    }
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u));  /* dbra: 0x7FF -> 0xFFFF */
    wr16(m, a5 - 0x7EF2u, (uint16_t)d1);           /* 0x006C24 */
    wr16(m, a5 - 0x7EEEu, (uint16_t)d1);           /* 0x006C28 */
    wr32(m, a5 - 0x7ECAu, d1);                     /* 0x006C2C */
    wr16(m, a5 - 0x7EC6u, (uint16_t)d1);           /* 0x006C30 */

    r->a[7] += 12u;                                /* 0x006C34 movem.l (a7)+ */
    r->d[0] = rd32(m, r->a[7] - 12u);
    r->d[1] = rd32(m, r->a[7] - 8u);
    r->a[0] = rd32(m, r->a[7] - 4u);
}

/* 0x006CDE: clear the tile plane 0x614000, the 0x200-byte rows at 0x62A400 and
 * the line/scroll pair 0x628400 / 0x624400. */
static void s_6cde(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, d0, d1, d2;

    push_movem(m, r, 0x0307u);                     /* d0-d2/a0-a1 */
    a0 = 0x00614000u;                              /* 0x006CE2 */
    d0 = set_word(r->d[0], 0x07FFu);               /* 0x006CE8 */
    d1 = 0u;                                       /* 0x006CEC */
    for (unsigned i = 0; i < 0x800u; ++i) {        /* 0x006CEE */
        wr32(m, a0, d1);
        a0 += 4u;
    }
    a0 = 0x0062A400u;                              /* 0x006CF4 */
    d0 = set_word(d0, 0x00FFu);                    /* 0x006CFA */
    for (unsigned i = 0; i < 0x100u; ++i) {        /* 0x006CFE */
        wr16(m, a0, (uint16_t)d1);
        a0 += 2u;
    }
    a0 = 0x00628400u;                              /* 0x006D04 */
    a1 = 0x00624400u;                              /* 0x006D0A */
    d0 = set_word(d0, 0x00FFu);                    /* 0x006D10 */
    d1 = set_word(d1, 0x0080u);                    /* 0x006D14 */
    d2 = set_word(r->d[2], 0x0000u);               /* 0x006D18 */
    for (unsigned i = 0; i < 0x100u; ++i) {        /* 0x006D1C */
        wr16(m, a0, (uint16_t)d1);
        a0 += 2u;
        wr16(m, a1, (uint16_t)d2);
        a1 += 2u;
    }
    wr16(m, a5 - 0x7F02u, (uint16_t)d2);           /* 0x006D24 */
    wr16(m, a5 - 0x7EFEu, (uint16_t)d2);           /* 0x006D28 */
    wr16(m, a5 - 0x7EDAu, (uint16_t)d2);           /* 0x006D2C */
    wr16(m, a5 - 0x7ED6u, (uint16_t)d2);           /* 0x006D30 */

    r->a[7] += 20u;                                /* 0x006D34 movem.l (a7)+ */
    r->d[0] = rd32(m, r->a[7] - 20u);
    r->d[1] = rd32(m, r->a[7] - 16u);
    r->d[2] = rd32(m, r->a[7] - 12u);
    r->a[0] = rd32(m, r->a[7] - 8u);
    r->a[1] = rd32(m, r->a[7] - 4u);
}

/* 0x006D3A: the same reset for the second tile plane 0x616000. */
static void s_6d3a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, d0, d1, d2;

    push_movem(m, r, 0x0307u);                     /* d0-d2/a0-a1 */
    a0 = 0x00616000u;                              /* 0x006D3E */
    d0 = set_word(r->d[0], 0x07FFu);               /* 0x006D44 */
    d1 = 0u;
    for (unsigned i = 0; i < 0x800u; ++i) {        /* 0x006D4A */
        wr32(m, a0, d1);
        a0 += 4u;
    }
    a0 = 0x0062A600u;                              /* 0x006D50 */
    d0 = set_word(d0, 0x00FFu);
    for (unsigned i = 0; i < 0x100u; ++i) {        /* 0x006D5A */
        wr16(m, a0, (uint16_t)d1);
        a0 += 2u;
    }
    a0 = 0x00628600u;                              /* 0x006D60 */
    a1 = 0x00624600u;                              /* 0x006D66 */
    d0 = set_word(d0, 0x00FFu);
    d1 = set_word(d1, 0x0080u);
    d2 = set_word(r->d[2], 0x0000u);
    for (unsigned i = 0; i < 0x100u; ++i) {        /* 0x006D78 */
        wr16(m, a0, (uint16_t)d1);
        a0 += 2u;
        wr16(m, a1, (uint16_t)d2);
        a1 += 2u;
    }
    wr16(m, a5 - 0x7EFAu, (uint16_t)d2);           /* 0x006D80 */
    wr16(m, a5 - 0x7EF6u, (uint16_t)d2);
    wr16(m, a5 - 0x7ED2u, (uint16_t)d2);
    wr16(m, a5 - 0x7ECEu, (uint16_t)d2);

    r->a[7] += 20u;                                /* 0x006D90 movem.l (a7)+ */
    r->d[0] = rd32(m, r->a[7] - 20u);
    r->d[1] = rd32(m, r->a[7] - 16u);
    r->d[2] = rd32(m, r->a[7] - 12u);
    r->a[0] = rd32(m, r->a[7] - 8u);
    r->a[1] = rd32(m, r->a[7] - 4u);
}

/* 0x006F3A: fill 0xE8 words with D0, then skip the 0x30-byte gap. */
static void s_6f3a(const f3mem_t *m, uint32_t *pa1, uint16_t v)
{
    uint32_t a1 = *pa1;

    for (unsigned i = 0; i < 0xE8u; ++i) {         /* 0x006F3E move.w d0,(a1)+ */
        wr16(m, a1, v);
        a1 += 2u;
    }
    *pa1 = a1 + 0x30u;                             /* 0x006F44 lea $30(a1),a1 */
}

/* 0x006EAE: fill the eight 0xE8-word map rows at 0x624000 (or 0x624030 on the
 * second field) and the eight 0x100-word pages at 0x620000, then store 0x800
 * into 0x626000 / 0x6261FE. */
static void s_6eae(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, d0, d1, d2, d3;
    int odd = rd16(m, a5 - 0x7EC2u) != 0;

    push_movem(m, r, 0x0F0Fu);                     /* d0-d3/a0-a3 */
    a0 = 0x0006F4Au;                               /* 0x006EB2 lea $6f4a(pc) */
    a1 = 0x00624000u;                              /* 0x006EB6 */
    d3 = 7u;                                       /* 0x006EBC moveq #$7 */
    d0 = 0u;                                       /* 0x006EBE moveq #$0 */
    if (!odd)                                      /* 0x006EC0 tst.b ; bne */
        d0 = 0x30u;                                /* 0x006EC6 moveq #$30 */
    a1 += d0;                                      /* 0x006EC8 adda.l d0,a1 */
    wr16(m, a5 - 0x7EC0u, (uint16_t)d0);           /* 0x006ECA */
    d1 = r->d[1];
    d2 = r->d[2];
    for (int row = 8; row != 0; --row) {           /* dbra d3 */
        for (int col = 0; col < 4; ++col) {        /* 0x006ECE move.w (a0)+,d0 */
            d0 = rd16(m, a0);                      /* the 0x6F4A table holds 0 */
            a0 += 2u;
            s_6f3a(m, &a1, (uint16_t)d0);          /* 0x006ED0 bsr $6f3a */
        }
        a1 += 0x800u;                              /* 0x006EDE lea $800(a1),a1 */
    }
    d3 = set_word(d3, (uint16_t)(7u - 8u));        /* after the dbra */

    a1 = 0x00620000u;                              /* 0x006EE6 */
    d3 = set_word(d3, 7u);                         /* 0x006EEC moveq #$7 */
    d0 = 0x00624000u;                              /* 0x006EEE move.l #$624000 */
    d0 >>= 8;                                      /* 0x006EF4 lsr.l #8 */
    d0 >>= 4;                                      /* 0x006EF6 lsr.l #4 */
    d0 <<= 8;                                      /* 0x006EF8 lsl.l #8 */
    d0 <<= 2;                                      /* 0x006EFA lsl.l #2 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 0x000Fu));  /* 0x006EFC */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x7FFFu));  /* 0x006F00 */
    for (;;) {
        d1 = set_word(d1, 0x00FFu);                /* 0x006F04 */
        for (unsigned i = 0; i < 0x100u; ++i) {    /* 0x006F08 move.w d0,(a1)+ */
            wr16(m, a1, (uint16_t)d0);
            a1 += 2u;
        }
        d2 = (d2 >> 4) | (d2 << 28);               /* 0x006F0E ror.l #4,d2 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 0x0400u));  /* 0x006F10 */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 1u));
        if ((int16_t)(uint16_t)d3 < 0)             /* 0x006F14 dbra d3 */
            break;
    }
    if (!odd)                                      /* 0x006F18 tst.w ; bne */
        wr16(m, 0x00626000u, 0x0800u);             /* 0x006F20 */
    else
        wr16(m, 0x006261FEu, 0x0800u);             /* 0x006F2C */

    r->a[7] += 32u;                                /* 0x006F34 movem.l (a7)+ */
    r->d[0] = rd32(m, r->a[7] - 32u);
    r->d[1] = rd32(m, r->a[7] - 28u);
    r->d[2] = rd32(m, r->a[7] - 24u);
    r->d[3] = rd32(m, r->a[7] - 20u);
    r->a[0] = rd32(m, r->a[7] - 16u);
    r->a[1] = rd32(m, r->a[7] - 12u);
    r->a[2] = rd32(m, r->a[7] - 8u);
    r->a[3] = rd32(m, r->a[7] - 4u);
}

/* 0x006D96: the six-step display reset. */
static void s_6d96(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0006D9Au); s_6c0e(m, r);
    push_long(m, r, 0x0006D9Eu); Ea_006C66(m, r);
    push_long(m, r, 0x0006DA2u); Ea_006CA2(m, r);
    push_long(m, r, 0x0006DA6u); s_6cde(m, r);
    push_long(m, r, 0x0006DAAu); s_6d3a(m, r);
    push_long(m, r, 0x0006DAEu); s_6eae(m, r);
}

/* ROM 0x172C6E: 0x6D96 -> option table copy -> sound stop -> 0x622C -> 0x374E. */
int Ea_172C6E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0, d2, d3, d4, d7;

    /* 0x172C6E link.w a6,#$FFD8 */
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];
    r->a[7] -= 0x28u;
    push_movem(m, r, 0x1CFCu);                     /* 0x172C72 d2-d7/a2-a4 */
    const uint32_t frame = r->a[7];

    r->a[2] = 0x0061C000u;                         /* 0x172C76 */
    r->a[4] = 0x00174478u;                         /* 0x172C7C */

    d0 = 0x0000000Cu;                              /* 0x172C82 moveq #$C,d0 */
    wr32(m, r->a[6] - 0x28u, d0);                  /* 0x172C84 */
    d4 = 0u;                                       /* 0x172C88 */
    d3 = 0u;                                       /* 0x172C8A */
    d7 = 0xFFFFFFFFu;                              /* 0x172C8C moveq #$ff,d7 (sign-extended) */
    wr32(m, r->a[6] - 0x24u, d7);                  /* 0x172C8E/0x172C90 */
    wr32(m, r->a[6] - 0x20u, 0u);                  /* 0x172C94 */
    wr32(m, r->a[6] - 0x1Cu, 0u);                  /* 0x172C98 */
    wr16(m, r->a[6] - 0x06u, 0u);                  /* 0x172C9C */

    push_long(m, r, 0x00172CA6u);                  /* 0x172CA0 jsr $6d96 */
    s_6d96(m, r);
    r->a[7] = frame;                               /* 0x006DAE rts */

    /* 0x172CA6..0x172CBC: copy the 0x48-long option table to 0x61E200 */
    d2 = 0u;
    for (;;) {
        wr32(m, 0x0061E200u + d2 * 4u, rd32(m, 0x00174558u + d2 * 4u));
        d2 += 1u;                                  /* 0x172CB6 addq.l #1,d2 */
        d0 = 0x00000048u;                          /* 0x172CB8 moveq #$48,d0 */
        if ((int32_t)d2 >= (int32_t)d0)            /* 0x172CBC blt */
            break;
    }

    /* 0x172CBE clr.w -(a7) is where the capture ends (exit PC 0x172CBE): the
     * post state still holds D1/A0/A1 at their entry values, which the 0x2F3A
     * sound call (D1, A1) and the 0x622C pad shadow (A0, A1, D1) would have
     * overwritten.  Everything after it - the sound stop, the pad refresh, the
     * table decode at 0x374E and the menu loop - is a later frame. */
    push_word(m, r, 0u);                           /* 0x172CBE clr.w -(a7) */
    r->pc = 0x00172CC0u;                           /* the host goes on at the jsr $2f3a */
    r->d[0] = d0;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[7] = d7;
    return 0;
}
