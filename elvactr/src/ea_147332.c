/* ROM 0x147332: publish the object position A4+4/+8 into the two A5-relative
 * scroll/camera word pairs. The first pair is the position relative to the
 * camera at A4+0x22/+0x26 (high words after the swap); the second pair is the
 * position shifted right by 3 and biased by the two screen bases.
 *
 *   147332  D0 = +4 - +0x22, D1 = +8 - +0x26 ; swap ; words A5-0x7EFA/-0x7EF6
 *           and A5-0x7F02/-0x7EFE
 *   147356  D0/D1 = +4/+8 asr 3, D2/D3 = copies, += 0x408000/0x8000 and
 *           0x418000/0x18000; swap; words A5-0x7F0A/-0x7F06 and
 *           A5-0x7F12/-0x7F0E */
#include "ea_auto.h"

static uint32_t s_swap16(uint32_t v)
{
    return (v << 16) | (v >> 16);
}

int Ea_147332(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2, d3;

    d0 = rd32(m, a4 + 0x04u);                          /* 0x147332 move.l $4(a4),d0 */
    d1 = rd32(m, a4 + 0x08u);                          /* 0x147336 move.l $8(a4),d1 */
    d0 -= rd32(m, a4 + 0x22u);                         /* 0x14733A sub.l $22(a4),d0 */
    d1 -= rd32(m, a4 + 0x26u);                         /* 0x14733E sub.l $26(a4),d1 */
    d0 = s_swap16(d0);                                 /* 0x147342 swap d0 */
    d1 = s_swap16(d1);                                 /* 0x147344 swap d1 */
    wr16(m, a5 - 0x7EFAu, (uint16_t)d0);               /* 0x147346 move.w d0,-$7efa(a5) */
    wr16(m, a5 - 0x7EF6u, (uint16_t)d1);               /* 0x14734A move.w d1,-$7ef6(a5) */
    wr16(m, a5 - 0x7F02u, (uint16_t)d0);               /* 0x14734E move.w d0,-$7f02(a5) */
    wr16(m, a5 - 0x7EFEu, (uint16_t)d1);               /* 0x147352 move.w d1,-$7efe(a5) */

    d0 = rd32(m, a4 + 0x04u);                          /* 0x147356 move.l $4(a4),d0 */
    d1 = rd32(m, a4 + 0x08u);                          /* 0x14735A move.l $8(a4),d1 */
    d0 = (uint32_t)((int32_t)d0 >> 3);                 /* 0x14735E asr.l #3,d0 */
    d1 = (uint32_t)((int32_t)d1 >> 3);                 /* 0x147360 asr.l #3,d1 */
    d2 = d0;                                           /* 0x147362 move.l d0,d2 */
    d3 = d1;                                           /* 0x147364 move.l d1,d3 */
    d0 += 0x408000u;                                   /* 0x147366 addi.l #$408000,d0 */
    d1 += 0x8000u;                                     /* 0x14736C addi.l #$8000,d1 */
    d2 += 0x418000u;                                   /* 0x147372 addi.l #$418000,d2 */
    d3 += 0x18000u;                                    /* 0x147378 addi.l #$18000,d3 */
    d0 = s_swap16(d0);                                 /* 0x14737E swap d0 */
    d1 = s_swap16(d1);                                 /* 0x147380 swap d1 */
    d2 = s_swap16(d2);                                 /* 0x147382 swap d2 */
    d3 = s_swap16(d3);                                 /* 0x147384 swap d3 */
    wr16(m, a5 - 0x7F0Au, (uint16_t)d0);               /* 0x147386 move.w d0,-$7f0a(a5) */
    wr16(m, a5 - 0x7F06u, (uint16_t)d1);               /* 0x14738A move.w d1,-$7f06(a5) */
    wr16(m, a5 - 0x7F12u, (uint16_t)d2);               /* 0x14738E move.w d2,-$7f12(a5) */
    wr16(m, a5 - 0x7F0Eu, (uint16_t)d3);               /* 0x147392 move.w d3,-$7f0e(a5) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[7] = r->a[7] + 4u;                            /* 0x147396 rts */
    return 0;
}
