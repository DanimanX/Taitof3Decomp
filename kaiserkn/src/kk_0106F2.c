/* ROM 0x010704: also translated in this file (lines with its addresses) */
/* ROM 0x0106F2, 0x010704: fighter command check (mirror of 0x010680 for sound 0xB2): if bit 7 of A2+0 is set, branch to the airborne variant 0x0109FE; else check AI via Kk_006A32, cancel to 0x0103D4 if bit 5 of A2+1 is set, otherwise fall through into 0x010712 (sound 0xB2, animation 0x18, tail-jump to 0x005B76). Ghidra's entry 0x010704 is the displacement word of the btst at 0x010700. */
#include "kk_auto.h"

int Kk_0106F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((rd8(m, a2) & 0x80u) != 0u) {                              /* 0x0106F2..0x0106F8 btst.b #$7,$0(a2) ; bne.w $109fe */
        return Kk_0109FE(m, r);
    }

    push_long(m, r, 0x00010700u);                                  /* 0x0106FC jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x010700..0x010706 btst.b #$5,$1(a2) ; beq.b $10712 */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x010708 bclr.b #$5,$1(a2) */
        { r->pc = 0x0103D4u; return 0; }                                                  /* 0x01070E bra.w $103d4 (dispatcher, stack untouched) */
    }

    return Kk_010712(m, r);                                        /* falls through into 0x010712 */
}
