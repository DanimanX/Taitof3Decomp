/* ROM 0x08E87E: wait until phase counter A5-0x3F6 >= 9, then initialize Y = 0xE8, VY = -0x000B0000 at A4 and advance task pointer (A6) to 0x08E8A0. */
#include "pb_auto.h"

int Pb_08E87E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];

    if ((int16_t)rd16(m, a5 - 0x03F6u) < 9) {          /* 0x08E87E..0x08E884 cmpi.w #$9, -$3f6(a5) ; blt.b $8e876 */
        wr32(m, a6, 0x0008E87Eu);                       /* 0x08E876 move.l #$8e87e, (a6) */
        r->a[7] += 4u;                                  /* 0x08E87C rts */
        return 0;
    }

    wr16(m, a4 + 0x0Cu, 0x00E8u);                       /* 0x08E886 move.w #$e8, $c(a4) */
    wr16(m, a4 + 0x0Eu, 0u);                            /* 0x08E88C clr.w $e(a4) */
    wr32(m, a4 + 0x14u, 0xFFF50000u);                   /* 0x08E890 move.l #$fff50000, $14(a4) */
    wr32(m, a6, 0x0008E8A0u);                           /* 0x08E898 move.l #$8e8a0, (a6) */
    r->a[7] += 4u;                                      /* 0x08E89E rts */
    return 0;
}
