/* ROM 0x0D730A: periodically start mode 4 when the target is up to 64 pixels above. */
#include "bb_auto.h"

int Bb_0D730A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint16_t timer, height_delta;

    r->a[0] = rd32(m, enemy + 0x7Cu);         /* 0x0D730A */
    timer = (uint16_t)(rd16(m, enemy + 0x70u) - 1u);
    wr16(m, enemy + 0x70u, timer);            /* 0x0D730E */
    if (!(timer & 0x8000u))                   /* 0x0D7312 */
        goto out;
    wr16(m, enemy + 0x70u, rd16(m, enemy + 0x78u)); /* 0x0D7314 */
    height_delta = (uint16_t)(rd16(m, enemy + 0x0Au) - rd16(m, r->a[0] + 0x0Au)); /* 0x0D731A-0x0D731E */
    r->d[0] = set_word(r->d[0], height_delta);
    if ((int16_t)height_delta > 0 && height_delta <= 0x40u) { /* 0x0D7322-0x0D732A */
        push_long(m, r, enemy);               /* 0x0D732C */
        push_word(m, r, 4u);                   /* 0x0D732E */
        push_long(m, r, 0x0D7338u);            /* 0x0D7332 */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                        /* 0x0D7338 */
    }

out:
    r->a[7] += 4u;                            /* 0x0D733C */
    return 0;
}
