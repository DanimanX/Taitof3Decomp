/* ROM 0x0C135A: start action 8 and install the landing handler */
#include "bb_auto.h"

static int call_object_action(const f3mem_t *m, f3regs_t *r,
                              int (*callee)(const f3mem_t *, f3regs_t *),
                              uint16_t action, uint32_t ret)
{
    push_long(m, r, r->a[6]);
    r->a[7] -= 2u;
    wr16(m, r->a[7], action);
    push_long(m, r, ret);
    int result = callee(m, r);
    r->a[7] += 6u;
    return result;
}

int Bb_0C135A(const f3mem_t *m, f3regs_t *r)
{
    if (call_object_action(m, r, Bb_01B308, 8, 0x0C1366u) < 0) /* 0x0C135A-0x0C1366 */
        return -1;
    uint32_t enemy = r->a[6];
    wr8(m, enemy + 2u, rd8(m, enemy + 2u) & ~0x58u);  /* 0x0C136A-0x0C1376 */
    wr8(m, enemy + 1u, rd8(m, enemy + 1u) & ~0x80u);  /* 0x0C137C */
    wr8(m, enemy + 0xEu, 0x66);                       /* 0x0C1382 */
    wr16(m, enemy + 0x16u, 3);                        /* 0x0C1388 */
    wr32(m, r->a[4], 0x0C1396u);                      /* 0x0C138E */
    r->a[7] += 4u;                                   /* 0x0C1394 */
    return 0;
}
