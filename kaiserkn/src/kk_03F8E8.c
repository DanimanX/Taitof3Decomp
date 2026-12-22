/* ROM 0x03F8E8: Yield every frame after clearing four scroll values. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03F8E8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0003F902u: goto L_03F902;
    default: goto L_03F8E8;
    }

L_03F8E8:
    r->d[0] = 0u;                                                      /* 0x03F8E8 moveq #$0, d0 */
    wr32(m, r->a[5] - 0x7ED4u, r->d[0]);                               /* 0x03F8EA move.l d0, -$7ed4(a5) */
    wr32(m, r->a[5] - 0x7EDCu, r->d[0]);                               /* 0x03F8EE move.l d0, -$7edc(a5) */
    wr32(m, r->a[5] - 0x7EB4u, r->d[0]);                               /* 0x03F8F2 move.l d0, -$7eb4(a5) */
    wr32(m, r->a[5] - 0x7EBCu, r->d[0]);                               /* 0x03F8F6 move.l d0, -$7ebc(a5) */
    push_word(m, r, 1u);                                               /* 0x03F8FA move.w #$1, -(a7) */
    push_long(m, r, 0x0003F902u);                                        /* 0x03F8FE jsr $a86.w */
    return leave(r, 0x00000A86u);
L_03F902:
    r->a[7] += 2u;                                                     /* 0x03F902 addq.l #$2, a7 */
    goto L_03F8E8;                                                     /* 0x03F904 bra.b $3f8e8 */
}
