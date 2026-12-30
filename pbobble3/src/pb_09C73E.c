/* ROM 0x09C73E: wait until phase counter A5-0x3F6 >= 0, then set D7.w = 0x1F and advance task pointer A5-0x3DA to 0x09C754. */
#include "pb_auto.h"

int Pb_09C73E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int16_t)rd16(m, a5 - 0x03F6u) < 0) {          /* 0x09C73E..0x09C744 cmpi.w #$0, -$3f6(a5) ; blt.b $9c734 */
        wr32(m, a5 - 0x03DAu, 0x0009C73Eu);             /* 0x09C734 move.l #$9c73e, -$3da(a5) */
        r->a[7] += 4u;                                  /* 0x09C73C rts */
        return 0;
    }

    r->d[7] = set_word(r->d[7], 0x001Fu);               /* 0x09C746 move.w #$1f, d7 */
    wr32(m, a5 - 0x03DAu, 0x0009C754u);                 /* 0x09C74A move.l #$9c754, -$3da(a5) */
    r->a[7] += 4u;                                      /* 0x09C752 rts */
    return 0;
}
