/* ROM 0x055FDE: when A5-0x1E96 is non-zero, toggle bit 0 of A5+0x635E and return D0.w = 0 on rising edge or 0xFFFF otherwise. */
#include "kk_auto.h"

int Kk_055FDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = 0xFFFFu;                                        /* 0x055FDE move.w #$ffff,d0 */

    if (rd16(m, a5 - 0x1E96u) != 0u) {                             /* 0x055FE2..0x055FE6 tst.w -$1e96(a5) ; beq.w $56004 */
        uint8_t flags = rd8(m, a5 + 0x635Eu);                      /* 0x055FEA btst.b #$0,$635e(a5) */
        if ((flags & 1u) == 0u) {                                  /* 0x055FF0 bne.b $55ffe */
            wr8(m, a5 + 0x635Eu, (uint8_t)(flags | 1u));           /* 0x055FF2 bset.b #$0,$635e(a5) */
            d0w = 0u;                                              /* 0x055FF8 move.w #$0,d0 ; 0x055FFC bra.b $56004 */
        } else {
            wr8(m, a5 + 0x635Eu, (uint8_t)(flags & ~1u));          /* 0x055FFE bclr.b #$0,$635e(a5) */
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                                                 /* 0x056004 rts */
    return 0;
}
