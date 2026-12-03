/* ROM 0x0A6BAC: oscillate the object's Y position (+0x0A) using the 16-entry delta table at 0x0A6C54. */
#include "bb_auto.h"

int Bb_0A6BAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t idx;
    uint32_t d0;

    if ((rd8(m, a6 + 0x23u) & 2u) == 0u) {         /* 0x0A6BAC-0x0A6BB2 */
        if (rd8(m, a6 + 2u) & 2u) {                /* 0x0A6BB4-0x0A6BBA */
            wr8(m, a6 + 0x23u, (uint8_t)(rd8(m, a6 + 0x23u) ^ 2u)); /* 0x0A6C06 */
            r->a[7] += 4u;                         /* 0x0A6C0C rts */
            return 0;
        }
        idx = rd8(m, a6 + 0x24u);                  /* 0x0A6BBE-0x0A6BC0 */
        r->a[2] = 0x000A6C54u;                     /* 0x0A6BC4 */
        d0 = rd32(m, r->a[2] + (uint32_t)idx * 4u); /* 0x0A6BCA */
        r->d[0] = d0;
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d0); /* 0x0A6BCE */
        wr8(m, a6 + 0x24u, (uint8_t)((rd8(m, a6 + 0x24u) + 1u) & 0x0Fu)); /* 0x0A6BD2-0x0A6BD6 */
        r->a[7] += 4u;                             /* 0x0A6BDC rts */
        return 0;
    }
    if (rd8(m, a6 + 2u) & 1u) {                    /* 0x0A6BDE-0x0A6BE4 */
        wr8(m, a6 + 0x23u, (uint8_t)(rd8(m, a6 + 0x23u) ^ 2u)); /* 0x0A6C06 */
        r->a[7] += 4u;                             /* 0x0A6C0C rts */
        return 0;
    }
    idx = rd8(m, a6 + 0x24u);                      /* 0x0A6BE6-0x0A6BE8 */
    r->a[2] = 0x000A6C54u;                         /* 0x0A6BEC */
    d0 = rd32(m, r->a[2] + (uint32_t)idx * 4u);    /* 0x0A6BF2 */
    r->d[0] = d0;
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - d0); /* 0x0A6BF6 */
    wr8(m, a6 + 0x24u, (uint8_t)((rd8(m, a6 + 0x24u) - 1u) & 0x0Fu)); /* 0x0A6BFA-0x0A6BFE */
    r->a[7] += 4u;                                 /* 0x0A6C04 rts */
    return 0;
}
