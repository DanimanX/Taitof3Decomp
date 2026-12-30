/* ROM 0x08EA90: wait until phase counter A5-0x3F6 >= 6, then initialize X = 0x140 at A4+0x08 and advance task pointer (A6) to 0x08EAAA. */
#include "pb_auto.h"

int Pb_08EA90(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];

    if ((int16_t)rd16(m, a5 - 0x03F6u) < 6) {          /* 0x08EA90..0x08EA96 cmpi.w #$6, -$3f6(a5) ; blt.b $8ea88 */
        wr32(m, a6, 0x0008EA90u);                       /* 0x08EA88 move.l #$8ea90, (a6) */
        r->a[7] += 4u;                                  /* 0x08EA8E rts */
        return 0;
    }

    wr16(m, a4 + 8u, 0x0140u);                          /* 0x08EA98 move.w #$140, $8(a4) */
    wr16(m, a4 + 10u, 0u);                              /* 0x08EA9E clr.w $a(a4) */
    wr32(m, a6, 0x0008EAAAu);                           /* 0x08EAA2 move.l #$8eaaa, (a6) */
    r->a[7] += 4u;                                      /* 0x08EAA8 rts */
    return 0;
}
