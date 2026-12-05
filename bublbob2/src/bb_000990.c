/* ROM 0x000990: xor D6 into D0 and store the constant word 0x04EC at A5-0x4080. */
#include "bb_auto.h"

int Bb_000990(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] ^= r->d[6];                                   /* 0x000990 eor.l d6,d0 */
    wr16(m, (uint32_t)(r->a[5] - 0x4080u), 0x04ECu);      /* 0x000992 move.w #$4ec,-$4080(a5) */
    r->a[7] += 4u;                                        /* 0x000998 rts */
    return 0;
}
