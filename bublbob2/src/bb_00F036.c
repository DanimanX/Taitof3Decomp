/* ROM 0x00F036: initialize player 1/2 saved coordinates at A5+0x6DB0..0x6DB6
 * from the stage spawn coordinates A5+0xF6 / A5+0xF8 for each active player
 * (A5-0x3280 for P1, A5-0x327F for P2). */
#include "bb_auto.h"

int Bb_00F036(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x3280u) != 0u) {          /* 0x00F036-0x00F03A tst.b -$3280(a5) ; beq */
        wr16(m, a5 + 0x6DB0u, rd16(m, a5 + 0x00F6u)); /* 0x00F03C */
        wr16(m, a5 + 0x6DB4u, rd16(m, a5 + 0x00F8u)); /* 0x00F042 */
    }
    if (rd8(m, a5 - 0x327Fu) != 0u) {          /* 0x00F048-0x00F04C tst.b -$327f(a5) ; beq */
        wr16(m, a5 + 0x6DB2u, rd16(m, a5 + 0x00F6u)); /* 0x00F04E */
        wr16(m, a5 + 0x6DB6u, rd16(m, a5 + 0x00F8u)); /* 0x00F054 */
    }
    r->a[7] += 4u;                             /* 0x00F05A rts */
    return 0;
}
