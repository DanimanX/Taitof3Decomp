/* ROM 0x0D8F52: reverse the walking direction on contact with a wall,
 * cancel the vertical velocity, and set the horizontal control byte
 * from the direction before the turn. */

#include "bb_auto.h"

int Bb_0D8F52(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], sp = r->a[7], saved_d0 = r->d[0];
    uint8_t direction;
    uint8_t wall;

    push_long(m, r, saved_d0);                     /* 0x0D8F52 */
    direction = rd8(m, enemy + 0x60u);             /* 0x0D8F56-0x0D8F58 */
    wall = direction == 0u ? 4u : 8u;              /* 0x0D8F5C-0x0D8F60, 0x0D8F7C */
    if (rd8(m, enemy + 1u) & wall) {                /* 0x0D8F66, 0x0D8F82 */
        wr8(m, enemy + 0x60u, direction == 0u);     /* 0x0D8F68, 0x0D8F84 */
        wr32(m, enemy + 0x40u, 0u);                 /* 0x0D8F6E, 0x0D8F88 */
        wr8(m, enemy + 0x52u, (uint8_t)rd16(m, 0x000D8F4Eu + direction * 2u)); /* 0x0D8F72-0x0D8F7A, 0x0D8F8C-0x0D8F90 */
    }
    r->d[0] = saved_d0;                             /* 0x0D8F94 */
    r->a[7] = sp + 4u;                              /* 0x0D8F98 */
    return 0;
}
