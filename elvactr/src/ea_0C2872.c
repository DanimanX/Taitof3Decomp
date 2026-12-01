/* ROM 0x0C2872: read one of two byte-pair flags below A5 (selected by the
 * word at A4+4), combine as (high << 8) | low into D0.b..D0.w and return the
 * complemented byte. */
#include "ea_auto.h"

int Ea_0C2872(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint8_t hi, lo;

    if (rd16(m, r->a[4] + 0x0004u) == 0u) {        /* 0x0C2872 tst.w / 0x0C2876 bne */
        hi = rd8(m, a5 - 0x7F47u);                 /* 0x0C2878 move.b -$7f47(a5),d0 */
        lo = rd8(m, a5 - 0x7F48u);                 /* 0x0C287E move.b -$7f48(a5),d0 */
    } else {
        hi = rd8(m, a5 - 0x7F43u);                 /* 0x0C2884 move.b -$7f43(a5),d0 */
        lo = rd8(m, a5 - 0x7F44u);                 /* 0x0C288A move.b -$7f44(a5),d0 */
    }
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)hi;        /* the byte move keeps the upper 24 bits */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) << 8); /* 0x0C287C lsl.w #8 */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)lo;
    d0 ^= 0xFFu;                                   /* 0x0C288E not.b d0 */
    r->d[0] = d0;
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | ((d0 & 0x80u) ? 0x0008u : 0u) | ((d0 & 0xFFu) == 0u ? 0x0004u : 0u));
    r->a[7] += 4u;                                 /* 0x0C2890 rts */
    return 0;
}
