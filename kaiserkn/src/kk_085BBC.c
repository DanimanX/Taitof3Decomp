/* ROM 0x085BBC: start of an object task (pointer at 0x083ACE): set its counter to 0x28 and its resume address to 0x085BE0, then go on at 0x085BCA. */
#include "kk_auto.h"

int Kk_085BBC(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] - 4u, 0x28u);                                       /* 0x085BBC move.w #$28, -$4(a2) */
    wr32(m, r->a[2] - 0xCu, 0x00085BE0u);                               /* 0x085BC2 move.l #$85be0, -$c(a2) */
    r->pc = 0x00085BCAu;
    return Kk_085BCA(m, r);
}
