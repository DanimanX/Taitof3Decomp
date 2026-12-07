/* ROM 0x173284: the test-mode CONFIGURATION panel task body (the 0x174D50
 * table entry "  CONFIGURATION"). One call is one frame of the panel: it
 * clears the six playfield layers (0x006D96), maps the pad/EEPROM shadow at
 * 0x4001F0 into 0x4000CB..0x4000D6 (0x00622C), seeds the option state from
 * the pad bytes at 0x4001F0, copies the 288-byte glyph strip to 0x61E200
 * (0x17267E) and draws the panel label at 0x61C09C (0x0069F4).
 *
 * Translated here: 0x173284..0x173318 (prologue, the whole per-frame setup,
 * 0x173318 bra.w 0x173B5C and its `tst.b -8(a6)`). The capture stops at
 * 0x17331C, the 0x00150C frame yield that suspends the task, so everything
 * from the yield on (the 14-item 0x1733AA switch, the closing panel and the
 * final rts) runs in later frames and is outside this file. */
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

/* ROM 0x005C72: three EEPROM transactions through 0x005DC4 (a tail call that
 * returns via A6) and the 0x40-word bitmap they write at arg+0x80. */
static void h_005C72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, d2;

    push_movem(m, r, 0x4004u);                           /* 0x005C72 movem.l d2/a6,-(a7) */
    a0 = rd32(m, r->a[7] + 0xCu);                        /* 0x005C88 movea.l $c(a7) */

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
    r->a[7] += 4u;                                       /* 0x005CC2 rts */
}

/* ROM 0x00622C: map the pad/EEPROM shadow at 0x4001F0 into 0x4000CB..0x4000D6
 * and the level geometry at 0x40CEB4/B6. */
static void h_00622C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = 0x004001F0u, a3 = 0x0040013Eu, a4 = 0x0040CEB8u;
    uint32_t d0, d1;

    push_movem(m, r, 0x1C00u);                           /* 0x00622C movem.l a2-a4,-(a7) */
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[4] = a4;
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
    d0 = ~d0;                                            /* 0x006266 not.l */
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
    r->a[7] += 4u;                                       /* 0x006352 rts */
}

int Ea_173284(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = 0x004001F0u;
    uint32_t a6;
    uint16_t w;

    /* 0x173284 link.w a6,#-$18 ; 0x173288 movem.l d2-d7/a2-a4,-(a7) */
    push_long(m, r, r->a[6]);
    a6 = r->a[7];
    r->a[6] = a6;
    r->a[7] -= 0x18u;
    push_movem(m, r, 0x1CFCu);

    r->a[2] = a2;                                        /* 0x17328C movea.l #$4001f0 */
    r->a[4] = 0x000069F4u;                               /* 0x173292 movea.l #$69f4 */
    r->d[4] = 0x0061C000u;                               /* 0x173298 move.l #$61c000 */
    r->d[6] = 0x004000B8u;                               /* 0x17329E move.l #$4000b8 */
    r->d[7] = 0x00172602u;                               /* 0x1732A4 move.l #$172602 */
    r->d[0] = 0x0000000Eu;                               /* 0x1732AA moveq #$e,d0 */
    wr32(m, a6 - 0x14u, r->d[0]);                        /* 0x1732AC move.l d0,-$14(a6) */
    r->d[3] = 0u;                                        /* 0x1732B0 moveq #$0,d3 */
    wr32(m, a6 - 0x10u, 0u);                             /* 0x1732B2 clr.l -$10(a6) */
    wr32(m, a6 - 0x0Cu, 0u);                             /* 0x1732B6 clr.l -$c(a6) */
    wr8(m, a6 - 8u, 0u);                                 /* 0x1732BA clr.b -$8(a6) */

    push_long(m, r, 0x001732C4u);                        /* 0x1732BE jsr $6d96.l */
    Ea_006D96(m, r);
    push_long(m, r, 0x001732CAu);                        /* 0x1732C4 jsr $622c.l */
    h_00622C(m, r);

    r->a[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x004000D4u); /* 0x1732CA movea.w */
    wr32(m, a6 - 0x0Cu, r->a[0]);                        /* 0x1732D0 move.l a0,-$c(a6) */

    /* 0x1732D4..0x1732E0 / 0x1732E4..0x1732F0: the two pad bit-7 flags
     * (btst.b #7,$a(a2) ; sne.b ; neg.b -> 1 when the bit is set). */
    w = ((rd8(m, a2 + 0x0Au) & 0x80u) != 0u) ? 1u : 0u;
    r->d[0] = w;
    wr16(m, a6 - 6u, w);                                 /* 0x1732E0 move.w d0,-$6(a6) */
    w = ((rd8(m, a2 + 0x0Au) & 0x80u) != 0u) ? 1u : 0u;
    r->d[0] = w;
    wr16(m, a6 - 4u, w);                                 /* 0x1732F0 move.w d0,-$4(a6) */

    r->d[0] = bfx(m, a2 + 0x0Cu, 0, 4);                  /* 0x1732F4 bfextu */
    wr8(m, a6 - 2u, (uint8_t)r->d[0]);                   /* 0x1732FA move.b d0,-$2(a6) */

    push_long(m, r, 0x00173302u);                        /* 0x1732FE jsr $17267e(pc) */
    Ea_17267E(m, r);

    push_word(m, r, 5u);                                 /* 0x173302 move.w #$5,-(a7) */
    r->a[0] = r->d[4];                                   /* 0x173306 movea.l d4,a0 */
    push_long(m, r, r->a[0] + 0x9Cu);                    /* 0x173308 pea.l $9c(a0) */
    push_long(m, r, 0x00174ADEu);                        /* 0x17330C pea.l $174ade */
    push_long(m, r, 0x00173314u);                        /* 0x173312 jsr (a4) */
    Ea_0069F4(m, r);
    r->a[7] += 0xAu;                                     /* 0x173314 lea.l $a(a7),a7 */

    /* 0x173318 bra.w $173b5c ; 0x173b5c tst.b -8(a6) ; 0x173b60 beq $17331c
     * -- the capture's post state is at 0x17331c, the 0x150c frame yield. */
    return 0;
}
