/* ROM 0x0461D6: shield attachment sprite when player A3 has shield word
 * +0x3E != 0 and state +0x30 != 9; mirrors bit 1 flip and applies +/-10 X offset. */
#include "bb_auto.h"

int Bb_0461D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3], a4 = r->a[4];
    uint32_t d0;

    if (rd16(m, a3 + 0x3Eu) == 0u || rd16(m, a3 + 0x30u) == 9u) { /* 0x0461D6 / 0x0461DE */
        r->a[7] += 4u;                         /* 0x046222 rts */
        return 0;
    }
    wr8(m, a4, 0x84u);                         /* 0x0461E6 */
    wr16(m, a4 + 6u, rd16(m, a3 + 6u));        /* 0x0461EA */
    wr16(m, a4 + 0x0Au, rd16(m, a3 + 0x0Au));  /* 0x0461F0 */
    wr16(m, a4 + 4u, 0x062Au);                 /* 0x0461F6 */
    wr8(m, a4 + 0x0Eu, 0u);                    /* 0x0461FC */
    wr16(m, r->a[6] + 0x10u, 0u);              /* 0x046202 */
    wr16(m, a4 + 0x12u, (uint16_t)(rd16(m, a3 + 0x12u) - 1u)); /* 0x046208-0x04620E */
    d0 = (rd8(m, a3) & 0x02u) ? 0xFFFFFFFFu : 0u; /* 0x046212 bfexts (a3){6:1},d0 */
    wr8(m, a4, (uint8_t)((rd8(m, a4) & ~0x02u) | (d0 & 0x02u))); /* 0x046216 bfins d0,(a4){6:1} */
    d0 = set_word(d0, rd16(m, 0x00046226u + (uint32_t)(int32_t)(int16_t)d0 * 2u)); /* 0x04621A */
    r->d[0] = d0;
    wr16(m, a4 + 6u, (uint16_t)(rd16(m, a4 + 6u) + (uint16_t)d0)); /* 0x04621E */
    r->a[7] += 4u;                             /* 0x046222 rts */
    return 0;
}
