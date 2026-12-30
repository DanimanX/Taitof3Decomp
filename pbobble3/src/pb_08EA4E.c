/* ROM 0x08EA4E: wait until phase counter A5-0x3F6 >= 8, then set A4+0x1C to 0x08EA62 and advance task pointer (A6) to 0x08EB14. */
#include "pb_auto.h"

int Pb_08EA4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];

    if ((int16_t)rd16(m, a5 - 0x03F6u) < 8) {          /* 0x08EA4E..0x08EA54 cmpi.w #$8, -$3f6(a5) ; blt.b $8ea46 */
        wr32(m, a6, 0x0008EA4Eu);                       /* 0x08EA46 move.l #$8ea4e, (a6) */
        r->a[7] += 4u;                                  /* 0x08EA4C rts */
        return 0;
    }

    wr32(m, a4 + 0x1Cu, 0x0008EA62u);                   /* 0x08EA56 move.l #$8ea62, $1c(a4) */
    wr32(m, a6, 0x0008EB14u);                           /* 0x08EA5E..0x08EB0C bra.w $8eb0c ; move.l #$8eb14, (a6) */
    r->a[7] += 4u;                                      /* 0x08EB12 rts */
    return 0;
}
