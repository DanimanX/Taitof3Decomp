/* ROM 0x1473E6: clear the 0x120-entry, stride-0x20 long table at A4+0x44
 * (the caller at 0x1466FC sets A4 = A5-0x6070 = 0x401F90, so the table is the
 * per-slot block list at 0x401FD4..0x4043D3); leaves D7 = 0xFFFF and A3 past
 * the last entry.
 *
 *   1473E6  lea.l $44(a4),a3
 *   1473EA  move.w #$11f,d7
 *   1473EE  clr.l (a3)            <- dbra target
 *   1473F0  lea.l $20(a3),a3
 *   1473F4  dbra d7,$1473ee
 *   1473F8  rts
 */
#include "ea_auto.h"

int Ea_1473E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[4] + 0x44u;      /* 0x1473E6 lea.l $44(a4),a3 */
    uint32_t d7 = 0x011Fu;              /* 0x1473EA move.w #$11f,d7 */

    do {
        wr32(m, a3, 0u);                /* 0x1473EE clr.l (a3) */
        a3 += 0x20u;                    /* 0x1473F0 lea.l $20(a3),a3 */
        d7 = (d7 & 0xFFFF0000u) | (uint32_t)(uint16_t)(d7 - 1u); /* 0x1473F4 dbra */
    } while ((d7 & 0xFFFFu) != 0xFFFFu);

    r->a[3] = a3;
    r->d[7] = d7;
    r->a[7] += 4u;                      /* 0x1473F8 rts */
    return 0;
}
