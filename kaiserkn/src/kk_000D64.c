/* ROM 0x000D64: store the long argument at offset 6 of the object pointed to by A5-0x1E9E. Nothing known calls it. */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_000D64(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, rd32(m, r->a[5] - 0x1E9Eu) + 6u, rd32(m, r->a[7] + 4u)); /* 0x000D64 move.l $4(a7), ([-$1e9e, a5], $6) */
    return rts(m, r);                                                /* 0x000D6E rts */
}
