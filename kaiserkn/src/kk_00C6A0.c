/* ROM 0x00C6A0: choose fighter A2+0x58 direction state (2 or 1) from opponent X minus self X and facing bit, then bra to 0x00C4DE. */
#include "kk_auto.h"

int Kk_00C6A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int16_t opp_x = (int16_t)rd16(m, rd32(m, a2 + 0x6Cu) + 4u);    /* 0x00C6A0 move.w ([$6c, a2], $4), d0 */
    int16_t self_x = (int16_t)rd16(m, a2 + 4u);                    /* 0x00C6A8 sub.w $4(a2), d0 */

    r->d[0] = set_word(r->d[0], (uint16_t)(opp_x - self_x));
    if (opp_x < self_x || (opp_x == self_x && (rd8(m, a2 + 0x0Cu) & 1u) != 0u)) { /* 0x00C6AC..0x00C6B6 blt/bgt/btst */
        wr16(m, a2 + 0x58u, 2u);                                   /* 0x00C6B8 move.w #$2, $58(a2) */
    } else {
        wr16(m, a2 + 0x58u, 1u);                                   /* 0x00C6C2 move.w #$1, $58(a2) */
    }
    { r->pc = 0x00C4DEu; return 0; }                                                      /* 0x00C6BE/0x00C6C8 bra.w $c4de (stack untouched) */
}
