/* ROM 0x0055E2: upload palette block 0x0B2192 to entry 0x404 via Gl_002C50 and yield via Gl_0014F2. */
#include "gl_auto.h"

int Gl_0055E2(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 0x0404u);               /* 0x0055E2 move.w #$404, d0 */
    r->d[1] = set_word(r->d[1], 0x000Eu);               /* 0x0055E6 move.w #$e, d1 */
    r->a[0] = 0x000B2192u;                              /* 0x0055EA lea.l $b2192.l, a0 */
    push_long(m, r, 0x000055F6u);                       /* 0x0055F0 jsr $2c50.l */
    if (Gl_002C50(m, r) < 0)
        return -1;

    push_word(m, r, 1u);                                /* 0x0055F6 move.w #$1, -(a7) */
    push_long(m, r, 0x00005600u);                       /* 0x0055FA jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x00005600u)                           /* yielded to scheduler */
        return 0;

    /* 0x005600..0x00566C (no capture reaches it yet, not counted) */
    return -1;
}
