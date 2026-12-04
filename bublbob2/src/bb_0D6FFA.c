/* ROM 0x0D6FFA: classify the target player's height and tick the jump timer. */
#include "bb_auto.h"

int Bb_0D6FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint16_t delta, timer;

    r->a[0] = rd32(m, enemy + 0x7Cu);         /* 0x0D6FFA */
    delta = (uint16_t)(rd16(m, r->a[0] + 0x0Au) - rd16(m, enemy + 0x0Au)); /* 0x0D6FFE-0x0D7002 */
    r->d[0] = set_word(r->d[0], delta);
    if (delta == 0u) {                        /* 0x0D7006 */
        wr8(m, enemy + 0x6Au, 0u);            /* 0x0D7008 */
        wr8(m, enemy + 0x64u, 0u);            /* 0x0D700C */
        wr8(m, enemy + 0x6Du, 2u);            /* 0x0D7010; 0x0D7016 */
    } else if (delta & 0x8000u) {              /* 0x0D7018-0x0D701A */
        wr8(m, enemy + 0x6Du, 0u);            /* 0x0D701C; 0x0D7020 */
    } else {
        wr8(m, enemy + 0x64u, 0u);            /* 0x0D7022 */
        wr8(m, enemy + 0x6Du, 1u);            /* 0x0D7026 */
    }

    timer = (uint16_t)(rd16(m, enemy + 0x60u) - 1u);
    wr16(m, enemy + 0x60u, timer);            /* 0x0D702C */
    if (timer & 0x8000u) {                    /* 0x0D7030 */
        timer = rd16(m, enemy + 0x7Au);
        r->d[1] = set_word(r->d[1], timer);            /* 0x0D7032 */
        wr16(m, enemy + 0x60u, timer);        /* 0x0D7036 */
        wr8(m, enemy + 0x64u, 0u);            /* 0x0D703A */
        wr8(m, enemy + 0x67u, rd8(m, enemy + 0x67u) ^ 1u); /* 0x0D703E */
    }
    r->a[7] += 4u;                            /* 0x0D7044 */
    return 0;
}
