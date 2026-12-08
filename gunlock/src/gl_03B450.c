/* ROM 0x03B450: one step of a wind/trail effect: stores state 0x3B458, takes
 * the next signed byte from the table at (A4)+0x60 (negative byte = done:
 * clears (A4).w), draws through 0x02D544, then applies the 7/8 and 15/16
 * decays to the a4+0x18 / a4+0x1C velocities and to the a4+8 / a4+0xC
 * positions. */
#include "gl_auto.h"

int Gl_03B450(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a0, d0, d1, d5;
    int32_t b;

    wr32(m, a4 + 4u, 0x0003B458u);                /* 0x03B450 move.l #$3b458,$4(a4) */

    a0 = rd32(m, a4 + 0x60u);                     /* 0x03B458 movea.l $60(a4),a0 */
    b = (int8_t)rd8(m, a0);                       /* 0x03B45C move.b (a0)+,d5 */
    a0 += 1u;
    d5 = (r->d[5] & 0xFFFF0000u) | (uint16_t)(int16_t)b; /* 0x03B45E ext.w d5 */
    if (b < 0) {                                  /* 0x03B460 bmi */
        wr16(m, a4, 0x0000u);                     /* 0x03B4A4 clr.w (a4) */
        r->d[5] = d5;
        r->a[7] = sp + 4u;                        /* 0x03B4A6 rts */
        return 0;
    }

    wr32(m, a4 + 0x60u, a0);                      /* 0x03B462 move.l a0,$60(a4) */
    d0 = rd32(m, a4 + 0x08u);                     /* 0x03B466 move.l $8(a4),d0 */
    d1 = rd32(m, a4 + 0x0Cu);                     /* 0x03B46A move.l $c(a4),d1 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[3] = 0x0000000Au;                        /* 0x03B46E moveq #$a,d3 */
    r->d[5] = d5;
    r->a[0] = rd32(m, a4 + 0x64u);                /* 0x03B470 movea.l $64(a4),a0 */
    push_long(m, r, 0x0003B47Au);                 /* 0x03B474 jsr $2d544.l */
    if (Gl_02D544(m, r) < 0)
        return -1;

    d1 = rd32(m, a4 + 0x18u);                     /* 0x03B47A move.l $18(a4),d1 */
    d0 = d1;                                      /* 0x03B47E move.l d1,d0 */
    d0 = (uint32_t)((int32_t)d0 >> 5);            /* 0x03B480 asr.l #$5,d0 */
    d1 -= d0;                                     /* 0x03B482 sub.l d0,d1 */
    wr32(m, a4 + 0x18u, d1);                      /* 0x03B484 move.l d1,$18(a4) */
    d0 = rd32(m, a4 + 0x08u);
    wr32(m, a4 + 0x08u, d0 + d1);                 /* 0x03B488 add.l d1,$8(a4) */

    d0 = rd32(m, 0x4056B4u);                      /* 0x03B48C move.l -$294c(a5),d0 */
    d1 = rd32(m, a4 + 0x1Cu);                     /* 0x03B490 move.l $1c(a4),d1 */
    d0 -= d1;                                     /* 0x03B494 sub.l d1,d0 */
    d0 = (uint32_t)((int32_t)d0 >> 4);            /* 0x03B496 asr.l #$4,d0 */
    d1 += d0;                                     /* 0x03B498 add.l d0,d1 */
    wr32(m, a4 + 0x1Cu, d1);                      /* 0x03B49A move.l d1,$1c(a4) */
    {
        uint32_t t = rd32(m, a4 + 0x0Cu);
        wr32(m, a4 + 0x0Cu, t + d1);              /* 0x03B49E add.l d1,$c(a4) */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] = sp + 4u;                            /* 0x03B4A2 rts */
    return 0;
}
