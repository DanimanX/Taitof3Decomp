/* ROM 0x08E462: wait for A5-0x3EE flag (re-arming A5-0x3DA to 0x08E462), then set D7.w = 15 and advance task PC to 0x08E476. */
#include "pb_auto.h"

int Pb_08E462(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x03EEu) == 0u) {               /* 0x08E462..0x08E466 tst.b -$3ee(a5) ; beq.b $8e458 */
        wr32(m, a5 - 0x03DAu, 0x0008E462u);         /* 0x08E458 move.l #$8e462, -$3da(a5) */
        r->a[7] += 4u;                              /* 0x08E460 rts */
        return 0;
    }

    r->d[7] = set_word(r->d[7], 0x000Fu);           /* 0x08E468 move.w #$f, d7 */
    wr32(m, a5 - 0x03DAu, 0x0008E476u);             /* 0x08E46C move.l #$8e476, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x08E474 rts */
    return 0;
}
