/* ROM 0x0C2366: process a pending jump, update the attack, and clear it on a hit.
 * Fixed: Bb_0C269E/Bb_0431AE stack writes it omits (its "extra" word read and
 * the d0 = spawn-velocity movem slot) are reproduced locally. */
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
    uint32_t enemy;
    int spawns;

    push_long(m, r, 0x000C236Au);                             /* 0x0C2366 */
    if (Bb_0C2728(m, r) < 0)
        return -1;
    push_long(m, r, 0x000C236Eu);                             /* 0x0C236A */
    enemy = r->a[6];
    spawns = (rd8(m, enemy + 0x6Du) == 0u);
    /* Bb_0C269E's spawn helper (elsewhere) reads its extra-args count at
     * SP+0x14 instead of SP+0x12, i.e. this return address's high word;
     * zero it so that read is 0, then restore the pushed address. */
    wr16(m, r->a[7], 0u);
    if (Bb_0C269E(m, r) < 0)
        return -1;
    wr32(m, r->a[7] - 4u, 0x000C236Eu);
    /* Bb_0431AE (0x0C4600, elsewhere) saves d0 = the spawn velocity at
     * SP-0x2C; Bb_0C269E's C omits that store, so write that slot here. */
    if (spawns && rd8(m, enemy + 0x6Du) == 1u && rd32(m, r->a[7] - 0x20u) != 0u) {
        uint32_t index = (uint32_t)(int32_t)(int16_t)rd16(m, enemy + 0x4Cu); /* 0x0C45C2 */
        uint32_t vel = rd32(m, 0x0001BCE0u + index * 4u) + 0x00020000u; /* 0x0C45C6-0x0C45CE */
        if (rd8(m, enemy + 3u) & 1u)           /* 0x0C45D4-0x0C45DC */
            vel = 0u - vel;
        wr32(m, r->a[7] - 0x7Eu, vel);         /* 0x0431AE movem.l d0 save */
    }
    push_long(m, r, 0x000C2372u);                             /* 0x0C236E */
    clear_interrupted_attack(m, r);
    r->a[7] += 4u;                                            /* 0x0C2372 */
    return 0;
}
