/* ROM 0x08EAD4: wait until phase counter A5-0x3F6 >= 5, then initialize X = -0x140 (0xFEC0) at A4+0x08 and advance task pointer (A6) to 0x08EAEE. */
#include "pb_auto.h"

int Pb_08EAD4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];

    if ((int16_t)rd16(m, a5 - 0x03F6u) < 5) {          /* 0x08EAD4..0x08EADA cmpi.w #$5, -$3f6(a5) ; blt.b $8eacc */
        wr32(m, a6, 0x0008EAD4u);                       /* 0x08EACC move.l #$8ead4, (a6) */
        r->a[7] += 4u;                                  /* 0x08EAD2 rts */
        return 0;
    }

    wr16(m, a4 + 8u, 0xFEC0u);                          /* 0x08EADC move.w #$fec0, $8(a4) */
    wr16(m, a4 + 10u, 0u);                              /* 0x08EAE2 clr.w $a(a4) */
    wr32(m, a6, 0x0008EAEEu);                           /* 0x08EAE6 move.l #$8eaee, (a6) */
    r->a[7] += 4u;                                      /* 0x08EAEC rts */
    return 0;
}
