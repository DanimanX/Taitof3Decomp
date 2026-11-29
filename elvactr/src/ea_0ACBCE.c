/* ROM 0x0ACBCE: one tick of an "arrival / door-reached" actor state.  If the
 * actor's event bit 13 (byte a4+0x5F, mask 0x04) is set, clear it and count
 * the event down in the global word A5-0x60B4; then always reset the actor's
 * a4+0x52 field.  No register is modified.
 *
 *   0ACBCE  bftst $5e(a4){13:1}   ; bit 13 of the window at a4+0x5E
 *   0ACBD4  beq.b 0ACBE0
 *   0ACBD6  bfclr $5e(a4){13:1}
 *   0ACBDC  subq.w #1,-$60B4(a5)
 *   0ACBE0  clr.w $52(a4)
 *   0ACBE4  rts
 *
 * Bit 13 counted from the MSB of the window: byte a4+0x5F, mask 0x80>>5. */
#include "ea_auto.h"

int Ea_0ACBCE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    /* 0x0ACBCE bftst $5e(a4){13:1} ; 0x0ACBD4 beq.b $acbe0 */
    if ((rd8(m, a4 + 0x5Fu) & 0x04u) != 0u) {
        /* 0x0ACBD6 bfclr $5e(a4){13:1} */
        wr8(m, a4 + 0x5Fu, (uint8_t)(rd8(m, a4 + 0x5Fu) & ~0x04u));
        /* 0x0ACBDC subq.w #1,-$60B4(a5) */
        wr16(m, a5 - 0x60B4u, (uint16_t)(rd16(m, a5 - 0x60B4u) - 1u));
    }
    /* 0x0ACBE0 clr.w $52(a4) */
    wr16(m, a4 + 0x52u, 0u);

    r->a[7] += 4u;                                     /* 0x0ACBE4 rts */
    return 0;
}
