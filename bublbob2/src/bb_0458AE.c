/* ROM 0x0458AE: select the tilemap handler using the two player-state bytes. */
#include "bb_auto.h"

int Bb_0458AE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->a[6] = a5 - 0x7078u;                             /* 0x0458AE lea */
    r->d[0] = 0u;                                      /* 0x0458B2 moveq */
    r->d[0] = rd8(m, a5 - 0x3280u);                     /* 0x0458B4 move.b */
    r->d[0] = (uint8_t)(r->d[0] << 2);                  /* 0x0458B8 lsl.b */
    r->d[0] = (uint8_t)(r->d[0] + rd8(m, a5 - 0x327Fu)); /* 0x0458BA add.b */

    switch (rd32(m, 0x0458C4u + r->d[0] * 4u)) {       /* 0x0458BE jmp */
    case 0x045904u:
        return Bb_045904(m, r);
    case 0x045958u:
        return Bb_045958(m, r);
    default:
        return -1;
    }
}
