/* ROM 0x086BB2: ending/player-number selector debug task; clears display layers, sets up palette/VRAM, polls P1 input edges to cycle player index D7 (0..10), draws "PLAYER NO." + hex byte, and spawns selected ending task via table at 0x086B86. */
#include "kk_auto.h"

/* ROM 0x001FC6: fill D1/2 words at A0 with D0.w. */
static void sKk_001FC6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t fill = (uint16_t)(r->d[0] & 0xFFFFu);
    uint32_t d1 = r->d[1] >> 1;                                    /* 0x001FC6 lsr.l #$1,d1 */
    uint16_t cnt = (uint16_t)((d1 & 0xFFFFu) - 1u);                /* 0x001FC8 subq.w #$1,d1 */
    uint32_t a0 = r->a[0];

    for (;;) {
        wr16(m, a0, fill);                                         /* 0x001FCA move.w d0,(a0)+ */
        a0 += 2u;
        cnt = (uint16_t)(cnt - 1u);                                /* 0x001FCC dbra d1,$1fca */
        if (cnt == 0xFFFFu) {
            break;
        }
    }
    r->d[1] = (d1 & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x001FD0 rts */
}

/* ROM 0x001FC4: clear D1 bytes (D1/2 words) at A0. */
static void sKk_001FC4(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] &= 0xFFFF0000u;                                        /* 0x001FC4 clr.w d0 */
    sKk_001FC6(m, r);
}

/* ROM 0x0025CA: mask D1/2 words at A0 with 0xFE00. */
static void sKk_0025CA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mask = 0xFE00u;                                       /* 0x0025CA move.w #$fe00,d0 */
    uint32_t d1 = r->d[1] >> 1;                                    /* 0x0025CE lsr.l #$1,d1 */
    uint16_t cnt = (uint16_t)((d1 & 0xFFFFu) - 1u);                /* 0x0025D0 subq.w #$1,d1 */
    uint32_t a0 = r->a[0];

    r->d[0] = set_word(r->d[0], mask);
    for (;;) {
        wr16(m, a0, (uint16_t)(rd16(m, a0) & mask));               /* 0x0025D2 and.w d0,(a0)+ */
        a0 += 2u;
        cnt = (uint16_t)(cnt - 1u);                                /* 0x0025D4 dbra d1,$25d2 */
        if (cnt == 0xFFFFu) {
            break;
        }
    }
    r->d[1] = (d1 & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x0025D8 rts */
}

/* ROM 0x0024D6: clear playfield 0 (0x610000) and line scroll 0 (0x62A000). */
static void sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;
    r->d[1] = 0x00001000u;
    push_long(m, r, 0x000024E8u);
    sKk_001FC4(m, r);
    r->a[0] = 0x0062A000u;
    r->d[1] = 0x00000200u;
    r->d[0] = set_word(r->d[0], 0x003Fu);
    sKk_001FC6(m, r);
}

/* ROM 0x0024FE: clear playfield 1 (0x611000) and line scroll 1 (0x62A200). */
static void sKk_0024FE(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00611000u;
    r->d[1] = 0x00001000u;
    push_long(m, r, 0x00002510u);
    sKk_001FC4(m, r);
    r->a[0] = 0x0062A200u;
    r->d[1] = 0x00000200u;
    r->d[0] = set_word(r->d[0], 0x003Fu);
    sKk_001FC6(m, r);
}

/* ROM 0x002526: clear playfield 2 (0x612000), line scroll 2 (0x62A400), and line RAM (0x624400/0x628400). */
static void sKk_002526(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00612000u;
    r->d[1] = 0x00001000u;
    push_long(m, r, 0x00002538u);
    sKk_001FC4(m, r);
    r->a[0] = 0x0062A400u;
    r->d[1] = 0x00000200u;
    r->d[0] = set_word(r->d[0], 0x003Fu);
    push_long(m, r, 0x0000254Eu);
    sKk_001FC6(m, r);
    r->a[0] = 0x00624400u;
    r->d[1] = 0x00000200u;
    push_long(m, r, 0x0000255Eu);
    sKk_0025CA(m, r);
    r->a[0] = (uint32_t)(0x00628400 + (int16_t)rd16(m, r->a[5] - 0x7EF8u));
    r->d[0] = set_word(r->d[0], 0x0080u);
    r->d[1] = 0x000001C0u;
    sKk_001FC6(m, r);
}

/* ROM 0x00262A: clear playfields 0..3 and text layer. */
static int sKk_00262A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0000262Eu);
    sKk_0024D6(m, r);
    push_long(m, r, 0x00002632u);
    sKk_0024FE(m, r);
    push_long(m, r, 0x00002636u);
    sKk_002526(m, r);
    push_long(m, r, 0x0000263Au);
    if (Kk_002578(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0000263Eu);
    if (Kk_0025DA(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0022B2: write null-terminated inline string following jsr backwards to -(A0) with high byte of D6.w. */
static void sKk_0022B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                               /* 0x0022B2 movea.l (a7), a1 */
    uint32_t a0 = r->a[0];
    uint32_t d6 = r->d[6];
    uint8_t ch;

    for (;;) {
        ch = rd8(m, a1++);                                         /* 0x0022B4 move.b (a1)+, d6 */
        d6 = (d6 & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                                            /* 0x0022B6 beq.b $22bc */
            break;
        }
        a0 -= 2u;                                                  /* 0x0022B8 move.w d6, -(a0) */
        wr16(m, a0, (uint16_t)d6);
    }
    a1 = (a1 + 1u) & ~1u;                                          /* 0x0022BC..0x0022C4 align return PC */
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[6] = d6;
    r->a[7] += 4u;                                                 /* 0x0022C8 rts */
}

/* ROM 0x002362: write 2 ASCII hex digits of D0.b (with high byte of D6.w) backwards to -(A0). */
static void sKk_002362(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d5w = 1u;                                             /* 0x002366 move.w #$1, d5 */
    uint32_t d4 = r->d[0];                                         /* 0x00236A move.l d0, d4 */
    uint32_t d6 = r->d[6];
    uint32_t a0 = r->a[0];

    r->a[7] -= 8u;                                                 /* 0x002362 movem.l d4-d5, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[4]);
    wr32(m, r->a[7] + 4u, r->d[5]);

    d4 = (d4 & 0xFFFF0000u) | (uint16_t)(((d4 & 0xFFFFu) << 8) | ((d4 & 0xFFFFu) >> 8)); /* 0x00236C..0x00236E */
    for (;;) {
        uint16_t d4w = (uint16_t)d4;
        uint8_t ch;
        d4w = (uint16_t)((d4w << 4) | (d4w >> 12));                /* 0x00237A rol.w #$4, d4 */
        d4 = (d4 & 0xFFFF0000u) | d4w;
        ch = (uint8_t)((d4w & 0x0Fu) + 0x30u);                     /* 0x00237C..0x002382 */
        if (ch >= 0x3Au) {                                         /* 0x002386..0x00238C */
            ch = (uint8_t)(ch + 7u);
        }
        d6 = (d6 & 0xFFFFFF00u) | ch;
        a0 -= 2u;                                                  /* 0x00238E move.w d6, -(a0) */
        wr16(m, a0, (uint16_t)d6);
        d5w = (uint16_t)(d5w - 1u);                                /* 0x002390 dbra d5, $237a */
        if (d5w == 0xFFFFu) {
            break;
        }
    }

    r->d[6] = d6;
    r->a[0] = a0;
    r->d[4] = rd32(m, r->a[7] + 0u);                               /* 0x002394 movem.l (a7)+, d4-d5 */
    r->d[5] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                                 /* 0x002398 rts */
}

/* ROM 0x000B56: deactivate task slots matching stack arg0; yields to 0x000A86 if current slot header >= 0. */
static int sKk_000B56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t id = rd16(m, sp + 4u);                                /* 0x000B5A move.w $c(a7), d0 */
    uint32_t a6;

    r->a[7] = sp - 8u;                                             /* 0x000B56 movem.l d0/a6, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    for (a6 = 0x00408162u; a6 < 0x0040E162u; a6 += 0x200u) {       /* 0x000B5E..0x000B7A */
        if (rd16(m, a6) != 0u && rd16(m, a6 + 6u) == id) {         /* 0x000B64..0x000B6C */
            wr16(m, a6, 0u);                                       /* 0x000B6E */
        }
    }

    a6 = rd32(m, 0x0040E162u);                                     /* 0x000B7C */
    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x000B86 movem.l (a7)+, d0/a6 */
    r->a[6] = rd32(m, r->a[7] + 4u);
    if ((int16_t)rd16(m, a6 - 2u) >= 0) {                          /* 0x000B82..0x000B8A tst.w -$2(a6) ; bpl.b $b8e */
        r->a[7] = sp;
        wr16(m, r->a[7] + 4u, 1u);                                 /* 0x000B8E move.w #1, $4(a7) */
        r->pc = 0x00000A86u;                                       /* 0x000B94 bra.w $a86 */
        return 1;
    }

    r->a[7] = sp + 4u;                                             /* 0x000B8C rts */
    return 0;
}

/* ROM 0x000CD2: deactivate matching task slots via 0x000B56, then fall through to Kk_000CDC. */
static int sKk_000CD2(const f3mem_t *m, f3regs_t *r)
{
    uint16_t id = rd16(m, r->a[7] + 4u);
    int rc;

    push_word(m, r, id);                                           /* 0x000CD2 move.w $4(a7), -(a7) */
    push_long(m, r, 0x00000CDAu);                                  /* 0x000CD6 jsr $b56(pc) */
    rc = sKk_000B56(m, r);
    if (rc != 0) {
        return rc;
    }
    r->a[7] += 2u;                                                 /* 0x000CDA addq.l #$2, a7 */
    return Kk_000CDC(m, r);
}

/* ROM 0x000C4C: deactivate matching task slots via 0x000B56, then fall through to Kk_000C56. */
static int sKk_000C4C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t id = rd16(m, r->a[7] + 4u);
    int rc;

    push_word(m, r, id);                                           /* 0x000C4C move.w $4(a7), -(a7) */
    push_long(m, r, 0x00000C54u);                                  /* 0x000C50 jsr $b56(pc) */
    rc = sKk_000B56(m, r);
    if (rc != 0) {
        return rc;
    }
    r->a[7] += 2u;                                                 /* 0x000C54 addq.l #$2, a7 */
    return Kk_000C56(m, r);
}

static int yield_086bb2(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t ret_pc)
{
    push_word(m, r, frames);
    push_long(m, r, ret_pc);
    r->pc = 0x00000A86u;
    return 0;
}

/* DATA 0x086C88-0x086C93: inline string "PLAYER NO.\0" + pad printed by 0x086C84 jsr $22b2 (returns after it) */
int Kk_086BB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00086BB2u: goto L_086BB2;
    case 0x00086C16u: goto L_086C16;
    case 0x00086C3Au: goto L_086C3A;
    case 0x00086C46u: goto L_086C46;
    case 0x00086CE8u:
        r->a[7] += 2u;                                             /* 0x086CE8 addq.l #$2, a7 */
        r->pc = 0x00087450u;
        push_long(m, r, 0x00086CEEu);                              /* 0x086CEA jsr $87450(pc): yields inside, comes back at 0x086CEE */
        return Kk_087450(m, r);
    case 0x00086CEEu:
        return yield_086bb2(m, r, 0x0349u, 0x00086CF6u);           /* 0x086CEE..0x086CF2 move.w #$349, -(a7) ; jsr $a86.w */
    case 0x00086CF6u:
        r->a[7] += 2u;                                             /* 0x086CF6 addq.l #$2, a7 */
        r->pc = 0x0008746Eu;
        push_long(m, r, 0x00086CFCu);                              /* 0x086CF8 jsr $8746e(pc): yields inside, comes back at 0x086CFC */
        return Kk_08746E(m, r);
    case 0x00086CFCu: goto L_086BB2;                               /* 0x086CFC bra.w $86bb2 */
    default: return -1;
    }

L_086BB2:
    push_long(m, r, 0x00086BB6u);                                  /* 0x086BB2 jsr $d0c.w */
    if (Kk_000D0C(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0047u);                                      /* 0x086BB6 move.w #$47, -(a7) */
    push_long(m, r, 0x00086BBEu);                                  /* 0x086BBA jsr $cd2.w */
    {
        int rc = sKk_000CD2(m, r);
        if (rc != 0) {
            return rc > 0 ? 0 : -1;
        }
    }
    r->a[7] += 2u;                                                 /* 0x086BBE addq.l #$2, a7 */
    push_long(m, r, 0x00086BC4u);                                  /* 0x086BC0 jsr $26ba.w */
    if (Kk_0026BA(m, r) < 0) {
        return -1;
    }
    wr8(m, a5 - 0x7EA0u, 0x00u);                                   /* 0x086BC4 sf.b -$7ea0(a5) */
    push_long(m, r, 0x00086BCCu);                                  /* 0x086BC8 jsr $262a.w */
    if (sKk_00262A(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00086BD0u);                                  /* 0x086BCC jsr $268e.w */
    if (Kk_00268E(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00086BD4u);                                  /* 0x086BD0 jsr $3d2.w */
    if (Kk_0003D2(m, r) < 0) {
        return -1;
    }
    {
        uint32_t d0 = 0x00F000F0u;                                 /* 0x086BD4 move.l #$f000f0, d0 */
        uint16_t d1w = 0x006Fu;                                    /* 0x086BDA move.w #$6f, d1 */
        uint32_t a0 = 0x00626200u + (uint32_t)(int16_t)rd16(m, a5 - 0x7EF8u); /* 0x086BDE..0x086BE4 */
        for (;;) {
            wr32(m, a0, d0);                                       /* 0x086BE8 move.l d0, (a0)+ */
            a0 += 4u;
            d1w = (uint16_t)(d1w - 1u);                            /* 0x086BEA dbra d1, $86be8 */
            if (d1w == 0xFFFFu) {
                break;
            }
        }
        r->d[0] = d0;
        r->d[1] = set_word(r->d[1], d1w);
        r->a[0] = a0;
    }
    r->a[0] = 0x00620400u;                                         /* 0x086BEE lea.l $620400.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0002u);                          /* 0x086BF4 move.w #$2, d0 */
    push_long(m, r, 0x00086BFEu);                                  /* 0x086BF8 jsr $29da8.l */
    if (Kk_029DA8(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00086ACEu);                                  /* 0x086BFE move.l #$86ace, -(a7) */
    push_word(m, r, 0x0014u);                                      /* 0x086C04 move.w #$14, -(a7) */
    push_long(m, r, 0x00086C0Cu);                                  /* 0x086C08 jsr $c4c.w */
    {
        int rc = sKk_000C4C(m, r);
        if (rc != 0) {
            return rc > 0 ? 0 : -1;
        }
    }
    r->a[7] += 6u;                                                 /* 0x086C0C addq.l #$6, a7 */
    return yield_086bb2(m, r, 0x0001u, 0x00086C16u);               /* 0x086C0E..0x086C12 */

L_086C16:
    r->a[7] += 2u;                                                 /* 0x086C16 addq.l #$2, a7 */
    push_long(m, r, 0x00086C1Eu);                                  /* 0x086C18 jsr $276a.l */
    if (Kk_00276A(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0009u);                                      /* 0x086C1E move.w #$9, -(a7) */
    push_long(m, r, 0x00086C26u);                                  /* 0x086C22 jsr $cd2.w */
    {
        int rc = sKk_000CD2(m, r);
        if (rc != 0) {
            return rc > 0 ? 0 : -1;
        }
    }
    r->a[7] += 2u;                                                 /* 0x086C26 addq.l #$2, a7 */
    push_word(m, r, 0x0005u);                                      /* 0x086C28 move.w #$5, -(a7) */
    push_long(m, r, 0x00086C30u);                                  /* 0x086C2C jsr $cd2.w */
    {
        int rc = sKk_000CD2(m, r);
        if (rc != 0) {
            return rc > 0 ? 0 : -1;
        }
    }
    r->a[7] += 2u;                                                 /* 0x086C30 addq.l #$2, a7 */
    return yield_086bb2(m, r, 0x0001u, 0x00086C3Au);               /* 0x086C32..0x086C36 */

L_086C3A:
    r->a[7] += 2u;                                                 /* 0x086C3A addq.l #$2, a7 */
    r->d[7] = 0u;                                                  /* 0x086C3C moveq #$0, d7 */
    return yield_086bb2(m, r, 0x0001u, 0x00086C46u);               /* 0x086C3E..0x086C42 */

L_086C46:
    r->a[7] += 2u;                                                 /* 0x086C46 addq.l #$2, a7 */
    {
        uint32_t d1 = r->d[1];
        uint32_t d0 = r->d[0];
        uint32_t d7 = r->d[7];
        uint8_t b = rd8(m, a5 + 0x138Au);                          /* 0x086C48 move.b $138a(a5), d1 */
        b = (uint8_t)(~b);                                         /* 0x086C4C not.b d1 */
        b = (uint8_t)(b | rd8(m, a5 + 0x138Bu));                   /* 0x086C4E or.b $138b(a5), d1 */
        b = (uint8_t)(~b);                                         /* 0x086C52 not.b d1 */
        d1 = (d1 & 0xFFFFFF00u) | b;
        d0 = set_word(d0, (uint16_t)d1);                           /* 0x086C54 move.w d1, d0 */
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(b & 0x70u);            /* 0x086C56 andi.b #$70, d0 */
        if ((uint8_t)d0 != 0u) {                                   /* 0x086C5A bne.b $86c9e */
            uint32_t a0;
            r->d[0] = d0;
            r->d[1] = d1;
            push_long(m, r, 0x00086CA2u);                          /* 0x086C9E jsr $25da.w */
            if (Kk_0025DA(m, r) < 0) {
                return -1;
            }
            wr8(m, a5 + 0x760Du, (uint8_t)r->d[7]);                /* 0x086CA2 move.b d7, $760d(a5) */
            push_long(m, r, 0x0008A758u);                          /* 0x086CA6 move.l #$8a758, -(a7) */
            push_word(m, r, 0x000Au);                              /* 0x086CAC move.w #$a, -(a7) */
            push_long(m, r, 0x00086CB4u);                          /* 0x086CB0 jsr $c56.w */
            if (Kk_000C56(m, r) < 0) {
                return -1;
            }
            r->a[7] += 6u;                                         /* 0x086CB4 addq.l #$6, a7 */
            push_long(m, r, 0x0008A6DAu);                          /* 0x086CB6 move.l #$8a6da, -(a7) */
            push_word(m, r, 0x000Au);                              /* 0x086CBC move.w #$a, -(a7) */
            push_long(m, r, 0x00086CC4u);                          /* 0x086CC0 jsr $cdc.w */
            if (Kk_000CDC(m, r) < 0) {
                return -1;
            }
            r->a[7] += 6u;                                         /* 0x086CC4 addq.l #$6, a7 */
            a0 = (uint32_t)(0x00086B86 + (int16_t)r->d[7] * 2);    /* 0x086CC6 lea.l (0x86b86, d7.w*2), a0 */
            a0 = (uint32_t)((int32_t)a0 + (int16_t)rd16(m, a0));   /* 0x086CCC adda.w (a0), a0 */
            r->a[0] = a0;
            push_long(m, r, a0);                                   /* 0x086CCE move.l a0, -(a7) */
            push_word(m, r, 0x000Au);                              /* 0x086CD0 move.w #$a, -(a7) */
            push_long(m, r, 0x00086CD8u);                          /* 0x086CD4 jsr $c56.w */
            if (Kk_000C56(m, r) < 0) {
                return -1;
            }
            r->a[7] += 6u;                                         /* 0x086CD8 addq.l #$6, a7 */
            wr16(m, a5 + 0x40DCu, 0x0FFFu);                        /* 0x086CDA move.w #$fff, $40dc(a5) */
            return yield_086bb2(m, r, 0x000Eu, 0x00086CE8u);       /* 0x086CE0..0x086CE4 */
        }

        d0 = set_word(d0, (uint16_t)d1);                           /* 0x086C5C move.w d1, d0 */
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(b & 0x0Au);            /* 0x086C5E andi.b #$a, d0 */
        if ((uint8_t)d0 != 0u) {                                   /* 0x086C62 beq.b $86c6e */
            uint16_t d7w = (uint16_t)((uint16_t)d7 + 1u);          /* 0x086C64 addq.w #$1, d7 */
            d7 = set_word(d7, d7w);
            if (d7w > 0x000Au) {                                   /* 0x086C66..0x086C6A cmpi.w #$a, d7 ; bls.b $86c6e */
                d7 = 0u;                                           /* 0x086C6C moveq #$0, d7 */
            }
        }
        b = (uint8_t)(b & 0x05u);                                  /* 0x086C6E andi.b #$5, d1 */
        d1 = (d1 & 0xFFFFFF00u) | b;
        if (b != 0u) {                                             /* 0x086C72 beq.b $86c7a */
            uint16_t d7w = (uint16_t)((uint16_t)d7 - 1u);          /* 0x086C74 subq.w #$1, d7 */
            d7 = set_word(d7, d7w);
            if ((int16_t)d7w < 0) {                                /* 0x086C76 bpl.b $86c7a */
                d7 = 0x0000000Au;                                  /* 0x086C78 moveq #$a, d7 */
            }
        }
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[7] = d7;
        r->d[6] = set_word(r->d[6], 0x8300u);                      /* 0x086C7A move.w #$8300, d6 */
        r->a[0] = 0x0061C8B4u;                                     /* 0x086C7E lea.l $61c8b4.l, a0 */
        push_long(m, r, 0x00086C88u);                              /* 0x086C84 jsr $22b2.w ("PLAYER NO.") */
        sKk_0022B2(m, r);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[7];      /* 0x086C94 move.b d7, d0 */
        push_long(m, r, 0x00086C9Cu);                              /* 0x086C96 jsr $2362.l */
        sKk_002362(m, r);
        return yield_086bb2(m, r, 0x0001u, 0x00086C46u);           /* 0x086C9C..0x086C42 */
    }
}
