/* ROM 0x08EA0C: wait until phase counter A5-0x3F6 >= 7, then set object handler A4+0x1C to 0x08EA20 and advance task pointer (A6) to 0x08EB14. */
#include "pb_auto.h"

int Pb_08EA0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];

    if ((int16_t)rd16(m, a5 - 0x03F6u) < 7) {          /* 0x08EA0C..0x08EA12 cmpi.w #$7, -$3f6(a5) ; blt.b $8ea04 */
        wr32(m, a6, 0x0008EA0Cu);                       /* 0x08EA04 move.l #$8ea0c, (a6) */
        r->a[7] += 4u;                                  /* 0x08EA0A rts */
        return 0;
    }

    wr32(m, a4 + 0x1Cu, 0x0008EA20u);                   /* 0x08EA14 move.l #$8ea20, $1c(a4) */
    wr32(m, a6, 0x0008EB14u);                           /* 0x08EB0C move.l #$8eb14, (a6) */
    r->a[7] += 4u;                                      /* 0x08EB12 rts */
    return 0;
}
