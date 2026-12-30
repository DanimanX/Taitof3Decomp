/* partial 0x0907E4: draw 20 horizontal RLE tile strips at 0x613000..0x61304C via Pb_0053A0. */
#include "pb_auto.h"

int Pb_0907E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t i;

    for (i = 0u; i < 20u; i++) {
        uint32_t ret_pc = 0x00090800u + i * 0x20u;
        int rc;

        push_word(m, r, 0u);                        /* 0x0907E4 + i*0x20 clr.w -(a7) */
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, 0x0024u);                   /* move.w #$24, -(a7) */
        push_long(m, r, 0x00613000u + i * 4u);      /* pea.l ($613000 + i*4).l */
        push_long(m, r, 0x000242A8u + i * 8u);      /* move.l #($242a8 + i*8), -(a7) */
        push_long(m, r, ret_pc);                    /* jsr $53a0.l */
        rc = Pb_0053A0(m, r);
        if (rc < 0) {
            return rc;
        }
        r->a[7] += 16u;                             /* lea.l $10(a7), a7 */
    }

    r->a[7] += 4u;                                  /* 0x090A64 rts */
    return 0;
}
