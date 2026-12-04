/* ROM 0x00A7D8: draw a 0x20 x 0xE0 block of 0x5A5A5A5A into (A5-0xAE4), a
 * pointer that walks 4 bytes per row while each row covers 0x400-byte-spaced
 * columns (the two 16.16 accumulators A5-0xAEC / A5-0xAE8 get 8 steps of
 * *(SP+0x28) / *(SP+0x24) per column, then *(SP+0x20) / *(SP+0x1C) per row).
 * The arguments are 8 longs and the rtd pops them (0x20 bytes).
 *
 *   00A7D8  movem.l d0-d3,-(a7)
 *   00A7DC  A5-0xAE4 = 0x630000 ; A5-0xAEC = arg8 ; A5-0xAE8 = arg7
 *   00A7F0  A5-0xAF6 = 0
 *   00A7F6  row: d5 = 0 ; d6 = A5-0xAEC ; d7 = A5-0xAE8 ; A0 = A5-0xAE4
 *   00A806  col: 8 x (d6 += arg6 ; d7 += arg5) ; (A0) = 0x5A5A5A5A ;
 *           A0 += 0x400 ; d5++ ; until d5 == 0x20
 *   00A86A  A5-0xAEC += arg4 ; A5-0xAE8 += arg3 ; A5-0xAE4 += 4 ;
 *           A5-0xAF6++ ; until A5-0xAF6 == 0xE0
 *   00A88C  movem.l (a7)+,d0-d3 ; rtd #$20
 *
 * d4 (0x5A5A5A5A), d5, d6, d7 and a0 are left changed; d0-d3 come back from
 * the saved frame. The drawn block lands in 0x630000-0x63837C. */
#include "bb_auto.h"

int Bb_00A7D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7] - 16u;                /* 0x00A7D8 movem.l d0-d3,-(a7) */
    uint32_t a0;
    uint32_t d5, d6, d7;
    int i;

    wr32(m, sp, r->d[0]);                       /* 0x00A7D8 */
    wr32(m, sp + 4u, r->d[1]);
    wr32(m, sp + 8u, r->d[2]);
    wr32(m, sp + 12u, r->d[3]);

    wr32(m, a5 - 0x0AE4u, 0x00630000u);         /* 0x00A7DC */
    wr32(m, a5 - 0x0AECu, rd32(m, sp + 0x30u)); /* 0x00A7E4 (arg8) */
    wr32(m, a5 - 0x0AE8u, rd32(m, sp + 0x2Cu)); /* 0x00A7EA (arg7) */
    wr16(m, a5 - 0x0AF6u, 0u);                  /* 0x00A7F0 */
    for (;;) {
        d5 = 0u;                                /* 0x00A7F6 */
        d6 = rd32(m, a5 - 0x0AECu);             /* 0x00A7FA */
        d7 = rd32(m, a5 - 0x0AE8u);             /* 0x00A7FE */
        a0 = rd32(m, a5 - 0x0AE4u);             /* 0x00A802 */
        do {
            for (i = 0; i < 8; i++) {           /* 0x00A806-0x00A852 (nop ; add.l x2) */
                d6 += rd32(m, sp + 0x28u);
                d7 += rd32(m, sp + 0x24u);
            }
            r->d[4] = 0x5A5A5A5Au;              /* 0x00A856 */
            wr32(m, a0, 0x5A5A5A5Au);           /* 0x00A85C */
            a0 += 0x400u;                       /* 0x00A85E adda.w #$400,a0 */
            d5 = (d5 & 0xFFFF0000u) | (uint16_t)(d5 + 1u); /* 0x00A862 */
        } while ((uint16_t)d5 != 0x20u);        /* 0x00A864-0x00A868 */
        wr32(m, a5 - 0x0AECu, rd32(m, a5 - 0x0AECu) + rd32(m, sp + 0x20u)); /* 0x00A86A */
        wr32(m, a5 - 0x0AE8u, rd32(m, a5 - 0x0AE8u) + rd32(m, sp + 0x1Cu)); /* 0x00A872 */
        wr32(m, a5 - 0x0AE4u, rd32(m, a5 - 0x0AE4u) + 4u);                  /* 0x00A87A */
        wr16(m, a5 - 0x0AF6u, (uint16_t)(rd16(m, a5 - 0x0AF6u) + 1u));      /* 0x00A87E */
        if (rd16(m, a5 - 0x0AF6u) == 0x00E0u)                               /* 0x00A882-0x00A888 */
            break;
    }
    r->d[3] = rd32(m, sp + 12u);                /* 0x00A88C movem.l (a7)+,d0-d3 */
    r->d[2] = rd32(m, sp + 8u);
    r->d[1] = rd32(m, sp + 4u);
    r->d[0] = rd32(m, sp);
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[7] = sp + 16u + 4u + 0x20u;            /* 0x00A890 rtd #$20 */
    return 0;
}
