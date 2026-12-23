/* ROM 0x034DE6: unused CPU step: try the move 0x32 (0x034EB8 leaves Z when it is refused), and give up when the opponent is more than 0x60 away. No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_034DE6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x034DF2u: goto L_034DF2;
    default: goto L_034DE6;
    }
L_034DE6:
    wr16(m, r->a[2] + 0x134u, 0x32u);                                   /* 0x034DE6 move.w #$32, $134(a2) */
    push_long(m, r, 0x034DF2u);                                         /* 0x034DEC jsr $34eb8.l */
    return leave(r, 0x034EB8u);
L_034DF2:
    if ((r->sr & 4u) != 0u) return leave(r, 0x034CF0u);                 /* 0x034DF2 beq.w $34cf0 */
    if ((uint16_t)r->d[2] > 0x60u) return leave(r, 0x0337C8u);          /* 0x034DF6 cmpi.w #$60, d2 ; 0x034DFA bhi.w $337c8 */
    return leave(r, 0x034DFEu);
}
