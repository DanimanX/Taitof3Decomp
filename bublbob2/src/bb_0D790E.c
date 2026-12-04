/* ROM 0x0D790E: reset the enemy animation and advance its state. */
#include "bb_auto.h"

int Bb_0D790E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];

    wr32(m, object + 0x2Au, 0x000D74A0u); /* 0x0D790E */
    wr16(m, object + 0x2Eu, 0u);          /* 0x0D7916 */
    wr8(m, object + 0x6Du, (uint8_t)(rd8(m, object + 0x6Du) + 1u)); /* 0x0D791A */
    r->a[7] += 4u;                        /* 0x0D791E */
    return 0;
}
