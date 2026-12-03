/* ROM 0x0D141A: clear bit 2 of the attached object's flags. */
#include "bb_auto.h"

int Bb_0D141A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[6];

    wr8(m, object, (uint8_t)(rd8(m, object) & ~0x04u)); /* 0x0D141A */
    r->a[7] += 4u;                                     /* 0x0D141E rts */
    return 0;
}
