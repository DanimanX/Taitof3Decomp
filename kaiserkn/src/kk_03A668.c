/* ROM 0x03A668: start action 9 on fighter A2 with the direction byte 0xFB (or 0xF7 when facing bit 0 is set), tail-jumping to 0x02A902 (up to its frame yield) */
#include "kk_auto.h"

int Kk_03A668(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;              /* 0x03A668 move.b #$fb,d0 */
    if (rd8(m, r->a[2] + 0x0Cu) & 1u)                       /* 0x03A66C btst #0,$c(a2) ; 0x03A672 beq */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;          /* 0x03A674 move.b #$f7,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);            /* 0x03A678 swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                        /* 0x03A67A move.w #9,d0 */
    r->pc = 0x02A902u;                                      /* 0x03A67E jmp $2a902.l */
    return Kk_02A902(m, r);
}
