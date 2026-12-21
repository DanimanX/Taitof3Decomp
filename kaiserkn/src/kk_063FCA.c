/* ROM 0x063FCA: tail of a task body: sets bit 2 of the flag byte at A5+0x67C2, then idles forever, yielding one frame at a time (jsr $A86). */
#include "kk_auto.h"

int Kk_063FCA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00063FCAu:
        wr8(m, r->a[5] + 0x67C2u,
            (uint8_t)(rd8(m, r->a[5] + 0x67C2u) | 0x04u)); /* 0x063FCA bset.b #2,$67c2(a5) */
        break;
    case 0x00063FD8u:
        r->a[7] += 2u;                                /* 0x063FD8 addq.l #2,a7 ; 0x063FDA bra.w $63fd0 */
        break;
    default:
        return -1;
    }

    push_word(m, r, 0x0001u);                         /* 0x063FD0 move.w #1,-(a7) */
    push_long(m, r, 0x00063FD8u);                     /* 0x063FD4 jsr $a86.w (yield 1 frame) */
    r->pc = 0x00000A86u;
    return 0;
}
