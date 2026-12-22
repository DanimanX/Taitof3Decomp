/* ROM 0x03F642: Yield every frame. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03F642(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0003F64Au: goto L_03F64A;
    default: goto L_03F642;
    }

L_03F642:
    push_word(m, r, 1u);                                               /* 0x03F642 move.w #$1, -(a7) */
    push_long(m, r, 0x0003F64Au);                                        /* 0x03F646 jsr $a86.w */
    return leave(r, 0x00000A86u);
L_03F64A:
    r->a[7] += 2u;                                                     /* 0x03F64A addq.l #$2, a7 */
    goto L_03F642;                                                     /* 0x03F64C bra.b $3f642 */
}
