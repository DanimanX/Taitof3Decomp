/* ROM 0x0C1B68: flag gate on the record pointed to by A4+0x9C.  It tests the
 * single bit field ([$9c,a4],$20){12:1} — bit 12 counted from the MSB of the
 * byte window at (*(A4+0x9C))+0x20, i.e. byte 1 (offset +0x21), mask 0x08.
 * When that bit is set it runs the 0x0C3ADC handler; otherwise nothing.  Only
 * SP moves (no locals, every register is left as the callee leaves it). */
#include "ea_auto.h"

int Ea_0C1B68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];

    /* 0x0C1B68 bftst ([$9c,a4],$20){12:1} ; 0x0C1B72 beq.b $c1b7a
     * Base = long read from A4+0x9C (memory-indirect), outer displacement
     * 0x20; field offset 12 -> byte 12>>3 = 1, mask 0x80 >> (12&7) = 0x08.
     * Z is set when the tested bit is 0, so beq skips the call. */
    if ((rd8(m, rd32(m, a4 + 0x009Cu) + 0x20u + 1u) & 0x08u) != 0u) {
        /* 0x0C1B74 jsr $0C3ADC.l — pushes 0x0C1B7A, the callee pops it. */
        push_long(m, r, 0x0C1B7Au);
        (void)Ea_0C3ADC(m, r);
    }

    r->a[7] = sp + 4u;                             /* 0x0C1B7A rts */
    return 0;
}
