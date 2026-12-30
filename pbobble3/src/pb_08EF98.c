/* ROM 0x08EF98: wait until phase counter A5-0x3F6 >= 0, then initialize position/velocity at A4 and advance task pointer (A6) to 0x08EFC8. */
#include "pb_auto.h"

int Pb_08EF98(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];

    if ((int16_t)rd16(m, a5 - 0x03F6u) < 0) {          /* 0x08EF98..0x08EF9E cmpi.w #$0, -$3f6(a5) ; blt.b $8ef90 */
        wr32(m, a6, 0x0008EF98u);                       /* 0x08EF90 move.l #$8ef98, (a6) */
        r->a[7] += 4u;                                  /* 0x08EF96 rts */
        return 0;
    }

    wr16(m, a4 + 0x08u, 0x00A0u);                       /* 0x08EFA0 move.w #$a0, $8(a4) */
    wr16(m, a4 + 0x0Cu, 0xFFF0u);                       /* 0x08EFA6 move.w #$fff0, $c(a4) */
    wr16(m, a4 + 0x0Au, 0u);                            /* 0x08EFAC clr.w $a(a4) */
    wr16(m, a4 + 0x0Eu, 0u);                            /* 0x08EFB0 clr.w $e(a4) */
    wr32(m, a4 + 0x10u, 0u);                            /* 0x08EFB4 clr.l $10(a4) */
    wr32(m, a4 + 0x14u, 0x00040000u);                   /* 0x08EFB8 move.l #$40000, $14(a4) */
    wr32(m, a6, 0x0008EFC8u);                           /* 0x08EFC0 move.l #$8efc8, (a6) */
    r->a[7] += 4u;                                      /* 0x08EFC6 rts */
    return 0;
}
