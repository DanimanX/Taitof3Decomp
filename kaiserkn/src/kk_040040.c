/* ROM 0x040040: a second player joins (branch from 0x03FD6A / 0x03FE12): raise A5+0x4560, wait a frame, clear the text and load the line colours */
#include "kk_auto.h"

int Kk_040040(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x0004004Cu) goto L_04004C;
    if (r->pc == 0x00040054u) goto L_040054;
    wr8(m, r->a[5] + 0x4560u, 0xFFu);                                   /* 0x040040 st $4560(a5) */
    push_word(m, r, 0x0001u);                                           /* 0x040044 move.w #$1,-(a7) */
    push_long(m, r, 0x0004004Cu); r->pc = 0x00000A86u; return 0;        /* 0x040048 jsr $a86.w */
L_04004C:
    r->a[7] += 2u;                                                      /* 0x04004C addq.l #2,a7 */
    push_long(m, r, 0x00040054u); r->pc = 0x0000532Cu;
    return Kk_00532C(m, r);                                             /* 0x04004E jsr $532c.l: yields, its rts comes back to 0x040054 */
L_040054:
    r->d[0] = set_word(r->d[0], rd16(m, 0x00620500u));                  /* 0x040054 move.w $620500.l,d0 */
    if ((r->d[0] & 0x00000002u) == 0u) { r->pc = 0x00040060u; return Kk_040060(m, r); } /* 0x04005A btst #1,d0; 0x04005E bne $400a8, else on to 0x040060 */
    r->d[3] = 0u;                                                       /* 0x0400A8 moveq #$0,d3 */
    r->d[4] = 0x0000000Fu;                                              /* 0x0400AA moveq #$f,d4 */
    r->d[5] = set_word(r->d[5], 0x001Fu);                               /* 0x0400AC move.w #$1f,d5 */
    r->a[0] = 0x00626200u;                                              /* 0x0400B0 lea $626200.l,a0 */
    r->pc = 0x000400B6u;
    return Kk_0400B6(m, r);                                             /* falls into 0x0400B6 */
}
