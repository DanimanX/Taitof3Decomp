/* ROM 0x0C2A2A: script-VM condition -- D0 = 0xFFFF when the object word at
 * A4+0x3A is zero, else the low word of D0 is cleared to 0. The upper word of
 * D0 and every other register (including the condition codes' explicit
 * effects on D0 only) are left alone; the routine touches no memory. */
#include "ea_auto.h"

int Ea_0C2A2A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0C2A2A tst.w $3a(a4) ; 0C2A2E seq.b d0 ; 0C2A30 ext.w d0
     * seq.b sets the low byte to FF when the word was zero (else 00), and
     * ext.w sign-extends that byte, so D0.w becomes FFFF or 0000. */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (rd16(m, a4 + 0x003Au) == 0u ? 0xFFFFu : 0x0000u);

    r->a[7] += 4u;                                  /* 0C2A32 rts */
    return 0;
}
