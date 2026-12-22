/* ROM 0x029B90: Wait 240 frames with a per-frame callback. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_029B90(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00029B9Au: goto L_029B9A;
    case 0x00029BA2u: goto L_029BA2;
    default: goto L_029B90;
    }

L_029B90:
    r->d[7] = set_word(r->d[7], 0xEFu);                                /* 0x029B90 move.w #$ef, d7 */
L_029B94:
    push_long(m, r, 0x00029B9Au);                                        /* 0x029B94 jsr $a878.l */
    return leave(r, 0x0000A878u);
L_029B9A:
    push_word(m, r, 1u);                                               /* 0x029B9A move.w #$1, -(a7) */
    push_long(m, r, 0x00029BA2u);                                        /* 0x029B9E jsr $a86.w */
    return leave(r, 0x00000A86u);
L_029BA2:
    r->a[7] += 2u;                                                     /* 0x029BA2 addq.l #$2, a7 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 1u));   /* 0x029BA4 dbra d7, $29b94 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_029B94;                   /* 0x029BA4 dbra d7, $29b94 */
    return leave(r, 0x000025DAu);                                        /* 0x029BA8 jmp $25da.l */
}
