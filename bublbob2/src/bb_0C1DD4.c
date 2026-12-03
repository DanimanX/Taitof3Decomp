/* ROM 0x0C1DD4: advance X by D5 and face right (clear bit 0 of +3), or set +0x60 = 1 if wall bit 2 of +1 is set. */
#include "bb_auto.h"

int Bb_0C1DD4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 1u) & 4u) {                /* 0x0C1DD4 btst.b #2,$1(a6) ; 0x0C1DDA beq */
        wr8(m, a6 + 0x60u, 1u);                /* 0x0C1DDC move.b #1,$60(a6) */
    } else {
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[5]); /* 0x0C1DE4 add.l d5,$6(a6) */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~1u)); /* 0x0C1DE8 bclr.b #0,$3(a6) */
    }
    r->a[7] += 4u;                             /* 0x0C1DEE rts */
    return 0;
}
