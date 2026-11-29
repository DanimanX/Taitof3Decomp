/* ROM 0x0A34AC: the "SLOW LEVEL" page of the operator/test menu. It draws the
 * 12x4 box of the page, prints the "MIN-MAX" title inside it, clears the
 * A5-0x784A state long, turns the level word A5-0x784C into the bar length and
 * then enters the interactive loop that polls the pad and redraws the bar; the
 * loop yields with TRAP #5 every pass, so no caller ever returns inside a
 * frame and the captured pair (F3_INJECT_ABORT at the trap) ends here:
 *
 *   0A34AC  movem.l d0-d1/a0-a1,-(a7)
 *   0A34B0  a0 = *(A5-0x7820)                    ; 0x4007E0: {word x, word y}
 *   0A34B4  push a0, #6, #4, #0xC ; jsr 0xA30C0  ; 12x4 box, border tile base 6
 *   0A34CA  d0.w = x+1 ; d1.w = y+1
 *   0A34D4  movem.l d0-d1,-(a7)                  ; saved for the loop's D0/D1
 *   0A34D8  push #8
 *   0A34DC  d1.w <<= 7 ; d0.w += d0.w ; d0.w += d1.w ; ext.l d0
 *   0A34E4  d0 += 0x61C000                       ; text cell of the title line
 *   0A34EA  push d0 ; push #0xA35F8 ("MIN-MAX") ; jsr 0x69F4
 *   0A34FC  movem.l (a7)+,d0-d1
 *   0A3500  *(A5-0x784A) = 0                     ; 0x4007B6 (long)
 *   0A3508  d1.w = A5-0x784C ; neg.w ; lsr.w #1  ; bar length
 *   0A3510  trap #5                              ; <- the captured pair ends
 *
 * Everything after the trap (0x172602 pad repeat, 0x172698 bar, 0x6A1E value,
 * the bit-4/bit-5 exit tests and the 0x0A3174 erase) is unreachable in a
 * one-frame pair: the yield suspends the task past the frame and test_fn drops
 * pairs whose frame advanced. The captured registers are D0 = x+1 in the low
 * word (the high word survives from entry), D1 = (-level)>>1 in the low word,
 * A0 = the position pointer; A1 is untouched. */
#include "ea_auto.h"

/* ROM 0x0A30C0: draw the menu box at the {word x, word y} record whose
 * address is the 4th argument. arg1 = width in cells, arg2 = height in cells,
 * arg3 = border tile base (<<9); the interior rows are cleared and the border
 * cells are only written when their low byte is below 0x20, so existing glyph
 * text survives the redraw. Cell = 0x61C000 + 2*x + (y<<7), one word per cell.
 *
 *   0A30C0  movem.l d0-d5/a0-a1,-(a7)
 *   0A30D4  d0 = x ; d1 = y ; a0 = 0x61C000 + (d0+d0) + (d1<<7)
 *   0A30E6  d4 = arg3<<9
 *   0A30EE  d0 = (arg1-1)*2 ; d1 = (arg2-1)<<7
 *   0A3100  top/bottom rows, cells 1..arg1-2 (dbra arg1-3), skip low byte >= 0x20
 *   0A3122  rows 1..arg2-2 (dbra arg2-3): side tiles 3, interior cleared
 *   0A3142  corners 4 (bottom |0x8000) and 5 (bottom |0x8000) */
static void h_0A30C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];                     /* -> return address */
    uint16_t cols = rd16(m, sp + 4u);
    uint16_t rows = rd16(m, sp + 6u);
    uint16_t tile = (uint16_t)(rd16(m, sp + 8u) << 8);
    uint32_t a0 = rd32(m, sp + 10u);
    uint16_t x = rd16(m, a0);                  /* 0x0A30D4 move.w (a0)+,d0 */
    uint16_t y = rd16(m, a0 + 2u);             /* 0x0A30D6 move.w (a0)+,d1 */
    uint16_t dw, dh, d2, d3;
    uint32_t a1;

    tile = (uint16_t)(tile << 1);              /* 0x0A30E6/E8 lsl.w #8/#1 */
    a0 = 0x0061C000u + (uint32_t)(int32_t)(int16_t)(uint16_t)(x + x)  /* 0x0A30DE/E2 */
                     + (uint32_t)(int32_t)(int16_t)(uint16_t)(y << 7); /* 0x0A30E0/E4 */

    dw = (uint16_t)(cols - 1u);                /* 0x0A30EA/EE */
    dw = (uint16_t)(dw + dw);                  /* 0x0A30F2 add.w d0,d0 */
    dh = (uint16_t)((uint16_t)(rows - 1u) << 7); /* 0x0A30EC/F0/F4 */
    a1 = a0 + 2u;                              /* 0x0A30F6 */
    d2 = (uint16_t)(cols - 3u);                /* 0x0A30FA subq.w #3,d2 */
    tile = (uint16_t)((tile & 0xFF00u) | 0x0002u); /* 0x0A30FC move.b #$2,d4 */

    for (;;) {                                 /* 0x0A3100 top and bottom row */
        uint16_t d5 = rd16(m, a1);
        if ((int8_t)(d5 & 0xFFu) < 0x20)       /* 0x0A3102 cmpi.b #$20,d5 */
            wr16(m, a1, tile);                 /* 0x0A310A move.w d4,(a1) */
        wr16(m, a1 + (uint32_t)(int32_t)(int16_t)dh, tile); /* 0x0A310C */
        a1 += 2u;                              /* 0x0A3110 */
        if (--d2 == 0xFFFFu)                   /* 0x0A3114 dbra d2 */
            break;
    }

    a1 = a0 + 0x80u;                           /* 0x0A3118 lea $80(a0),a1 */
    d3 = (uint16_t)(rows - 3u);                /* 0x0A311C subq.w #3,d3 */
    tile = (uint16_t)((tile & 0xFF00u) | 0x0003u); /* 0x0A311E move.b #$3,d4 */

    for (;;) {                                 /* 0x0A3122 side rows 1..rows-2 */
        wr16(m, a1, tile);                     /* 0x0A3122 */
        wr16(m, a1 + (uint32_t)(int32_t)(int16_t)dw, tile); /* 0x0A3124 */
        d2 = 2u;                               /* 0x0A3128 move.w #2,d2 */
        do {
            wr16(m, a1 + (uint32_t)(int32_t)(int16_t)d2, 0u); /* 0x0A312C */
            d2 = (uint16_t)(d2 + 2u);          /* 0x0A3130 */
        } while ((int16_t)d2 < (int16_t)dw);   /* 0x0A3132 cmp.w d0,d2 ; blt */
        a1 += 0x80u;                           /* 0x0A3136 */
        if (--d3 == 0xFFFFu)                   /* 0x0A313A dbra d3 */
            break;
    }

    tile = (uint16_t)((tile & 0xFF00u) | 0x0004u); /* 0x0A313E move.b #$4,d4 */
    wr16(m, a0, tile);                         /* 0x0A3142 top-left */
    tile = (uint16_t)(tile | 0x8000u);         /* 0x0A3144 bset.b #$f,d4 */
    wr16(m, a0 + (uint32_t)(int32_t)(int16_t)dh, tile); /* 0x0A3148 bottom-left */
    tile = (uint16_t)(tile & 0x7FFFu);         /* 0x0A314C bclr.b #$f,d4 */
    a0 += (uint32_t)(int32_t)(int16_t)dw;      /* 0x0A3150 adda.w d0,a0 */
    tile = (uint16_t)((tile & 0xFF00u) | 0x0005u); /* 0x0A3152 move.b #$5,d4 */
    tile = (uint16_t)(tile & 0x7FFFu);         /* 0x0A3156 bclr.b #$f,d4 */
    if ((int8_t)(rd16(m, a0) & 0xFFu) < 0x20)  /* 0x0A315A cmpi.b #$20,d5 */
        wr16(m, a0, tile);                     /* 0x0A3164 top-right */
    tile = (uint16_t)(tile | 0x8000u);         /* 0x0A3166 bset.b #$f,d4 */
    wr16(m, a0 + (uint32_t)(int32_t)(int16_t)dh, tile); /* 0x0A316A bottom-right */

    r->a[7] += 4u;                             /* 0x0A3172 rts */
}

int Ea_0A34AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, d0, d1, movem_sp;
    uint16_t v;

    /* 0x0A34AC movem.l d0-d1/a0-a1,-(a7) */
    r->a[7] = sp - 16u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    /* 0x0A34B0 movea.l -$7820(a5),a0 ; the page's {word x, word y} record */
    a0 = rd32(m, a5 - 0x7820u);
    r->a[0] = a0;

    /* 0x0A34B4..0x0A34C2: box 12 wide, 4 high, tile base 6, at a0 */
    push_long(m, r, a0);
    push_word(m, r, 0x0006u);
    push_word(m, r, 0x0004u);
    push_word(m, r, 0x000Cu);
    push_long(m, r, 0x000A34C6u);
    h_0A30C0(m, r);                            /* 0x0A34C2 jsr $a30c0(pc) */
    r->a[7] += 0x0Au;                          /* 0x0A34C6 lea.l $a(a7),a7 */

    /* 0x0A34CA..0x0A34D2 */
    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a0) + 1u));
    d1 = set_word(r->d[1], (uint16_t)(rd16(m, a0 + 2u) + 1u));

    /* 0x0A34D4 movem.l d0-d1,-(a7) */
    r->a[7] -= 8u;
    movem_sp = r->a[7];
    wr32(m, movem_sp + 0u, d0);
    wr32(m, movem_sp + 4u, d1);

    /* 0x0A34D8 move.w #$8,-(a7) */
    push_word(m, r, 0x0008u);

    /* 0x0A34DC..0x0A34E4: d0 = 0x61C000 + 2*(x+1) + 128*(y+1) */
    d1 = set_word(d1, (uint16_t)((uint16_t)(d1 & 0xFFFFu) << 7));
    d0 = set_word(d0, (uint16_t)((uint16_t)(d0 & 0xFFFFu) + (uint16_t)(d0 & 0xFFFFu)));
    d0 = set_word(d0, (uint16_t)((uint16_t)(d0 & 0xFFFFu) + (uint16_t)(d1 & 0xFFFFu)));
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;   /* 0x0A34E2 ext.l d0 */
    d0 += 0x0061C000u;                               /* 0x0A34E4 addi.l #$61c000 */

    /* 0x0A34EA..0x0A34F2: 0x69F4(src 0x0A35F8 "MIN-MAX", dst d0, colour 8) */
    push_long(m, r, d0);
    push_long(m, r, 0x000A35F8u);
    push_long(m, r, 0x000A34F8u);
    (void)Ea_0069F4(m, r);
    /* 0x0A34F8 lea.l $a(a7),a7 : back to the 0x0A34D4 movem frame. A7 is
     * rebuilt from the known frame base because Ea_0069F4's UNLK emulation
     * loads SP from 0x006A1C's stack slot instead of a6+4. */
    r->a[7] = movem_sp;

    /* 0x0A34FC movem.l (a7)+,d0-d1 */
    r->d[0] = rd32(m, movem_sp + 0u);
    r->d[1] = rd32(m, movem_sp + 4u);
    r->a[7] = movem_sp + 8u;

    /* 0x0A3500 move.l #0,-$784a(a5) */
    wr32(m, a5 - 0x784Au, 0u);

    /* 0x0A3508..0x0A350E: bar length = (-level) >> 1 */
    v = rd16(m, a5 - 0x784Cu);
    v = (uint16_t)(0u - v);                    /* 0x0A350C neg.w d1 */
    v = (uint16_t)(v >> 1);                    /* 0x0A350E lsr.w #1,d1 */
    r->d[1] = set_word(r->d[1], v);

    /* 0x0A3510 trap #5 : the captured pair ends at the yield */
    return 0;
}
