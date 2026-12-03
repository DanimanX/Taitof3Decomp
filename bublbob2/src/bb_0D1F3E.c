/* ROM 0x0D1F3E: set up the enemy script and run its initializer. */
#include "bb_auto.h"

int Bb_0D1F3E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[0];

    push_movem(m, r, 0x0F3Fu);                           /* 0x0D1F3E */
    wr32(m, object, 0u);                                 /* 0x0D1F42 */
    wr8(m, object, 0x8Eu);                               /* 0x0D1F48 */
    wr16(m, object + 4u, 0x14u);                         /* 0x0D1F4C */
    wr16(m, object + 0x10u, 0u);                         /* 0x0D1F52 */
    wr8(m, object + 0xEu, 0u);                           /* 0x0D1F58 */
    wr16(m, object + 0x12u, 0x100u);                     /* 0x0D1F5E */
    wr8(m, object + 3u, rd8(m, object + 3u) | 1u);        /* 0x0D1F64 */
    wr16(m, object + 0x4Eu, 0u);                         /* 0x0D1F6A */
    wr32(m, object + 0x22u, 0x0BD46Cu);                  /* 0x0D1F70 */
    r->a[3] = rd32(m, 0x0BD454u);                       /* 0x0D1F78-0x0D1F7E */
    r->a[2] = 0x0BD458u;
    wr32(m, object + 0x32u, r->a[2]);                    /* 0x0D1F80 */
    push_movem(m, r, 0x4100u);                           /* 0x0D1F84 */
    r->a[6] = object;                                    /* 0x0D1F88 */
    push_long(m, r, 0x0D1F8Cu);                         /* 0x0D1F8A */
    if (Bb_0BD5A8(m, r) < 0)
        return -1;
    r->a[0] = rd32(m, r->a[7]);                          /* 0x0D1F8C */
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    wr16(m, object + 0x54u, rd16(m, object + 0x3Eu));    /* 0x0D1F90 */
    wr16(m, object + 0x58u, 0u);                         /* 0x0D1F96 */
    wr32(m, object + 0x40u, 0u);                         /* 0x0D1F9C */
    for (unsigned i = 0; i < 6; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);            /* 0x0D1FA4 */
    for (unsigned i = 0; i < 4; ++i)
        r->a[i] = rd32(m, r->a[7] + 24u + 4u * i);
    r->a[7] += 44u;                                     /* 0x0D1FA8 */
    return 0;
}
