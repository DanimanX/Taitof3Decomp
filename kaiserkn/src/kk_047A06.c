/* ROM 0x047A06: decrement step counters at (A6)/(A6+2) and update X/Y offsets in A5-0x7EE4/A5-0x7EEC. */
#include "kk_auto.h"

int Kk_047A06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    int16_t v0 = (int16_t)rd16(m, a6);                             /* 0x047A06 tst.w (a6) */

    if (v0 > 0) {                                                  /* 0x047A08 ble.b $47a14 */
        uint16_t d2w = (uint16_t)((uint16_t)r->d[2] - 2u);

        wr16(m, a6, (uint16_t)(v0 - 2));                           /* 0x047A0A subq.w #$2,(a6) */
        r->d[2] = set_word(r->d[2], d2w);                          /* 0x047A0C subq.w #$2,d2 */
        wr16(m, r->a[5] - 0x7EE4u, d2w);                           /* 0x047A0E move.w d2,-$7ee4(a5) */
    } else {
        int16_t v2 = (int16_t)rd16(m, a6 + 2u);                    /* 0x047A14 tst.w $2(a6) */

        if (v2 > 0) {                                              /* 0x047A18 ble.b $47a24 */
            uint16_t d3w = (uint16_t)((uint16_t)r->d[3] - 2u);

            wr16(m, a6 + 2u, (uint16_t)(v2 - 2));                  /* 0x047A1A subq.w #$2,$2(a6) */
            r->d[3] = set_word(r->d[3], d3w);                      /* 0x047A1E subq.w #$2,d3 */
            wr16(m, r->a[5] - 0x7EECu, d3w);                       /* 0x047A20 move.w d3,-$7eec(a5) */
        }
    }

    r->a[7] += 4u;                                                 /* 0x047A24 rts */
    return 0;
}
