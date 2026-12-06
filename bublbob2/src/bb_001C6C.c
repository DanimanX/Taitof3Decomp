/* ROM 0x001C6C: row block of the 0x001C24 map renderer (its loop head, reached
 * with A0 = map row, A1 = tile dest, A4 = attribute dest, D0 = rows-1, D6 = row
 * index). For each of the 40 columns it stores the attribute word 0x001D62[ch]
 * (+0x600 when A5+0xFF bit 0 is set) into (A4)+ and copies one 0x20-byte tile
 * pattern into (A1), then steps A1 by 0x400. Chars 0-8 pick the pattern through
 * the state table 0x257A and tile table 0x21254, 2 leaves the tile slot alone,
 * >=9 uses the 8x8 table at 0x001C5C+ch*0x20.
 * The tail pops the 14 registers 0x001C24 saved in its prologue (the chunk has
 * Fixed round 2: the per-chunk 0x001D30 pop / 0x001D34-0x001D38 advance /
 * 0x001D3C movem.l a1/a4,-(a7) re-push is modelled, so the frame keeps the
 * values advanced by 0x20/0x80 per chunk (26 chunks with the captured D0).
 * no prologue of its own), so the return leaves SP at entry+0x38. */
#include "bb_auto.h"

int Bb_001C6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t a0 = r->a[0], a1 = r->a[1], a4 = r->a[4];
    uint16_t d0 = (uint16_t)r->d[0], d2, d4, d5;
    uint32_t d1 = 0u, d6 = r->d[6];
    uint32_t a3, a6, row_a1, row_a4;
    int i;

    r->a[7] = sp;                           /* 0x movem.l a1/a4,-(a7) */
    push_movem(m, r, 0x1200u);
    wr32(m, r->a[7], a1);
    wr32(m, r->a[7] + 4u, a4);

    for (;;) {
        row_a1 = a1; row_a4 = a4;
        d1 = 0u;                                /* 0x001C70 moveq #0,d1 */
        do {
            d2 = 0u;                            /* 0x001C72 moveq #0,d2 */
            d2 = rd8(m, a0++);                  /* 0x001C74 move.b (a0)+,d2 */
            d5 = rd16(m, 0x00001D62u + (uint32_t)d2 * 2u); /* 0x001C76 */
            if (rd8(m, a5 + 0xFFu) & 1u)        /* 0x001C7C btst #0,$ff(a5) */
                d5 = (uint16_t)(d5 + 0x600u);   /* 0x001C84 addi.w #$600,d5 */
            wr16(m, a4, d5);                    /* 0x001C88 move.w d5,(a4)+ */
            a4 += 2u;

            if (d2 != 2u) {                     /* 0x001C8A cmpi.w #2,d2 ; beq */
                if ((int16_t)d2 >= 9) {         /* 0x001C92 cmpi.w #9,d2 ; bmi */
                    d2 = (uint16_t)(d2 << 5);   /* 0x001C98 lsl.w #5,d2 */
                    a3 = 0x00001C5Cu + (uint32_t)(int32_t)(int16_t)d2; /* 0x001C9A lea */
                    for (i = 0; i < 8; i++) {   /* 0x001CA2-0x001CB0 move.l (a3)+,(a1)+ */
                        wr32(m, a1, rd32(m, a3));
                        a3 += 4u;
                        a1 += 4u;
                    }
                    a1 -= 0x20u;                /* 0x001CB2 suba.w #$20,a1 */
                } else {
                    uint16_t st = (uint16_t)(rd16(m, a5 + 0x1ACu) * 0x18u); /* 0x001CB8-0x001CBC */

                    a6 = 0x0000257Au + (uint32_t)(int32_t)(int16_t)st; /* 0x001CC0 */
                    d4 = rd16(m, 0x00001D4Eu + (uint32_t)d2 * 2u); /* 0x001CC8 */
                    a6 = rd32(m, a6 + (uint32_t)(int32_t)(int16_t)d4); /* 0x001CD0 */
                    if ((int16_t)d2 < 3) {      /* 0x001CD4 cmpi.w #3,d2 ; bpl */
                        uint16_t w = rd8(m, a6++);          /* 0x001CDC */
                        uint16_t d7 = (uint16_t)(d1 % w);   /* 0x001CDE-0x001CE2 */
                        uint16_t h = rd8(m, a6++);          /* 0x001CE6 */

                        d4 = (uint16_t)(d6 % h);            /* 0x001CE8-0x001CEC */
                        d4 = (uint16_t)(d4 * w + d7);       /* 0x001CEE-0x001CF0 */
                        d4 = rd16(m, a6 + (uint32_t)(int32_t)(int16_t)d4 * 2u); /* 0x001CF2 */
                    } else {
                        d4 = rd16(m, a6 - 4u + (uint32_t)(int32_t)(int16_t)d2 * 2u); /* 0x001CF8 */
                    }
                    a3 = 0x00021254u + ((uint32_t)d4 << 5); /* 0x001CFC-0x001D0A */
                    for (i = 0; i < 8; i++) {   /* 0x001D0C-0x001D1A */
                        wr32(m, a1, rd32(m, a3));
                        a3 += 4u;
                        a1 += 4u;
                    }
                    a1 -= 0x20u;                /* 0x001D1C suba.w #$20,a1 */
                }
            }
            a1 += 0x400u;                       /* 0x001D20 adda.w #$400,a1 */
            d1 += 1u;                           /* 0x001D24 addq.l #1,d1 */
        } while ((int16_t)(uint16_t)d1 < 0x28); /* 0x001D26-0x001D2A */

        d6 += 1u;                               /* 0x001D2E addq.l #1,d6 */
        /* 0x001D30 movem.l (a7)+,a1/a4: read the frame back, then advance */
        row_a1 = rd32(m, sp - 8u);
        row_a4 = rd32(m, sp - 4u);
        a1 = row_a1 + 0x20u;                    /* 0x001D38 adda.w #$20,a1 */
        a4 = row_a4 + 0x80u;                    /* 0x001D34 adda.w #$80,a4 */
        /* 0x001D3C movem.l a1/a4,-(a7): push the advanced pair again, so the
         * frame memory keeps the last chunk's values (a1 lower address). */
        wr32(m, sp - 8u, a1);
        wr32(m, sp - 4u, a4);
        if (d0-- == 0u)                         /* 0x001D40 dbra d0 ; 0x001D42 -> 0x001C70 */
            break;
    }

    a1 = rd32(m, sp - 8u);                      /* 0x001D44 movem.l (a7)+,a1/a4 */
    a4 = rd32(m, sp - 4u);
    r->d[0] = rd32(m, sp + 0u);                 /* 0x001D48 movem.l (a7)+,d0-d7/a0-a4/a6 */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 0x0Cu);
    r->d[4] = rd32(m, sp + 0x10u);
    r->d[5] = rd32(m, sp + 0x14u);
    r->d[6] = rd32(m, sp + 0x18u);
    r->d[7] = rd32(m, sp + 0x1Cu);
    r->a[0] = rd32(m, sp + 0x20u);
    r->a[1] = rd32(m, sp + 0x24u);
    r->a[2] = rd32(m, sp + 0x28u);
    r->a[3] = rd32(m, sp + 0x2Cu);
    r->a[4] = rd32(m, sp + 0x30u);
    r->a[6] = rd32(m, sp + 0x34u);
    r->a[7] = sp + 0x38u;                       /* 0x001D4C rts */
    return 0;
}
