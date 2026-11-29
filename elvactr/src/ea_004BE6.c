/* ROM 0x004BE6: clear bit 3 of the object mode byte at A0+0x10, then run the
 * shared 0x004A50 fire/spawn staging on the same record:
 *
 *   004BE6  bclr.b  #$3,$10(a0)
 *   004BEC  bsr.w   $4a50
 *   004BF0  rts
 *
 * Only A0+0x10 changes here (also A0+0x10 bit 7 is cleared by the caller
 * 0x004B6E); everything else is 0x004A50's work. */
#include "ea_auto.h"

int Ea_004BE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    wr8(m, a0 + 0x10u,                            /* 0x004BE6 bclr.b #$3,$10(a0) */
        (uint8_t)(rd8(m, a0 + 0x10u) & (uint8_t)~0x08u));

    push_long(m, r, 0x004BF0u);                   /* 0x004BEC bsr.w $4a50 */
    (void)Ea_004A50(m, r);

    r->a[7] += 4u;                                /* 0x004BF0 rts */
    return 0;
}
