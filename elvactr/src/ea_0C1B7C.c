/* ROM 0x0C1B7C: gate on bit 12 of the +0x20 word of the target that the frame
 * descriptor points at (the long at A4+0x9C is dereferenced and biased by the
 * outer displacement +0x20). When that bit is set, spawn one hit record with
 * 0x0C3ADC and, if that call reports success, stamp the record's +0x1D byte
 * with 1. Every other path just returns. */
#include "ea_auto.h"

int Ea_0C1B7C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a0 = r->a[0];
    const uint32_t address = rd32(m, r->a[4] + 0x009Cu) + 0x20u;

    /* 0x0C1B7C bftst ([$9c, a4], $20){12:1} ; 0x0C1B86 beq.b $c1b96
     * Memory-indirect post-indexed with the index suppressed: the base is the
     * long at A4+0x9C, biased by the outer displacement 0x20. Bit 12 of the
     * bit string is bit 4 of its second byte, i.e. 0x08. */
    if ((rd8(m, address + 1u) & 0x08u) == 0u) {
        r->a[7] += 4u;                              /* 0x0C1B96 rts */
        return 0;
    }

    push_long(m, r, 0x000C1B8Eu);                   /* 0x0C1B88 jsr $c3adc.l */
    Ea_0C3ADC(m, r);

    /* 0x0C1B8E beq.b $c1b96 reads the Z flag 0x0C3ADC returns in: it is clear
     * only on the path that allocated a record and left it in A0, so an
     * unchanged A0 means the record pool was full and nothing is stored. */
    if (r->a[0] == a0) {
        r->a[7] += 4u;                              /* 0x0C1B96 rts */
        return 0;
    }

    wr8(m, r->a[0] + 0x1Du, 0x01u);                 /* 0x0C1B90 move.b #$1,$1d(a0) */
    r->a[7] += 4u;                                  /* 0x0C1B96 rts */
    return 0;
}
