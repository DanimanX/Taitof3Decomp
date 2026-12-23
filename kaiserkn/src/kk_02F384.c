/* ROM 0x02F384: CPU fighter AI: with a projectile more than 0x80 away and the opponent at 0xA8 or more, jump towards it (command 0x13); otherwise
 * take the range choice at 0x02F280. Both are in Kk_02F21C, that has the whole block 0x02F21C-0x02F4E0. */
#include "kk_auto.h"

int Kk_02F384(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc != 0x02F3B4u) r->pc = 0x02F384u;
    return Kk_02F21C(m, r);
}
