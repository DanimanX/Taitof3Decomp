/* ROM 0x0005E4: consume credits when P1 or P2 presses Start while inactive
 * (A5 = 0x410000). */
#include "kk_auto.h"

static void check_player_start(const f3mem_t *m, f3regs_t *r, uint32_t a5,
                               uint32_t active_off, uint32_t lock_off,
                               uint32_t started_off, uint32_t cont_off,
                               uint32_t prev_in_off, uint32_t curr_in_off,
                               uint32_t flag_off)
{
    if (rd8(m, a5 + active_off) != 0u || rd8(m, a5 + lock_off) != 0u ||
        rd8(m, a5 + started_off) != 0u)            /* 0x0005EC..0x000600 / 0x000698..0x0006AC */
        return;

    if (rd16(m, 0x001FFFFEu) == 2u && rd8(m, a5 + cont_off) != 0u &&
        rd16(m, a5 - 0x1E4Cu) != 0u) {             /* 0x000604..0x000618 / 0x0006B0..0x0006C4 */
        /* 0x00061A..0x000666 / 0x0006C6..0x000712 (not run in this copy, not counted here: validated in another file) */
        if (rd16(m, a5 - 0x1E8Cu) == 0u) {
            uint16_t d0w = rd16(m, a5 - 0x1E68u);
            r->d[0] = set_word(r->d[0], d0w);
            if ((int16_t)d0w < (int16_t)rd16(m, a5 - 0x1E4Cu))
                return;
        }
        if ((rd8(m, a5 + prev_in_off) & 0x80u) == 0u ||
            (rd8(m, a5 + curr_in_off) & 0x80u) != 0u)
            return;
        {
            uint16_t diff = (uint16_t)(rd16(m, a5 - 0x1E68u) - rd16(m, a5 - 0x1E4Cu));
            if ((diff & 0x8000u) != 0u) {
                wr16(m, a5 - 0x1E8Cu, (uint16_t)(rd16(m, a5 - 0x1E8Cu) - 1u));
                diff = (uint16_t)(diff + rd16(m, a5 - 0x1E84u));
            }
            r->d[0] = set_word(r->d[0], diff);
            wr16(m, a5 - 0x1E68u, diff);
        }
    } else {
        if (rd16(m, a5 - 0x1E8Cu) == 0u)          /* 0x000668..0x00066C / 0x000714..0x000718 */
            return;
        if ((rd8(m, a5 + prev_in_off) & 0x80u) == 0u) /* 0x00066E..0x000674 / 0x00071A..0x000720 */
            return;
        if ((rd8(m, a5 + curr_in_off) & 0x80u) != 0u) /* 0x000676..0x00067C / 0x000722..0x000728 */
            return;
        wr16(m, a5 - 0x1E8Cu, (uint16_t)(rd16(m, a5 - 0x1E8Cu) - 1u)); /* 0x00067E / 0x00072A */
    }

    wr8(m, a5 + started_off, 0xFFu);               /* 0x000682 / 0x00072E */
    wr8(m, a5 + flag_off, 0x00u);                  /* 0x000686 / 0x000732 */
    if (rd8(m, a5 + cont_off) != 0u) {             /* 0x00068A..0x00068E / 0x000736..0x00073A */
        wr8(m, a5 + flag_off, 0xFFu);              /* 0x000690 / 0x00073C */
        wr8(m, a5 + cont_off, 0x00u);              /* 0x000694 / 0x000740 */
    }
}

int Kk_0005E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x13CBu) == 0u) {              /* 0x0005E4..0x0005E8 */
        check_player_start(m, r, a5,
                           0x13C9u, 0x139Bu, 0x139Fu, 0x139Eu,
                           0x138Au, 0x138Bu, 0x45B0u); /* 0x0005EC..0x000694 */
        check_player_start(m, r, a5,
                           0x13CAu, 0x139Cu, 0x13A1u, 0x13A0u,
                           0x138Cu, 0x138Du, 0x45B2u); /* 0x000698..0x000740 */
    }

    r->a[7] += 4u;                                 /* 0x000744 rts */
    return 0;
}
