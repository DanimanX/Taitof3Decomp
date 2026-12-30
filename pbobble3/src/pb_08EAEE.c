/* ROM 0x08EAEE: draw sprite group via 0x08EB1C and slide X at A4+0x08 right by 6 px/frame until >= 0, then lock to idle draw state 0x08EB14. */
#include "pb_auto.h"

int Pb_08EAEE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint32_t x32;

    push_long(m, r, 0x0008EAF2u);                       /* 0x08EAEE bsr.w $8eb1c */
    if (Pb_08EB1C(m, r) != 0) {
        return -1;
    }

    x32 = rd32(m, a4 + 8u) + 0x00060000u;               /* 0x08EAF2 addi.l #$60000, $8(a4) */
    wr32(m, a4 + 8u, x32);
    if ((int16_t)(x32 >> 16) < 0) {                     /* 0x08EAFA..0x08EAFE tst.w $8(a4) ; bmi.b $8eae6 */
        wr32(m, a6, 0x0008EAEEu);                       /* 0x08EAE6 move.l #$8eaee, (a6) */
        r->a[7] += 4u;                                  /* 0x08EAEC rts */
        return 0;
    }

    wr32(m, a4 + 8u, 0u);                               /* 0x08EB00..0x08EB12 (no capture reaches it yet, not counted) */
    wr32(m, a4 + 0x1Cu, 0x0008EB1Cu);
    wr32(m, a6, 0x0008EB14u);
    r->a[7] += 4u;
    return 0;
}
