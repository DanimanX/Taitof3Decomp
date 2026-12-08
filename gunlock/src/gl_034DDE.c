/* ROM 0x034DDE: build a fixed 11-word command block (constants interleaved with
 * words pulled from A4) plus D5/D1/D4/(A4) on the stack below A0, then rts. */
#include "gl_auto.h"

int Gl_034DDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t d5 = r->d[5];
    uint32_t sp = r->a[7];

    /* 0x034DDE subq.l #$8,a0 ; 0x034DE0 move.w #$7700,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0x7700u);

    /* 0x034DE4 subq.l #$8,a0 ; 0x034DE6 move.w (a4)+,(a0) */
    a0 -= 8u;
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;

    /* 0x034DE8 subq.l #$8,a0 ; 0x034DEA move.w #$CF00,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0xCF00u);

    /* 0x034DEE subq.l #$8,a0 ; 0x034DF0 move.w (a4)+,(a0) */
    a0 -= 8u;
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;

    /* 0x034DF2 subq.l #$8,a0 ; 0x034DF4 move.w #$7F00,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0x7F00u);

    /* 0x034DF8 subq.l #$8,a0 ; 0x034DFA move.w (a4)+,(a0) */
    a0 -= 8u;
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;

    /* 0x034DFC subq.l #$8,a0 ; 0x034DFE move.w #$CF00,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0xCF00u);

    /* 0x034E02 subq.l #$8,a0 ; 0x034E04 move.w (a4)+,(a0) */
    a0 -= 8u;
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;

    /* 0x034E06 subq.l #$8,a0 ; 0x034E08 move.w #$7F00,(a0) */
    a0 -= 8u;
    wr16(m, a0, 0x7F00u);

    /* 0x034E0C subq.l #$8,a0 ; 0x034E0E move.w (a4)+,(a0) */
    a0 -= 8u;
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;

    /* 0x034E10 subq.l #$8,a0 */
    a0 -= 8u;

    /* 0x034E12 ori.w #$0B00,d5 (low word only) */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 | 0x0B00u);

    /* 0x034E16 move.w d5,(a0) */
    wr16(m, a0, (uint16_t)d5);

    /* 0x034E18 move.l d1,-(a0) */
    a0 -= 4u;
    wr32(m, a0, r->d[1]);

    /* 0x034E1A move.w d4,-(a0) */
    a0 -= 2u;
    wr16(m, a0, (uint16_t)r->d[4]);

    /* 0x034E1C move.w (a4),-(a0)  (A4 is NOT advanced here) */
    a0 -= 2u;
    wr16(m, a0, rd16(m, a4));

    /* 0x034E1E rts */
    r->a[0] = a0;
    r->a[4] = a4;
    r->d[5] = d5;
    r->a[7] = sp + 4u;
    return 0;
}
