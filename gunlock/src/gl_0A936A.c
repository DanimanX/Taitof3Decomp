/* ROM 0x0A936A: Advance two animation counters from the timed event table. */
#include "gl_auto.h"

int Gl_0A936A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t *a = r->a, *d = r->d;
    push_long(m, r, a[3]); /* 0x0A936A */
    a[3] = a[7];
    a[7] -= 4;
    push_long(m, r, a[3]); /* 0x0A936E */
    wr32(m, a[3] -= 4, 0xffffffffu); /* 0x0A9372 */
    wr16(m, a[5] - 0x292a, 32); /* 0x0A9378 */
    push_long(m, r, 0x0A9384); /* 0x0A937E */
    if (Gl_02E3AC(m, r)) return -1;
    a[2] = 0xaa552; /* 0x0A9384 */
    do {
        d[5] = set_word(d[5], rd16(m, a[2])); /* 0x0A938A */
        if ((uint16_t)d[5] < rd16(m, 0x40f04c)) { /* 0x0A938C..0x0A9392 */
            a[2] += 2; /* 0x0A9396 */
            d[5] = set_word(d[5], rd16(m, a[2])); /* 0x0A9398 */
            a[2] += 2;
            /* 0x0A939A..0x0A93B0 Both paths of the comparison with 5 join at 0x0A93AC. */
            uint32_t counter = a[3] + ((uint16_t)d[5] ? 2 : 0);
            wr16(m, counter, rd16(m, counter) + 1);
        }
        push_long(m, r, 0x0A93B8); /* 0x0A93B2 */
        if (Gl_0A93E8(m, r)) return -1;
        push_word(m, r, 1); /* 0x0A93B8 */
        push_long(m, r, 0x0A93C2); /* 0x0A93BC */
        if (Gl_0014F2(m, r)) return -1;
        if (r->pc != 0x0A93C2) return 0;
        a[7] += 2; /* 0x0A93C2 */
    } while (rd16(m, 0x40f04c) < 0x564); /* 0x0A93C4..0x0A93CC */
    a[3] = rd32(m, a[7]); /* 0x0A93CE */
    a[7] = a[3]; a[3] = rd32(m, a[7]); a[7] += 4; /* 0x0A93D2 */
    wr16(m, a[5] - 0x292e, 0x110); /* 0x0A93D4 */
    wr16(m, a[5] - 0x292a, 0x3d0); /* 0x0A93DA */
    push_long(m, r, 0x0A93E6); /* 0x0A93E0 */
    if (Gl_02E3AC(m, r)) return -1;
    a[7] += 4; /* 0x0A93E6 */
    return 0;
}
