/* ROM 0x090CF2: draw RLE tilemap block 0x0248FA into 0x612000 via Pb_0053A0 (using 8 bytes of pre-pushed stack args) and call Pb_0907E4. */
#include "pb_auto.h"

int Pb_090CF2(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00612000u);                   /* 0x090CF2 pea.l $612000.l */
    push_long(m, r, 0x000248FAu);                   /* 0x090CF8 move.l #$248fa, -(a7) */
    push_long(m, r, 0x00090D04u);                   /* 0x090CFE jsr $53a0.l */
    rc = Pb_0053A0(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 16u;                                 /* 0x090D04 lea.l $10(a7), a7 */

    push_long(m, r, 0x00090D0Cu);                   /* 0x090D08 bsr.w $907e4 */
    rc = Pb_0907E4(m, r);
    if (rc < 0) {
        return rc;
    }

    r->a[7] += 4u;                                  /* 0x090D0C rts */
    return 0;
}
