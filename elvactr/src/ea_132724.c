/* ROM 0x132724: clear the ten 232-word horizontal-blank (0x0100) and
 * scroll-line (0x1000 | n) tables at 0x627430/0x62B030 and 0x440000, walking
 * forwards from the low base when A5-0x7EC2 is clear and backwards from the
 * mirrored base at +0x1A0 when it is set. Every register is restored by the
 * movem at 0x132836. */
#include "ea_auto.h"

/* 232 words of `val`, filled up or down from base (dbra d0 with d0 = 0xE7). */
static void ea_fill_words(const f3mem_t *m, uint32_t base, uint16_t val, int up)
{
    for (unsigned i = 0; i <= 0xE7u; ++i) {
        if (up) {
            wr16(m, base, val);
            base += 2u;
        } else {
            base -= 2u;
            wr16(m, base, val);
        }
    }
}

int Ea_132724(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    int mirror;

    wr32(m, 0x00440000u, 0u);                      /* 0x132728 */
    mirror = rd16(m, a5 - 0x7EC2u) != 0u;          /* 0x132732 */

    /* 0x13273A: horizontal blank table. */
    ea_fill_words(m, mirror ? 0x006275D0u : 0x00627430u, 0x0100u, !mirror);
    /* 0x13276E: scroll plane 0. */
    ea_fill_words(m, mirror ? 0x0062B1D0u : 0x0062B030u, 0x1002u, !mirror);
    /* 0x1327A2: scroll plane 1. */
    ea_fill_words(m, mirror ? 0x0062B3D0u : 0x0062B230u, 0x1004u, !mirror);
    /* 0x1327D6: scroll plane 2. */
    ea_fill_words(m, mirror ? 0x0062B5D0u : 0x0062B430u, 0x1008u, !mirror);
    /* 0x13280A: scroll plane 3. */
    ea_fill_words(m, mirror ? 0x0062B7D0u : 0x0062B630u, 0x100Cu, !mirror);

    r->a[7] = sp + 4u;                             /* 0x13283A rts */
    return 0;
}
