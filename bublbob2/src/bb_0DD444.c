/* ROM 0x0DD444: initialise one effect object (A6) with a random-ish angle:
 * Fixed: SP - the capture stops at the 0x0DD4B4 rts, so no +4 for the return address.
 * copy the long at (A4) into (A3), discard the four stack longs the caller
 * pushed, set the countdown fields +0x26/+0x2A to 0x0DC684 and +0x2E word to
 * 0, aim from the object position (+6/+0xA) at (0xA00000,0x800000) with
 * 0x0BDC16, turn the measured angle word into a velocity via 0x0BDD3E at
 * speed 0x10, store the x/y speeds at +0x68/+0x6C and bump the phase byte
 * +0x73.
 *
 *   0x0DD444 move.l (a4),(a3) ; lea $10(a7),a7
 *   0x0DD44A +0x26 = +0x2A = 0x0DC684 ; +0x2E word = 0
 *   0x0DD45C push 0xA00000,0x800000,+6(a6),+0xA(a6),word 0,long 0
 *   0x0DD47A jsr $0BDC16 ; d0 = word at 4(a7) >> 8 (angle byte)
 *   0x0DD48C push word 0x10 (speed), long 0, long 0 ; jsr $0BDD3E
 *   0x0DD4A2 +0x68 = 4(a7) ; +0x6C = (a7) ; +0x73 += 1 ; rts
 * Fixed: inlined 0x0BDC16 with its movem.l d0-d4/a0-a2,-(a7) save.
 */
#include "bb_auto.h"

/* ROM 0x0BDC16: measure angle and distance between two 16.16 positions.
 * Same logic as Bb_0BDC16, plus its movem.l d0-d4/a0-a2,-(a7) save. */
static void h_0BDC16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t y, x, factor;
    unsigned octant = 0u, index = 32u;
    int16_t ratio;
    uint16_t angle;

    wr32(m, sp - 32u, r->d[0]);                    /* 0x0BDC16 movem.l d0-d4/a0-a2,-(a7) */
    wr32(m, sp - 28u, r->d[1]);
    wr32(m, sp - 24u, r->d[2]);
    wr32(m, sp - 20u, r->d[3]);
    wr32(m, sp - 16u, r->d[4]);
    wr32(m, sp - 12u, r->a[0]);
    wr32(m, sp - 8u, r->a[1]);
    wr32(m, sp - 4u, r->a[2]);
    y = rd32(m, sp + 18u) - rd32(m, sp + 10u);     /* 0x0BDC1A-0x0BDC2C */
    x = rd32(m, sp + 22u) - rd32(m, sp + 14u);     /* 0x0BDC1E-0x0BDC3A */
    if (y & 0x80000000u) {                         /* 0x0BDC2E-0x0BDC36 */
        octant = 1u;
        y = 0u - y;
    } else if (y == 0u) {
        y = 1u;
    }
    if (x & 0x80000000u) {                         /* 0x0BDC3C-0x0BDC44 */
        octant += 2u;
        x = 0u - x;
    } else if (x == 0u) {
        x = 1u;
    }
    if ((int32_t)y >= (int32_t)x) {                /* 0x0BDC48-0x0BDC4E */
        uint32_t tmp = x;
        x = y;
        y = tmp;
        octant += 4u;
    }
    ratio = (int16_t)((y << 8) / x);               /* 0x0BDC50-0x0BDC52 */
    while (ratio <= (int16_t)rd16(m, 0x0BDC9Cu + 2u * (index - 1u))) {
        if (--index == 0u)
            break;
    }
    angle = (uint16_t)index;                       /* 0x0BDC62-0x0BDC66 */
    if (rd16(m, 0x0BDCDEu + 4u * octant) != 0u)
        angle = (uint16_t)(0u - angle);
    angle = (uint16_t)(angle + rd16(m, 0x0BDCDCu + 4u * octant));
    factor = rd16(m, 0x0BDCFCu + 2u * index);      /* 0x0BDC7C */
    wr32(m, sp + 4u, (factor * (x >> 16)) << 4);   /* 0x0BDC84-0x0BDC8E */
    wr8(m, sp + 8u, (uint8_t)angle);               /* 0x0BDC92 */
    r->a[7] += 4u;                                 /* 0x0BDC96-0x0BDC9A */
}

int Bb_0DD444(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], sp = r->a[7];
    uint16_t d0;

    wr32(m, r->a[3], rd32(m, r->a[4]));        /* 0x0DD444 move.l (a4),(a3) */
    r->a[7] = sp + 0x10u;                       /* 0x0DD446 lea $10(a7),a7 */

    wr32(m, a6 + 0x26u, 0x000DC684u);           /* 0x0DD44A */
    wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));   /* 0x0DD452 */
    wr16(m, a6 + 0x2Eu, 0u);                    /* 0x0DD458 */

    push_long(m, r, 0x00A00000u);               /* 0x0DD45C */
    push_long(m, r, 0x00800000u);               /* 0x0DD462 */
    push_long(m, r, rd32(m, a6 + 0x6u));        /* 0x0DD468 */
    push_long(m, r, rd32(m, a6 + 0xAu));        /* 0x0DD46C */
    push_word(m, r, 0u);                        /* 0x0DD470 */
    push_long(m, r, 0u);                        /* 0x0DD474 */
    push_long(m, r, 0x000DD480u);               /* 0x0DD47A jsr $0BDC16 */
    h_0BDC16(m, r);

    d0 = rd16(m, r->a[7] + 4u);                 /* 0x0DD480 move.w 4(a7),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] += 0x16u;                           /* 0x0DD484 adda.w #$16,a7 */
    d0 = (uint16_t)(d0 >> 8);                   /* 0x0DD488 lsr.w #$8,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    push_word(m, r, d0);                        /* 0x0DD48A */
    push_word(m, r, 0x10u);                     /* 0x0DD48C */
    push_long(m, r, 0u);                        /* 0x0DD490 */
    push_long(m, r, 0u);                        /* 0x0DD496 */
    push_long(m, r, 0x000DD4A2u);               /* 0x0DD49C jsr $0BDD3E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;

    wr32(m, a6 + 0x68u, rd32(m, r->a[7] + 4u)); /* 0x0DD4A2 */
    wr32(m, a6 + 0x6Cu, rd32(m, r->a[7] + 0u)); /* 0x0DD4A8 */
    r->a[7] += 0x0Cu;                           /* 0x0DD4AC adda.w #$c,a7 */
    wr8(m, a6 + 0x73u, (uint8_t)(rd8(m, a6 + 0x73u) + 1u)); /* 0x0DD4B0 */
    /* 0x0DD4B4: capture stops at the rts (no return-address pop) */
    return 0;
}
