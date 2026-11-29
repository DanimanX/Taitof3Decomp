/* ROM 0x0A398A: colour-select panel task of the in-game item window.  One pass
 * draws the 8x6 tile frame (base tile 6) around the {x,y} record at *(A5-0x7820)
 * and its label string 0x0A3294, then yields with TRAP #5 (0x0A39E6).  On every
 * later frame it blanks the cursor cell, moves the cursor with input bits 0/1
 * (clamped to 0..2), takes the palette long at 0x440000 + (index<<6) + (pal<<2),
 * rotates it by 8*(2-cursor), brightens its low colour byte through 0x172602,
 * stores it back and mirrors it at +0xF44, rebuilds the three 4-cell colour rows
 * through 0x172698 and prints the packed index at (x+2, y+4) through 0x006A1E.
 * It leaves through the rts at 0x0A3C12 once input bit 5 or bit 4 is set, after
 * blanking the 8x6 block through 0x0A3174.
 *
 * The routine spans frames, so it is translated as the three segments the
 * captures use (the entry PC picks one):
 *   0x0A398A -> 0x0A39E6  prologue, frame + label, reach the TRAP #5
 *   0x0A39E8 -> 0x0A39E6  one loop pass that ends by branching back to the TRAP
 *   0x0A39E8 -> 0x0A3C12  one loop pass that takes the rts path
 * The last one stops at the rts instruction itself (the capture's exit PC; the
 * movem.l at 0x0A3C0E has already restored D0-D3/A0-A2), so a[7] is left at the
 * rts and r->pc = 0x0A3C12.
 * The harness capture elvactr/work/ram/fn_0A398A is these three segment
 * captures (fn_0A398A_sgA/sgB/sgC) merged; the loop-back pass runs with input
 * bits 0+1 set, the rts pass with bits 0+4+5.
 *
 * 0x0A30C0 (frame), 0x172698 (cell run) and 0x0069F4 (label string) are static
 * helpers here: they are not translated yet, and Ea_0069F4 leaves A7 at the
 * stacked return address instead of popping it, which would corrupt ours. */
#include "ea_auto.h"

#define W(v)       ((uint16_t)((uint32_t)(v) & 0xFFFFu))
#define SETW(v, w) (((v) & 0xFFFF0000u) | (uint16_t)(w))
#define SXW(v)     ((int32_t)(int16_t)(uint16_t)(v))

static uint32_t h_ror32(uint32_t v, uint32_t n)
{
    n &= 31u;
    return n ? ((v >> n) | (v << (32u - n))) : v;
}

static uint32_t h_rol32(uint32_t v, uint32_t n)
{
    n &= 31u;
    return n ? ((v << n) | (v >> (32u - n))) : v;
}

/* ROM 0x0069F4: copy the NUL-terminated string at arg1 into the tile plane at
 * arg2, two bytes per character (attribute d7<<1, then the character), and
 * return the end pointer in D0.  D7/A0/A1/A6 are saved and restored; the rts
 * pops the return address, so A7 ends at entry SP + 4.
 *   args (after link): A6+8 = src long, A6+0xC = dst long, A6+0x10 = count word. */
static void h_69F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    uint32_t a0, a1, d0;
    uint16_t d7;

    wr32(m, a6, r->a[6]);                          /* 0x0069F4 link.w a6,#0 */
    r->a[7] = a6 - 12u;                            /* 0x0069F8 movem.l d7/a0-a1 */
    wr32(m, r->a[7] + 0u, r->d[7]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    wr32(m, r->a[7] + 8u, r->a[1]);

    a0 = rd32(m, a6 + 8u);                         /* 0x0069FC movea.l $8(a6),a0 */
    a1 = rd32(m, a6 + 12u);                        /* 0x006A00 movea.l $c(a6),a1 */
    d7 = rd16(m, a6 + 16u);                        /* 0x006A04 move.w $10(a6),d7 */
    d7 = (uint16_t)(d7 + d7);                      /* 0x006A08 add.w d7,d7 */

    for (;;) {
        d0 = rd8(m, a0);                           /* 0x006A0A move.b (a0)+,d0 */
        a0 += 1u;
        if (W(d0) == 0u)                           /* 0x006A0C beq */
            break;
        wr8(m, a1, (uint8_t)d7);                   /* 0x006A0E move.b d7,(a1)+ */
        a1 += 1u;
        wr8(m, a1, (uint8_t)d0);                   /* 0x006A10 move.b d0,(a1)+ */
        a1 += 1u;
    }

    r->d[0] = a1;                                  /* 0x006A14 move.l a1,d0 */
    r->d[7] = rd32(m, r->a[7] + 0u);               /* 0x006A16 movem.l (a7)+ */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[6] = rd32(m, a6);                         /* 0x006A1A unlk a6 */
    r->a[7] = sp + 4u;                             /* 0x006A1C rts */
}

/* ROM 0x0A30C0: draw a d2-wide by d3-high frame of tiles (base d4<<9) in the
 * 0x61C000 tile plane around the {x,y} word pair at a0.  Every register it
 * uses is pushed and popped; only plane words change.
 *   args (after the 32-byte movem): SP+4 = w, SP+6 = h, SP+8 = tile base,
 *   SP+0xA = record long. */
static void h_0A30C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0, a1;
    uint16_t d0, d1, d2, d3, d4, d5;

    r->a[7] = sp - 32u;                            /* 0x0A30C0 movem.l d0-d5/a0-a1 */
    wr32(m, r->a[7] + 0x00u, r->d[0]);
    wr32(m, r->a[7] + 0x04u, r->d[1]);
    wr32(m, r->a[7] + 0x08u, r->d[2]);
    wr32(m, r->a[7] + 0x0Cu, r->d[3]);
    wr32(m, r->a[7] + 0x10u, r->d[4]);
    wr32(m, r->a[7] + 0x14u, r->d[5]);
    wr32(m, r->a[7] + 0x18u, r->a[0]);
    wr32(m, r->a[7] + 0x1Cu, r->a[1]);

    d2 = rd16(m, sp + 4u);                         /* 0x0A30C4 move.w $24(a7),d2 */
    d3 = rd16(m, sp + 6u);                         /* 0x0A30C8 move.w $26(a7),d3 */
    d4 = rd16(m, sp + 8u);                         /* 0x0A30CC move.w $28(a7),d4 */
    a0 = rd32(m, sp + 10u);                        /* 0x0A30D0 movea.l $2a(a7),a0 */
    d0 = rd16(m, a0);                              /* 0x0A30D4 move.w (a0)+,d0 */
    a0 += 2u;
    d1 = rd16(m, a0);                              /* 0x0A30D6 move.w (a0)+,d1 */
    a0 += 2u;
    a0 = 0x0061C000u;                              /* 0x0A30D8 lea.l $61c000.l,a0 */
    d0 = (uint16_t)(d0 + d0);                      /* 0x0A30DE add.w d0,d0 */
    d1 = (uint16_t)(d1 << 7);                      /* 0x0A30E0 lsl.w #7,d1 */
    a0 += (uint32_t)SXW(d0);                       /* 0x0A30E2 adda.w d0,a0 */
    a0 += (uint32_t)SXW(d1);                       /* 0x0A30E4 adda.w d1,a0 */
    d4 = (uint16_t)(d4 << 8);                      /* 0x0A30E6 lsl.w #8,d4 */
    d4 = (uint16_t)(d4 << 1);                      /* 0x0A30E8 lsl.w #1,d4 */

    d0 = d2;                                       /* 0x0A30EA move.w d2,d0 */
    d1 = d3;                                       /* 0x0A30EC move.w d3,d1 */
    d0 = (uint16_t)(d0 - 1u);                      /* 0x0A30EE subq.w #1,d0 */
    d1 = (uint16_t)(d1 - 1u);                      /* 0x0A30F0 subq.w #1,d1 */
    d0 = (uint16_t)(d0 + d0);                      /* 0x0A30F2 add.w d0,d0 */
    d1 = (uint16_t)(d1 << 7);                      /* 0x0A30F4 lsl.w #7,d1 */
    a1 = a0 + 2u;                                  /* 0x0A30F6 lea.l $2(a0),a1 */
    d2 = (uint16_t)(d2 - 3u);                      /* 0x0A30FA subq.w #3,d2 */
    d4 = (uint16_t)((d4 & 0xFF00u) | 0x02u);       /* 0x0A30FC move.b #$2,d4 */

    for (;;) {                                     /* 0x0A3100 top/bottom edge */
        d5 = rd16(m, a1);                          /* 0x0A3100 move.w (a1),d5 */
        if ((int8_t)(uint8_t)W(d5) < 0x20)         /* 0x0A3102 cmpi.b #$20 ; bge */
            wr16(m, a1, d4);                       /* 0x0A310A move.w d4,(a1) */
        wr16(m, a1 + (uint32_t)SXW(d1), d4);       /* 0x0A310C move.w d4,(a1,d1.w) */
        a1 += 2u;                                  /* 0x0A3110 lea.l $2(a1),a1 */
        d2 = (uint16_t)(d2 - 1u);                  /* 0x0A3114 dbra d2 */
        if (d2 == 0xFFFFu)
            break;
    }

    a1 = a0 + 0x80u;                               /* 0x0A3118 lea.l $80(a0),a1 */
    d3 = (uint16_t)(d3 - 3u);                      /* 0x0A311C subq.w #3,d3 */
    d4 = (uint16_t)((d4 & 0xFF00u) | 0x03u);       /* 0x0A311E move.b #$3,d4 */
    for (;;) {                                     /* 0x0A3122 body rows */
        wr16(m, a1, d4);                           /* 0x0A3122 move.w d4,(a1) */
        wr16(m, a1 + (uint32_t)SXW(d0), d4);       /* 0x0A3124 move.w d4,(a1,d0.w) */
        d2 = 2u;                                   /* 0x0A3128 move.w #$2,d2 */
        for (;;) {
            wr16(m, a1 + (uint32_t)SXW(d2), 0u);   /* 0x0A312C clr.w (a1,d2.w) */
            d2 = (uint16_t)(d2 + 2u);              /* 0x0A3130 addq.w #2,d2 */
            if (!((int16_t)d2 < (int16_t)d0))      /* 0x0A3132 cmp.w d0,d2 ; blt */
                break;
        }
        a1 += 0x80u;                               /* 0x0A3136 lea.l $80(a1),a1 */
        d3 = (uint16_t)(d3 - 1u);                  /* 0x0A313A dbra d3 */
        if (d3 == 0xFFFFu)
            break;
    }

    d4 = (uint16_t)((d4 & 0xFF00u) | 0x04u);       /* 0x0A313E move.b #$4,d4 */
    wr16(m, a0, d4);                               /* 0x0A3142 move.w d4,(a0) */
    d4 = (uint16_t)(d4 | 0x8000u);                 /* 0x0A3144 bset.b #$f,d4 */
    wr16(m, a0 + (uint32_t)SXW(d1), d4);           /* 0x0A3148 move.w d4,(a0,d1.w) */
    d4 = (uint16_t)(d4 & 0x7FFFu);                 /* 0x0A314C bclr.b #$f,d4 */
    a0 += (uint32_t)SXW(d0);                       /* 0x0A3150 adda.w d0,a0 */
    d4 = (uint16_t)((d4 & 0xFF00u) | 0x05u);       /* 0x0A3152 move.b #$5,d4 */
    d4 = (uint16_t)(d4 & 0x7FFFu);                 /* 0x0A3156 bclr.b #$f,d4 */
    d5 = rd16(m, a0);                              /* 0x0A315A move.w (a0),d5 */
    if ((int8_t)(uint8_t)W(d5) < 0x20)             /* 0x0A315C cmpi.b #$20 ; bge */
        wr16(m, a0, d4);                           /* 0x0A3164 move.w d4,(a0) */
    d4 = (uint16_t)(d4 | 0x8000u);                 /* 0x0A3166 bset.b #$f,d4 */
    wr16(m, a0 + (uint32_t)SXW(d1), d4);           /* 0x0A316A move.w d4,(a0,d1.w) */

    r->d[0] = rd32(m, r->a[7] + 0x00u);            /* 0x0A316E movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 0x04u);
    r->d[2] = rd32(m, r->a[7] + 0x08u);
    r->d[3] = rd32(m, r->a[7] + 0x0Cu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    r->a[0] = rd32(m, r->a[7] + 0x18u);
    r->a[1] = rd32(m, r->a[7] + 0x1Cu);
    r->a[7] = sp + 4u;                             /* 0x0A3172 rts */
}

/* ROM 0x172698: write `count` tile words at `dst` for one packed colour long:
 * value>>3 cells of (tile<<9)+0x18, then the low 3 bits as the first cell of
 * the (tile<<9)+0x10+i group.  D2-D4 are saved; D0 returns the end pointer,
 * A0 the end, A1 the start and D1 = 9.
 *   args (after the 12-byte movem): SP+0x10 = dst, +0x14 = value long,
 *   +0x18 = count long, +0x1C = tile word. */
static void h_172698(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0, a1, d0, d1, d2, d3, d4, value;
    int32_t count;
    uint16_t tile;

    r->a[7] = sp - 12u;                            /* 0x172698 movem.l d2-d4,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->d[4]);

    /* the $10/$14/$18/$1c offsets are relative to the SP after the movem */
    a0 = rd32(m, sp + 0x04u);                      /* 0x17269C movea.l $10(a7),a0 */
    value = rd32(m, sp + 0x08u);                   /* 0x1726A0 move.l $14(a7),d0 */
    count = (int32_t)rd32(m, sp + 0x0Cu);          /* 0x1726E6 cmp.l $18(a7),d2 */
    tile = rd16(m, sp + 0x10u);                    /* 0x1726BC/CE move.w $1c(a7) */

    d0 = value;
    if ((int32_t)d0 < 0)                           /* 0x1726A4 bpl */
        d0 += 7u;                                  /* 0x1726A6 addq.l #7,d0 */
    d0 = (uint32_t)((int32_t)d0 >> 3);             /* 0x1726A8 asr.l #3,d0 */
    d4 = d0;                                       /* 0x1726AA move.l d0,d4 */
    d3 = value & 7u;                               /* 0x1726AC/6AE and.l $14(a7),d3 */
    a1 = a0;                                       /* 0x1726B2 movea.l a0,a1 */
    d1 = r->d[1];
    d2 = 1u;                                       /* 0x1726B4 moveq #1,d2 */

    while ((int32_t)d2 <= count) {                 /* 0x1726E6 cmp.l $18(a7),d2 ; ble */
        d4 -= 1u;                                  /* 0x1726B8 subq.l #1,d4 */
        if ((int32_t)d4 < 0) {                     /* 0x1726BA bmi */
            d0 = (uint32_t)SXW(tile) << 9;          /* 0x1726CE..D6 */
            d0 += d3;                              /* 0x1726D8 add.l d3,d0 */
            d0 = SETW(d0, (uint16_t)(W(d0) + 0x10u));        /* 0x1726DA addi.w */
            wr16(m, a0, W(d0));                    /* 0x1726DE move.w d0,(a0) */
            d3 = 0u;                               /* 0x1726E0 moveq #0,d3 */
        } else {
            d0 = (uint32_t)SXW(tile) << 9;          /* 0x1726BC..C4 */
            d0 = SETW(d0, (uint16_t)(W(d0) + 0x18u));        /* 0x1726C6 addi.w */
            wr16(m, a0, W(d0));                    /* 0x1726CA move.w d0,(a0) */
        }
        d1 = 9u;                                   /* 0x1726C2/D4 moveq #9,d1 */
        a0 += 2u;                                  /* 0x1726E2 addq.l #2,a0 */
        d2 += 1u;                                  /* 0x1726E4 addq.l #1,d2 */
    }

    r->d[0] = a0;                                  /* 0x1726EC move.l a0,d0 */
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[2] = rd32(m, r->a[7] + 0u);               /* 0x1726EE movem.l (a7)+,d2-d4 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                             /* 0x1726F2 rts */
}

/* 0x0A3B06..0x0A3B16 (and the 0x0A3B3E/0x0A3B76 copies): take the next colour
 * byte out of the palette long, keep colour>>3 in D3 and pack it into D0/D1
 * with the two ROXR.W that rotate through X (the X entering the first one is
 * the bit the preceding lsr.w #3 shifted out, i.e. bit 2 of the byte), then
 * ROR.L #4 the whole D0. */
static void h_pack(uint32_t *d0, uint32_t *d1, uint32_t *d3, uint32_t colour)
{
    uint16_t x = (uint16_t)((colour & 0x04u) ? 1u : 0u); /* X out of lsr.w #3 */
    uint16_t w0 = W(*d0), w1 = W(*d1);

    *d3 = (colour & 0xFFu) >> 3;                   /* 0x0A3B08..0x0A3B0E */
    w0 = (uint16_t)(w0 | W(*d3));                  /* 0x0A3B10 or.w d3,d0 */
    w1 = (uint16_t)((w1 >> 1) | (uint16_t)((w0 & 1u) << 15)); /* 0x0A3B14 roxr.w */
    w0 = (uint16_t)((w0 >> 1) | (uint16_t)(x << 15));         /* 0x0A3B12 roxr.w */
    *d0 = SETW(*d0, w0);
    *d1 = SETW(*d1, w1);
    *d0 = h_ror32(*d0, 4u);                        /* 0x0A3B16 ror.l #4,d0 */
}

/* 0x0A3B18/0x0A3B50/0x0A3B88: movem.l d0-d2/a0-a1,-(a7) ; move.w #tile,-(a7) ;
 * move.l #4,-(a7) ; move.l d3,-(a7) ; move.l a2,-(a7) ; jsr 0x172698 ;
 * lea $e(a7),a7 ; movem.l (a7)+,d0-d2/a0-a1.  The callee never touches those
 * saved slots, so the caller's D0-D2/A0/A1 come back unchanged. */
static void h_cell_run(const f3mem_t *m, f3regs_t *r, uint32_t ret, uint16_t tile,
                       uint32_t *d0, uint32_t *d1, uint32_t *d2,
                       uint32_t *d3, uint32_t *a0, uint32_t *a1, uint32_t a2)
{
    r->a[7] -= 20u;
    wr32(m, r->a[7] + 0u, *d0);
    wr32(m, r->a[7] + 4u, *d1);
    wr32(m, r->a[7] + 8u, *d2);
    wr32(m, r->a[7] + 12u, *a0);
    wr32(m, r->a[7] + 16u, *a1);
    push_word(m, r, tile);
    push_long(m, r, 4u);
    push_long(m, r, *d3);
    push_long(m, r, a2);
    push_long(m, r, ret);
    h_172698(m, r);
    r->a[7] += 14u;                                /* lea.l $e(a7),a7 */
    *d0 = rd32(m, r->a[7] + 0u);
    *d1 = rd32(m, r->a[7] + 4u);
    *d2 = rd32(m, r->a[7] + 8u);
    *a0 = rd32(m, r->a[7] + 12u);
    *a1 = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
}

int Ea_0A398A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];

    if (r->pc != 0x0A39E8u) {
        /* ---- segment 0x0A398A: prologue, frame + label, TRAP #5 ---------- */
        r->a[7] = r->a[7] - 28u;                   /* 0x0A398A movem.l d0-d3/a0-a2 */
        wr32(m, r->a[7] + 0u, d0);
        wr32(m, r->a[7] + 4u, d1);
        wr32(m, r->a[7] + 8u, d2);
        wr32(m, r->a[7] + 12u, d3);
        wr32(m, r->a[7] + 16u, a0);
        wr32(m, r->a[7] + 20u, a1);
        wr32(m, r->a[7] + 24u, a2);

        a0 = rd32(m, a5 - 0x7820u);                /* 0x0A398E movea.l -$7820(a5),a0 */
        a1 = 0x00440000u;                          /* 0x0A3992 lea.l $440000.l,a1 */

        push_long(m, r, a0);                       /* 0x0A3998 move.l a0,-(a7) */
        push_word(m, r, 6u);                       /* 0x0A399A move.w #$6,-(a7) */
        push_word(m, r, 6u);                       /* 0x0A399E move.w #$6,-(a7) */
        push_word(m, r, 8u);                       /* 0x0A39A2 move.w #$8,-(a7) */
        push_long(m, r, 0x0A39AAu);                /* 0x0A39A6 jsr $a30c0(pc) */
        h_0A30C0(m, r);
        r->a[7] += 10u;                            /* 0x0A39AA lea.l $a(a7),a7 */

        d0 = SETW(d0, rd16(m, a0));                /* 0x0A39AE move.w (a0),d0 */
        d0 = SETW(d0, (uint16_t)(W(d0) + 2u));     /* 0x0A39B0 addq.w #2,d0 */
        d1 = SETW(d1, rd16(m, a0 + 2u));           /* 0x0A39B2 move.w $2(a0),d1 */
        d1 = SETW(d1, (uint16_t)(W(d1) + 0u));     /* 0x0A39B6 addi.w #0,d1 */

        r->a[7] -= 8u;                             /* 0x0A39BA movem.l d0-d1,-(a7) */
        wr32(m, r->a[7] + 0u, d0);
        wr32(m, r->a[7] + 4u, d1);
        push_word(m, r, 5u);                       /* 0x0A39BE move.w #$5,-(a7) */
        d1 = SETW(d1, (uint16_t)(W(d1) << 7));     /* 0x0A39C2 lsl.w #7,d1 */
        d0 = SETW(d0, (uint16_t)(W(d0) + W(d0)));  /* 0x0A39C4 add.w d0,d0 */
        d0 = SETW(d0, (uint16_t)(W(d0) + W(d1)));  /* 0x0A39C6 add.w d1,d0 */
        d0 = (uint32_t)SXW(d0);                    /* 0x0A39C8 ext.l d0 */
        d0 += 0x0061C000u;                         /* 0x0A39CA addi.l #$61c000 */
        push_long(m, r, d0);                       /* 0x0A39D0 move.l d0,-(a7) */
        push_long(m, r, 0x000A3294u);              /* 0x0A39D2 move.l #$a3294,-(a7) */
        push_long(m, r, 0x0A39DEu);                /* 0x0A39D8 jsr $69f4.l */
        h_69F4(m, r);
        r->a[7] += 10u;                            /* 0x0A39DE lea.l $a(a7),a7 */
        d0 = rd32(m, r->a[7] + 0u);                /* 0x0A39E2 movem.l (a7)+,d0-d1 */
        d1 = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        /* 0x0A39E6 trap #5: the segment is suspended here. */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        r->a[0] = a0;
        r->a[1] = a1;
        r->a[2] = a2;
        r->pc = 0x0A39E6u;
        return 0;
    }

    /* ---- segments 0x0A39E8..: one loop pass ----------------------------- */

    a2 = 0x0061C000u;                              /* 0x0A39E8 lea.l $61c000.l,a2 */
    d0 = SETW(d0, rd16(m, a0));                    /* 0x0A39EE move.w (a0),d0 */
    d0 = SETW(d0, (uint16_t)(W(d0) + 1u));         /* 0x0A39F0 addq.w #1,d0 */
    a2 += (uint32_t)(SXW(d0) * 2);                 /* 0x0A39F2 lea.l (a2,d0.w*2),a2 */
    d0 = SETW(d0, rd16(m, a0 + 2u));               /* 0x0A39F6 move.w $2(a0),d0 */
    d0 = SETW(d0, (uint16_t)(W(d0) + 1u));         /* 0x0A39FA addq.w #1,d0 */
    d0 = SETW(d0, (uint16_t)(W(d0) << 7));         /* 0x0A39FC lsl.w #7,d0 */
    a2 += (uint32_t)SXW(d0);                       /* 0x0A39FE adda.w d0,a2 */
    d0 = SETW(d0, rd16(m, a5 - 0x7842u));          /* 0x0A3A00 move.w -$7842(a5),d0 */
    d0 = SETW(d0, (uint16_t)(W(d0) << 7));         /* 0x0A3A04 lsl.w #7,d0 */
    wr16(m, a2 + (uint32_t)SXW(d0), 0u);           /* 0x0A3A06 move.w #0,(a2,d0.w) */

    if (rd8(m, a5 - 0x7F47u) & 0x01u)              /* 0x0A3A0C btst.b #0 ; beq */
        wr16(m, a5 - 0x7842u, (uint16_t)(rd16(m, a5 - 0x7842u) - 1u)); /* 0x0A3A16 */
    if (rd8(m, a5 - 0x7F47u) & 0x02u)              /* 0x0A3A1A btst.b #1 ; beq */
        wr16(m, a5 - 0x7842u, (uint16_t)(rd16(m, a5 - 0x7842u) + 1u)); /* 0x0A3A24 */
    if ((int16_t)rd16(m, a5 - 0x7842u) < 0)        /* 0x0A3A28 cmpi.w #0 ; bge */
        wr16(m, a5 - 0x7842u, 0u);                 /* 0x0A3A32 */
    if ((int16_t)rd16(m, a5 - 0x7842u) > 2)        /* 0x0A3A38 cmpi.w #2 ; ble */
        wr16(m, a5 - 0x7842u, 2u);                 /* 0x0A3A42 */

    d0 = SETW(d0, rd16(m, a5 - 0x7842u));          /* 0x0A3A48 move.w -$7842(a5),d0 */
    d0 = SETW(d0, (uint16_t)(W(d0) << 7));         /* 0x0A3A4C lsl.w #7,d0 */
    d1 = SETW(d1, 5u);                             /* 0x0A3A4E move.w #$5,d1 */
    d1 = SETW(d1, (uint16_t)(W(d1) << 8));         /* 0x0A3A52 lsl.w #8,d1 */
    d1 = SETW(d1, (uint16_t)(W(d1) << 1));         /* 0x0A3A54 lsl.w #1,d1 */
    d1 = (d1 & 0xFFFFFF00u) | 0x06u;               /* 0x0A3A56 move.b #$6,d1 */
    wr16(m, a2 + (uint32_t)SXW(d0), W(d1));        /* 0x0A3A5A move.w d1,(a2,d0.w) */

    d0 = SETW(d0, rd16(m, a5 - 0x7846u));          /* 0x0A3A5E move.w -$7846(a5),d0 */
    d0 = SETW(d0, (uint16_t)(W(d0) << 6));         /* 0x0A3A62 lsl.w #6,d0 */
    d1 = SETW(d1, rd16(m, a5 - 0x7844u));          /* 0x0A3A64 move.w -$7844(a5),d1 */
    d1 = SETW(d1, (uint16_t)(W(d1) << 2));         /* 0x0A3A68 lsl.w #2,d1 */
    d0 = SETW(d0, (uint16_t)(W(d0) + W(d1)));      /* 0x0A3A6A add.w d1,d0 */
    d1 = SETW(d1, 2u);                             /* 0x0A3A6C move.w #$2,d1 */
    d1 = SETW(d1, (uint16_t)(W(d1) - rd16(m, a5 - 0x7842u))); /* 0x0A3A70 sub.w */
    d1 = SETW(d1, (uint16_t)(W(d1) << 3));         /* 0x0A3A74 lsl.w #3,d1 */
    d2 = rd32(m, a1 + (uint32_t)SXW(d0));          /* 0x0A3A76 move.l (a1,d0.w),d2 */
    d2 = h_ror32(d2, d1);                          /* 0x0A3A7A ror.l d1,d2 */
    d3 = d2;                                       /* 0x0A3A7C move.l d2,d3 */
    d2 &= 0xFFFFFF00u;                             /* 0x0A3A7E andi.l #$ffffff00,d2 */
    d3 &= 0x000000FFu;                             /* 0x0A3A84 andi.l #$ff,d3 */

    /* 0x0A3A8A movem.l d1-d2/a1 ; 0x0A3A8E movem.l d0 ; 0x0A3A92 movem.l a0 */
    r->a[7] -= 12u;
    wr32(m, r->a[7] + 0u, d1);
    wr32(m, r->a[7] + 4u, d2);
    wr32(m, r->a[7] + 8u, a1);
    r->a[7] -= 4u;
    wr32(m, r->a[7] + 0u, d0);
    r->a[7] -= 4u;
    wr32(m, r->a[7] + 0u, a0);

    push_word(m, r, 8u);                           /* 0x0A3A96 move.w #$8,-(a7) */
    push_word(m, r, 0xFFu);                        /* 0x0A3A9A move.w #$ff,-(a7) */
    push_word(m, r, 0u);                           /* 0x0A3A9E move.w #$0,-(a7) */
    push_word(m, r, W(d3));                        /* 0x0A3AA2 move.w d3,-(a7) */
    d0 = SETW(d0, (uint16_t)(int16_t)(int8_t)rd8(m, a5 - 0x7F48u)); /* 0x0A3AA4/AA8 */
    push_word(m, r, W(d0));                        /* 0x0A3AAA move.w d0,-(a7) */
    push_long(m, r, 0x0A3AB2u);                    /* 0x0A3AAC jsr $172602.l */
    Ea_172602(m, r);
    r->a[7] += 10u;                                /* 0x0A3AB2 lea.l $a(a7),a7 */

    a0 = rd32(m, r->a[7] + 0u);                    /* 0x0A3AB6 movem.l (a7)+,a0 */
    r->a[7] += 4u;
    d3 = SETW(d3, W(r->d[0]));                     /* 0x0A3ABA move.w d0,d3 */
    d0 = rd32(m, r->a[7] + 0u);                    /* 0x0A3ABC movem.l (a7)+,d0 */
    r->a[7] += 4u;
    d1 = rd32(m, r->a[7] + 0u);                    /* 0x0A3AC0 movem.l (a7)+,d1-d2/a1 */
    d2 = rd32(m, r->a[7] + 4u);
    a1 = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    d2 |= d3;                                      /* 0x0A3AC4 or.l d3,d2 */
    d2 = h_rol32(d2, d1);                          /* 0x0A3AC6 rol.l d1,d2 */
    wr32(m, a1 + (uint32_t)SXW(d0), d2);           /* 0x0A3AC8 move.l d2,(a1,d0.w) */

    d0 = SETW(d0, rd16(m, a5 - 0x7844u));          /* 0x0A3ACC move.w -$7844(a5),d0 */
    if ((int16_t)W(d0) >= 0x0F) {                  /* 0x0A3AD0 cmpi.w #$f ; blt */
        d0 = SETW(d0, (uint16_t)(W(d0) + 1u));     /* 0x0A3AD8 addq.w #1,d0 */
        if ((int16_t)W(d0) >= 0x1F)                /* 0x0A3ADA cmpi.w #$1f ; blt */
            d0 = SETW(d0, (uint16_t)(W(d0) + 1u)); /* 0x0A3AE2 addq.w #1,d0 */
    }
    /* 0x0A3AE4 move.l d2,$f44(a1,d0.w*4): full-format EA, word base
     * displacement 0x0F44 plus the sign-extended d0.w index times 4. */
    wr32(m, a1 + 0xF44u + (uint32_t)(SXW(d0) * 4), d2);

    a2 = 0x0061C000u;                              /* 0x0A3AEA lea.l $61c000.l,a2 */
    d0 = SETW(d0, rd16(m, a0));                    /* 0x0A3AF0 move.w (a0),d0 */
    d0 = SETW(d0, (uint16_t)(W(d0) + 2u));         /* 0x0A3AF2 addq.w #2,d0 */
    a2 += (uint32_t)(SXW(d0) * 2);                 /* 0x0A3AF4 lea.l (a2,d0.w*2),a2 */
    d0 = SETW(d0, rd16(m, a0 + 2u));               /* 0x0A3AF8 move.w $2(a0),d0 */
    d0 = SETW(d0, (uint16_t)(W(d0) + 3u));         /* 0x0A3AFC addq.w #3,d0 */
    d0 = SETW(d0, (uint16_t)(W(d0) << 7));         /* 0x0A3AFE lsl.w #7,d0 */
    a2 += (uint32_t)SXW(d0);                       /* 0x0A3B00 adda.w d0,a2 */

    d0 = 0u;                                       /* 0x0A3B02 moveq #0,d0 */
    d1 = d0;                                       /* 0x0A3B04 move.l d0,d1 */
    h_pack(&d0, &d1, &d3, d2);                     /* 0x0A3B06..0x0A3B16 */
    h_cell_run(m, r, 0x0A3B30u, 4u, &d0, &d1, &d2, &d3, &a0, &a1, a2); /* 0x0A3B18 */
    a2 -= 0x80u;                                   /* 0x0A3B38 lea.l -$80(a2),a2 */
    d2 >>= 8;                                      /* 0x0A3B3C lsr.l #8,d2 */
    h_pack(&d0, &d1, &d3, d2);                     /* 0x0A3B3E..0x0A3B4E */
    h_cell_run(m, r, 0x0A3B68u, 3u, &d0, &d1, &d2, &d3, &a0, &a1, a2); /* 0x0A3B50 */
    a2 -= 0x80u;                                   /* 0x0A3B70 lea.l -$80(a2),a2 */
    d2 >>= 8;                                      /* 0x0A3B74 lsr.l #8,d2 */
    h_pack(&d0, &d1, &d3, d2);                     /* 0x0A3B76..0x0A3B86 */
    h_cell_run(m, r, 0x0A3BA0u, 2u, &d0, &d1, &d2, &d3, &a0, &a1, a2); /* 0x0A3B88 */

    d1 = SETW(d1, (uint16_t)((uint16_t)(W(d1) << 4) | (uint16_t)(W(d1) >> 12))); /* 0x0A3BA8 rol.w */
    d0 = (d0 << 16) | (d0 >> 16);                  /* 0x0A3BAA swap d0 */
    d0 = SETW(d0, (uint16_t)(W(d0) | W(d1)));      /* 0x0A3BAC or.w d1,d0 */

    d1 = SETW(d1, rd16(m, a0));                    /* 0x0A3BAE move.w (a0),d1 */
    d1 = SETW(d1, (uint16_t)(W(d1) + 2u));         /* 0x0A3BB0 addq.w #2,d1 */
    d2 = SETW(d2, rd16(m, a0 + 2u));               /* 0x0A3BB2 move.w $2(a0),d2 */
    d2 = SETW(d2, (uint16_t)(W(d2) + 4u));         /* 0x0A3BB6 addq.w #4,d2 */

    r->a[7] -= 8u;                                 /* 0x0A3BB8 movem.l d1-d2,-(a7) */
    wr32(m, r->a[7] + 0u, d1);
    wr32(m, r->a[7] + 4u, d2);
    push_word(m, r, 8u);                           /* 0x0A3BBC move.w #$8,-(a7) */
    d2 = SETW(d2, (uint16_t)(W(d2) << 7));         /* 0x0A3BC0 lsl.w #7,d2 */
    d1 = SETW(d1, (uint16_t)(W(d1) + W(d1)));      /* 0x0A3BC2 add.w d1,d1 */
    d1 = SETW(d1, (uint16_t)(W(d1) + W(d2)));      /* 0x0A3BC4 add.w d2,d1 */
    d1 = (uint32_t)SXW(d1);                        /* 0x0A3BC6 ext.l d1 */
    d1 += 0x0061C000u;                             /* 0x0A3BC8 addi.l #$61c000 */
    push_long(m, r, d1);                           /* 0x0A3BCE move.l d1,-(a7) */
    push_word(m, r, 4u);                           /* 0x0A3BD0 move.w #$4,-(a7) */
    push_long(m, r, d0);                           /* 0x0A3BD4 move.l d0,-(a7) */
    push_long(m, r, 0x0A3BDCu);                    /* 0x0A3BD6 jsr $6a1e.l */
    Ea_006A1E(m, r);
    d0 = r->d[0];                                  /* 0x006A6C returns its buffer end */
    r->a[7] += 12u;                                /* 0x0A3BDC lea.l $c(a7),a7 */
    d1 = rd32(m, r->a[7] + 0u);                    /* 0x0A3BE0 movem.l (a7)+,d1-d2 */
    d2 = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    if (!(rd8(m, a5 - 0x7F47u) & 0x20u) &&         /* 0x0A3BE4 btst.b #5 ; bne */
        !(rd8(m, a5 - 0x7F47u) & 0x10u)) {         /* 0x0A3BEE btst.b #4 ; bne */
        /* 0x0A3BF8 bra.w $a39e6: back to the TRAP #5 */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        r->a[0] = a0;
        r->a[1] = a1;
        r->a[2] = a2;
        r->pc = 0x0A39E6u;
        return 0;
    }

    /* 0x0A3BFC..0x0A3C0A: blank the 8x6 block, then fall into the epilogue. */
    push_long(m, r, a0);                           /* 0x0A3BFC move.l a0,-(a7) */
    push_word(m, r, 6u);                           /* 0x0A3BFE move.w #$6,-(a7) */
    push_word(m, r, 8u);                           /* 0x0A3C02 move.w #$8,-(a7) */
    push_long(m, r, 0x0A3C0Au);                    /* 0x0A3C06 jsr $a3174(pc) */
    Ea_0A3174(m, r);
    r->a[7] += 8u;                                 /* 0x0A3C0A lea.l $8(a7),a7 */

    d0 = rd32(m, r->a[7] + 0u);                    /* 0x0A3C0E movem.l (a7)+,d0-d3/a0-a2 */
    d1 = rd32(m, r->a[7] + 4u);
    d2 = rd32(m, r->a[7] + 8u);
    d3 = rd32(m, r->a[7] + 12u);
    a0 = rd32(m, r->a[7] + 16u);
    a1 = rd32(m, r->a[7] + 20u);
    a2 = rd32(m, r->a[7] + 24u);
    r->a[7] += 28u;

    /* 0x0A3C12 rts: the capture's exit PC is the rts itself. */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->pc = 0x0A3C12u;
    return 0;
}
