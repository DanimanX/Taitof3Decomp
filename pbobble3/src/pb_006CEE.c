/* ROM 0x006CEE: adjust D0.w by -1 / +1 according to bits 0 and 1 of A5-0x06AB (0x407955). */
#include "pb_auto.h"

int Pb_006CEE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x06ABu;                  /* 0x006CEE -$6ab(a5) */
    uint8_t flags = rd8(m, addr);
    uint16_t d0 = (uint16_t)r->d[0];

    if (flags & 0x01u) {                                /* 0x006CEE..0x006CF8 btst.b #0,-$6ab(a5); beq.w; subq.w #1,d0 */
        d0 = (uint16_t)(d0 - 1u);
    }
    if (flags & 0x02u) {                                /* 0x006CFA..0x006D04 btst.b #1,-$6ab(a5); beq.w; addq.w #1,d0 */
        d0 = (uint16_t)(d0 + 1u);
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] += 4u;                                      /* 0x006D06 rts */
    return 0;
}
