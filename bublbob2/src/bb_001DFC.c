/* ROM 0x001DFC: draw columns of block-map tiles from the 40-byte-wide padded
 * map at SP+10 starting at column SP+8, screen column SP+6, column count SP+4
 * (0 -> 0x28) into tile RAM (0x630040) and playfield RAM (0x61C100).
 * Fixed: the movem.l d0-d7/a0-a4/a6 prologue frame is written below SP. */
#include "bb_auto.h"

int Bb_001DFC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv[14];
    uint32_t a0, a1, a3, a4, a6;
    uint16_t d0, d2, d4, d5;
    uint32_t d1, d6;
    int i;

    for (i = 0; i < 8; i++)                    /* 0x001DFC movem.l d0-d7/a0-a4/a6,-(a7) */
        sv[i] = r->d[i];
    sv[8] = r->a[0]; sv[9] = r->a[1]; sv[10] = r->a[2];
    sv[11] = r->a[3]; sv[12] = r->a[4]; sv[13] = r->a[6];
    r->a[7] = sp - 56u;                        /* 0x001DFC movem.l d0-d7/a0-a4/a6,-(a7) */
    for (i = 0; i < 14; i++)
        wr32(m, r->a[7] + 4u * (uint32_t)i, sv[i]);

    a0 = rd32(m, sp + 0x0Au);                  /* 0x001E00 movea.l $42(a7),a0 */
    d0 = rd16(m, sp + 0x08u);                  /* 0x001E04 move.w $40(a7),d0 */
    d6 = d0;                                   /* 0x001E08-0x001E0A */
    a0 += (uint32_t)(int32_t)(int16_t)d0;      /* 0x001E0C lea (a0,d0.w),a0 */

    d0 = (uint16_t)((rd16(m, sp + 0x06u) & 0x3Fu) << 8); /* 0x001E10-0x001E18 */
    a1 = 0x00630040u + (uint32_t)(int32_t)(int16_t)d0 * 4u; /* 0x001E1A */
    d0 = (uint16_t)(rd16(m, sp + 0x06u) & 0x3Fu); /* 0x001E22-0x001E26 */
    a4 = 0x0061C100u + (uint32_t)(int32_t)(int16_t)d0 * 2u; /* 0x001E2A */

    d0 = rd16(m, sp + 0x04u);                  /* 0x001E32 move.w $3c(a7),d0 */
    if (d0 == 0u)                              /* 0x001E36 bne */
        d0 = 0x28u;                            /* 0x001E38 move.w #$28,d0 */
    d0 = (uint16_t)(d0 - 1u);                  /* 0x001E3C subq.w #1,d0 */

    for (;;) {
        uint32_t col_a0 = a0, col_a1 = a1, col_a4 = a4; /* 0x001E3E movem.l a0-a1/a4,-(a7) */

        wr32(m, sp - 68u, a0);                 /* 0x001E3E movem.l a0-a1/a4,-(a7) */
        wr32(m, sp - 64u, a1);
        wr32(m, sp - 60u, a4);

        d1 = 0u;                               /* 0x001E42 moveq #0,d1 */
        do {
            d2 = rd8(m, a0);                   /* 0x001E44-0x001E46 move.b (a0),d2 */
            d5 = rd16(m, 0x00001D62u + (uint32_t)d2 * 2u); /* 0x001E48 */
            if (rd8(m, a5 + 0xFFu) & 1u)       /* 0x001E4E btst #0,$ff(a5) */
                /* 0x001E56 (no capture reaches it yet, not counted) */
                d5 = (uint16_t)(d5 + 0x600u);
            wr16(m, a4, d5);                   /* 0x001E5A move.w d5,(a4) */

            if (d2 != 2u) {                    /* 0x001E5C cmpi.w #2,d2 ; beq */
                if ((int16_t)d2 >= 9) {        /* 0x001E64 cmpi.w #9,d2 ; bmi */
                    d2 = (uint16_t)(d2 << 5);  /* 0x001E6A lsl.w #5,d2 */
                    a3 = 0x00001C5Cu + (uint32_t)(int32_t)(int16_t)d2; /* 0x001E6C */
                    for (i = 0; i < 8; i++) {  /* 0x001E74-0x001E82 */
                        wr32(m, a1, rd32(m, a3));
                        a3 += 4u;
                        a1 += 4u;
                    }
                    a1 -= 0x20u;               /* 0x001E84 suba.w #$20,a1 */
                } else {
                    uint16_t st = (uint16_t)(rd16(m, a5 + 0x1ACu) * 0x18u); /* 0x001E8A-0x001E8E */

                    a6 = 0x0000257Au + (uint32_t)(int32_t)(int16_t)st; /* 0x001E92 */
                    d4 = rd16(m, 0x00001D4Eu + (uint32_t)d2 * 2u); /* 0x001E9A */
                    a6 = rd32(m, a6 + (uint32_t)(int32_t)(int16_t)d4); /* 0x001EA2 */
                    if ((int16_t)d2 < 3) {     /* 0x001EA6 cmpi.w #3,d2 ; bpl */
                        uint16_t w = rd8(m, a6); /* 0x001EAC-0x001EAE move.b (a6),d2 */
                        uint16_t d7 = (uint16_t)(d6 % w); /* 0x001EB0-0x001EB4 */
                        uint16_t h = rd8(m, a6 + 1u); /* 0x001EB6-0x001EB8 move.b 1(a6),d3 */

                        d4 = (uint16_t)(d1 % h); /* 0x001EBC-0x001EC0 */
                        d4 = (uint16_t)(d4 * w + d7); /* 0x001EC2-0x001EC4 */
                        d4 = rd16(m, a6 + 2u + (uint32_t)(int32_t)(int16_t)d4 * 2u); /* 0x001EC6 */
                    } else {
                        d4 = rd16(m, a6 - 4u + (uint32_t)(int32_t)(int16_t)d2 * 2u); /* 0x001ECC */
                    }
                    a3 = 0x00021254u + ((uint32_t)d4 << 5); /* 0x001ED0-0x001EDE */
                    for (i = 0; i < 8; i++) {  /* 0x001EE0-0x001EEE */
                        wr32(m, a1, rd32(m, a3));
                        a3 += 4u;
                        a1 += 4u;
                    }
                    a1 -= 0x20u;               /* 0x001EF0 suba.w #$20,a1 */
                }
            }
            a1 += 0x20u;                       /* 0x001EF4 adda.w #$20,a1 */
            a4 += 0x80u;                       /* 0x001EF8 adda.w #$80,a4 */
            d1 += 1u;                          /* 0x001EFC addq.l #1,d1 */
            a0 += 0x28u;                       /* 0x001EFE adda.w #$28,a0 */
        } while ((int16_t)(uint16_t)d1 < 0x1A); /* 0x001F02-0x001F06 */

        d6 += 1u;                              /* 0x001F0A addq.l #1,d6 */
        a4 = col_a4 + 2u;                      /* 0x001F0C-0x001F10 */
        a1 = col_a1 + 0x400u;                  /* 0x001F14 */
        a0 = col_a0 + 1u;                      /* 0x001F18 */
        wr32(m, sp - 68u, a0);                 /* 0x001F1C movem.l a0-a1/a4,-(a7) */
        wr32(m, sp - 64u, a1);
        wr32(m, sp - 60u, a4);
        if (d0-- == 0u)                        /* 0x001F20 dbra d0 */
            break;
    }

    for (i = 0; i < 8; i++)                    /* 0x001F28 movem.l (a7)+ */
        r->d[i] = sv[i];
    r->a[0] = sv[8]; r->a[1] = sv[9]; r->a[2] = sv[10];
    r->a[3] = sv[11]; r->a[4] = sv[12]; r->a[6] = sv[13];
    r->a[7] = sp + 4u;                         /* 0x001F2C rts */
    return 0;
}
