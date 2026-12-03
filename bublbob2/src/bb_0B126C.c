/* ROM 0x0B126C: Set effect motion and animation, then unwind the frame from 0x0B1234. */
#include "bb_auto.h"

int Bb_0B126C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], effect = r->a[3], a5 = r->a[5];

    wr8(m, effect + 0x14u, rd8(m, sp + 0x15u));   /* 0x0B126C */
    wr8(m, effect + 0x22u, 8u);                   /* 0x0B1272 */
    wr16(m, effect + 0x26u, 0u);                  /* 0x0B1278 */
    wr32(m, effect + 0x2Cu, 0x30000u);            /* 0x0B127C */
    uint16_t index = rd16(m, sp + 0x26u);         /* 0x0B1284 */
    wr8(m, effect + 0x15u, (uint8_t)index);        /* 0x0B1288 */
    uint16_t sound = rd16(m, 0x0B130Au + 2 * (int16_t)index); /* 0x0B128C */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | sound;
    if (rd8(m, a5 - 0x7E62u) || !rd8(m, a5 + 0x21Cu) ||
        rd8(m, a5 - 0x326Bu) == 2u || sound == 0x8Bu) { /* 0x0B1292-0x0B12B0 */
        wr16(m, a5 - 0x32B4u, sound);               /* 0x0B12B2 */
        r->a[7] -= 2u;                             /* 0x0B12B6 */
        wr16(m, r->a[7], sound);
        push_long(m, r, 0x0B12BEu);                /* 0x0B12B8 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                             /* 0x0B12BE */
    }

    r->d[1] = 0x100000u;                         /* 0x0B12C0 */
    if (!(rd8(m, r->a[0] + 3u) & 0x80u)) {       /* 0x0B12C6-0x0B12CC */
        wr8(m, effect + 3u, rd8(m, effect + 3u) | 1u); /* 0x0B12CE */
        r->d[1] = 0u - r->d[1];                  /* 0x0B12D4 */
    }
    wr32(m, effect + 6u, rd32(m, sp + 0x1Au) + r->d[1]); /* 0x0B12D6-0x0B12DC */
    wr32(m, effect + 0xAu, rd32(m, sp + 0x16u));  /* 0x0B12E0 */
    wr32(m, effect + 0x38u, 0x0B2A04u);           /* 0x0B12E6 */
    wr16(m, effect + 0x3Eu, 0xFFFFu);             /* 0x0B12EE */
    wr16(m, effect + 0x3Cu, 0u);                 /* 0x0B12F4 */
    push_long(m, r, effect);                     /* 0x0B12F8 */
    push_long(m, r, 0x0B1300u);                   /* 0x0B12FA */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x0B1300 */
    /* 0x0B1304 movem.l / rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 20u;
    return 0;
}
