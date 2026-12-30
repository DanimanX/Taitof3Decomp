/* ROM 0x08E41E: wait until flag A5-0x3EE is non-zero, then set D7 = 0xF and advance task PC A5-0x3DA to 0x08E432. */
#include "pb_auto.h"

int Pb_08E41E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x03EEu) == 0u) {               /* 0x08E41E..0x08E422 tst.b -$3ee(a5) ; beq.b $8e414 */
        wr32(m, a5 - 0x03DAu, 0x0008E41Eu);         /* 0x08E414 move.l #$8e41e, -$3da(a5) */
        r->a[7] += 4u;                              /* 0x08E41C rts */
        return 0;
    }

    r->d[7] = set_word(r->d[7], 0x000Fu);           /* 0x08E424 move.w #$f, d7 */
    wr32(m, a5 - 0x03DAu, 0x0008E432u);             /* 0x08E428 move.l #$8e432, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x08E430 rts */
    return 0;
}
