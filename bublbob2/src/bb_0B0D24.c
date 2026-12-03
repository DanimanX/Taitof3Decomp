/* ROM 0x0B0D24: find a live, hit enemy below the selected counter limit
 * and return its slot number and pointer in the caller's stack. */
#include "bb_auto.h"

int Bb_0B0D24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0CE0u);                       /* 0x0B0D24 */
    uint32_t counters = r->a[5] + 0x6D0Cu;           /* 0x0B0D28 */
    if (rd16(m, sp + 10u) != 0u)                     /* 0x0B0D2C-0x0B0D30 */
        counters += 0x10u;                           /* 0x0B0D32 */
    uint32_t enemy = 0x404148u;                      /* 0x0B0D36 */
    uint16_t slot = 0u;                              /* 0x0B0D3C-0x0B0D40 */
    for (; slot < 16u; ++slot, enemy += 0x80u) {      /* 0x0B0D68-0x0B0D70 */
        if (!(rd8(m, enemy) & 0x80u))                 /* 0x0B0D42-0x0B0D46 */
            continue;
        uint8_t count = rd8(m, counters + slot);      /* 0x0B0D48 */
        if ((int8_t)count >= 5 || rd16(m, enemy + 0x3Eu) == 0u) /* 0x0B0D4C-0x0B0D58 */
            continue;
        wr8(m, counters + slot, (uint8_t)(count + 1u)); /* 0x0B0D5A */
        wr16(m, sp + 4u, slot);                      /* 0x0B0D5E */
        wr32(m, sp + 6u, enemy);                     /* 0x0B0D62 */
        goto out;                                    /* 0x0B0D66 */
    }
    wr16(m, sp + 4u, 0u);                            /* 0x0B0D74 */
    wr32(m, sp + 6u, 0u);                            /* 0x0B0D7A */
out:
    r->a[7] = sp + 4u;                               /* 0x0B0D82-0x0B0D86 */
    return 0;
}
