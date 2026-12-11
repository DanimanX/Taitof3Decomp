/* ROM 0x03D100: case -1 of 0x03D080's jump table; advance X/Y positions in A4 slot, continue 0x03D0A0 loop until D7 expires, then pop A6 and return. */
#include "gl_auto.h"

int Gl_03D100(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;
    uint32_t d7 = r->d[7];

    d0 = rd32(m, a4) + rd32(m, a4 + 4u);        /* 0x03D100..0x03D102 move.l (a4)+,d0 ; add.l (a4),d0 */
    a4 += 4u;
    wr32(m, a4, d0);                            /* 0x03D104 move.l d0,(a4)+ */
    a4 += 4u;

    d0 = rd32(m, a4) + rd32(m, a4 + 4u);        /* 0x03D106..0x03D108 move.l (a4)+,d0 ; add.l (a4),d0 */
    a4 += 4u;
    wr32(m, a4, d0);                            /* 0x03D10A move.l d0,(a4)+ */
    a4 += 4u;

    for (;;) {                                  /* 0x03D10C dbra d7,$3d0a0 */
        d7 = set_word(d7, (uint16_t)d7 - 1u);
        if ((uint16_t)d7 == 0xFFFFu)
            break;
        if (rd32(m, a4) != 0u) {                /* 0x03D0A0 tst.l (a4) ; bne */
            /* 0x03D0B0 (no capture reaches a second active slot yet, not counted) */
            r->a[4] = a4;
            r->d[0] = d0;
            r->d[7] = d7;
            return -1;
        }
        a4 += 0x20u;                            /* 0x03D0A4 lea.l $20(a4),a4 */
    }

    r->a[4] = a4;
    r->d[0] = d0;
    r->d[7] = d7;
    r->a[6] = rd32(m, r->a[7]);                 /* 0x03D110 / 0x03D0AC movea.l (a7)+,a6 */
    r->a[7] += 8u;                              /* +4 for A6 pop, +4 for rts */
    return 0;
}
