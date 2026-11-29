/* ROM 0x0A6954: unlink the object's "next" pointer at 4(a4) and push it onto
 * the free list rooted at A5-$AE8:
 *
 *   0A6954  move.l $4(a4),d0 ; beq rts
 *   0A695A  movea.l d0,a1
 *   0A695C  movea.l -$ae8(a5),a0
 *   0A6960  move.l a1,-(a0)          ; link node -> old free head
 *   0A6962  move.l a0,-$ae8(a5)      ; free head = node
 *   0A6966  move.b #$0,$13(a1)       ; clear the node's state byte
 *   0A696C  move.l #$0,$4(a4)        ; and detach it from the object
 *   0A6974  rts */
#include "ea_auto.h"

int Ea_0A6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = rd32(m, a4 + 4u);                  /* 0x0A6954 move.l $4(a4),d0 */
    uint32_t a0, a1;

    r->d[0] = d0;                                    /* move.l $4(a4),d0 always lands */
    if (d0 != 0u) {                                  /* 0x0A6958 beq rts */
        a1 = d0;                                     /* 0x0A695A movea.l d0,a1 */
        a0 = rd32(m, a5 - 0x0AE8u);                  /* 0x0A695C movea.l -$ae8(a5),a0 */
        a0 -= 4u;                                    /* 0x0A6960 move.l a1,-(a0) */
        wr32(m, a0, a1);
        wr32(m, a5 - 0x0AE8u, a0);                   /* 0x0A6962 */
        wr8(m, a1 + 0x13u, 0u);                      /* 0x0A6966 move.b #0,$13(a1) */
        wr32(m, a4 + 4u, 0u);                        /* 0x0A696C move.l #0,$4(a4) */

        r->a[0] = a0;
        r->a[1] = a1;
    }

    r->a[7] = sp + 4u;                               /* 0x0A6974 rts */
    return 0;
}
