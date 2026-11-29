/* ROM 0x0C1B98: gate on one "hit record" status bit and, when that bit is set,
 * spawn two hit records through 0x0C3ADC (group 5) and 0x0C3B1E (group 6):
 *
 *   0C1B98  bftst ([$9c,A4],$20){12:1}   ; field base = long at A4+0x9C + 0x20
 *   0C1BA2  beq.b $c1bb0                 ; Z set (field zero) -> skip the spawns
 *   0C1BA4  jsr   $c3adc
 *   0C1BAA  jsr   $c3b1e
 *   0C1BB0  rts
 *
 * Only the two callees touch RAM and the registers; the test itself is
 * read-only, and each callee pops the return address pushed for it. */
#include "ea_auto.h"

int Ea_0C1B98(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t field;

    /* 0x0C1B98 bftst ([$9c,A4],$20){12:1}.  The field is addressed as
     * (long at A4+0x9C) + the word outer displacement 0x20; offset 12 counts
     * from the byte's MSB, i.e. bit 4 of the second byte, mask 0x08.  The
     * following beq leaves when the field is zero, so the spawns run only
     * when the bit is set. */
    field = rd32(m, a4 + 0x009Cu) + 0x0020u;
    if ((rd8(m, field + 1u) & 0x08u) != 0u) {
        push_long(m, r, 0x0C1BA4u);                 /* 0x0C1BA4 jsr $0C3ADC */
        Ea_0C3ADC(m, r);

        push_long(m, r, 0x0C1BAAu);                 /* 0x0C1BAA jsr $0C3B1E */
        Ea_0C3B1E(m, r);
    }

    r->a[7] += 4u;                                  /* 0x0C1BB0 rts */
    return 0;
}
