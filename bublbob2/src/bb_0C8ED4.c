/* ROM 0x0C8ED4: write the low word of D0 to two spaced bytes, then step the indicator. */
#include "bb_auto.h"

int Bb_0C8ED4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t destination = r->a[1] + 0xAu;
    wr8(m, destination, (uint8_t)(r->d[0] >> 8)); /* 0x0C8ED4 movep.w */
    wr8(m, destination + 2u, (uint8_t)r->d[0]);
    /* 0x0C8ED8 ori.b #0,d0 affects only condition codes. */
    return Bb_0C8EDC(m, r);                       /* 0x0C8EDC fallthrough */
}
