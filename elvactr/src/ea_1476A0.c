/* ROM 0x1476A0: clear the leading long of each of the 0x120 32-byte entries of
 * the second per-object sub-table at A4+0x2444 (A4 = 0x401F90 during the init at
 * 0x146700, so the table spans 0x4043D4..0x4067D3):
 *
 *   1476A0  lea.l  $2444(a4),a3
 *   1476A4  move.w #$11f,d7
 *   1476A8  clr.l  (a3)          ; 0x120 slots, stride 0x20
 *   1476AA  lea.l  $20(a3),a3
 *   1476AE  dbra   d7,$1476a8
 *   1476B2  rts
 *
 * Only the table longs (and D7 low word, A3) change; no callees, no stack use. */
#include "ea_auto.h"

int Ea_1476A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[4] + 0x2444u;               /* 0x1476A0 lea.l $2444(a4),a3 */
    uint16_t d7 = 0x011Fu;                         /* 0x1476A4 move.w #$11f,d7 */

    do {
        wr32(m, a3, 0u);                           /* 0x1476A8 clr.l (a3) */
        a3 += 0x20u;                               /* 0x1476AA lea.l $20(a3),a3 */
        d7 = (uint16_t)(d7 - 1u);                  /* 0x1476AE dbra d7 */
    } while (d7 != 0xFFFFu);

    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0xFFFFu;    /* dbra ends with -1 in the low word */
    r->a[3] = a3;                                   /* A3 is left at end of table + 0x20 */
    r->a[7] += 4u;                                  /* rts pops the return address */
    return 0;
}
