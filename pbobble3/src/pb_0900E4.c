/* ROM 0x0900E4: attract-mode task entry; set scene descriptor pointer A5+0x2FF2 to 0x090E8C, arm callback A5+0x2FEE to 0x090600, and yield at 0x090100 trap #$5. */
#include "pb_auto.h"

int Pb_0900E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (r->pc != 0x000900E4u) {
        return -1;
    }

    wr32(m, a5 + 0x2FF2u, 0x00090E8Cu);             /* 0x0900E4 move.l #$90e8c, $2ff2(a5) */
    wr32(m, a5 + 0x2FEEu, 0x00090600u);             /* 0x0900EC bra.w $900f8 ; 0x0900F8 move.l #$90600, $2fee(a5) */
    r->pc = 0x00090100u;                            /* 0x090100 trap #$5 */
    return 0;
}
