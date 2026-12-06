/* ROM 0x001C60: draw rows of block-map tiles from the map pointer A0 starting
 * Fixed: SP - the capture stops at the 0x001D4C rts, so the final pop is 56 not 60.
 * Fixed (Codewhale, stack check): the movem.l a1/a4 row-pointer frame at
 * 0x001C6C / 0x001D3C is written and popped each row iteration.
 * at row D6, text row A1 (0x630000 + (row&0x1F)*0x20) and line/playfield
 * attribute row A4 (0x61C000 + (row&0x3F)*0x80); row count at SP+0x3C
 * (0 -> 0x1A). This is the second half of 0x001C24 (its prologue sets A0,
 * A1, A4 and D6 from the stack arguments); entered here the epilogue at
 * 0x1D48 still pops d0-d7/a0-a4/a6, so the routine is only meaningful with
 * that frame on the stack.
 * Note the entry at 0x001C60 has no branch or pointer reference to it: it is
 * the fall-through label after the prologue's LEA pair. */
#include "bb_auto.h"

int Bb_001C60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t a0 = r->a[0], a1 = r->a[1], a4 = r->a[4], a3, a6;
    uint32_t d1 = 0u, d6 = r->d[6];
    uint16_t d0, d2, d4, d5, d7;
    int i;

    d0 = rd16(m, sp + 0x3Cu);                  /* 0x001C60 move.w $3c(a7),d0 */
    if (d0 == 0u)                              /* 0x001C64 bne */
        d0 = 0x1Au;                            /* 0x001C66 move.w #$1a,d0 */
    d0 = (uint16_t)(d0 - 1u);                  /* 0x001C6A subq.w #1,d0 */

    for (;;) {
        uint32_t row_a1 = a1, row_a4 = a4;     /* 0x001C6C movem.l a1/a4,-(a7) */

        wr32(m, sp - 8u, a1);                  /* save the two row pointers */
        wr32(m, sp - 4u, a4);
        r->a[7] = sp - 8u;

        d1 = 0u;                               /* 0x001C70 moveq #0,d1 */
        do {
            d2 = rd8(m, a0);                   /* 0x001C72 moveq #0,d2 ; 0x001C74 move.b (a0)+,d2 */
            a0 += 1u;
            d5 = rd16(m, 0x00001D62u + (uint32_t)d2 * 2u); /* 0x001C76 */
            if (rd8(m, a5 + 0xFFu) & 1u)       /* 0x001C7C btst #0,$ff(a5) */
                d5 = (uint16_t)(d5 + 0x600u);  /* 0x001C84 addi.w #$600,d5 */
            wr16(m, a4, d5);                   /* 0x001C88 move.w d5,(a4)+ */
            a4 += 2u;

            if (d2 != 2u) {                    /* 0x001C8A cmpi.w #2,d2 ; beq */
                if (d2 >= 9u) {                /* 0x001C92 cmpi.w #9,d2 ; bmi */
                    d2 = (uint16_t)(d2 << 5);  /* 0x001C98 lsl.w #5,d2 */
                    a3 = 0x00001C5Cu + (uint32_t)(int32_t)(int16_t)d2; /* 0x001C9A */
                    for (i = 0; i < 8; i++) {  /* 0x001CA2-0x001CB0 */
                        wr32(m, a1, rd32(m, a3));
                        a3 += 4u;
                        a1 += 4u;
                    }
                    a1 -= 0x20u;               /* 0x001CB2 suba.w #$20,a1 */
                } else {
                    uint16_t st = (uint16_t)(rd16(m, a5 + 0x1ACu) * 0x18u); /* 0x001CB8-0x001CBC */
                    uint16_t w, h;

                    a6 = 0x0000257Au + (uint32_t)(int32_t)(int16_t)st; /* 0x001CC0 */
                    d4 = rd16(m, 0x00001D4Eu + (uint32_t)d2 * 2u); /* 0x001CC8 */
                    a6 = rd32(m, a6 + (uint32_t)(int32_t)(int16_t)d4); /* 0x001CD0 */
                    if (d2 < 3u) {             /* 0x001CD4 cmpi.w #3,d2 ; bpl */
                        w = rd8(m, a6);        /* 0x001CDC move.b (a6)+,d2 */
                        a6 += 1u;
                        d7 = (uint16_t)(d1 % w); /* 0x001CDE-0x001CE2 divu.w d2,d7 */
                        h = rd8(m, a6);        /* 0x001CE6 move.b (a6)+,d3 */
                        a6 += 1u;
                        d4 = (uint16_t)(d6 % h); /* 0x001CE8-0x001CEC divu.w d3,d4 */
                        d4 = (uint16_t)(d4 * w + d7); /* 0x001CEE-0x001CF0 */
                        d4 = rd16(m, a6 + (uint32_t)(int32_t)(int16_t)d4 * 2u); /* 0x001CF2 */
                    } else {
                        d4 = rd16(m, a6 - 4u + (uint32_t)(int32_t)(int16_t)d2 * 2u); /* 0x001CF8 */
                    }
                    a3 = 0x00021254u + (((uint32_t)d4 & 0xFFFFu) << 5); /* 0x001CFC-0x001D0A */
                    for (i = 0; i < 8; i++) {  /* 0x001D0C-0x001D1A */
                        wr32(m, a1, rd32(m, a3));
                        a3 += 4u;
                        a1 += 4u;
                    }
                    a1 -= 0x20u;               /* 0x001D1C suba.w #$20,a1 */
                }
            }
            a1 += 0x400u;                      /* 0x001D20 adda.w #$400,a1 */
            d1 += 1u;                          /* 0x001D24 addq.l #1,d1 */
        } while ((uint16_t)d1 < 0x28u);        /* 0x001D26 cmpi.w #$28,d1 ; bmi.w */

        d6 += 1u;                              /* 0x001D2E addq.l #1,d6 */
        r->a[7] = sp;                          /* 0x001D30 movem.l (a7)+,a1/a4 */
        a1 = row_a1 + 0x20u;                   /* 0x001D34 ; 0x001D38 */
        a4 = row_a4 + 0x80u;
        wr32(m, sp - 8u, a1);                  /* 0x001D3C movem.l a1/a4,-(a7) */
        wr32(m, sp - 4u, a4);
        r->a[7] = sp - 8u;
        if (d0-- == 0u)                        /* 0x001D40 dbra d0 */
            break;
    }

    r->a[7] = sp;                              /* 0x001D44 movem.l (a7)+,a1/a4 */
    r->d[0] = rd32(m, sp);                     /* 0x001D48 movem.l (a7)+,d0-d7/a0-a4/a6 */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->d[4] = rd32(m, sp + 16u);
    r->d[5] = rd32(m, sp + 20u);
    r->d[6] = rd32(m, sp + 24u);
    r->d[7] = rd32(m, sp + 28u);
    r->a[0] = rd32(m, sp + 32u);
    r->a[1] = rd32(m, sp + 36u);
    r->a[2] = rd32(m, sp + 40u);
    r->a[3] = rd32(m, sp + 44u);
    r->a[4] = rd32(m, sp + 48u);
    r->a[6] = rd32(m, sp + 52u);
    r->a[7] += 56u;   /* 0x001D4C: capture stops at the rts, no return-address pop */
    return 0;
}
