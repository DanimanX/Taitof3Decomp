/* ROM 0x1546D4: the idle/hold script of a scripted actor. Neither player being
 * live (bits 0/1 of A5-0x6105), it queues the actor through 0x1548CE and then
 * tail-jumps into its per-frame handler (0x3AA0 -> *(A4+0x14) -> *(A4+0x18) =
 * 0x3AAC, which refreshes the corner box, pushes a sprite record and re-arms
 * the object's driver at 0x3A7A). With a live player nearby (0x154842 ->
 * 0x14F494) it switches to script 0x154510 instead. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* 0x004856: copy the +0x70..+0x8A box to the sprite block at *(A4+4) and add
 * the +0x46/+0x4A origin. Entered by jsr, so it pops its own return address. */
static void h_4856(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0, d0, d1;

    d0 = rd32(m, a4 + 0x04u);                    /* 0x004856 move.l $4(a4),d0 */
    if (d0 == 0u) {                              /* 0x00485A beq.w $48F4 */
        r->d[0] = d0;
        r->a[7] += 4u;                           /* 0x0048F4 rts */
        return;
    }
    a0 = d0;                                     /* 0x00485E movea.l d0,a0 */

    if ((int16_t)rd16(m, a4 + 0x00ACu) != 0) {   /* 0x004860 tst.w $ac(a4) */
        wr16(m, a4 + 0x00A8u, rd16(m, a4 + 0x0088u)); /* 0x004876 */
        d0 = wset(d0, rd16(m, a4 + 0x0072u));    /* 0x00487C */
        d1 = wset(r->d[1], rd16(m, a4 + 0x007Cu)); /* 0x004880 */
    } else {
        wr16(m, a4 + 0x00A8u, rd16(m, a4 + 0x0086u)); /* 0x004866 */
        d0 = wset(d0, rd16(m, a4 + 0x0070u));    /* 0x00486C */
        d1 = wset(r->d[1], rd16(m, a4 + 0x007Au)); /* 0x004870 */
    }

    wr16(m, a0 + 0x0u, (uint16_t)d0);            /* 0x004884 move.w d0,(a0) */
    d0 = wset(d0, (uint16_t)(d0 + rd16(m, a4 + 0x0076u))); /* 0x004886/0x00488A */
    wr16(m, a0 + 0x2u, (uint16_t)d0);
    d0 = wset(d0, rd16(m, a4 + 0x0074u));        /* 0x00488E */
    wr16(m, a0 + 0x4u, (uint16_t)d0);            /* 0x004892 */
    d0 = wset(d0, (uint16_t)(d0 + rd16(m, a4 + 0x0078u))); /* 0x004896/0x00489A */
    wr16(m, a0 + 0x6u, (uint16_t)d0);
    wr16(m, a0 + 0x8u, (uint16_t)d1);            /* 0x00489E */
    d1 = wset(d1, (uint16_t)(d1 + rd16(m, a4 + 0x0080u))); /* 0x0048A2/0x0048A6 */
    wr16(m, a0 + 0xAu, (uint16_t)d1);
    d0 = wset(d0, rd16(m, a4 + 0x007Eu));        /* 0x0048AA */
    wr16(m, a0 + 0xCu, (uint16_t)d0);            /* 0x0048AE */
    d0 = wset(d0, (uint16_t)(d0 + rd16(m, a4 + 0x0082u))); /* 0x0048B2/0x0048B6 */
    wr16(m, a0 + 0xEu, (uint16_t)d0);
    wr16(m, a4 + 0x00AAu, rd16(m, a4 + 0x008Au)); /* 0x0048BA */

    d0 = wset(d0, (uint16_t)(rd16(m, a4 + 0x0046u) + rd16(m, a4 + 0x0052u)));
    d1 = wset(d1, (uint16_t)(rd16(m, a4 + 0x004Au) + rd16(m, a4 + 0x0054u)));
    wr16(m, a0 + 0x0u, (uint16_t)(rd16(m, a0 + 0x0u) + d0)); /* 0x0048D0 */
    wr16(m, a0 + 0x2u, (uint16_t)(rd16(m, a0 + 0x2u) + d0)); /* 0x0048D2 */
    wr16(m, a0 + 0x4u, (uint16_t)(rd16(m, a0 + 0x4u) + d1)); /* 0x0048D6 */
    wr16(m, a0 + 0x6u, (uint16_t)(rd16(m, a0 + 0x6u) + d1)); /* 0x0048DA */
    wr16(m, a0 + 0x8u, (uint16_t)(rd16(m, a0 + 0x8u) + d0)); /* 0x0048DE */
    wr16(m, a0 + 0xAu, (uint16_t)(rd16(m, a0 + 0xAu) + d0)); /* 0x0048E2 */
    wr16(m, a0 + 0xCu, (uint16_t)(rd16(m, a0 + 0xCu) + d1)); /* 0x0048E6 */
    wr16(m, a0 + 0xEu, (uint16_t)(rd16(m, a0 + 0xEu) + d1)); /* 0x0048EA */
    wr8(m, a0 + 0x13u, 1u);                      /* 0x0048EE move.b #1,$13(a0) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;                               /* 0x0048F4 rts */
}

/* cmp2.w bounds at addr: carry (bcs) means "outside". */
static int cmp2_out_w(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    return (int16_t)v < (int16_t)rd16(m, addr)
        || (int16_t)v > (int16_t)rd16(m, addr + 2u);
}

/* 0x14F494: is (x,y) inside the player box? The actor's own x/y must stand
 * inside the player record's +0x66/+0xBA window with an 8-pixel margin, the
 * map surface under (x,y) must not be below the record's +0x66, and the
 * resulting offset has to fall inside the pushed {lo,hi} bound pair.
 * Returns that offset (1 when it is exactly zero) or 0. */
static uint16_t h_14F494(const f3mem_t *m, f3regs_t *r, uint16_t x, uint16_t y,
                         uint32_t rec, uint16_t lo, uint16_t hi)
{
    uint16_t d0, d1, d2;

    d0 = y;                                         /* 0x14F498 move.w $12(a7),d0 */
    d2 = rd16(m, rec + 0x66u);                      /* 0x14F4A0 move.w $66(a1),d2 */
    d2 = (uint16_t)(d2 - 0u);                       /* 0x14F4A4 subi.w #$0,d2 */
    if ((int16_t)d0 > (int16_t)d2)                  /* 0x14F4A8 cmp.w d2,d0 / bgt */
        return 0;                                   /* 0x14F4E4 moveq #$0,d0 */
    d1 = d0;                                        /* 0x14F4AE move.w d0,d1 */
    r->d[0] = set_word(r->d[0], x);                 /* 0x14F4B0 move.w $10(a7),d0 */
    r->d[1] = set_word(r->d[1], d1);
    push_long(m, r, 0x0014F4BAu);                   /* 0x14F4B4 jsr $bd9f2 */
    (void)Ea_0BD9F2(m, r);
    d0 = (uint16_t)r->d[0];
    if ((int16_t)d2 > (int16_t)d0)                  /* 0x14F4BA cmp.w d0,d2 / bgt */
        return 0;
    d0 = (uint16_t)(rd16(m, rec + 0xBAu) + 8u);     /* 0x14F4C0 move.w $ba(a1),d0 */
    d0 = (uint16_t)(d0 - x);                        /* 0x14F4C6 sub.w $10(a7),d0 */
    d1 = d0;                                        /* 0x14F4CA move.w d0,d1 */
    if (d1 == 0u)                                   /* 0x14F4CC bne / 0x14F4D0 */
        d0 = 1u;
    if ((int16_t)d1 < (int16_t)lo || (int16_t)d1 > (int16_t)hi) /* 0x14F4D4 cmp2.w / bcs */
        return 0;
    return d0;
}

/* 0x154842: probe the actor against the player record in A0, mirrored bounds
 * depending on the actor's facing (A4+0xBA). */
static uint16_t h_154842(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint16_t x = rd16(m, a4 + 0x46u);         /* 0x154842 move.w $46(a4),d0 */
    const uint16_t y = rd16(m, a4 + 0x4Au);         /* 0x154846 move.w $4a(a4),d1 */
    const uint32_t rec = r->a[0];

    if (rd16(m, a4 + 0xBAu) != 0)                   /* 0x15484A tst.w $ba(a4) / bne */
        return h_14F494(m, r, x, y, rec, 0x0000u, 0x0080u); /* 0x15486C..0x15487A */
    return h_14F494(m, r, x, y, rec, 0xFF80u, 0x0000u);     /* 0x154852..0x154860 */
}

/* 0x000C58: append one 8-byte record {d1.w, a0.l, d0.w} to the table at
 * 0x416000 (word count at 0x417240, capped at 0x30) and flag 0x417242 = 2.
 * D0 = 0 on success, -1 when the table is full; D1/D2/A0/A2 are restored. */
static void h_0C58(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t d0v,
                   uint32_t d1v)
{
    uint16_t d2 = rd16(m, 0x00417240u);             /* 0x0C70 move.w $417240.l,d2 */
    uint32_t a2;

    if ((int16_t)d2 >= 0x30) {                      /* 0x0C76 cmpi.w #$30 / bge */
        r->d[0] = 0xFFFFFFFFu;                      /* 0x0CAC moveq #$ff,d0 */
        return;
    }
    a2 = 0x00416000u + (uint32_t)(uint16_t)(d2 << 3); /* 0x0C7C lsl.w #3 / 0x0C84 adda.w */
    wr16(m, a2, (uint16_t)d1v);                     /* 0x0C86 move.w d1,(a2) */
    wr32(m, a2 + 2u, a0);                           /* 0x0C88 move.l a0,$2(a2) */
    wr16(m, a2 + 6u, (uint16_t)d0v);                /* 0x0C8C move.w d0,$6(a2) */
    wr16(m, 0x00417242u, 2u);                       /* 0x0C90 move.w #$2,$417242.l */
    wr16(m, 0x00417240u, (uint16_t)(rd16(m, 0x00417240u) + 1u)); /* 0x0C98 */
    r->d[0] = 0u;                                   /* 0x0C9E moveq #$0,d0 */
}

/* 0x1548CE: queue the (0x1548EC, 0x51F8, 2) record. */
static void h_1548CE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 2u);                            /* 0x1548D4 move.l #$2,-(a7) */
    push_long(m, r, 0x000051F8u);                   /* 0x1548D4 move.l #$51f8,-(a7) */
    push_long(m, r, 0x001548ECu);                   /* 0x1548DA move.l #$1548ec,-(a7) */
    push_long(m, r, 0x001548E6u);                   /* 0x1548E0 jsr $c58 */
    h_0C58(m, r, 0x001548ECu, 0x000051F8u, 2u);
    r->a[7] += 12u;                                 /* 0x1548E6 lea.l $c(a7),a7 */
    r->a[7] += 4u;                                  /* 0x1548EA rts */
}

/* 0x14FCCA: count the "hold" timer A4+0x56 down while the object at A4+4 has a
 * non-zero word at +0x10. */
static void h_14FCCA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a0 = rd32(m, a4 + 4u);           /* 0x14FCCA movea.l $4(a4),a0 */

    if (rd16(m, a0 + 0x10u) == 0)                   /* 0x14FCCE tst.w $10(a0) / beq */
        return;
    wr16(m, a4 + 0x56u, (uint16_t)(rd16(m, a4 + 0x56u) - 1u)); /* 0x14FCD6 subq.w #1 */
}

/* 0x15039A: the map word at A5+0x4A68+depth is a 0xBBBB/0x0B0B marker. */
static uint16_t h_15039A(const f3mem_t *m, f3regs_t *r, uint16_t depth)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t w;

    if (rd16(m, a5 + 0x3790u) != 0)                 /* 0x15039A tst.w / bne */
        return 0x00FFu;                             /* 0x1503BE moveq #$ff,d0 */
    a0 = a5 + 0x4A68u;                              /* 0x1503A2 lea.l $4a68(a5),a0 */
    depth = (uint16_t)(depth - rd16(m, a5 + 0x1BC6u)); /* 0x1503A6 sub.w $1bc6(a5) */
    w = rd16(m, a0 + 2u * (uint32_t)(int32_t)(int16_t)depth); /* 0x1503AA */
    if (w == 0xBBBBu || w == 0x0B0Bu)               /* 0x1503AA / 0x1503B4 */
        return 0u;                                  /* 0x1503C2 moveq #$0,d0 */
    return 0x00FFu;
}

/* 0x15033C: add the depth table entry at 0x783C to the player record's +0x62. */
static void h_15033C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0 = rd32(m, a4 + 4u);                 /* 0x150340 movea.l $4(a4),a0 */
    uint32_t a1 = a5 - 0x842u;                      /* 0x150344 lea.l -$842(a5),a1 */
    uint32_t d1;
    uint16_t d0;

    if (!(rd8(m, a0 + 0x10u) & 0x20u)) {            /* 0x150348 btst.b #$5 / bne */
        if (rd8(m, a0 + 0x10u) & 0x08u)             /* 0x150350 btst.b #$3 / beq */
            a1 = a5 + 0x9Au;                        /* 0x150358 lea.l $9a(a5),a1 */
        d0 = rd16(m, a4 + 0x5Au);                   /* 0x150364 move.w $5a(a4),d0 */
        d0 = (uint16_t)(d0 - 0x0101u);              /* 0x150368 subi.w #$101,d0 */
        d1 = rd32(m, 0x0000783Cu                     /* 0x15036C move.l (a0,d0.w*4),d1 */
                  + 4u * (uint32_t)(int32_t)(int16_t)d0);
        d0 = rd16(m, a4 + 0x4Au);                   /* 0x150370 move.w $4a(a4),d0 */
        if (h_15039A(m, r, d0) != 0u)               /* 0x150378 bsr / 0x150380 beq */
            d1 = (d1 << 1);                         /* 0x150384 asl.l #$1,d1 */
        if (rd8(m, a0 + 0x10u) & 0x80u)             /* 0x150386 btst.b #$7 / beq */
            d1 = (d1 << 1);                         /* 0x15038E asl.l #$1,d1 */
        wr32(m, a1 + 0x62u, rd32(m, a1 + 0x62u) + d1); /* 0x150390 add.l d1,$62(a1) */
    }
    /* 0x150394 movem.l (a7)+,d0/a1 ; rts -- SP is untouched here */
}

/* 0x14F3F8: while the stage clock A5+0x1BAC is still low the actor's flash
 * bits (A4+0x5E bits 1 and 2) come on. */
static void h_14F3F8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0;

    if (rd8(m, a5 + 0x1BD9u) != 0)                  /* 0x14F3F8 tst.b / bne */
        return;
    d0 = (uint16_t)(rd16(m, a4 + 0xD2u) + 0x0200u); /* 0x14F400 addi.w #$200,d0 */
    if ((int16_t)d0 >= (int16_t)rd16(m, a5 + 0x1BACu)) /* 0x14F408 cmp.w / bge */
        return;
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) | 0x40u)); /* 0x14F410 bfset {1:1} */
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) | 0x20u)); /* 0x14F416 bfset {2:1} */
}

/* 0x14F392: the on-screen test -- bit 2 of A4+0x5E marks "visible", bit 1 the
 * opposite, from the box of the descriptor at A4+8 against A5+0x1BC4/0x1BC6. */
static void h_14F392(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0, d0;
    uint16_t d1;

    d0 = rd32(m, a4 + 8u);                          /* 0x14F392 move.l $8(a4),d0 */
    if ((int32_t)d0 <= 0)                           /* 0x14F396 ble.w */
        return;
    a0 = d0;                                        /* 0x14F39A movea.l d0,a0 */
    d0 = (uint16_t)(rd16(m, a4 + 0x4Au) - rd16(m, a5 + 0x1BC6u)); /* 0x14F39C..0x14F3A0 */
    d1 = (uint16_t)((uint16_t)(rd16(m, a0) + 1u) << 4); /* 0x14F3A4..0x14F3A8 */
    if ((int16_t)(uint16_t)d0 < (int16_t)0xFF18)    /* 0x14F3AA cmpi.w / blt.w */
        goto off_screen;
    d0 = (uint16_t)((uint16_t)d0 + d1);             /* 0x14F3B2 add.w d1,d0 */
    if ((int16_t)(uint16_t)d0 > 0x01D0)             /* 0x14F3B4 cmpi.w / bgt.w */
        goto off_screen;
    d0 = (uint16_t)(rd16(m, a4 + 0x46u) - rd16(m, a5 + 0x1BC4u)); /* 0x14F3BC..0x14F3C0 */
    d1 = (uint16_t)((uint16_t)(rd16(m, a0 + 2u) + 1u) << 3); /* 0x14F3C4..0x14F3CA */
    d0 = (uint16_t)((uint16_t)d0 - d1);             /* 0x14F3CC sub.w d1,d0 */
    if ((int16_t)(uint16_t)d0 < (int16_t)0xFF18)    /* 0x14F3CE cmpi.w / blt.w */
        goto off_screen;
    d0 = (uint16_t)((uint16_t)d0 + d1);             /* 0x14F3D6 add.w d1,d0 */
    d0 = (uint16_t)((uint16_t)d0 + d1);             /* 0x14F3D8 add.w d1,d0 */
    if ((int16_t)(uint16_t)d0 > 0x0228)             /* 0x14F3DA cmpi.w / bgt.w */
        goto off_screen;
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & (uint8_t)~0x40u)); /* 0x14F3E2 */
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) | 0x20u));          /* 0x14F3E8 */
    return;                                         /* 0x14F3EE bra.b */
off_screen:
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) | 0x40u)); /* 0x14F3F0 bfset {1:1} */
}

/* 0x14F2E0: the visibility/blink tick; the 0x14FA3C follow-up arm is not
 * translated (it needs the 0x14F41E / 0x15073C chain). */
static int h_14F2E0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint8_t f;

    h_14F392(m, r);
    h_14F3F8(m, r);
    f = rd8(m, a4 + 0x5Eu);
    if (!(f & 0x40u) || !(f & 0x20u))               /* 0x14F2E8 / 0x14F2F0 */
        return 0;                                   /* 0x14F314 rts */
    return -1;                                      /* 0x14F2FA bsr $14fa3c: not decompiled */
}

/* 0x3AAC: refresh the corner box at A4+0x98..0x9F, hand the sprite record to
 * the queue at A5+0x1CF0 (index A4+0x4E & 7), copy the box into the sprite
 * block and re-arm the object driver at 0x3A7A. */
static void h_3AAC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a1, a2, d0, d1, d2;
    uint16_t d2w, d3;

    wr16(m, a4 + 0xAEu, 0u);                        /* 0x3AAC clr.w $ae(a4) */
    if (rd16(m, a4 + 0xB2u) != 0)                   /* 0x3AB0 tst.w $b2(a4) / bne.w */
        goto arm;
    d0 = set_word(r->d[0], rd16(m, a4 + ((rd16(m, a4 + 0xACu) != 0) ? 0x72u : 0x70u)));
    wr16(m, a4 + 0x98u, (uint16_t)d0);              /* 0x3AC8 move.w d0,$98(a4) */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x76u)));
    wr16(m, a4 + 0x9Au, (uint16_t)d0);              /* 0x3AD0 move.w d0,$9a(a4) */
    d0 = set_word(d0, rd16(m, a4 + 0x74u));
    wr16(m, a4 + 0x9Eu, (uint16_t)d0);              /* 0x3AD8 move.w d0,$9e(a4) */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x78u)));
    wr16(m, a4 + 0x9Cu, (uint16_t)d0);              /* 0x3AE0 move.w d0,$9c(a4) */

    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x46u) + rd16(m, a4 + 0x52u)));
    d1 = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x4Au) + rd16(m, a4 + 0x54u)));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u))); /* 0x3AF4 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u))); /* 0x3AF8 */
    a1 = rd32(m, a4 + 8u);                          /* 0x3AFC movea.l $8(a4),a1 */
    d3 = (uint16_t)(rd16(m, a1) + 1u);              /* 0x3B00/0x3B08 */
    d2w = (uint16_t)(rd16(m, a1 + 2u) + 1u);        /* 0x3B02/0x3B06 */
    d2w = (uint16_t)(d2w << 4);                     /* 0x3B0A lsl.w #$4,d2 */
    d3 = (uint16_t)(d3 << 4);                       /* 0x3B0C lsl.w #$4,d3 */
    wr32(m, a5 - 0x60DEu, 0x00000140u);             /* 0x3B0E move.l #$140,-$60de(a5) */
    wr32(m, a5 - 0x60DAu, 0x000000E8u);             /* 0x3B16 move.l #$e8,-$60da(a5) */
    wr16(m, a5 - 0x60DEu, (uint16_t)(rd16(m, a5 - 0x60DEu) - d2w)); /* 0x3B1E */
    wr16(m, a5 - 0x60DAu, (uint16_t)(rd16(m, a5 - 0x60DAu) - d3));  /* 0x3B22 */
    wr16(m, a5 - 0x60DCu, (uint16_t)(rd16(m, a5 - 0x60DCu) + d2w)); /* 0x3B26 */
    wr16(m, a5 - 0x60D8u, (uint16_t)(rd16(m, a5 - 0x60D8u) + d3));  /* 0x3B2A */
    if (cmp2_out_w(m, a5 - 0x60DEu, (uint16_t)d0))  /* 0x3B2E cmp2.w / bcs */
        goto tail;
    if (cmp2_out_w(m, a5 - 0x60DAu, (uint16_t)d1))  /* 0x3B38 cmp2.w / bcs */
        goto tail;
    d2w = (uint16_t)(d2w + 1u);                     /* 0x3B42 addq.w #1,d2 */
    d3 = (uint16_t)(d3 + 1u);                       /* 0x3B44 addq.w #1,d3 */
    d2w = (uint16_t)(d2w >> 1);                     /* 0x3B46 lsr.w #$1,d2 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - d2w)); /* 0x3B48 sub.w d2,d0 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - d3));  /* 0x3B4A sub.w d3,d1 */
    d2w = (uint16_t)(rd16(m, a4 + 0x4Eu) & 0x0007u); /* 0x3B4C move.w $4e(a4),d2 */
    a2 = a5 + 0x1CF0u + 2u * (uint32_t)d2w;         /* 0x3B54/0x3B58 */
    if (rd16(m, a2) == 0)                           /* 0x3B5C tst.w / beq */
        goto tail;
    wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u));      /* 0x3B60 subq.w #1,(a2) */
    d2 = a5 + 0x1D00u + 4u * (uint32_t)d2w;         /* 0x3B62..0x3B66 */
    a2 = rd32(m, d2);                               /* 0x3B6C movea.l (a2),a2 */
    wr16(m, a2 -= 2u, rd16(m, a4 + 0xCEu));         /* 0x3B6E move.w $ce(a4),-(a2) */
    wr16(m, a2 -= 2u, rd16(m, a4 + 0xACu));         /* 0x3B72 */
    wr16(m, a2 -= 2u, rd16(m, a4 + 0x96u));         /* 0x3B76 */
    wr16(m, a2 -= 2u, (uint16_t)d1);                /* 0x3B7A move.w d1,-(a2) */
    wr16(m, a2 -= 2u, (uint16_t)d0);                /* 0x3B7C move.w d0,-(a2) */
    wr16(m, a2 -= 2u, rd16(m, a4 + 0xD0u));         /* 0x3B7E */
    wr16(m, a2 -= 2u, rd16(m, a4 + 0x84u));         /* 0x3B82 */
    wr32(m, a2 -= 4u, a1);                          /* 0x3B86 move.l a1,-(a2) */
    wr32(m, d2, a2);                                /* 0x3B88 move.l a2,(d2.l) */
tail:
    r->a[1] = a1;                                   /* A1 keeps the descriptor */
    push_long(m, r, 0x003B92u);                     /* 0x3B8C jsr $4856.l */
    h_4856(m, r);
arm:
    wr32(m, a4, 0x00003A7Au);                       /* 0x3A72 lea.l $3a7a(pc),a6 */
    r->a[6] = 0x00003A7Au;                          /* 0x3A76 move.l a6,(a4) */
}

int Ea_1546D4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t target;

    if (rd8(m, a5 - 0x6105u) & 0x01u) {             /* 0x1546D4 btst.b #$0 / beq */
        r->a[0] = a5 - 0x842u;                      /* 0x1546DC lea.l -$842(a5),a0 */
        push_long(m, r, 0x001546E4u);               /* 0x1546E0 bsr.w $154842 */
        if (h_154842(m, r) != 0u)                   /* 0x1546E4 tst.w d0 / bne.w */
            goto switch_script;                     /* 0x1546E6 bne.w $154708 */
    }
    if (rd8(m, a5 - 0x6105u) & 0x02u) {             /* 0x1546EA btst.b #$1 / beq */
        r->a[0] = a5 + 0x9Au;                       /* 0x1546F2 lea.l $9a(a5),a0 */
        push_long(m, r, 0x001546FAu);               /* 0x1546F6 bsr.w $154842 */
        if (h_154842(m, r) != 0u)                   /* 0x1546FA tst.w d0 / bne.w */
            goto switch_script;
    }
    push_long(m, r, 0x00154704u);                   /* 0x154700 bsr.w $1548ce */
    h_1548CE(m, r);
    goto dispatch;                                  /* 0x154704 bra.w $15471c */

switch_script:
    wr32(m, a4 + 0x1Cu, 0x00154510u);               /* 0x154708 move.l #$154510,$1c(a4) */
    r->a[0] = a4 + 0x34u;                           /* 0x154710 lea.l $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                   /* 0x154714 move.l a0,$20(a4) */
    wr16(m, a4 + 0x44u, 0u);                        /* 0x154718 clr.w $44(a4) */

dispatch:
    /* 0x15471C jmp $3aa0.l: 0x3AA0 jmp (*(A4+0x14)), which holds 0x3AA6 --
     * 0x3AA6 jmp (*(A4+0x18)) -- the actor's per-frame handler 0x154790. */
    target = rd32(m, a4 + 0x14u);
    for (unsigned hop = 0; hop < 4u && target == 0x00003AA6u; ++hop)
        target = rd32(m, a4 + 0x18u);
    if (target != 0x00154790u)
        return -1;                                  /* per-frame handler not decompiled */
    {
        /* 0x154790: the hold/attack timer tick, entered through the handler. */
        uint32_t a0;
        if (rd16(m, a4 + 0x96u) != 0              /* 0x154790 tst.w $96(a4) / beq */
            && (a0 = rd32(m, a4 + 4u)) != 0u      /* 0x154798 / 0x15479C */
            && rd16(m, a0 + 0x10u) != 0u) {       /* 0x1547A2 */
            if ((rd8(m, a0 + 0x10u) & 0x10u)      /* 0x1547AA btst.b #$4 / bne */
                || (rd8(m, a0 + 0x10u) & 0x40u)) { /* 0x1547B4 btst.b #$6 / bne */
                wr32(m, a4 + 0x1Cu, 0x00154598u); /* 0x1547C6 move.l #$154598,$1c(a4) */
                r->a[0] = a4 + 0x34u;             /* 0x1547CE */
                wr32(m, a4 + 0x20u, r->a[0]);     /* 0x1547D2 */
                wr16(m, a4 + 0x44u, 0u);          /* 0x1547D6 clr.w $44(a4) */
                wr16(m, a4 + 0x56u, 0u);          /* 0x1547DA move.w #$0,$56(a4) */
                goto done;                        /* 0x1547E2 bne.w $154828 */
            }
            wr16(m, a4 + 0x56u, (uint16_t)(rd16(m, a4 + 0x56u) - 1u)); /* 0x1547BE */
        }
        push_long(m, r, 0x001547ECu);             /* 0x1547E6 jsr $14fcca.l */
        h_14FCCA(m, r);
        if ((int16_t)rd16(m, a4 + 0x56u) <= 0) {  /* 0x1547EC tst.w / bgt.w */
            a0 = rd32(m, a4 + 4u);                /* 0x1547F4 movea.l $4(a4),a0 */
            if (rd16(m, a0 + 0x10u) & 0x0800u)    /* 0x1547F8/0x1547FC andi.w #$800 */
                wr16(m, a4 + 0xCCu, 1u);          /* 0x154802 move.w #$1,$cc(a4) */
            wr16(m, a4 + 0x54u, 4u);              /* 0x154808 move.w #$4,$54(a4) */
            push_long(m, r, 0x0015480Eu);         /* 0x15480E jsr $15033c.l */
            h_15033C(m, r);
            wr32(m, a4 + 0x1Cu, 0x0015454Au);     /* 0x154814 move.l #$15454a,$1c(a4) */
            r->a[0] = a4 + 0x34u;                 /* 0x15481C */
            wr32(m, a4 + 0x20u, r->a[0]);         /* 0x154820 */
            wr16(m, a4 + 0x44u, 0u);              /* 0x154824 clr.w $44(a4) */
        }
done:
        push_long(m, r, 0x0015482Eu);             /* 0x154828 jsr $14f2e0.l */
        if (h_14F2E0(m, r) < 0)
            return -1;
    }
    push_long(m, r, 0x00154832u);                   /* 0x15482E jmp $3aac.l */
    h_3AAC(m, r);
    /* 0x3AAC ends with bra.w $3a72, whose rts pops our caller's return address
     * (the tail jump pushed none of its own). */
    r->a[7] += 4u;
    return 0;
}
