/* ROM 0x090DA6: draw RLE tilemap 0x024A38 into 0x612000 using 4 stack words via Pb_0053A0, pop 16 bytes, and draw 20 columns via Pb_090A66. */
#include "pb_auto.h"

int Pb_090DA6(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00612000u);                   /* 0x090DA6 pea.l $612000.l */
    push_long(m, r, 0x00024A38u);                   /* 0x090DAC move.l #$24a38, -(a7) */
    push_long(m, r, 0x00090DB8u);                   /* 0x090DB2 jsr $53a0.l */
    if ((rc = Pb_0053A0(m, r)) < 0) return rc;
    r->a[7] += 16u;                                 /* 0x090DB8 lea.l $10(a7), a7 */

    push_long(m, r, 0x00090DC0u);                   /* 0x090DBC bsr.w $90a66 */
    if ((rc = Pb_090A66(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x090DC0 rts */
    return 0;
}
