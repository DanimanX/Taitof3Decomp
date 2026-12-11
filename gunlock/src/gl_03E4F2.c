/* ROM 0x03E4F2: check whether the diving object has reached the trigger Y
 * threshold (0xE000 - (-0x2964(A5) - A4+0xAC)); while still above it jump to
 * 0x03E562, otherwise negate A4+0x1C into A4+0x64, arm state 0x03E60A and
 * tail-jump to 0x03E60A. */
#include "gl_auto.h"

int Gl_03E4F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;

    d0 = rd32(m, a5 - 0x2964u) - rd32(m, a4 + 0xACu); /* 0x03E4F2..0x03E4F6 */
    d1 = 0x0000E000u - d0;                            /* 0x03E4FA..0x03E500 */
    r->d[0] = d0;
    r->d[1] = d1;
    if (((d1 - rd32(m, a4 + 0x0Cu)) & 0x80000000u) != 0u) /* 0x03E502..0x03E506 */
        return Gl_03E562(m, r);

    d0 = 0u - rd32(m, a4 + 0x1Cu);                    /* 0x03E508..0x03E50C */
    r->d[0] = d0;
    wr32(m, a4 + 0x64u, d0);                          /* 0x03E50E */
    wr32(m, a4 + 0x04u, 0x0003E60Au);                 /* 0x03E512 */
    return Gl_03E60A(m, r);                           /* 0x03E51A */
}
