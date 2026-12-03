/* ROM 0x0AEBC6: apply the pickup's preset to the collecting player. */
#include "bb_auto.h"

int Bb_0AEBC6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d4 = (r->d[4] & 0xFFFF0000u) | (uint16_t)r->d[1]; /* 0x0AEBCA */
    d4 <<= 7;                                         /* 0x0AEBCC */
    r->a[1] = r->a[5] - 0x36B8u + (int32_t)(int16_t)d4; /* 0x0AEBC6 / 0x0AEBCE */
    uint16_t preset = (rd16(m, a4 + 0x22u) - 0xF4u) & 7u; /* 0x0AEBD0–0x0AEBD8 */
    r->d[4] = (d4 & 0xFFFF0000u) | preset;
    wr16(m, r->a[1] + 0x6Cu, rd16(m, 0x0AEBE8u + 2u * preset)); /* 0x0AEBDC */
    wr32(m, a4, 0u);                                  /* 0x0AEBE4 */
    r->a[7] += 4u;                                    /* 0x0AEBE6 */
    return 0;
}
