/* ROM 0x090E66: draw 20 blocks via 0x0907E4 then RLE tilemap block 0x025566 into 0x612000. */
#include "pb_auto.h"

/* partial 0x0907E4: draw 20 RLE tilemap blocks from 0x0242A8..0x024340 into 0x613000..0x61304C via Pb_0053A0. */
static int sub_0907E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t i;
    int rc;

    for (i = 0u; i < 20u; i++) {                   /* 0x0907E4..0x090A60 */
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, 0x0024u);
        push_long(m, r, 0x00613000u + i * 4u);
        push_long(m, r, 0x000242A8u + i * 8u);
        push_long(m, r, 0x00090800u + i * 0x20u);
        if ((rc = Pb_0053A0(m, r)) < 0) return rc;
        r->a[7] += 16u;
    }

    r->a[7] += 4u;                                  /* 0x090A64 rts */
    return 0;
}

int Pb_090E66(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00090E6Au);                   /* 0x090E66 bsr.w $907e4 */
    if ((rc = sub_0907E4(m, r)) < 0) return rc;

    push_word(m, r, 0u);                            /* 0x090E6A clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x090E6C clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x090E6E clr.w -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x090E70 move.w #$20, -(a7) */
    push_long(m, r, 0x00612000u);                   /* 0x090E74 pea.l $612000.l */
    push_long(m, r, 0x00025566u);                   /* 0x090E7A move.l #$25566, -(a7) */
    push_long(m, r, 0x00090E86u);                   /* 0x090E80 jsr $53a0.l */
    if ((rc = Pb_0053A0(m, r)) < 0) return rc;
    r->a[7] += 16u;                                 /* 0x090E86 lea.l $10(a7), a7 */

    r->a[7] += 4u;                                  /* 0x090E8A rts */
    return 0;
}
