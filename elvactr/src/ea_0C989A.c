/* ROM 0x0C989A: stage-script cue. In stage state 1 at scroll 0x420, or state 4
 * at scroll 0x670, it sets the long A5+0x1C14 to -1 (a pending transition). */
#include "ea_auto.h"

int Ea_0C989A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0C989A cmpi.w #$1,$1c02(a5) ; 0x0C98A0 bne */
    if (rd16(m, a5 + 0x1C02u) == 1u) {
        /* 0x0C98A2 cmpi.w #$420,$1bac(a5) ; 0x0C98A8 bne */
        if (rd16(m, a5 + 0x1BACu) == 0x0420u)
            wr32(m, a5 + 0x1C14u, 0xFFFFFFFFu);       /* 0x0C98AA */
    }
    /* 0x0C98B2 cmpi.w #$4,$1c02(a5) ; 0x0C98B8 bne */
    if (rd16(m, a5 + 0x1C02u) == 4u) {
        /* 0x0C98BA cmpi.w #$670,$1bac(a5) ; 0x0C98C0 bne */
        if (rd16(m, a5 + 0x1BACu) == 0x0670u)
            wr32(m, a5 + 0x1C14u, 0xFFFFFFFFu);       /* 0x0C98C2 */
    }
    r->a[7] += 4u;                                    /* 0x0C98CA rts */
    return 0;
}
