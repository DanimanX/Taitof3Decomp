/* ROM 0x0312CC: interpolate a beam trail with a negative vertical delta. */
#include "gl_auto.h"

int Gl_0312CC(const f3mem_t *m, f3regs_t *r)
{
    int32_t offset = 2 * (int16_t)r->d[0];
    r->d[4] = set_word(r->d[4], -r->d[4]);                  /* 0x0312CC */
    uint16_t y = r->d[3] - rd16(m, 0x031746u + offset);     /* 0x0312CE */
    r->d[1] |= 0x0100u;                                     /* 0x0312D4 */

    /* Both directions join at 0x0312D8. Undo the positive-direction
     * table subtraction in advance so Gl_0312C4 enters that loop with y. */
    r->d[3] = set_word(r->d[3], y + rd16(m, 0x031726u + offset));
    return Gl_0312C4(m, r);
}
