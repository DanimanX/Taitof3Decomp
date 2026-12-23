/* ROM 0x000B98: increment active task lock byte for tasks matching arg0, then check current task state. */
#include "kk_auto.h"

int Kk_000B98(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t a6 = r->a[6];
    uint16_t target;
    uint32_t cur;

    r->a[7] = sp - 8u;                                             /* 0x000B98 movem.l d0/a6,-(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, a6);

    target = rd16(m, r->a[7] + 0x0Cu);                             /* 0x000B9C move.w $c(a7),d0 */
    d0 = (d0 & 0xFFFF0000u) | target;
    a6 = 0x00408162u;                                              /* 0x000BA0 lea.l $408162.l,a6 */

    do {
        if (rd16(m, a6) != 0u) {                                   /* 0x000BA6 tst.w (a6) ; 0x000BA8 beq.b $bb2 */
            if (rd16(m, a6 + 6u) == target)                        /* 0x000BAA cmp.w $6(a6),d0 ; 0x000BAE bne.b $bb2 */
                wr8(m, a6, (uint8_t)(rd8(m, a6) + 1u));            /* 0x000BB0 addq.b #$1,(a6) */
        }
        a6 += 0x200u;                                              /* 0x000BB2 lea.l $200(a6),a6 */
    } while (a6 < 0x0040E162u);                                    /* 0x000BB6 cmpa.l #$40e162,a6 ; 0x000BBC bcs.b $ba6 */

    cur = rd32(m, 0x0040E162u);                                    /* 0x000BBE bra.b $b7c ; 0x000B7C movea.l $40e162.l,a6 */
    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x000B86 movem.l (a7)+,d0/a6 */
    r->a[6] = rd32(m, r->a[7] + 4u);
    if ((rd16(m, cur - 2u) & 0x8000u) == 0u) {                     /* 0x000B82 tst.w -$2(a6) ; 0x000B8A bpl.b $b8e */
        r->a[7] = sp;
        wr16(m, sp + 4u, 1u);                                      /* 0x000B8E move.w #$1,$4(a7) */
        if (r->pc != 0x000B98u) return -1;                         /* old callers that do not look at r->pc after the call: stop there */
        r->pc = 0x000A86u;                                         /* 0x000B94 bra.w $a86: the slot of this task is free, it never comes back */
        return 0;
    }
    r->a[7] = sp + 4u;                                             /* 0x000B8C rts */
    return 0;
}
