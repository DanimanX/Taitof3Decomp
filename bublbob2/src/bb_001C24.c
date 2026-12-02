/* ROM 0x001C24: draw rows of block-map tiles from the map pointer SP+10
 * starting at row SP+8, text row SP+6, row count SP+4 (0 -> 0x1A) into
 * tile RAM (0x630000) and line/playfield attribute RAM (0x61C000). */
#include "bb_auto.h"

int Bb_001C24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv[14];
    uint32_t a0, a1, a3, a4, a6;
    uint16_t d0, d2, d4, d5;
    uint32_t d1, d6;
    int i;

    for (i = 0; i < 8; i++)
        sv[i] = r->d[i];
    sv[8] = r->a[0]; sv[9] = r->a[1]; sv[10] = r->a[2];
    sv[11] = r->a[3]; sv[12] = r->a[4]; sv[13] = r->a[6];

    a0 = rd32(m, sp + 0x0Au);                  /* 0x001C28 movea.l $42(a7),a0 */
    d0 = rd16(m, sp + 0x08u);                  /* 0x001C2C move.w $40(a7),d0 */
    d6 = d0;                                   /* 0x001C30-0x001C32 */
    d0 = (uint16_t)(d0 * 0x28u);               /* 0x001C34 mulu.w #$28,d0 */
    a0 += (uint32_t)(int32_t)(int16_t)d0;      /* 0x001C38 lea (a0,d0.w),a0 */

    d0 = rd16(m, sp + 0x06u);                  /* 0x001C3C move.w $3e(a7),d0 */
    a1 = 0x00630000u + ((uint32_t)(d0 & 0x1Fu) << 5); /* 0x001C40-0x001C46 */
    d0 = rd16(m, sp + 0x06u);                  /* 0x001C4E move.w $3e(a7),d0 */
    a4 = 0x0061C000u + ((uint32_t)(d0 & 0x3Fu) << 7); /* 0x001C52-0x001C58 */

    /* ROM 0x001C60: entry when a0/a1/a4/d6 are already set, row count at SP+4 */
    d0 = rd16(m, sp + 0x04u);                  /* 0x001C60 move.w $3c(a7),d0 */
    if (d0 == 0u) {                            /* 0x001C64 bne */
        /* 0x001C66 (no capture reaches it yet, not counted) */
        d0 = 0x1Au;
    }
    d0 = (uint16_t)(d0 - 1u);                  /* 0x001C6A subq.w #1,d0 */

    for (;;) {
        uint32_t row_a1 = a1, row_a4 = a4;     /* 0x001C6C movem.l a1/a4,-(a7) */

        d1 = 0u;                               /* 0x001C70 moveq #0,d1 */
        do {
            d2 = rd8(m, a0++);                 /* 0x001C72-0x001C74 move.b (a0)+,d2 */
            d5 = rd16(m, 0x00001D62u + (uint32_t)d2 * 2u); /* 0x001C76 */
            if (rd8(m, a5 + 0xFFu) & 1u)       /* 0x001C7C btst #0,$ff(a5) */
                d5 = (uint16_t)(d5 + 0x600u);  /* 0x001C84 addi.w #$600,d5 */
            wr16(m, a4, d5);                   /* 0x001C88 move.w d5,(a4)+ */
            a4 += 2u;

            if (d2 != 2u) {                    /* 0x001C8A cmpi.w #2,d2 ; beq */
                if ((int16_t)d2 >= 9) {        /* 0x001C92 cmpi.w #9,d2 ; bmi */
                    /* 0x001C98-0x001CB6 (no capture reaches it yet, not counted) */
                    d2 = (uint16_t)(d2 << 5);
                    a3 = 0x00001C5Cu + (uint32_t)(int32_t)(int16_t)d2; /* 0x001C9A */
                    for (i = 0; i < 8; i++) {  /* 0x001CA2-0x001CB0 */
                        wr32(m, a1, rd32(m, a3));
                        a3 += 4u;
                        a1 += 4u;
                    }
                    a1 -= 0x20u;               /* 0x001CB2 suba.w #$20,a1 */
                } else {
                    uint16_t st = (uint16_t)(rd16(m, a5 + 0x1ACu) * 0x18u); /* 0x001CB8-0x001CBC */

                    a6 = 0x0000257Au + (uint32_t)(int32_t)(int16_t)st; /* 0x001CC0 */
                    d4 = rd16(m, 0x00001D4Eu + (uint32_t)d2 * 2u); /* 0x001CC8 */
                    a6 = rd32(m, a6 + (uint32_t)(int32_t)(int16_t)d4); /* 0x001CD0 */
                    if ((int16_t)d2 < 3) {     /* 0x001CD4 cmpi.w #3,d2 ; bpl */
                        uint16_t w = rd8(m, a6++); /* 0x001CDC */
                        uint16_t d7 = (uint16_t)(d1 % w); /* 0x001CDE-0x001CE2 */
                        uint16_t h = rd8(m, a6++); /* 0x001CE6 */

                        d4 = (uint16_t)(d6 % h); /* 0x001CE8-0x001CEC */
                        d4 = (uint16_t)(d4 * w + d7); /* 0x001CEE-0x001CF0 */
                        d4 = rd16(m, a6 + (uint32_t)(int32_t)(int16_t)d4 * 2u); /* 0x001CF2 */
                    } else {
                        d4 = rd16(m, a6 - 4u + (uint32_t)(int32_t)(int16_t)d2 * 2u); /* 0x001CF8 */
                    }
                    a3 = 0x00021254u + ((uint32_t)d4 << 5); /* 0x001CFC-0x001D0A */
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
        } while ((int16_t)(uint16_t)d1 < 0x28); /* 0x001D26-0x001D2A */

        d6 += 1u;                              /* 0x001D2E addq.l #1,d6 */
        a1 = row_a1 + 0x20u;                   /* 0x001D30-0x001D38 */
        a4 = row_a4 + 0x80u;
        if (d0-- == 0u)                        /* 0x001D40 dbra d0 */
            break;
    }

    for (i = 0; i < 8; i++)                    /* 0x001D48 movem.l (a7)+ */
        r->d[i] = sv[i];
    r->a[0] = sv[8]; r->a[1] = sv[9]; r->a[2] = sv[10];
    r->a[3] = sv[11]; r->a[4] = sv[12]; r->a[6] = sv[13];
    r->a[7] = sp + 4u;                         /* 0x001D4C rts */
    return 0;
}
