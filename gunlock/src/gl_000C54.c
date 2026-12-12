/* ROM 0x000C54: Check service inputs and replace the task list with task 2 on request. */
#include "gl_auto.h"

int Gl_000C54(const f3mem_t *m, f3regs_t *r)
{
    uint32_t base = r->a[5];
    if ((!(rd8(m, 0x4A0000u) & 8u) || !(rd8(m, 0x4A0001u) & 2u)) && /* 0x000C54..0x000C66 */
        !(rd8(m, base-0x5CE0u) & 128u) && (rd8(m, base-0x7FF2u) & 128u)) { /* 0x000C6A..0x000C74 */
        r->sr |= 0x700u;                    /* 0x000C76 */
        r->a[0] = 0x410000u;                /* 0x000C7A */
        r->d[1] = 0;                        /* 0x000C84 */
        for (unsigned i = 0; i < 24; ++i) { /* 0x000C80, 0x000C86..0x000C8C */
            wr16(m, r->a[0], 0);
            r->a[0] += 0x200u;
        }
        r->d[0] |= 0xFFFFu;
        r->sr &= 0xF0FFu;                   /* 0x000C90 */
        push_word(m, r, 2);                 /* 0x000C94 */
        push_long(m, r, 0x000C9Eu);         /* 0x000C98 */
        if (Gl_001638(m, r) < 0) return -1;
        r->a[7] += 2u;                      /* 0x000C9E */
    }
    r->pc = rd32(m, r->a[7]);               /* 0x000C68, 0x000CA0 */
    r->a[7] += 4u;
    return 0;
}
