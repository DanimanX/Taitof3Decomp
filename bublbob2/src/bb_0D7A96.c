/* ROM 0x0D7A96: tick the timer and enter mode 4 when it expires. */
#include "bb_auto.h"

int Bb_0D7A96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint16_t timer = (uint16_t)(rd16(m, obj + 0x6Au) - 1u);

    wr16(m, obj + 0x6Au, timer);                      /* 0x0D7A96 */
    if (timer & 0x8000u) {                            /* 0x0D7A9A */
        wr16(m, obj + 0x6Au, 0x4Bu);                 /* 0x0D7A9C */
        push_long(m, r, obj);                        /* 0x0D7AA2 */
        push_word(m, r, 4u);                         /* 0x0D7AA4 */
        push_long(m, r, 0x0D7AAEu);                  /* 0x0D7AA8 */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                /* 0x0D7AAE */
        wr8(m, obj + 0x60u, 0x14u);                  /* 0x0D7AB2-0x0D7AC4: the nonzero write always takes BNE */
        wr8(m, obj + 0x62u, 0x14u);                  /* 0x0D7AC4 */
        wr8(m, obj + 0x6Cu, 0u);                     /* 0x0D7ACA */
        wr8(m, obj + 0x6Du, 0u);                     /* 0x0D7ACE */
    }
    r->a[7] += 4u;                                    /* 0x0D7AD2 */
    return 0;
}
