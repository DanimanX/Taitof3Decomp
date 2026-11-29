/* ROM 0x173CC4: the hidden five-entry test menu loop (prefix capture). The
 * capture stops at the 0x173D14 `bra.w 0x173FC0`, i.e. after the frame setup:
 *   0x173CEE clear + refill every playfield window (0x006D96 -> 0x006C0E,
 *           0x006C66, 0x006CA2, 0x006CDE, 0x006D3A, 0x006EAE)
 *   0x173CF4 map the pad/EEPROM shadow at 0x4001F0 into 0x4000CB..0x4000D6
 *           and the level geometry at 0x40CEB4/B6 (0x00622C)
 *   0x173CFA copy the 288-byte ROM table to 0x61E200 (0x17267E)
 *   0x173CFE draw the 5-character run at 0x174C7A into 0x61C09C (0x0069F4)
 * Everything past 0x173D18 (the 0x00150C kernel switch and the five-case
 * 0x173D74 dispatch) is outside this capture. */
#include "ea_auto.h"

/* bfextu (addr){off:n}: for a memory bitfield the offset counts from the MSB
 * of the first byte. */
static uint32_t bfx(const f3mem_t *m, uint32_t addr, unsigned off, unsigned n)
{
    uint32_t v = 0u;
    unsigned i;

    for (i = 0; i < n; i++) {
        unsigned bit = off + i;
        v = (v << 1) | ((uint32_t)(rd8(m, addr + (bit >> 3)) >> (7u - (bit & 7u))) & 1u);
    }
    return v;
}

/* Movem-style clear of n long words from base. */
static void h_clear_longs(const f3mem_t *m, uint32_t base, uint32_t n)
{
    uint32_t i;

    for (i = 0; i < n; i++)
        wr32(m, base + i * 4u, 0u);
}

/* Movem-style fill of n words with the constant v from base upward. */
static void h_fill_words(const f3mem_t *m, uint32_t base, uint32_t n, uint16_t v)
{
    uint32_t i;

    for (i = 0; i < n; i++)
        wr16(m, base + i * 2u, v);
}

/* ROM 0x006C0E: text RAM 0x61C000..0x61DFFF clear. */
static void h_006C0E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    h_clear_longs(m, 0x0061C000u, 0x800u);               /* 0x006C1E */
    wr16(m, a5 - 0x7EF2u, 0u);                           /* 0x006C24 */
    wr16(m, a5 - 0x7EEEu, 0u);
    wr32(m, a5 - 0x7ECAu, 0u);
    wr16(m, a5 - 0x7EC6u, 0u);
    r->d[0] = set_word(r->d[0], 0x07FFu);
    r->d[1] = set_word(r->d[1], 0u);
}

/* ROM 0x006C66: playfield 0x610000. */
static void h_006C66(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    h_clear_longs(m, 0x00610000u, 0x800u);
    h_fill_words(m, 0x0062A000u, 0x100u, 0u);
    wr16(m, a5 - 0x7F12u, 0u);
    wr16(m, a5 - 0x7F0Eu, 0u);
    wr16(m, a5 - 0x7EEAu, 0u);
    wr16(m, a5 - 0x7EE6u, 0u);
    r->d[0] = set_word(r->d[0], 0x07FFu);
    r->d[1] = set_word(r->d[1], 0u);
}

/* ROM 0x006CA2: playfield 0x612000. */
static void h_006CA2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    h_clear_longs(m, 0x00612000u, 0x800u);
    h_fill_words(m, 0x0062A200u, 0x100u, 0u);
    wr16(m, a5 - 0x7F0Au, 0u);
    wr16(m, a5 - 0x7F06u, 0u);
    wr16(m, a5 - 0x7EE2u, 0u);
    wr16(m, a5 - 0x7EDEu, 0u);
    r->d[0] = set_word(r->d[0], 0x07FFu);
    r->d[1] = set_word(r->d[1], 0u);
}

/* ROM 0x006CDE: playfield 0x614000 plus the 0x62A400 / 0x624400 rows. */
static void h_006CDE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t i;

    h_clear_longs(m, 0x00614000u, 0x800u);               /* 0x006CEE */
    h_fill_words(m, 0x0062A400u, 0x100u, 0u);            /* 0x006CFE */
    for (i = 0; i < 0x100u; i++) {                       /* 0x006D1C */
        wr16(m, 0x00628400u + i * 2u, 0x0080u);
        wr16(m, 0x00624400u + i * 2u, 0u);
    }
    wr16(m, a5 - 0x7F02u, 0u);                           /* 0x006D24 */
    wr16(m, a5 - 0x7EFEu, 0u);
    wr16(m, a5 - 0x7EDAu, 0u);
    wr16(m, a5 - 0x7ED6u, 0u);
    r->d[0] = set_word(r->d[0], 0x00FFu);
    r->d[1] = set_word(r->d[1], 0x0080u);
    r->d[2] = set_word(r->d[2], 0u);
}

/* ROM 0x006D3A: playfield 0x616000 plus the 0x62A600 / 0x624600 rows. */
static void h_006D3A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t i;

    h_clear_longs(m, 0x00616000u, 0x800u);
    h_fill_words(m, 0x0062A600u, 0x100u, 0u);
    for (i = 0; i < 0x100u; i++) {
        wr16(m, 0x00628600u + i * 2u, 0x0080u);
        wr16(m, 0x00624600u + i * 2u, 0u);
    }
    wr16(m, a5 - 0x7EFAu, 0u);
    wr16(m, a5 - 0x7EF6u, 0u);
    wr16(m, a5 - 0x7ED2u, 0u);
    wr16(m, a5 - 0x7ECEu, 0u);
    r->d[0] = set_word(r->d[0], 0x00FFu);
    r->d[1] = set_word(r->d[1], 0x0080u);
    r->d[2] = set_word(r->d[2], 0u);
}

/* ROM 0x006EAE: tile rows from the 0x006F4A table plus the 0x620000 map. */
static void h_006EAE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00006F4Au, a1 = 0x00624000u;
    uint32_t d0 = 0u, d1 = 0u;
    int row;

    if (rd8(m, a5 - 0x7EC2u) == 0u)                      /* 0x006EC0 tst.b */
        d0 = 0x30u;                                      /* 0x006EC6 moveq #$30 */
    a1 += d0;
    wr16(m, a5 - 0x7EC0u, (uint16_t)d0);                 /* 0x006ECA */
    for (row = 0; row < 8; row++) {                      /* 0x006ECE..0x006EE2 */
        int k;

        for (k = 0; k < 4; k++) {                        /* 0x006ECE bsr $6f3a */
            uint16_t v = rd16(m, a0);
            a0 += 2u;
            h_fill_words(m, a1, 0xE8u, v);               /* 0x006F3E */
            a1 += 0xE8u * 2u + 0x30u;                    /* 0x006F44 lea $30(a1) */
        }
        a1 += 0x800u;                                  /* 0x006EDE lea $800(a1) */
    }
    /* 0x006EE6..0x006F14: eight runs of 0x100 words at 0x620000 */
    a1 = 0x00620000u;
    d0 = 0x00624000u;
    d0 >>= 8; d0 >>= 4; d0 <<= 8; d0 <<= 2;               /* 0x006EF4..0x006EFA */
    d0 = (uint16_t)(d0 + 0x0Fu);                         /* 0x006EFC addi.w */
    d0 = (uint16_t)(d0 & 0x7FFFu);                       /* 0x006F00 andi.w */
    for (row = 0; row < 8; row++) {
        d1 = 0xFFu;                                      /* 0x006F04 move.w #$ff,d1 */
        do {                                             /* 0x006F08 */
            wr16(m, a1, (uint16_t)d0);
            a1 += 2u;
            d1 = (d1 - 1u) & 0xFFFFu;
        } while (d1 != 0xFFFFu);
        d0 = (d0 + 0x400u) & 0xFFFFu;                    /* 0x006F10 addi.w #$400 */
    }
    if (rd16(m, a5 - 0x7EC2u) == 0u)                     /* 0x006F18 */
        wr16(m, 0x00626000u, 0x0800u);                   /* 0x006F20 */
    else
        wr16(m, 0x006261FEu, 0x0800u);                   /* 0x006F2C */
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    r->d[1] = set_word(r->d[1], (uint16_t)d1);
}

/* ROM 0x006D96: the six window clears. */
static void h_006D96(const f3mem_t *m, f3regs_t *r)
{
    h_006C0E(m, r);                                      /* 0x006D96 jsr $6c0e */
    h_006C66(m, r);                                      /* 0x006D9A jsr $6c66 */
    h_006CA2(m, r);                                      /* 0x006D9E jsr $6ca2 */
    h_006CDE(m, r);                                      /* 0x006DA2 jsr $6cde */
    h_006D3A(m, r);                                      /* 0x006DA6 jsr $6d3a */
    h_006EAE(m, r);                                      /* 0x006DAA jsr $6eae */
}

/* ROM 0x005C72: three EEPROM transactions through 0x005DC4 (a tail call that
 * returns via A6) and the 0x40-word bitmap they write at arg+0x80. */
static void h_005C72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = rd32(m, r->a[7] + 4u);                 /* 0x005C88 movea.l $c(a7) */
    uint32_t d2;

    a0 += 0x80u;                                         /* 0x005C8C lea $80(a0) */
    r->a[0] = a0;
    r->d[0] = 0x130u;                                    /* 0x005C76 move.l #$130 */
    r->d[1] = set_word(r->d[1], 9u);                     /* 0x005C7C moveq #$9,d1 */
    r->a[6] = 0x00005C88u;                               /* 0x005C7E lea $5c88(pc) */
    Ea_005DC4(m, r);                                     /* 0x005C82 jmp $5dc4 */

    for (d2 = 0x3Fu;; d2--) {                            /* 0x005C90 moveq #$3f,d2 */
        r->d[0] = d2 | 0x80000180u;                      /* 0x005C92/0x005C94 */
        r->d[1] = set_word(r->d[1], 9u);                 /* 0x005C9A */
        r->a[6] = 0x00005CA6u;                           /* 0x005C9C lea */
        Ea_005DC4(m, r);                                 /* 0x005CA0 jmp $5dc4 */
        a0 -= 2u;                                        /* 0x005CA6 move.w d0,-(a0) */
        wr16(m, a0, (uint16_t)r->d[0]);
        r->a[0] = a0;
        if (d2 == 0u)                                    /* 0x005CA8 dbra d2 */
            break;
    }
    r->d[0] = 0x100u;                                    /* 0x005CAC move.l #$100 */
    r->d[1] = set_word(r->d[1], 9u);                     /* 0x005CB2 */
    r->a[6] = 0x00005CBEu;                               /* 0x005CB4 */
    Ea_005DC4(m, r);                                     /* 0x005CB8 jmp $5dc4 */
    /* 0x005CBE movem.l (a7)+,d2/a6 ; 0x005CC2 rts */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
}

/* ROM 0x00622C: map the pad/EEPROM shadow at 0x4001F0 into 0x4000CB..0x4000D6
 * and the level geometry at 0x40CEB4/B6. */
static void h_00622C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = 0x004001F0u, a3 = 0x0040013Eu, a4 = 0x0040CEB8u;
    uint32_t d0, d1;

    push_long(m, r, a2);                                 /* 0x006242 move.l a2,-(a7) */
    push_long(m, r, 0x0000624Au);                        /* 0x006244 jsr $5c72 */
    h_005C72(m, r);
    r->a[7] += 4u;                                       /* 0x00624A addq.l #4,a7 */

    d0 = 0u;                                             /* 0x00624C moveq #0,d0 */
    if ((rd8(m, a2 + 0x0Au) & 0x80u) != 0u)              /* 0x00624E btst.b #7 */
        d0 = 1u;                                         /* 0x006254 sne.b/neg.b */
    d0 = 0u - d0;                                        /* 0x006258 muls.l #$ffff */
    r->d[0] = d0;
    wr16(m, a3, (uint16_t)d0);                           /* 0x006260 move.w d0,(a3) */
    d0 = (uint32_t)rd16(m, a3);                          /* 0x006264 move.w (a3),d0 */
    d0 = ~d0;                                            /* 0x006266 not.l d0 */
    r->d[0] = d0;
    wr16(m, a3, (uint16_t)d0);                           /* 0x006268 */

    d0 = bfx(m, a2 + 0x0Au, 11, 3);                      /* 0x00626A bfextu */
    r->d[0] = d0;
    wr8(m, 0x004000CEu, (uint8_t)d0);                    /* 0x006270 move.b */
    d0 = ((rd8(m, a2 + 0x18u) & 0x40u) != 0u) ? 1u : 0u; /* 0x006276 btst.b #6 */
    r->d[0] = d0;
    wr8(m, 0x004000D1u, (uint8_t)d0);                    /* 0x006280 */
    d0 = bfx(m, a2 + 0x0Au, 14, 2);                      /* 0x006286 bfextu */
    r->d[0] = d0;
    wr8(m, 0x004000D0u, (uint8_t)d0);                    /* 0x00628C */
    d0 = ((rd8(m, a2 + 0x18u) & 0x80u) != 0u) ? 1u : 0u; /* 0x006292 btst.b #7 */
    r->d[0] = d0;
    wr8(m, 0x004000D3u, (uint8_t)d0);                    /* 0x00629C */
    d0 = ((rd8(m, a2 + 0x0Au) & 0x20u) != 0u) ? 1u : 0u; /* 0x0062A2 btst.b #5 */
    r->d[0] = d0;
    wr8(m, 0x004000D2u, (uint8_t)d0);                    /* 0x0062AC */

    d0 = bfx(m, a2 + 0x0Cu, 0, 4) << 4;                  /* 0x0062B2..0x0062B8 */
    d1 = bfx(m, a2 + 0x0Cu, 4, 4);                       /* 0x0062BA */
    d0 |= d1;                                            /* 0x0062C0 or.l */
    r->d[0] = d0;
    r->d[1] = d1;
    wr8(m, 0x004000CBu, (uint8_t)d0);                    /* 0x0062C2 */
    d0 = bfx(m, a2 + 0x0Cu, 8, 4) << 4;                  /* 0x0062C8..0x0062CE */
    d1 = bfx(m, a2 + 0x0Cu, 12, 4);                      /* 0x0062D0 */
    d0 |= d1;                                            /* 0x0062D6 */
    r->d[0] = d0;
    r->d[1] = d1;
    wr8(m, 0x004000CCu, (uint8_t)d0);                    /* 0x0062D8 */

    r->d[0] = rd8(m, a2 + 0x0Eu);                        /* 0x0062DE/0x0062E0 */
    wr16(m, 0x004000D4u, (uint16_t)r->d[0]);             /* 0x0062E4 */
    r->d[0] = rd8(m, a2 + 0x0Fu);                        /* 0x0062EA/0x0062EC */
    wr16(m, 0x004000D6u, (uint16_t)r->d[0]);             /* 0x0062F0 */
    r->d[0] = bfx(m, a2 + 0x18u, 2, 3);                  /* 0x0062F6 bfextu */
    wr16(m, 0x0040CEB4u, (uint16_t)r->d[0]);             /* 0x0062FC */
    r->d[0] = bfx(m, a2 + 0x18u, 5, 6);                  /* 0x006302 bfextu */
    wr16(m, 0x0040CEB6u, (uint16_t)r->d[0]);             /* 0x006308 */

    d0 = 0u;                                             /* 0x00630E moveq #0,d0 */
    if ((rd8(m, a2 + 0x19u) & 0x10u) != 0u)              /* 0x006310 btst.b #4 */
        d0 = 1u;
    d0 = 0u - d0;                                        /* 0x00631A muls.l */
    r->d[0] = d0;
    wr16(m, a4, (uint16_t)d0);                           /* 0x006322 (a4) */
    d0 = (uint32_t)rd16(m, a4);                          /* 0x006326 */
    d0 = ~d0;                                            /* 0x006328 not.l */
    r->d[0] = d0;
    wr16(m, a4, (uint16_t)d0);                           /* 0x00632A */

    push_long(m, r, 0x00006332u);                        /* 0x00632C jsr $619e */
    Ea_00619E(m, r);
    push_long(m, r, 0x00006336u);                        /* 0x006330 jsr $6138 */
    Ea_006138(m, r);

    if ((rd8(m, a2 + 0x0Au) & 0x40u) != 0u)              /* 0x006334 btst.b #6 */
        wr8(m, 0x004000CFu, 0u);                         /* 0x006346 clr.b */
    else
        wr8(m, 0x004000CFu, 1u);                         /* 0x00633C move.b #1 */
    /* 0x00634C movem.l (a7)+,a2-a4 ; 0x006352 rts */
    r->a[2] = rd32(m, r->a[7] + 0u);
    r->a[3] = rd32(m, r->a[7] + 4u);
    r->a[4] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
}

int Ea_173CC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6, a0;

    push_long(m, r, r->a[6]);                            /* 0x173CC4 link.w a6,#-8 */
    r->a[7] -= 8u;
    a6 = r->a[7];
    r->a[6] = a6;
    push_movem(m, r, 0x1CFCu);                           /* 0x173CC8 d2-d7/a2-a4 */
    r->a[3] = 0x000069F4u;                               /* 0x173CCC movea.l #$69f4 */
    r->a[4] = 0x004001F0u;                               /* 0x173CD2 */
    r->d[4] = 0x0061C000u;                               /* 0x173CD8 move.l #$61c000 */
    r->d[7] = 0x004000B8u;                               /* 0x173CDE move.l #$4000b8 */
    r->d[0] = 5u;                                        /* 0x173CE4 moveq #5,d0 */
    wr32(m, a6 - 4u, 5u);                                /* 0x173CE6 move.l d0,-4(a6) */
    r->d[3] = 0u;                                        /* 0x173CEA moveq #0,d3 */
    r->d[6] = 0u;                                        /* 0x173CEC moveq #0,d6 */

    h_006D96(m, r);                                      /* 0x173CEE jsr $6d96 */
    push_long(m, r, 0x000173F4u);                        /* 0x173CF4 jsr $622c */
    h_00622C(m, r);
    push_long(m, r, 0x000173D00u);                       /* 0x173CFA jsr $17267e(pc) */
    Ea_17267E(m, r);

    push_word(m, r, 5u);                                 /* 0x173CFE move.w #5,-(a7) */
    a0 = r->d[4];                                        /* 0x173D02 movea.l d4,a0 */
    r->a[0] = a0;
    push_long(m, r, a0 + 0x9Cu);                         /* 0x173D04 pea.l $9c(a0) */
    push_long(m, r, 0x00174C7Au);                        /* 0x173D08 pea.l $174c7a */
    push_long(m, r, 0x00017310u);                        /* 0x173D0E jsr (a3) */
    Ea_0069F4(m, r);
    r->a[7] += 0xAu;                                     /* 0x173D10 lea.l $a(a7),a7 */

    /* 0x173D14 bra.w 0x173fc0: the capture stops here, mid-frame */
    return 0;
}
