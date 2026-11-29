/* ROM 0x000B00: evaluate price/need/credit to set D0 to 0, the signed difference, or 0xFF */
#include "ea_auto.h"

int Ea_000B00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t upper = r->d[0] & 0xFFFF0000u;
    uint16_t price = rd16(m, a5 - 0x7F5Eu);          /* 0x000B00 move.w -$7f5e(a5), d0 */
    uint16_t need = rd16(m, a5 - 0x7F6Eu);          /* 0x000B06 sub.w -$7f6e(a5), d0 */
    uint16_t credit = rd16(m, a5 - 0x7F70u);        /* 0x000B0C tst.w -$7f70(a5) */

    if (price == 0u) {
        /* 0x000B04 beq.b $b16 */
        /* 0x000B16 tst.w -$7f70(a5) ; 0x000B1A seq.b d0 */
        r->d[0] = upper | (credit == 0u ? 0xFFu : 0u);
    } else {
        int16_t diff = (int16_t)(price - need);
        /* 0x000B0A ble.b $b12 */
        if (diff <= 0 && credit == 0u) {
            /* 0x000B10 beq.b $b14 */
            /* 0x000B12 moveq #$0, d0 */
            r->d[0] = 0u;
        } else {
            /* 0x000B14 bra.b $b1c */
            r->d[0] = upper | (uint16_t)diff;
        }
    }
    /* 0x000B1C rts */
    r->a[7] = sp + 4u;                              /* the rts pops the caller's PC */
    return 0;
}
