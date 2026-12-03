/* ROM 0x0B2AF6: raise the difficulty by one in active play, capped at 30. */
#include "bb_auto.h"

int Bb_0B2AF6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if (rd8(m, a5 - 0x326Bu) == 2u) {         /* 0x0B2AF6-0x0B2AFC */
        uint32_t difficulty = a5 + 0x6D3Cu;
        uint16_t value = (uint16_t)(rd16(m, difficulty) + 1u); /* 0x0B2AFE */
        wr16(m, difficulty, value);
        if ((int16_t)value > 0x1E)            /* 0x0B2B02-0x0B2B08 */
            wr16(m, difficulty, 0x1Eu);       /* 0x0B2B0A */
    }
    r->a[7] += 4u;                            /* 0x0B2B10 */
    return 0;
}
