/* ROM 0x00C742: choose fighter A2+0x58 direction state (5 or 6) from opponent X minus self X and facing bit, then bra to 0x00C4DE. */
#include "kk_auto.h"

int Kk_00C742(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int16_t opp_x = (int16_t)rd16(m, rd32(m, a2 + 0x6Cu) + 4u);    /* 0x00C742 move.w ([$6c, a2], $4), d0 */
    int16_t self_x = (int16_t)rd16(m, a2 + 4u);                    /* 0x00C74A sub.w $4(a2), d0 */

    r->d[0] = set_word(r->d[0], (uint16_t)(opp_x - self_x));
    if (opp_x < self_x || (opp_x == self_x && (rd8(m, a2 + 0x0Cu) & 1u) != 0u)) { /* 0x00C74E..0x00C758 blt/bgt/btst */
        wr16(m, a2 + 0x58u, 5u);                                   /* 0x00C75A move.w #$5, $58(a2) */
    } else {
        wr16(m, a2 + 0x58u, 6u);                                   /* 0x00C764 move.w #$6, $58(a2) */
    }
    { r->pc = 0x00C4DEu; return 0; }                                                      /* 0x00C760/0x00C76A bra.w $c4de (stack untouched) */
}
