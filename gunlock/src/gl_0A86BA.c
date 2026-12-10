/* ROM 0x0A86BA: Enqueue fourteen sprite records at consecutive horizontal positions. */
#include "gl_auto.h"

int Gl_0A86BA(const f3mem_t *m, f3regs_t *r)
{
    r->d[6] = 13u; /* 0x0A86BA */
    do {
        for (int reg = 7; reg >= 0; --reg)
            push_long(m, r, r->d[reg]); /* 0x0A86BC */
        push_long(m, r, 0x0A86C6u); /* 0x0A86C0 */
        if (Gl_02EE20(m, r) < 0)
            return -1;
        for (unsigned reg = 0; reg < 8u; ++reg) {
            r->d[reg] = rd32(m, r->a[7]); /* 0x0A86C6 */
            r->a[7] += 4u;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x10u)); /* 0x0A86CA */
        r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 1u)); /* 0x0A86CE */
    } while ((uint16_t)r->d[6] != 0xFFFFu);
    r->a[7] += 4u; /* 0x0A86D2 */
    return 0;
}
