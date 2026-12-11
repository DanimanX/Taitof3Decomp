/* ROM 0x02597E: Test an object rectangle against the active players' hitboxes. */
#include "gl_auto.h"

int Gl_02597E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t work = r->a[5];
    const uint8_t active = rd8(m, work - 0x34EEu);

    r->d[0] = 0;                                                      /* 0x0259BE */
    for (unsigned player = 0; player < 2; ++player) {
        if ((active & (1u << player)) == 0u)                          /* 0x02597E..025984 / 0x02599E..0259A4 */
            continue;

        r->a[0] = work - 0x34ACu + player * 0x100u;                    /* 0x025986 / 0x0259A6 */
        uint32_t boundary = rd32(m, r->a[0]);
        r->a[0] += 4u;                                               /* 0x02598A / 0x0259AA */
        if ((int32_t)r->d[3] <= (int32_t)boundary)                    /* 0x02598C / 0x0259AC */
            continue;

        boundary = rd32(m, r->a[0]);
        r->a[0] += 4u;                                               /* 0x02598E / 0x0259AE */
        if ((int32_t)r->d[2] > (int32_t)boundary)                     /* 0x025990 / 0x0259B0 */
            continue;

        boundary = rd32(m, r->a[0]);
        r->a[0] += 4u;                                               /* 0x025992 / 0x0259B2 */
        if ((int32_t)r->d[5] <= (int32_t)boundary)                    /* 0x025994 / 0x0259B4 */
            continue;

        boundary = rd32(m, r->a[0]);
        r->a[0] += 4u;                                               /* 0x025996 / 0x0259B6 */
        if ((int32_t)r->d[4] > (int32_t)boundary)                     /* 0x025998 / 0x0259B8 */
            continue;

        r->d[0] = UINT32_MAX;                                         /* 0x02599A / 0x0259BA */
        break;
    }

    r->sr = (uint16_t)((r->sr & ~0x0Fu) | (r->d[0] == 0u ? 4u : 8u)); /* 0x02599A / 0x0259BA / 0x0259BE */
    r->a[7] += 4u;                                                    /* 0x02599C / 0x0259BC / 0x0259C0 */
    return 0;
}
