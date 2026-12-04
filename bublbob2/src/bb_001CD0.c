/* ROM 0x001CD0: tile-pattern half of the 0x001C24 map renderer, entered with
 * A6 = glyph table base, D4 = entry index, D2 = preloaded char, D1 = first
 * column, D6 = row, D0 = rows-1, A0 = map pointer, A1 = tile dest, A4 = attr
 * dest. It resolves A6 = *(A6+D4.w) and picks the tile index (D2 < 3: width /
 * height walk through the descriptor, else the word at A6-4+D2*2), copies the
 * 0x20-byte pattern at 0x21254+idx*0x20 to (A1), then runs the remaining
 * columns of 0x001C24's inner loop: attribute word 0x001D62[ch] into (A4)+
 * (skipped when ch == 2) and a pattern into (A1), A1 stepping 0x400 per column.
 * The first preloaded column writes no attribute word.
 * The tail pops A1/A4 and the 14 registers 0x001C24 saved in its prologue, so the
 * return leaves SP at entry+0x40. */
#include "bb_auto.h"

/* 0x001C9A-0x001D1C and 0x001D0C-0x001D1C: copy 8 longs from the pattern at a3
 * into (A1), leaving A1 where it was. */
static void tile_copy(const f3mem_t *m, uint32_t *a1, uint32_t a3)
{
    int i;

    for (i = 0; i < 8; i++) {
        wr32(m, *a1, rd32(m, a3));
        a3 += 4u;
        *a1 += 4u;
    }
    *a1 -= 0x20u;
}

/* 0x001CB8-0x001CF2: tile index of char d2 (3..8) through the descriptor
 * *(0x257A + (A5+0x1AC)*0x18 + 0x1D4E[d2]); 0x001CD4 also covers the 0..2 case
 * entered from a preloaded D4. */
static uint16_t tile_index(const f3mem_t *m, uint32_t a5, uint16_t d2, uint32_t d1,
                           uint32_t d6, uint32_t a6)
{
    uint16_t d4;

    if ((int16_t)d2 < 3) {                                  /* 0x001CD4 cmpi.w #3,d2 ; bpl */
        uint16_t w = rd8(m, a6++);                          /* 0x001CDC */
        uint16_t d7 = (uint16_t)(d1 % w);                   /* 0x001CDE-0x001CE2 */
        uint16_t h = rd8(m, a6++);                          /* 0x001CE6 */

        d4 = (uint16_t)(d6 % h);                            /* 0x001CE8-0x001CEC */
        d4 = (uint16_t)(d4 * w + d7);                       /* 0x001CEE-0x001CF0 */
        return rd16(m, a6 + (uint32_t)(int32_t)(int16_t)d4 * 2u); /* 0x001CF2 */
    }
    (void)a5;
    return rd16(m, a6 - 4u + (uint32_t)(int32_t)(int16_t)d2 * 2u); /* 0x001CF8 */
}

int Bb_001CD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t a0 = r->a[0], a1 = r->a[1], a4 = r->a[4], a6 = r->a[6];
    uint16_t d0 = (uint16_t)r->d[0], d2 = (uint16_t)r->d[2];
    uint16_t d4 = (uint16_t)r->d[4], d5;
    uint32_t d1 = r->d[1], d6 = r->d[6];
    uint32_t base_a1, base_a4;

    a6 = rd32(m, a6 + (uint32_t)(int32_t)(int16_t)d4);      /* 0x001CD0 movea.l (a6,d4.w),a6 */
    base_a1 = rd32(m, sp + 0u);                             /* row base of the 0x001C6C frame */
    base_a4 = rd32(m, sp + 4u);

    /* first column: the caller preloaded D2/D4, no attribute word is written */
    d4 = tile_index(m, a5, d2, d1, d6, a6);                 /* 0x001CD4-0x001CFA */
    tile_copy(m, &a1, 0x00021254u + ((uint32_t)d4 << 5));   /* 0x001CFC-0x001D1C */
    a1 += 0x400u;                                           /* 0x001D20 adda.w #$400,a1 */
    d1 += 1u;                                               /* 0x001D24 addq.l #1,d1 */

    for (;;) {
        if ((int16_t)(uint16_t)d1 >= 0x28) {                /* 0x001D26-0x001D2A cmpi.w #$28,d1 ; bmi */
            d6 += 1u;                                       /* 0x001D2E addq.l #1,d6 */
            a1 = base_a1 + 0x20u;                           /* 0x001D30 movem.l (a7)+,a1/a4 ; adda.w */
            a4 = base_a4 + 0x80u;
            base_a1 = a1;                                   /* 0x001D3C movem.l a1/a4,-(a7) */
            base_a4 = a4;
            wr32(m, sp + 0u, base_a1);
            wr32(m, sp + 4u, base_a4);
            if (d0-- == 0u)                                 /* 0x001D40 dbra d0 */
                break;
            d1 = 0u;                                        /* 0x001D42 -> 0x001C70 moveq #0,d1 */
        }

        d2 = 0u;                                            /* 0x001C72 moveq #0,d2 */
        d2 = rd8(m, a0++);                                  /* 0x001C74 move.b (a0)+,d2 */
        d5 = rd16(m, 0x00001D62u + (uint32_t)d2 * 2u);      /* 0x001C76 */
        if (rd8(m, a5 + 0xFFu) & 1u)                        /* 0x001C7C btst #0,$ff(a5) */
            d5 = (uint16_t)(d5 + 0x600u);                   /* 0x001C84 addi.w #$600,d5 */
        wr16(m, a4, d5);                                    /* 0x001C88 move.w d5,(a4)+ */
        a4 += 2u;

        if (d2 != 2u) {                                     /* 0x001C8A cmpi.w #2,d2 ; beq */
            if ((int16_t)d2 >= 9) {                         /* 0x001C92 cmpi.w #9,d2 ; bmi */
                uint16_t sh = (uint16_t)(d2 << 5);

                tile_copy(m, &a1, 0x00001C5Cu + (uint32_t)(int32_t)(int16_t)sh); /* 0x001C98-0x001CB6 */
            } else {
                uint16_t st = (uint16_t)(rd16(m, a5 + 0x1ACu) * 0x18u); /* 0x001CB8-0x001CBC */
                uint32_t dsc = 0x0000257Au + (uint32_t)(int32_t)(int16_t)st; /* 0x001CC0 */
                uint16_t idx = rd16(m, 0x00001D4Eu + (uint32_t)d2 * 2u); /* 0x001CC8 */

                dsc = rd32(m, dsc + (uint32_t)(int32_t)(int16_t)idx); /* 0x001CD0 */
                d4 = tile_index(m, a5, d2, d1, d6, dsc);    /* 0x001CD4-0x001CFA */
                tile_copy(m, &a1, 0x00021254u + ((uint32_t)d4 << 5)); /* 0x001CFC-0x001D1C */
            }
        }
        a1 += 0x400u;                                       /* 0x001D20 adda.w #$400,a1 */
        d1 += 1u;                                           /* 0x001D24 addq.l #1,d1 */
    }

    r->a[1] = rd32(m, sp + 0u);                             /* 0x001D44 movem.l (a7)+,a1/a4 */
    r->a[4] = rd32(m, sp + 4u);
    r->d[0] = rd32(m, sp + 8u);                             /* 0x001D48 movem.l (a7)+,d0-d7/a0-a4/a6 */
    r->d[1] = rd32(m, sp + 0x0Cu);
    r->d[2] = rd32(m, sp + 0x10u);
    r->d[3] = rd32(m, sp + 0x14u);
    r->d[4] = rd32(m, sp + 0x18u);
    r->d[5] = rd32(m, sp + 0x1Cu);
    r->d[6] = rd32(m, sp + 0x20u);
    r->d[7] = rd32(m, sp + 0x24u);
    r->a[0] = rd32(m, sp + 0x28u);
    r->a[1] = rd32(m, sp + 0x2Cu);
    r->a[2] = rd32(m, sp + 0x30u);
    r->a[3] = rd32(m, sp + 0x34u);
    r->a[4] = rd32(m, sp + 0x38u);
    r->a[6] = rd32(m, sp + 0x3Cu);
    r->a[7] = sp + 0x40u;                                   /* 0x001D4C rts */
    return 0;
}
