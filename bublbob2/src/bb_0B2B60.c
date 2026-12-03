/* ROM 0x0B2B60: initialize difficulty, rank and per-player round counters. */
#include "bb_auto.h"

int Bb_0B2B60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];                   /* 0x0B2B60: D0-D1 preserved */
    wr16(m, a5 + 0x6D3Cu, 7u);               /* 0x0B2B64 */
    wr16(m, a5 + 0x6D40u, 0u);               /* 0x0B2B6A */
    if (rd8(m, a5 - 0x326Bu) == 2u) {        /* 0x0B2B6E-0x0B2B74 */
        uint16_t setting = rd16(m, a5 - 0x7E56u) & 3u; /* 0x0B2B76 */
        wr16(m, a5 + 0x6D40u, rd16(m, 0x0B2BD2u + 2u * setting)); /* 0x0B2B7C */
        uint16_t difficulty = rd16(m, 0x0B2BC0u + 2u * setting); /* 0x0B2B84 */
        wr16(m, a5 + 0x6D3Cu, difficulty);
        uint16_t adjustment = rd16(m, a5 + 0x6D3Eu) & 0x1Fu; /* 0x0B2B8C */
        wr16(m, a5 + 0x6D3Cu, difficulty + rd16(m, 0x0B2BE4u + 2u * adjustment)); /* 0x0B2B92-0x0B2B98 */
    }
    wr8(m, a5 + 0x6D54u, 0u);                /* 0x0B2B9C */
    wr8(m, a5 + 0x6CE2u, 0u);                /* 0x0B2BA0 */
    wr32(m, a5 + 0x6D50u, 0u);               /* 0x0B2BA4 */
    uint16_t round = rd16(m, a5 + 0xF4u);     /* 0x0B2BA8 */
    wr16(m, a5 + 0x6D49u, round);             /* 0x0B2BAC-0x0B2BB6, d1 = 1 */
    wr16(m, a5 + 0x6D47u, round);             /* 0x0B2BB0-0x0B2BB6, d1 = 0 */
    r->a[7] += 4u;                            /* 0x0B2BBA-0x0B2BBE */
    return 0;
}
