/* ROM 0x02C630: synthetic entry in the MOVEM mask at 0x02C62E, dispatch by D2. */
#include "gl_auto.h"

int Gl_02C630(const f3mem_t *m, f3regs_t *r)
{
    r->d[7] = (r->d[7] & 0xFFFFFF00u) |
              (uint8_t)(r->d[7] - 0xCEu); /* 0x02C630 */
    for (unsigned i = 0; i < 3; ++i) {     /* 0x02C634 */
        r->d[i] = (uint32_t)(int16_t)rd16(m, r->a[7]);
        r->a[7] += 2u;
    }
    r->a[7] += 16u;                         /* 0x02C638 */
    r->pc = rd32(m, 0x02C642u + 4u * r->d[2]); /* 0x02C63C */
    return 0;
}
