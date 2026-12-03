/* ROM 0x0C2366: process a pending jump, update the attack, and clear it on a hit. */
#include "bb_auto.h"

/* ROM 0x0C2714: clear the active attack when the enemy's hit flag is set. */
static void clear_interrupted_attack(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    if (rd8(m, enemy + 0x6Du) && (rd8(m, enemy + 2u) & 0x80u)) /* 0x0C2714-0x0C2720 */
        wr8(m, enemy + 0x6Du, 0u);                            /* 0x0C2722 */
    r->a[7] += 4u;                                            /* 0x0C2726 */
}

int Bb_0C2366(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000C236Au);                             /* 0x0C2366 */
    if (Bb_0C2728(m, r) < 0)
        return -1;
    push_long(m, r, 0x000C236Eu);                             /* 0x0C236A */
    if (Bb_0C269E(m, r) < 0)
        return -1;
    push_long(m, r, 0x000C2372u);                             /* 0x0C236E */
    clear_interrupted_attack(m, r);
    r->a[7] += 4u;                                            /* 0x0C2372 */
    return 0;
}
