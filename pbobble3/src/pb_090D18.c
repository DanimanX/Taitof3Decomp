/* ROM 0x090D18: draw RLE tilemap block 0x024140 into 0x612000 (using 8 bytes of pre-pushed stack args) and block 0x02421A into 0x613000 via Pb_0053A0. */
#include "pb_auto.h"

int Pb_090D18(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00612000u);                   /* 0x090D18 pea.l $612000.l */
    push_long(m, r, 0x00024140u);                   /* 0x090D1E move.l #$24140, -(a7) */
    push_long(m, r, 0x00090D2Au);                   /* 0x090D24 jsr $53a0.l */
    if ((rc = Pb_0053A0(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 16u;                                 /* 0x090D2A lea.l $10(a7), a7 */

    push_word(m, r, 0u);                            /* 0x090D2E clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x090D30 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x090D32 clr.w -(a7) */
    push_word(m, r, 0x0024u);                       /* 0x090D34 move.w #$24, -(a7) */
    push_long(m, r, 0x00613000u);                   /* 0x090D38 pea.l $613000.l */
    push_long(m, r, 0x0002421Au);                   /* 0x090D3E move.l #$2421a, -(a7) */
    push_long(m, r, 0x00090D4Au);                   /* 0x090D44 jsr $53a0.l */
    if ((rc = Pb_0053A0(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 16u;                                 /* 0x090D4A lea.l $10(a7), a7 */

    r->a[7] += 4u;                                  /* 0x090D4E rts */
    return 0;
}
