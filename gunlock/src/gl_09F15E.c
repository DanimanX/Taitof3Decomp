/* ROM 0x09F15E: Initialize the selected sprite and move it toward the camera until it expires. */
#include "gl_auto.h"

int Gl_09F15E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    wr32(m, object + 0x60u, 0x09F0DAu);               /* 0x09F15E */
    wr16(m, object + 0x46u, 0x18u);                   /* 0x09F166 */
    if (rd8(m, object + 0x43u) != 0u) {              /* 0x09F16C–0x09F170 */
        wr32(m, object + 0x60u, 0x09F11Cu);           /* 0x09F172 */
        wr16(m, object + 0x46u, 0x1Au);               /* 0x09F17A */
    }
    wr32(m, object + 0x10u, 0x30000u);                /* 0x09F180 */
    wr32(m, object + 4u, 0x09F190u);                  /* 0x09F188 */
    r->d[1] = rd32(m, r->a[5] - 0x2950u);            /* 0x09F190 */
    if ((int32_t)r->d[1] < 0x400)                    /* 0x09F194–0x09F19A */
        r->d[1] = 0x400u;                            /* 0x09F19C */
    r->d[0] = rd32(m, object + 0x10u);                /* 0x09F1A2 */
    r->d[0] -= r->d[1];                               /* 0x09F1A6 */
    if ((int32_t)r->d[0] < -0x8000) {                /* 0x09F1A8–0x09F1AE */
        wr16(m, object, 0u);                          /* 0x09F1C4 */
        r->a[7] += 4u;                                /* 0x09F1C6 */
        return 0;
    }
    wr32(m, object + 0x10u, r->d[0]);                /* 0x09F1B0 */
    r->d[0] = (int32_t)r->d[0] >> 8;                 /* 0x09F1B4 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x400u);   /* 0x09F1B6 */
    r->a[0] = 0x09F1C8u;                             /* 0x09F1BA */
    return Gl_02941E(m, r);                          /* 0x09F1BE */
}
