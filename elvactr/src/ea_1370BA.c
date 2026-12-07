/* ROM 0x1370BA: rebuild the "MISSION 1 / RED AFTER IMAGE" panel: clear seven
 * gfx strips (0x6204F0, the four 0x62B0xx blocks, 0x626030, 0x626230), arm the
 * 0x66-paced sound cue through 0x132BDA, advance the A4 motion block
 * (0x13724A..0x1372E0), then re-emit the panel's display list: two centred
 * text runs (0x137F66/0x12C348), the four corner tiles of 0x13807A and the
 * icon of 0x138176, and load the next gfx strip row in 0x137FCA. */
#include "ea_auto.h"

/* ---- 0x132902: blit one strip -----------------------------------------
 * Copies `cols` longs per row from the source block into gfx RAM with the EOR
 * mask (d6 & 0x1FF) << 16, `rows` rows, row stride D3 and column step D2. The
 * 0x13295A table picks D2/D3 and the A1 row base from d5{0:2}; every call here
 * enters with the word type in D6 and d5 cleared, so the index is always 0.
 * The epilogue's movem omits D7, which is left clobbered. */
static uint16_t h_132902(const f3mem_t *m, uint32_t src, uint32_t dst,
                         uint16_t xbase, uint16_t type, uint16_t flags)
{
    uint32_t a0 = src, a1 = dst;
    uint32_t d0, d1, d4, d5, d6, d7;
    const uint16_t d2 = 0x0004u, d3 = 0x0100u;

    d6 = type;                                       /* 0x132912 */
    d0 = rd16(m, a0);                                /* 0x13291A (a0)+,d0 */
    a0 += 2u;
    d1 = rd16(m, a0);                                /* 0x13291C (a0)+,d1 */
    a0 += 2u;
    d0 = (uint16_t)(d0 - 1u);                        /* 0x13291E subq.w #1,d0 */
    d1 = (uint16_t)(d1 - 1u);                        /* 0x132920 subq.w #1,d1 */
    d5 = (uint32_t)flags << 16;                      /* 0x132916 move.l $14(a6),d5 + 0x132922 clr.w d5 */
    d5 = (d5 & ~0x01FF0000u) | ((d6 & 0x01FFu) << 16); /* 0x132932 bfins d6,d5{7:9} */

    d7 = (uint16_t)xbase;                            /* 0x132936 movea.w $10(a6),a2 */
    do {
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)xbase;   /* 0x13293A move.w a2,d7 */
        d4 = d1;                                     /* 0x13293C move.w d1,d4 */
        do {
            d6 = rd32(m, a0);                        /* 0x13293E move.l (a0)+,d6 */
            a0 += 4u;
            d6 ^= d5;                                /* 0x132940 eor.l d5,d6 */
            wr32(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d7, d6); /* 0x132942 */
            d7 = (d7 & 0xFFFF0000u) |
                 (uint16_t)((uint16_t)d7 + d2);      /* 0x132946 add.w d2,d7 */
            d4 = (d4 & 0xFFFF0000u) | (uint16_t)((uint16_t)d4 - 1u);
        } while ((uint16_t)d4 != 0xFFFFu);           /* 0x132948 dbra d4 */
        xbase = (uint16_t)(xbase + d3);              /* 0x13294C adda.w d3,a2 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u);
    } while ((uint16_t)d0 != 0xFFFFu);               /* 0x13294E dbra d0 */

    return (uint16_t)d7;                             /* D7 is not restored */
}

/* 0x132902 call: (src.l, dst.l, xbase.w, type.w, flags.w); only D7 survives. */
static void call_132902(const f3mem_t *m, f3regs_t *r, uint32_t src, uint32_t dst,
                        uint16_t xbase, uint16_t type, uint16_t flags)
{
    uint16_t d7 = h_132902(m, src, dst, xbase, type, flags);

    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
}

/* ---- 0x3706: pitch ramp for the queued cue ---------------------------- */
static uint16_t h_3706(const f3mem_t *m, uint32_t a5)
{
    uint32_t d0 = rd16(m, a5 - 0x7F2Au);             /* 0x370A moveq #0 + 0x370C */
    uint16_t v, add = rd16(m, a5 - 0x7E1Au);

    if (rd16(m, a5 - 0x7E1Cu) != 0u) {               /* 0x3710 tst.w / beq 0x3728 */
        d0 = (uint16_t)(d0 - 0x0020u);               /* 0x3716 subi.w #$20,d0 */
        if ((int16_t)d0 >= 0)                        /* 0x371A bge 0x373C */
            d0 = add;                                /* 0x373C move.w -$7e1a(a5),d0 */
        else {
            v = (uint16_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)add);
            v = (uint16_t)((int16_t)v >> 8);         /* 0x3720 asr.w #8,d0 */
            d0 = (uint16_t)(v + add);                /* 0x3722 add.w -$7e1a(a5),d0 */
        }
    } else {
        d0 = (uint16_t)(d0 - 0x0020u);               /* 0x3728 subi.w #$20,d0 */
        if ((int16_t)d0 <= 0)                        /* 0x372C ble 0x373C */
            d0 = add;
        else {
            v = (uint16_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)add);
            v = (uint16_t)((int16_t)v >> 8);         /* 0x3732 asr.w #8,d0 */
            v = (uint16_t)(0u - v);                  /* 0x3734 neg.w d0 */
            d0 = (uint16_t)(v + add);                /* 0x3736 add.w -$7e1a(a5),d0 */
        }
    }
    d0 = (d0 & 0xFFFFFF00u) | ((uint8_t)d0 & 0x7Fu);  /* 0x3740 andi.b #$7f,d0 */
    wr8(m, a5 - 0x7E18u, (uint8_t)d0);               /* 0x3744 move.b d0,-$7e18(a5) */
    return (uint16_t)d0;                             /* 0x3748 movem.l (a7)+,d0 */
}

/* ---- 0x2E8C: copy the staged command bytes into DPRAM ----------------- */
static uint32_t h_2E8C(const f3mem_t *m, uint32_t a5, uint32_t a1, uint32_t d1)
{
    uint32_t a2 = a5 - 0x7E2Cu;
    uint32_t d0 = rd8(m, a2);                        /* 0x2E90 moveq #0 + move.b (a2)+ */

    a2 += 1u;
    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1, (uint8_t)d0);
    d0 = (uint16_t)(d0 - 1u);                        /* 0x2E98 subq.w #1,d0 */
    for (;;) {
        d1 = (uint16_t)(d1 + 1u);                     /* 0x2EA0 addq.w #1,d1 */
        d1 = d1 & 0x03FFu;                            /* 0x2EA2 andi.w #$3ff,d1 */
        if ((uint16_t)d0 == 0xFFFFu)                  /* 0x2EA6 dbra d0 */
            break;
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1, rd8(m, a2));
        a2 += 1u;
        d0 = (uint16_t)(d0 - 1u);
    }
    return d1;
}

/* ---- 0x342E: queue the engine cue, gated by the per-object slot map --- */
static void h_342E(const f3mem_t *m, uint32_t a5, uint16_t arg0, uint16_t arg1,
                   uint16_t arg2, uint16_t arg3, uint16_t arg4, uint16_t arg5)
{
    uint32_t a0, d0, d1;
    uint8_t slot;

    d0 = arg2;                                       /* 0x3432 move.w $18(a7),d0 */
    a0 = rd32(m, a5 - 0x7EB4u);                      /* 0x3436 movea.l -$7eb4(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u); /* 0x343A */
    a0 += 1u;                                        /* 0x343E adda.w #$1,a0 */
    d0 = (uint32_t)rd8(m, a0);                       /* 0x3442 moveq #0 + move.b (a0),d0 */
    d0 = (uint16_t)(d0 - 1u);                        /* 0x3446 subi.w #$1,d0 */
    d0 = (uint16_t)((uint16_t)d0 << 3);              /* 0x344A asl.w #$3,d0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 + rd8(m, a0 + 2u)); /* 0x344C */
    slot = rd8(m, a5 + 0x9E8Fu + (uint32_t)(int32_t)(int16_t)(uint16_t)d0); /* 0x3450 */
    if (slot == 0u)                                  /* 0x3456 beq 0x349A */
        return;
    if (slot != rd8(m, a0 + 5u))                     /* 0x3458 cmp.b $5(a0),d0 / bne */
        return;
    d1 = rd16(m, 0xC00480u) >> 1;                    /* 0x3464 move.w $480(a1),d1 */
    wr16(m, a5 - 0x7E1Cu, 0xFFFFu);                  /* 0x346A move.w #$ffff,-$7e1c(a5) */
    wr16(m, a5 - 0x7E1Au, 0u);                       /* 0x3470 clr.w -$7e1a(a5) */
    wr8(m, a5 - 0x7E19u, (uint8_t)(arg1 >> 8));      /* 0x3474 move.b $1b(a7),-$7e19(a5) */
    (void)h_3706(m, a5);                             /* 0x347A bsr 0x3706 */
    wr16(m, a5 - 0x7E2Cu, 0x058Au);                  /* 0x347E lea + move.w #$58a,(a2)+ */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));                /* 0x3486 move.b (a0),(a2)+ */
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));           /* 0x3488 move.b $2(a0),(a2)+ */
    wr8(m, a5 - 0x7E28u, rd8(m, a5 - 0x7E18u));      /* 0x348C move.b -$7e18(a5),(a2)+ */
    d1 = h_2E8C(m, a5, 0xC00000u, d1);               /* 0x3490 bsr 0x2E8C */
    d1 = (uint16_t)(d1 + d1);                        /* 0x3494 add.w d1,d1 */
    wr16(m, 0xC00480u, (uint16_t)d1);                /* 0x3496 move.w d1,$480(a1) */
    (void)arg0; (void)arg3; (void)arg4; (void)arg5;
}

/* ---- 0x132BDA: arm the 0x66-paced cue and its ramp rate --------------- */
static void h_132BDA(const f3mem_t *m, uint32_t a5, uint16_t d0, uint16_t d1,
                     uint16_t d2, uint16_t d3, uint16_t d4)
{
    int32_t dividend, divisor;
    uint32_t q, d3_hi;

    if (rd16(m, a5 + 0x3612u) != 0u)                 /* 0x132BE2 tst.w / bne 0x132C40 */
        return;
    wr16(m, a5 + 0x3612u, d0);                       /* 0x132BFE move.w d0,$3612(a5) */
    wr16(m, a5 + 0x3614u, d0);                       /* 0x132C02 move.w d0,$3614(a5) */
    h_342E(m, a5, d0, d2, d1, d2, d3, d4);           /* 0x132C06..0x132C0E jsr 0x342E */
    wr16(m, a5 + 0x3616u, d1);                       /* 0x132C1A move.w d1,$3616(a5) */
    if (d1 == 0u)                                    /* 0x132C1E bne 0x132C24 */
        d1 = 1u;                                     /* 0x132C22 moveq #$1,d1 */
    wr16(m, a5 + 0x361Au, d2);                       /* 0x132C24 move.w d2,$361a(a5) */
    wr16(m, a5 + 0x3618u, d3);                       /* 0x132C28 move.w d3,$3618(a5) */
    wr16(m, a5 + 0x3622u, d4);                       /* 0x132C2C move.w d4,$3622(a5) */
    /* 0x132C30 sub.w d2,d3 ; swap d3 ; clr.w d3 : (d3-d2) into the high word */
    d3_hi = (uint32_t)(uint16_t)(d3 - d2) << 16;
    /* 0x132C36 ext.l d1 ; 0x132C38 divs.l d1,d3 ; 0x132C3C move.l d3,$361e(a5) */
    dividend = (int32_t)d3_hi;
    divisor = (int32_t)(int16_t)d1;
    if (divisor != 0) {
        q = (uint32_t)(int32_t)((dividend < 0 ? -((-dividend) / divisor) : dividend / divisor));
        if (dividend != INT32_MIN || divisor != -1)
            wr32(m, a5 + 0x361Eu, q);
    }
}

/* ---- display-list emitter shared by the panel's tile entries ----------- */
/* 18-byte entry built backwards from the cursor: long tag, w0, w1, x, y, w2, 0, 0 */
static uint32_t emit_entry(const f3mem_t *m, uint32_t cnt_addr, uint32_t cur_addr,
                           uint32_t tag, uint16_t w0, uint16_t w1, uint16_t x,
                           uint16_t y, uint16_t w2)
{
    uint32_t a0;

    if (rd16(m, cnt_addr) == 0u)                     /* tst.w / beq */
        return rd32(m, cur_addr);
    wr16(m, cnt_addr, (uint16_t)(rd16(m, cnt_addr) - 1u));
    a0 = rd32(m, cur_addr);
    a0 -= 2u; wr16(m, a0, 0u);
    a0 -= 2u; wr16(m, a0, 0u);
    a0 -= 2u; wr16(m, a0, w2);
    a0 -= 2u; wr16(m, a0, y);
    a0 -= 2u; wr16(m, a0, x);
    a0 -= 2u; wr16(m, a0, w1);
    a0 -= 2u; wr16(m, a0, w0);
    a0 -= 4u; wr32(m, a0, tag);
    wr32(m, cur_addr, a0);
    return a0;
}

/* ---- text engine -------------------------------------------------------
 * 0x12C40A draws one 16-byte glyph record per character, emitting an 18-byte
 * display entry each; 0x12C48C measures the run and shifts its x origin before
 * falling into 0x12C40A. Both read the caller frame's x from a6+0xC. */
static uint16_t text_draw(const f3mem_t *m, uint32_t a5, uint32_t str, uint16_t x,
                          uint16_t y, uint16_t w10, uint16_t w12, uint16_t w14,
                          uint16_t w16)
{
    uint32_t a1 = str, a2, d0 = x, d4, d2;
    uint32_t cnt = a5 + 0x1CF0u + (uint32_t)(w16 & 7u) * 2u;
    uint32_t cur = a5 + 0x1D00u + (uint32_t)(w16 & 7u) * 4u;
    int16_t c;

    d2 = (uint16_t)(~(uint16_t)w12 & 0x00FFu);       /* 0x12C416 move.w $12(a6),d2 */
    d2 = (uint16_t)(d2 + 1u);                        /* 0x12C41A..0x12C420 */
    for (;;) {
        c = (int8_t)rd8(m, a1);                      /* 0x12C422 move.b (a1)+,d4 */
        a1 += 1u;
        if (c == 0)                                  /* 0x12C424 beq 0x12C48A */
            break;
        a2 = 0x0012C4EEu + (uint32_t)(int16_t)(uint16_t)(((uint16_t)c - 0x20u) << 4);
        d4 = (uint32_t)(int32_t)(int16_t)rd16(m, a2 + 0x04u);          /* 0x12C434 */
        d4 = (uint32_t)((int32_t)d4 * (int32_t)(int16_t)d2);           /* 0x12C438 */
        d4 = (uint32_t)((int32_t)d4 >> 8);                             /* 0x12C43A */
        d4 = (d4 & 0xFFFF0000u) | (uint16_t)((uint16_t)d4 + (uint16_t)d0); /* 0x12C43C */
        /* 0x12C43E..0x12C476: one 18-byte display entry */
        if (rd16(m, cnt) != 0u) {                    /* 0x12C44E tst.w / beq 0x12C47A */
            uint32_t a3;

            wr16(m, cnt, (uint16_t)(rd16(m, cnt) - 1u));   /* 0x12C452 */
            a3 = rd32(m, cur);
            a3 -= 2u; wr16(m, a3, 0u);               /* 0x12C460 */
            a3 -= 2u; wr16(m, a3, 0u);               /* 0x12C462 */
            a3 -= 2u; wr16(m, a3, w10);              /* 0x12C464 $10(a6) */
            a3 -= 2u; wr16(m, a3, y);                /* 0x12C468 move.w d1 */
            a3 -= 2u; wr16(m, a3, (uint16_t)d4);     /* 0x12C46A move.w d4 */
            a3 -= 2u; wr16(m, a3, w12);              /* 0x12C46C $12(a6) */
            a3 -= 2u; wr16(m, a3, w14);              /* 0x12C470 $14(a6) */
            a3 -= 4u; wr32(m, a3, rd32(m, a2));      /* 0x12C474 move.l (a2) */
            wr32(m, cur, a3);                        /* 0x12C476 move.l a3,(d6.l) */
        }
        /* 0x12C47A: advance the run origin through the swap/add/swap trick */
        d4 = (uint32_t)(int32_t)(int16_t)rd16(m, a2 + 0x08u);
        d4 = (uint32_t)((int32_t)d4 * (int32_t)(int16_t)d2);           /* 0x12C47E */
        d4 = d4 << 8;                                                  /* 0x12C480 */
        d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x12C482 swap */
        d0 += d4;                                                      /* 0x12C484 */
        d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x12C486 swap */
    }
    return (uint16_t)d0;
}

/* 0x12C48C: measure the run (sum of the glyph advances), then draw it. */
static uint16_t text_measure_draw(const f3mem_t *m, uint32_t a5, uint32_t str,
                                  uint16_t x, uint16_t y, uint16_t w10,
                                  uint16_t w12, uint16_t w14, uint16_t w16)
{
    uint32_t a2 = str, d0 = 0u, d1, prod;
    int16_t c, idx;

    for (;;) {
        c = (int8_t)rd8(m, a2);                      /* 0x12C490 move.b (a2)+,d1 */
        a2 += 1u;
        if (c == 0)                                  /* 0x12C492 beq 0x12C4A4 */
            break;
        idx = (int16_t)(int16_t)((((uint16_t)c - 0x20u) << 4)); /* ext/subi/lsl */
        d0 = (d0 & 0xFFFF0000u) |
             (uint16_t)((uint16_t)d0 + rd16(m, 0x0012C4EEu +
                                            (uint32_t)(int16_t)idx + 8u)); /* 0x12C49E */
    }
    d1 = (uint16_t)(~(uint16_t)w12 & 0x00FFu);       /* 0x12C4A4 move.w $12(a6),d1 */
    d1 = (uint16_t)(d1 + 1u);                        /* 0x12C4A8..0x12C4AE */
    prod = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)d1); /* 0x12C4B0 muls.w */
    prod = (uint32_t)((int32_t)prod >> 8);           /* 0x12C4B2 asr.l #8 */
    prod = (uint32_t)((int32_t)prod >> 1);           /* 0x12C4B4 asr.l #1 */
    x = (uint16_t)(x - (uint16_t)prod);              /* 0x12C4B6 sub.w d0,$c(a6) */
    return text_draw(m, a5, str, x, y, w10, w12, w14, w16); /* 0x12C4BA bra 0x12C40A */
}

/* 0x12C348: dispatch on (last word & 0xF) through the 0x12C38A fn table. */
static void h_12C348(const f3mem_t *m, uint32_t a5, uint32_t str, uint16_t x,
                     uint16_t y, uint16_t w10, uint16_t w12, uint16_t w14,
                     uint16_t w16, uint16_t w18)
{
    static const uint8_t fn[16] = { 0, 1, 2, 0, 1, 2, 0, 1, 2, 3, 3, 3, 3, 3, 3, 3 };
    unsigned idx;

    if (str == 0u)                                   /* 0x12C350 tst.l $8(a6) / beq */
        return;
    idx = (unsigned)(w18 & 0x000Fu);                 /* 0x12C35C / 0x12C360 */
    switch (fn[idx]) {
    case 3:                                          /* table entry 0: no handler */
        return;
    case 0:                                          /* 0x12C40A */
        (void)text_draw(m, a5, str, x, y, w10, w12, w14, w16);
        return;
    case 1:                                          /* 0x12C48C -> 0x12C40A */
        (void)text_measure_draw(m, a5, str, x, y, w10, w12, w14, w16);
        return;
    default:                                         /* 0x12C4BE: not used here */
        (void)text_measure_draw(m, a5, str, x, y, w10, w12, w14, w16);
        return;
    }
}

/* ---- 0x137F66: the panel's two centred text runs ---------------------- */
static void h_137F66(const f3mem_t *m, uint32_t a5)
{
    if (rd16(m, a5 + 0x34FEu) != 0u)                 /* 0x137F66 tst.w / beq 0x137F70 */
        return;
    /* 0x137F70..0x137F92: "MISSION 1" at (0xA0, 0x40), 0x80 tile base */
    h_12C348(m, a5, 0x00138890u, 0x00A0u, 0x0040u, 0x001Cu, 0x0000u,
             0x0080u, 0x0000u, 0x0001u);
    /* 0x137F9C..0x137FBE: "RED AFTER IMAGE" at (0xA0, 0x60) */
    h_12C348(m, a5, 0x0013889Au, 0x00A0u, 0x0060u, 0x001Cu, 0x0000u,
             0x0000u, 0x0000u, 0x0001u);
}

/* ---- 0x137FCA: ramp the panel in and pull the next strip row ---------- */
static void h_137FCA(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a5)
{
    uint32_t d0, a0;
    uint16_t w, idx;
    int above = ((int16_t)rd16(m, a4 + 0x0Cu) > (int16_t)0xFF30); /* 0x137FCA cmpi.w */

    if (above) {                                     /* 0x137FD0 bgt 0x137FEC */
        d0 = 0xFFFC0000u;
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);   /* 0x137FF2 */
    } else if ((int32_t)rd32(m, a4 + 0x10u) < 0) {   /* 0x137FD4 tst.l / bpl 0x137FF6 */
        d0 = rd32(m, a4 + 0x10u);                    /* 0x137FDC move.l $10(a4),d0 */
        wr32(m, a4 + 0x10u, d0 + 0x000006F8u);       /* 0x137FE0 */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);   /* 0x137FF2 */
    }

    /* 0x137FF6 move.w $c(a4),d0 ; 0x137FFA move.w d0,-$7f06(a5) */
    d0 = (uint32_t)rd16(m, a4 + 0x0Cu);
    wr16(m, a5 - 0x7F06u, (uint16_t)d0);
    /* 0x137FFE cmpi.w #$0,d0 ; bgt 0x138010 */
    if ((int16_t)d0 <= 0) {
        /* 0x138006 move.w d0,d1 ; 0x138008 addi.w #$1c0,d1 ; 0x13800C */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 0x01C0u);
        wr16(m, a5 + 0x1C0Cu, (uint16_t)((uint16_t)d0 + 0x01C0u));
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
    /* 0x138010 cmp.w $2e(a4),d0 ; bgt.w 0x138064 */
    if ((int16_t)d0 > (int16_t)rd16(m, a4 + 0x2Eu))
        return;                                      /* rts at 0x138064 */
    idx = rd16(m, a4 + 0x2Cu);                       /* 0x138018 move.w $2c(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | idx;
    a0 = rd32(m, 0x00138066u + (uint32_t)(int32_t)(int16_t)idx * 4u); /* 0x13801C/0x138028 */
    if (a0 == 0u)                                    /* 0x138024 beq 0x138064 */
        return;
    r->a[0] = a0;                                    /* 0x138028 movea.l ...,a0 */
    w = rd16(m, a0);                                 /* 0x138030 move.w (a0),d0 */
    w = (uint16_t)(w << 4);                          /* 0x138032 lsl.w #$4,d0 */
    wr16(m, a4 + 0x2Eu, (uint16_t)(rd16(m, a4 + 0x2Eu) - w)); /* 0x138034 sub.w */
    w = rd16(m, a4 + 0x2Eu);                         /* 0x138038 move.w $2e(a4),d0 */
    w = (uint16_t)((int16_t)w >> 4);                 /* 0x13803C asr.w #$4,d0 */
    w = (uint16_t)(w & 0x001Fu);                     /* 0x13803E andi.w #$1f,d0 */
    w = (uint16_t)(w << 8);                          /* 0x138042 lsl.w #$8,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    call_132902(m, r, a0, 0x00612000u, w, 0x00E8u, 0x0200u); /* 0x138044..0x138056 */
    wr16(m, a4 + 0x2Cu, (uint16_t)(rd16(m, a4 + 0x2Cu) + 1u)); /* 0x138060 */
}

/* ---- 0x13807A: the four corner tiles -------------------------------- */
static void h_13807A(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a5)
{
    uint32_t d0, d1, d2, a1, a2, a0 = r->a[0];
    uint32_t cnt = a5 + 0x1CF0u, cur = a5 + 0x1D00u;

    if (rd16(m, a5 + 0x34FEu) != 0u)                 /* 0x13807A tst.w / beq 0x138084 */
        return;
    d0 = rd16(m, a4 + 0x14u);                        /* 0x13808C move.w $14(a4),d0 */
    d1 = rd16(m, a4 + 0x18u);                        /* 0x138090 move.w $18(a4),d1 */
    d0 = (uint16_t)(d0 - rd16(m, a4 + 0x08u));       /* 0x138094 sub.w $8(a4),d0 */
    d1 = (uint16_t)(d1 - rd16(m, a4 + 0x0Cu));       /* 0x138098 sub.w $c(a4),d1 */
    d2 = rd16(m, a4 + 0x26u);                        /* 0x13809C move.w $26(a4),d2 */
    d2 = (uint16_t)(d2 & 0x0002u);                   /* 0x1380A0 andi.w #$2,d2 */
    a1 = 0x00138166u + (uint32_t)(int32_t)(int16_t)d2 * 2u; /* 0x138084 + 0x1380A4 */
    a2 = 0x0013816Eu + (uint32_t)(int32_t)(int16_t)d2 * 2u; /* 0x138088 + 0x1380A8 */
    d0 = (uint16_t)(d0 + 0x00B0u);                   /* 0x1380AC addi.w #$b0,d0 */
    d1 = (uint16_t)(d1 + 0x0008u);                   /* 0x1380B0 addi.w #$8,d1 */
    d0 = (uint16_t)(d0 - 0x00F0u);                   /* 0x1380D8 addi.w #$ff10,d0 */
    d1 = (uint16_t)(d1 - 0x0008u);                   /* 0x1380DC addi.w #$fff8,d1 */
    d0 = (uint16_t)(d0 + 0x0070u);                   /* 0x138104 addi.w #$70,d0 */
    d1 = (uint16_t)(d1 + 0x0020u);                   /* 0x138108 addi.w #$20,d1 */
    d0 = (uint16_t)(d0 - 0x0030u);                   /* 0x138134 addi.w #$ffd0,d0 */
    d1 = (uint16_t)(d1 - 0x0020u);                   /* 0x138138 addi.w #$ffe0,d1 */
    /* the four emits run in ROM order: (a2), (a1), 0x4223A, 0x41EAA */
    {
        uint16_t base_d0 = rd16(m, a4 + 0x14u) - rd16(m, a4 + 0x08u);
        uint16_t base_d1 = rd16(m, a4 + 0x18u) - rd16(m, a4 + 0x0Cu);
        uint16_t cd0 = (uint16_t)(base_d0 + 0x00B0u);
        uint16_t cd1 = (uint16_t)(base_d1 + 0x0008u);

        a0 = emit_entry(m, cnt, cur, rd32(m, a2), 0u, 0u, cd0, cd1, 0x0080u); /* 0x1380B4 */
        cd0 = (uint16_t)(cd0 - 0x00F0u);
        cd1 = (uint16_t)(cd1 - 0x0008u);
        a0 = emit_entry(m, cnt, cur, rd32(m, a1), 0u, 0u, cd0, cd1, 0x0080u); /* 0x1380E0 */
        cd0 = (uint16_t)(cd0 + 0x0070u);
        cd1 = (uint16_t)(cd1 + 0x0020u);
        a0 = emit_entry(m, cnt, cur, 0x0004223Au, 0u, 0u, cd0, cd1, 0x0080u); /* 0x13810C */
        cd0 = (uint16_t)(cd0 - 0x0030u);
        cd1 = (uint16_t)(cd1 - 0x0020u);
        a0 = emit_entry(m, cnt, cur, 0x00041EAAu, 0u, 0u, cd0, cd1, 0x0080u); /* 0x13813C */
        d0 = cd0;
        d1 = cd1;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;   /* 0x138164 rts */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)d1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)d2;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
}

/* ---- 0x13836A: rotate the tile-pair selector ------------------------- */
static void h_13836A(const f3mem_t *m, uint32_t a4)
{
    wr16(m, a4 + 0x26u, (uint16_t)(rd16(m, a4 + 0x26u) + 1u)); /* 0x13836A addq.w */
    wr16(m, a4 + 0x26u, (uint16_t)(rd16(m, a4 + 0x26u) & 0x0003u)); /* 0x13836E andi.w */
}

/* ---- 0x138176: the panel icon --------------------------------------- */
static void h_138176(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a5)
{
    uint32_t d0, d1, a0, a1;
    uint16_t idx;

    if (rd16(m, a5 + 0x34FEu) != 0u)                 /* 0x138176 tst.w / beq 0x138180 */
        return;
    idx = rd16(m, a4 + 0x28u);                       /* 0x138180 move.w $28(a4),d0 */
    a0 = rd32(m, 0x001381C2u + (uint32_t)(int32_t)(int16_t)idx); /* 0x138184 movea.l */
    d0 = 0x0048u;                                    /* 0x13818C move.w #$48,d0 */
    d1 = 0xFE48u;                                    /* 0x138190 move.w #$fe48,d1 */
    d0 = (uint16_t)(d0 - rd16(m, a4 + 0x08u));       /* 0x138194 sub.w $8(a4),d0 */
    d1 = (uint16_t)(d1 - rd16(m, a4 + 0x0Cu));       /* 0x138198 sub.w $c(a4),d1 */
    if (rd16(m, a5 + 0x1CF8u) != 0u) {               /* 0x13819C tst.w / beq 0x1381C0 */
        wr16(m, a5 + 0x1CF8u, (uint16_t)(rd16(m, a5 + 0x1CF8u) - 1u)); /* 0x1381B8 */
        a1 = rd32(m, a5 + 0x1D10u);                  /* 0x1381A2 */
        a1 -= 2u; wr16(m, a1, 0u);                   /* 0x1381A6 */
        a1 -= 2u; wr16(m, a1, 0u);                   /* 0x1381A8 */
        a1 -= 2u; wr16(m, a1, 0x007Cu);              /* 0x1381AA */
        a1 -= 2u; wr16(m, a1, (uint16_t)d1);         /* 0x1381AE */
        a1 -= 2u; wr16(m, a1, (uint16_t)d0);         /* 0x1381B0 */
        a1 -= 2u; wr16(m, a1, 0u);                   /* 0x1381B2 */
        a1 -= 2u; wr16(m, a1, 0u);                   /* 0x1381B4 */
        a1 -= 4u; wr32(m, a1, a0);                   /* 0x1381B6 move.l a0,-(a1) */
        wr32(m, a5 + 0x1D10u, a1);                   /* 0x1381BC */
        r->a[1] = a1;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;   /* 0x1381C0 rts */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)d1;
    r->a[0] = a0;
}

/* one 0x132D2E-style strip fill: forwards when A5-0x7EC2 == 0, else backwards */
static void strip(const f3mem_t *m, uint32_t a5, uint32_t fwd, uint32_t back,
                  uint16_t value, uint32_t *d0p)
{
    uint32_t a0, d0 = 0u;

    if (rd16(m, a5 - 0x7EC2u) == 0u) {              /* tst.w / bne */
        a0 = fwd;
        do {
            wr16(m, a0, value);                     /* move.w d1,(a0)+ */
            a0 += 2u;
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u);
        } while ((uint16_t)d0 != 0xFFFFu);          /* dbra d0 */
    } else {
        a0 = back;
        do {
            a0 -= 2u;                               /* move.w d1,-(a0) */
            wr16(m, a0, value);
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u);
        } while ((uint16_t)d0 != 0xFFFFu);
    }
    *d0p = d0;
}

int Ea_1370BA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    const uint32_t sp0 = r->a[7];
    uint32_t d0;
    uint16_t w;

    /* 0x1370BA..0x137212: seven strip fills, one word each */
    strip(m, a5, 0x006204F0u, 0x006204C0u, 0x1800u, &d0);  /* 0x1370BA */
    strip(m, a5, 0x0062B030u, 0x0062B1D0u, 0x7002u, &d0);  /* 0x1370EE */
    strip(m, a5, 0x0062B230u, 0x0062B3D0u, 0x700Cu, &d0);  /* 0x137122 */
    strip(m, a5, 0x0062B430u, 0x0062B5D0u, 0x7008u, &d0);  /* 0x137156 */
    strip(m, a5, 0x0062B630u, 0x0062B7D0u, 0x700Bu, &d0);  /* 0x13718A */
    strip(m, a5, 0x00626030u, 0x006261D0u, 0x0057u, &d0);  /* 0x1371BE */
    strip(m, a5, 0x00626230u, 0x006263D0u, 0xFFF7u, &d0);  /* 0x1371F2 */
    /* the last strip's dbf leaves A0 one word past the one it wrote */
    r->a[0] = (rd16(m, a5 - 0x7EC2u) == 0u) ? 0x00626232u : 0x006263CEu;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;      /* 0x13720A dbra leaves -1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFF7u;           /* 0x137212 move.w #$fff7,d1 */
    wr16(m, a4 + 0x04u, 0xFFF7u);                    /* 0x137226 move.w #$fff7,$4(a4) */

    /* 0x13722C..0x137246: cue 0x66 with args (0x1e, 0x10, 0x7f, 0x7f) */
    h_132BDA(m, a5, 0x0066u, 0x001Eu, 0x0010u, 0x007Fu, 0x007Fu);

    /* 0x13724A: blink counter; on expiry reload it and step the strip value */
    w = (uint16_t)(rd16(m, a4 + 0x00u) - 1u);        /* subq.w #$1,(a4) */
    wr16(m, a4 + 0x00u, w);
    if ((int16_t)w <= 0) {                           /* 0x13724C bgt 0x13728E */
        wr16(m, a4 + 0x00u, 0x0004u);                /* 0x137250 */
        w = (uint16_t)(rd16(m, a4 + 0x04u) - 0x10FFu); /* 0x137254 subi.w #$10ff */
        wr16(m, a4 + 0x04u, w);
        d0 = rd16(m, a4 + 0x04u);                    /* 0x13725A move.w $4(a4),d0 */
        d0 = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
        if (rd16(m, a5 - 0x7EC2u) == 0u) {           /* 0x13725E tst.w / bne */
            uint32_t a0 = 0x00626230u;
            wr16(m, a0, (uint16_t)d0);               /* 0x137272 dbra d1 (one pass) */
            a0 += 2u;
            r->a[0] = a0;                            /* 0x137274 dbra leaves A0 = 0x626232 */
        } else {
            uint32_t a0 = 0x006263D0u;
            a0 -= 2u;                                /* 0x137288 move.w d2,-(a0) */
            wr16(m, a0, (uint16_t)d0);
            r->a[0] = a0;
        }
        r->d[0] = d0;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu; /* 0x137274 dbra d1 leaves -1 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)d0;
    }

    /* 0x13728E bra 0x13729E */
    h_137FCA(m, r, a4, a5);                          /* 0x13729E */

    if ((int32_t)rd32(m, a4 + 0x20u) >= 0)           /* 0x1372A2 tst.l / bpl 0x1372E2 */
        goto path_2E2;

    if ((int32_t)rd32(m, a4 + 0x1Cu) < 0) {          /* 0x1372AA tst.l / bpl 0x1372C0 */
        d0 = rd32(m, a4 + 0x1Cu);                    /* 0x1372B0 move.l $1c(a4),d0 */
        wr32(m, a4 + 0x14u, rd32(m, a4 + 0x14u) + d0);           /* 0x1372B4 */
        wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + 0x00001000u);  /* 0x1372B8 */
    }
    d0 = rd32(m, a4 + 0x20u);                        /* 0x1372C0 move.l $20(a4),d0 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + d0);   /* 0x1372C4 add.l d0,$18(a4) */
    wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + 0x00001B10u);      /* 0x1372C8 */
    r->d[0] = d0;                                    /* 0x1372C0 move.l $20(a4),d0 */
    h_137F66(m, a5);                                 /* 0x1372D0 bsr $137f66 */
    push_long(m, r, 0x001372D8u);                    /* 0x1372D4 jsr $13807a */
    Ea_13807A(m, r);
    push_long(m, r, 0x001372DCu);                    /* 0x1372D8 jsr $13836a */
    Ea_13836A(m, r);
    push_long(m, r, 0x001372E0u);                    /* 0x1372DC jsr $138176 */
    Ea_138176(m, r);
    r->a[7] = sp0 + 4u;                              /* 0x1372E0 rts */
    return 0;

path_2E2:                                            /* 0x1372E2 */
    d0 = rd16(m, a4 + 0x24u);                        /* 0x1372E2 move.w $24(a4),d0 */
    wr16(m, a4 + 0x24u, (uint16_t)(rd16(m, a4 + 0x24u) + 0x0400u));   /* 0x1372E6 */
    d0 = (uint16_t)(d0 >> 8);                        /* 0x1372EC lsr.w #$8,d0 */
    d0 = (uint16_t)(int16_t)(int8_t)(uint8_t)d0;     /* 0x1372EE ext.w d0 */
    d0 = (uint16_t)((uint16_t)d0 + (uint16_t)d0);    /* 0x1372F0 add.w d0,d0 */
    d0 = (uint16_t)((uint16_t)d0 + (uint16_t)d0);    /* 0x1372F2 add.w d0,d0 */
    d0 = rd32(m, 0x001B54u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0); /* 0x1372F8 */
    d0 = d0 << 2;                                    /* 0x1372FC lsl.l #$2,d0 */
    d0 += 0xFE380000u;                               /* 0x1372FE addi.l #$fe380000 */
    wr32(m, a4 + 0x18u, d0);                         /* 0x137304 move.l d0,$18(a4) */
    r->d[0] = d0;
    h_137F66(m, a5);                                 /* 0x137308 bsr $137f66 */
    push_long(m, r, 0x00137310u);                    /* 0x13730C jsr $13807a */
    Ea_13807A(m, r);
    push_long(m, r, 0x00137314u);                    /* 0x137310 jsr $13836a */
    Ea_13836A(m, r);
    push_long(m, r, 0x00137318u);                    /* 0x137314 jsr $138176 */
    Ea_138176(m, r);
    r->a[7] = sp0 + 4u;                              /* 0x137318 rts */
    return 0;
}
