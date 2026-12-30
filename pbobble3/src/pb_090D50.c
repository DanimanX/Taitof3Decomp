/* ROM 0x090D50: draw RLE tilemap block 0x024276 into 0x612000 and 20 blocks via 0x0907E4. */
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

int Pb_090D50(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_word(m, r, 0u);                            /* 0x090D50 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x090D52 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x090D54 clr.w -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x090D56 move.w #$20, -(a7) */
    push_long(m, r, 0x00612000u);                   /* 0x090D5A pea.l $612000.l */
    push_long(m, r, 0x00024276u);                   /* 0x090D60 move.l #$24276, -(a7) */
    push_long(m, r, 0x00090D6Cu);                   /* 0x090D66 jsr $53a0.l */
    if ((rc = Pb_0053A0(m, r)) < 0) return rc;
    r->a[7] += 16u;                                 /* 0x090D6C lea.l $10(a7), a7 */

    push_long(m, r, 0x00090D74u);                   /* 0x090D70 bsr.w $907e4 */
    if ((rc = sub_0907E4(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x090D74 rts */
    return 0;
}
