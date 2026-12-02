/* ROM 0x01C086: react to ground contact for an enemy in mode 3.
 * Switch to mode 1, then refresh the walking script or select action 1.
 * SP points at the four saved registers of the enclosing routine 0x01C056. */
#include "bb_auto.h"

int Bb_01C086(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], sp = r->a[7];

    if (rd8(m, enemy + 2u) & 0x02u) {                    /* 0x01C086-0x01C08C */
        r->a[7] -= 6u;                                   /* 0x01C090-0x01C092 */
        wr32(m, r->a[7] + 2u, enemy);
        wr16(m, r->a[7], 1u);
        push_long(m, r, 0x0001C09Au);                    /* 0x01C096 */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                   /* 0x01C09A */

        if (rd8(m, enemy + 0x50u) == 0u) {               /* 0x01C09E-0x01C0A2 */
            r->a[7] -= 6u;                               /* 0x01C0A4-0x01C0A6 */
            wr32(m, r->a[7] + 2u, r->a[0]);
            wr16(m, r->a[7], 1u);
            push_long(m, r, 0x0001C0B0u);                /* 0x01C0AA */
            if (Bb_01B308(m, r) < 0)
                return -1;
            r->a[7] += 6u;                               /* 0x01C0B0 */
        } else {
            push_long(m, r, 0x0001C114u);                /* 0x01C10E */
            wr32(m, r->a[7] - 8u, r->d[0]);              /* 0x018554 */
            wr32(m, r->a[7] - 4u, r->a[0]);
            Bb_018554_walk(m, r);
        }
    }

    r->d[0] = rd32(m, sp);                                /* 0x01C0B4 / 0x01C114 / 0x01C118 */
    r->a[0] = rd32(m, sp + 4u);
    r->a[1] = rd32(m, sp + 8u);
    r->a[6] = rd32(m, sp + 12u);
    r->a[7] = sp + 20u;                                   /* 0x01C11C */
    return 0;
}
