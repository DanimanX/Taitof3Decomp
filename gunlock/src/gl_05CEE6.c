/* ROM 0x05CEE6: install the trail state and run its first tick. */
#include "gl_auto.h"

int Gl_05CEE6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    wr32(m, a4 + 4u, 0x05CEEEu);                         /* 0x05CEE6 move.l #$5ceee,$4(a4) */
    if (rd16(m, a4 + 0x36u) != rd16(m, rd32(m, a4 + 0x3Cu)))
        r->d[1] = (uint16_t)r->d[1];                     /* 0x05CF1C moveq clears the upper word */
    return Gl_05CEEE(m, r);                             /* 0x05CEEE fallthrough */
}
