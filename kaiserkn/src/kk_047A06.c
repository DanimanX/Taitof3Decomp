/* ROM 0x047A06: decrement step counters at (A6)/(A6+2) and update X/Y offsets in A5-0x7EE4/A5-0x7EEC. */
#include "kk_auto.h"

int Kk_047A06(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)rd16(m, r->a[6]) <= 0) goto L_047A14;                  /* 0x047A06 tst.w (a6); 0x047A08 ble $47a14 */
    wr16(m, r->a[6], (uint16_t)(rd16(m, r->a[6]) - 0x0002u));           /* 0x047A0A subq.w #2,(a6) */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0002u)); /* 0x047A0C subq.w #2,d2 */
    wr16(m, r->a[5] - 0x7EE4u, (uint16_t)r->d[2]);                      /* 0x047A0E move.w d2,-$7ee4(a5) */
    goto L_047A24;                                                      /* 0x047A12 bra $47a24 */
L_047A14:
    if ((int16_t)rd16(m, r->a[6] + 0x2u) <= 0) goto L_047A24;           /* 0x047A14 tst.w $2(a6); 0x047A18 ble $47a24 */
    wr16(m, r->a[6] + 0x2u, (uint16_t)(rd16(m, r->a[6] + 0x2u) - 0x0002u)); /* 0x047A1A subq.w #2,$2(a6) */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - 0x0002u)); /* 0x047A1E subq.w #2,d3 */
    wr16(m, r->a[5] - 0x7EECu, (uint16_t)r->d[3]);                      /* 0x047A20 move.w d3,-$7eec(a5) */
L_047A24:
    r->a[7] += 4u; return 0;                                            /* 0x047A24 rts */
}
