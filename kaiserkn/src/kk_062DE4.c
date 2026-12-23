/* ROM 0x062DE4: accelerate in eighths and accumulate whole steps below the limit. */
#include "kk_auto.h"

int Kk_062DE4(const f3mem_t *m, f3regs_t *r)
{
    r->d[3] += 0x2000u; /* 0x062DE4 */
    uint16_t step = r->d[3] >> 16; /* 0x062DEA */
    if ((int16_t)step < 3) { /* 0x062DEC..0x062DF0 */
        uint32_t addr = r->a[5] - 0x7ED4u;
        uint16_t pos = rd16(m, addr); /* 0x062DF4 */
        r->d[4] = set_word(r->d[4], (uint16_t)(pos + step)); /* 0x062DF8 */
        wr16(m, addr, (uint16_t)r->d[4]); /* 0x062DFA */
        r->d[3] = ((uint32_t)step << 16) | (uint16_t)r->d[3]; /* 0x062DFE */
        goto done; /* 0x062E00 */
    }
    r->d[3] = 0x30000u; /* 0x062E04 */
done:
    r->a[7] += 4u; /* 0x062E0A */
    return 0;
}
