/* ROM 0x04008A: XOR low nibble of D0.w with 0xF, mask with 0xDD, fill 0x620400 line-control table via Kk_029DA8, then yield 1 frame at 0x000A86. */
#include "kk_auto.h"

int Kk_04008A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0];

    if (r->pc == 0x000400A6u) {
        r->a[7] += 2u;                                                      /* 0x0400A6 addq.l #2,a7 */
        r->d[3] = 0u;                                                       /* 0x0400A8 moveq #$0,d3 */
        r->d[4] = 0x0000000Fu;                                              /* 0x0400AA moveq #$f,d4 */
        r->d[5] = set_word(r->d[5], 0x001Fu);                               /* 0x0400AC move.w #$1f,d5 */
        r->a[0] = 0x00626200u;                                              /* 0x0400B0 lea $626200.l,a0 */
        return Kk_0400B6(m, r);                                    /* falls into 0x0400B6 */
    }

    d0w ^= 0x000Fu;                                                /* 0x04008A eori.w #$f, d0 */
    d0w &= 0x00DDu;                                                /* 0x04008E andi.w #$dd, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = 0x00620400u;                                         /* 0x040092 lea.l $620400.l, a0 */
    push_long(m, r, 0x0004009Eu);                                  /* 0x040098 jsr $29da8.l */
    if (Kk_029DA8(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0001u);                                      /* 0x04009E move.w #$1, -(a7) */
    push_long(m, r, 0x000400A6u);                                  /* 0x0400A2 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
