/* ROM 0x002E18: rotate task: move the D3.w + 2 words at A4 one place down, the first one to the end (queued by 0x002D5E). */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_002E18(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4]));                   /* 0x002E18 move.w (a4)+, d1 */
    r->a[4] += 2u;
    do {
        r->a[4] += 2u;                                               /* 0x002E1A move.w (a4)+, -$4(a4) */
        wr16(m, r->a[4] - 4u, rd16(m, r->a[4] - 2u));
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));       /* 0x002E1E dbra d3, $2e1a */
    } while ((uint16_t)r->d[3] != 0xFFFFu);
    wr16(m, r->a[4] - 2u, (uint16_t)r->d[1]);                        /* 0x002E22 move.w d1, -$2(a4) */
    return rts(m, r);                                                /* 0x002E26 rts */
}
