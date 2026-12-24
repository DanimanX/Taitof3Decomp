/* ROM 0x047AE2: disarm slot tick to 0x047AE0, fill tilemap bank 0x627600 via Kk_04817C, and fill palette nibbles in 0x62B000 via 0x048196. */
#include "kk_auto.h"

int Kk_047AE2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr32(m, a2 - 0x0Cu, 0x00047AE0u);                              /* 0x047AE2 move.l #$47ae0,-$c(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 - 8u));                 /* 0x047AEA move.w -$8(a2),d0 */
    push_long(m, r, 0x00047AF4u);                                  /* 0x047AEE jsr $4817c.l */
    if (Kk_04817C(m, r) < 0) {
        return -1;
    }
    r->d[0] = set_word(r->d[0], rd16(m, a2 - 6u));                 /* 0x047AF4 move.w -$6(a2),d0 */
    return Kk_048196(m, r);                                       /* 0x047AF8 jmp $48196.l */
}
