/* ROM 0x016000: Synthetic entry in the immediate handler pointer before 0x016004. */
#include "gl_auto.h"

int Gl_016000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4], base = r->a[5];
    r->d[1] |= 4u;                          /* 0x016000 */
    if ((int32_t)rd32(m, obj+8) >= 0x3A800) { /* 0x016004, 0x01600C */
        wr32(m, obj, 0);                    /* 0x01602E */
    } else {
        r->d[0] = rd32(m, base-0x3D08u);    /* 0x01600E */
        wr32(m, obj+8, rd32(m, obj+8)-r->d[0]); /* 0x016012 */
        r->d[0] = rd32(m, base-0x2950u);    /* 0x016016 */
        wr32(m, obj+16, rd32(m, obj+16)-r->d[0]); /* 0x01601A */
        push_long(m, r, 0x016022u);          /* 0x01601E */
        if (Gl_012B24(m, r) < 0) return -1;
        wr16(m, base-0x7F50u, rd16(m, base-0x7F50u)+9u); /* 0x016022 */
        push_long(m, r, 0x01602Cu);          /* 0x016028 */
        r->pc = 0x01310Au;
        return 0;
    }
    r->pc = rd32(m, r->a[7]);                /* 0x01602C, 0x016030 */
    r->a[7] += 4u;
    return 0;
}
