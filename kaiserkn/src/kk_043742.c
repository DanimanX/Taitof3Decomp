/* ROM 0x043742: task loop calling 0x001FFA (PRNG step) once per frame. */
#include "kk_auto.h"

int Kk_043742(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x043742u: goto L_043742;
    case 0x04374Eu: goto L_04374E;
    default: return -1;
    }

L_04374E:
    r->a[7] += 2u;                                              /* 0x04374E addq.l #$2,a7 */
    /* 0x043750 bra.b $43742 */

L_043742:
    push_long(m, r, 0x043746u);                                 /* 0x043742 jsr $1ffa.w */
    Kk_001FFA(m, r);
    push_word(m, r, 1u);                                        /* 0x043746 move.w #$1,-(a7) */
    push_long(m, r, 0x04374Eu);                                 /* 0x04374A jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
