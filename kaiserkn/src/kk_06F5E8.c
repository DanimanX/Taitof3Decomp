/* ROM 0x06F5E8: run the ranking task, then wait while bit 4 is set. Tested by PC injection. */
#include "kk_auto.h"

int Kk_06F5E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int nonzero;
    switch (r->pc) {
    case 0x06F5E8u: goto L_06F5E8;
    case 0x06F5F0u: goto L_06F5F0;
    case 0x06F5F8u: goto L_06F5F8;
    default: return -1;
    }
L_06F5E8:
    push_long(m, r, 0x0006F5ECu);                                /* 0x06F5E8 jsr $6f6b4(pc) */
    if (Kk_06F6B4(m, r) < 0) return -1;
    push_long(m, r, 0x0006F5F0u);                                /* 0x06F5EC jsr $6f826(pc) */
    r->pc = 0x0006F826u;
    return Kk_06F826(m, r);
L_06F5F0:
    push_word(m, r, 0x00000001u);                                /* 0x06F5F0 move.w #$1, -(a7) */
    push_long(m, r, 0x0006F5F8u);                                /* 0x06F5F4 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_06F5F8:
    r->a[7] += 2u;                                               /* 0x06F5F8 addq.l #$2, a7 */
    nonzero = (rd8(m, a5 + 0x138Au) & 0x10u) != 0u;              /* 0x06F5FA btst.b #$4, $138a(a5) */
    if (nonzero) goto L_06F5F0;                                  /* 0x06F600 bne.b $6f5f0 */
    goto L_06F5E8;                                               /* 0x06F602 bra.b $6f5e8 */
}
