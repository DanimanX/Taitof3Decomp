/* ROM 0x025E48: Start task nine and repeat once the wait bit clears. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_025E48(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00025E50u: goto L_025E50;
    case 0x00025E56u: goto L_025E56;
    case 0x00025E5Eu: goto L_025E5E;
    default: goto L_025E48;
    }

L_025E48:
    push_word(m, r, 9u);                                               /* 0x025E48 move.w #$9, -(a7) */
    push_long(m, r, 0x00025E50u);                                        /* 0x025E4C jsr $cd2.w */
    return leave(r, 0x00000CD2u);
L_025E50:
    r->a[7] += 2u;                                                     /* 0x025E50 addq.l #$2, a7 */
    push_long(m, r, 0x00025E56u);                                        /* 0x025E52 jsr $25e6a(pc) */
    return leave(r, 0x00025E6Au);
L_025E56:
    push_word(m, r, 1u);                                               /* 0x025E56 move.w #$1, -(a7) */
    push_long(m, r, 0x00025E5Eu);                                        /* 0x025E5A jsr $a86.w */
    return leave(r, 0x00000A86u);
L_025E5E:
    r->a[7] += 2u;                                                     /* 0x025E5E addq.l #$2, a7 */
    if ((rd8(m, r->a[5] + 0x138Bu) & 0x10u) != 0u) goto L_025E56;      /* 0x025E60 btst.b #$4, $138b(a5); 0x025E66 bne.b $25e56 */
    goto L_025E48;                                                     /* 0x025E68 bra.b $25e48 */
}
