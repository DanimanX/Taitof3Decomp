/* ROM 0x06F23C: shift 8-byte high-score entries from A0 down toward A5+0x6AAC+0x48 and store D0 at A0+4. */
#include "kk_auto.h"

int Kk_06F23C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[5] + 0x6AACu + 0x48u;                       /* 0x06F23C..0x06F240 lea.l $6aac(a5),a1 ; adda.w #$48,a1 */

    while (a1 != a0) {                                             /* 0x06F244..0x06F246 cmpa.l a0,a1 ; beq.b $6f258 */
        wr32(m, a1 + 4u, rd32(m, a1 - 4u));                        /* 0x06F248 move.l -$4(a1),$4(a1) */
        wr32(m, a1, rd32(m, a1 - 8u));                             /* 0x06F24E move.l -$8(a1),(a1) */
        a1 -= 8u;                                                  /* 0x06F252 subq.w #$8,a1 ; 0x06F254 bra.w $6f244 */
    }
    wr32(m, a1 + 4u, r->d[0]);                                     /* 0x06F258 move.l d0,$4(a1) */
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x06F25C rts */
    return 0;
}
