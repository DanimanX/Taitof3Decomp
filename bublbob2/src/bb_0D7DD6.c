/* ROM 0x0D7DD6: update the target-height state and toggle the movement timer. */
#include "bb_auto.h"

int Bb_0D7DD6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t actor = r->a[6];
    int reload = 0;
    r->a[0] = rd32(m, actor + 0x7Cu);                             /* 0x0D7DD6 */
    if (rd8(m, actor + 0x6Du) != 3u) {                            /* 0x0D7DDA */
        uint16_t dy = (uint16_t)(rd16(m, r->a[0] + 0xAu) -
                                  rd16(m, actor + 0xAu));          /* 0x0D7DE2-0x0D7DE6 */
        r->d[0] = set_word(r->d[0], dy);
        if (dy == 0u) {                                           /* 0x0D7DEA */
            wr8(m, actor + 0x6Au, 0u);                           /* 0x0D7DEC */
            wr8(m, actor + 0x64u, 0u);                           /* 0x0D7DF0 */
            wr8(m, actor + 0x6Du, 2u);                           /* 0x0D7DF4 */
            reload = 1;                                          /* 0x0D7DFA */
        } else if (dy & 0x8000u) {                                       /* 0x0D7DFC-0x0D7DFE */
            wr8(m, actor + 0x6Du, 0u);                           /* 0x0D7E00 */
        } else {
            wr8(m, actor + 0x64u, 0u);                           /* 0x0D7E06 */
            wr8(m, actor + 0x6Du, 1u);                           /* 0x0D7E0A */
        }
    }
    if (!reload) {
        uint16_t timer = (uint16_t)(rd16(m, actor + 0x60u) - 1u); /* 0x0D7E10 */
        wr16(m, actor + 0x60u, timer);
        reload = (timer & 0x8000u) != 0u;                         /* 0x0D7E14 */
    }
    if (reload) {
        uint16_t period = rd16(m, actor + 0x7Au);                 /* 0x0D7E16 */
        r->d[1] = set_word(r->d[1], period);
        wr16(m, actor + 0x60u, period);                           /* 0x0D7E1A */
        wr8(m, actor + 0x64u, 0u);                               /* 0x0D7E1E */
        wr8(m, actor + 0x67u, rd8(m, actor + 0x67u) ^ 1u);        /* 0x0D7E22 */
    }
    r->a[7] += 4u;                                                /* 0x0D7E28 */
    return 0;
}
