/* ROM 0x08E4A6: wait until A5-0x3EE is nonzero (re-arming 0x08E4A6), then set D7 = 0x000F and advance task PC to 0x08E4BA. */
#include "pb_auto.h"

int Pb_08E4A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x03EEu) == 0u) {              /* 0x08E4A6..0x08E4AA tst.b -$3ee(a5) ; beq.b $8e49c */
        wr32(m, a5 - 0x03DAu, 0x0008E4A6u);         /* 0x08E49C move.l #$8e4a6, -$3da(a5) */
        r->a[7] += 4u;                              /* 0x08E4A4 rts */
        return 0;
    }

    r->d[7] = set_word(r->d[7], 0x000Fu);           /* 0x08E4AC move.w #$f, d7 */
    wr32(m, a5 - 0x03DAu, 0x0008E4BAu);             /* 0x08E4B0 move.l #$8e4ba, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x08E4B8 rts */
    return 0;
}
