/* ROM 0x000824: copy the ROM text tilemap and jump to the stacked continuation. */
#include "gl_auto.h"

int Gl_000824(const f3mem_t *m, f3regs_t *r)
{
    /* 0x000824: pop continuation address */
    r->a[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x000826, 0x00082C, 0x000832 */
    r->a[2] = 0x0D857Cu;
    r->a[1] = 0x61E000u;
    r->d[0] = set_word(r->d[0], 0x7FFu);
    do {
        /* 0x000836, 0x000838 */
        wr32(m, r->a[1], rd32(m, r->a[2]));
        r->a[1] += 4u;
        r->a[2] += 4u;
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));
    } while ((uint16_t)r->d[0] != 0xFFFFu);
    /* 0x00083C: jmp (a0) */
    return 0;
}
