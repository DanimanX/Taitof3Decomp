/* ROM 0x000D9C: expand D2.w runs of D1.w-bit RGB deltas into the 0x18-byte
 * records at 0x410000 + D6 (the palette-ramp table):
 *
 *   000D9C  a2 = 0x410000 + d6 ; d6 = d1.w (shift count) ; d7 = d2.w - 1
 *   000DAA  for each of D2.w iterations:
 *             d0 = long[a0++] ; d1 = d0 ; d2 = d0
 *             d3 = long[a1++] ; d4 = d3 ; d5 = d3
 *             (a2)+0x00 = start red   = d0 & 0xFF0000
 *             (a2)+0x0C = (end-start red) asr d6, end from d3 & 0xFF0000
 *             (a2)+0x04 = start green = (d1 & 0xFF00) << 8
 *             (a2)+0x10 = same delta for green
 *             (a2)+0x08 = start blue  = (d2 & 0xFF) << 16
 *             (a2)+0x14 = same delta for blue
 *             a2 += 0x18
 *   000E0C  rts
 */
#include "ea_auto.h"

/* asr.l: the 68020 uses the low 6 bits of the count; 32..63 shift out every
 * non-sign bit. */
static uint32_t asr_long(uint32_t v, uint32_t count)
{
    unsigned n = (unsigned)(count & 63u);

    if (n >= 32u)
        return ((int32_t)v < 0) ? 0xFFFFFFFFu : 0u;
    return (uint32_t)((int32_t)v >> n);
}

int Ea_000D9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = 0x00410000u + r->d[6];      /* 0x000D9C lea / 0x000DA2 adda.l */
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3 = r->d[3], d4 = r->d[4], d5 = r->d[5];
    uint32_t d6 = (r->d[6] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu); /* 0x000DA4 */
    uint32_t d7 = ((r->d[2] & 0xFFFFu) - 1u) & 0xFFFFu;          /* 0x000DA6/8 */
    uint32_t a0 = r->a[0], a1 = r->a[1];
    unsigned i, n = (unsigned)(r->d[2] & 0xFFFFu);

    for (i = 0; i < n; i++) {
        /* 0x000DAA move.l (a0)+,d0 ; 0x000DAC/0x000DAE copies ;
         * 0x000DB0 move.l (a1)+,d3 ; copies */
        d0 = rd32(m, a0); a0 += 4u;
        d1 = d0;
        d2 = d0;
        d3 = rd32(m, a1); a1 += 4u;
        d4 = d3;
        d5 = d3;

        /* red */
        d0 &= 0x00FF0000u;                    /* 0x000DB6 andi.l #$ff0000 */
        wr32(m, a2, d0);                      /* 0x000DBC */
        d3 &= 0x00FF0000u;                    /* 0x000DBE */
        d3 -= d0;                             /* 0x000DC4 */
        d3 = asr_long(d3, d6);                /* 0x000DC6 eca3 */
        wr32(m, a2 + 0x0Cu, d3);              /* 0x000DC8 */

        /* green */
        d1 &= 0x0000FF00u;                    /* 0x000DCC */
        d1 <<= 8;                             /* 0x000DD2 */
        wr32(m, a2 + 0x04u, d1);              /* 0x000DD4 */
        d4 &= 0x0000FF00u;                    /* 0x000DD8 */
        d4 <<= 8;                             /* 0x000DDE */
        d4 -= d1;                             /* 0x000DE0 */
        d4 = asr_long(d4, d6);                /* 0x000DE2 */
        wr32(m, a2 + 0x10u, d4);              /* 0x000DE4 */

        /* blue */
        d2 &= 0x000000FFu;                    /* 0x000DE8 */
        d2 = (d2 << 16) | (d2 >> 16);         /* 0x000DEE swap d2 */
        wr32(m, a2 + 0x08u, d2);              /* 0x000DF0 */
        d5 &= 0x000000FFu;                    /* 0x000DF4 */
        d5 = (d5 << 16) | (d5 >> 16);         /* 0x000DFA swap d5 */
        d5 -= d2;                             /* 0x000DFC */
        d5 = asr_long(d5, d6);                /* 0x000DFE */
        wr32(m, a2 + 0x14u, d5);              /* 0x000E00 */

        a2 += 0x18u;                          /* 0x000E04 */
        d7 = (d7 - 1u) & 0xFFFFu;             /* 0x000E08 dbra */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;                            /* 0x000E0C rts */
    return 0;
}
