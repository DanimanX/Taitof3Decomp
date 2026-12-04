/* ROM 0x0DBBE4: hold the enemy script and advance the animation on timeout. */
#include "bb_auto.h"

int Bb_0DBBE4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint16_t timer = (uint16_t)(rd16(m, enemy + 0x6Au) - 1u);

    wr8(m, enemy + 2u, rd8(m, enemy + 2u) | 0x10u); /* 0x0DBBE4 */
    wr16(m, enemy + 0x6Au, timer);                 /* 0x0DBBEA */
    if (timer & 0x8000u) {                         /* 0x0DBBEE */
        wr16(m, enemy + 0x6Au, 0x1Eu);             /* 0x0DBBF0 */
        wr16(m, enemy + 4u, 0x0893u);              /* 0x0DBBF6 */
        wr8(m, enemy + 0x6Cu, rd8(m, enemy + 0x6Cu) + 1u); /* 0x0DBBFC */
    }
    r->a[7] += 4u;                                /* 0x0DBC00 */
    return 0;
}
