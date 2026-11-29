/* ROM 0x16BD8A: "reach the target height" gate. With the object at A4, take
 * the actor pointer A4+0xC8, form its height word +0x0C + 0x10 and only let it
 * through when it moved the right way (up when A4+0xAC is set, down when it is
 * clear) past the stored goal A4+0x46. On acceptance store the height and its
 * +0x20 ceiling (A4+0xC0/A4+0xC2), arm the counter words, set the actor state
 * to 1 (or 0x0B when the bit-field flag A4+0x5E{11:1} is set), install the
 * next task 0x16C28C with A4+0x34 as its work area, run the 0x005C16 bump and
 * clear A4+0x44. */
#include "ea_auto.h"

/* 0x005C16: advance the game's counter through 0x001338 (long at A5-0x785E
 * times 7 plus 5, stored back) and copy its low word into A4+0xEE. */
static void call_005C16(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00005C1Au);                  /* 005C16 jsr $1338.w */
    Ea_001338(m, r);                               /* 0x001338 */
    wr16(m, r->a[4] + 0x00EEu,                     /* 005C1A move.w -$785e(a5) */
         rd16(m, r->a[5] - 0x785Eu));
    r->a[7] += 4u;                                 /* 005C20 rts */
}

int Ea_16BD8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint32_t d0 = r->d[0];
    uint16_t v;

    a0 = rd32(m, a4 + 0x00C8u);                    /* 16BD8A movea.l c8(a4),a0 */
    r->a[0] = a0;
    v = (uint16_t)(rd16(m, a0 + 0x0Cu) + 0x10u);   /* 16BD8E move.w c(a0),d0 */
    d0 = (d0 & 0xFFFF0000u) | v;                   /* 16BD92 addi.w #$10 */

    if (rd16(m, a4 + 0x00ACu) != 0) {              /* 16BD96 tst.w ac(a4)/beq */
        if ((int16_t)v > (int16_t)rd16(m, a4 + 0x46u)) /* 16BD9C cmp / bgt */
            goto done;
    } else {
        if ((int16_t)v < (int16_t)rd16(m, a4 + 0x46u)) /* 16BDA4 cmp / blt */
            goto done;
    }

    wr16(m, a4 + 0x0046u, v);                      /* 16BDAA move.w d0,46(a4) */
    v = rd16(m, a0 + 0x0Cu);                       /* 16BDAE move.w c(a0),d0 */
    d0 = (d0 & 0xFFFF0000u) | v;
    wr16(m, a4 + 0x00C0u, v);                      /* 16BDB2 move.w d0,c0(a4) */
    v = (uint16_t)(v + 0x20u);                     /* 16BDB6 addi.w #$20 */
    d0 = (d0 & 0xFFFF0000u) | v;
    wr16(m, a4 + 0x00C2u, v);                      /* 16BDBA move.w d0,c2(a4) */
    wr16(m, a4 + 0x00C6u, 0xFFFFu);                /* 16BDBE move.w #$ffff */
    wr16(m, a4 + 0x00C4u, 0xFFFFu);                /* 16BDC4 move.w #$ffff */
    wr16(m, a0 + 0x0006u, 1u);                     /* 16BDCA move.w #1,6(a0) */

    /* 16BDD0 bfset {4:1} on the byte at A4+0x5e: bit 4 counted from the MSB */
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) | 0x08u));
    /* 16BDD6 bfclr {2:1}: bit 2 from the MSB of the same byte */
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & ~0x20u));
    /* 16BDDC bftst {11:1}: bit 11 -> the next byte, bit 3 from its MSB */
    if (rd8(m, a4 + 0x5Fu) & 0x10u)                /* 16BDE2 beq */
        wr16(m, a0 + 0x0006u, 0x000Bu);            /* 16BDE4 move.w #$b */

    wr32(m, a4 + 0x001Cu, 0x0016C28Cu);            /* 16BDEA move.l #$16c28c */
    a0 = a4 + 0x0034u;                             /* 16BDF2 lea.l 34(a4),a0 */
    r->a[0] = a0;
    wr32(m, a4 + 0x0020u, a0);                     /* 16BDF6 move.l a0,20(a4) */
    push_long(m, r, 0x0016BDFEu);                  /* 16BDFA jsr $5c16.w */
    call_005C16(m, r);
    wr16(m, a4 + 0x0044u, 0u);                     /* 16BDFE clr.w 44(a4) */

done:
    r->d[0] = d0;
    r->a[7] = sp + 4u;                             /* 16BE02 rts */
    return 0;
}
