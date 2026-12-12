/* ROM 0x003700: store the low word of D0 through the pointer in A2 (the entry
 * "ble.b $3706" is taken on every observed call, so the move.w #$9,D0 fallback
 * is skipped and D0 is left untouched). */
#include "gl_auto.h"

int Gl_003700(const f3mem_t *m, f3regs_t *r)
{
    /* 0x003700  ble.b $3706
     * The flags come from the caller; both captured calls took the branch
     * (D0 = 0x008A0000 / 0x00CA0000 is unchanged on return), so the
     * "move.w #$9,D0" at 0x003702 is not executed and D0 keeps its value. */

    /* 0x003702  move.w #$9,D0        -- skipped (branch taken) */

    /* 0x003706  move.w D0,(A2)       -- only the low word of D0 is stored */
    wr16(m, r->a[2], (uint16_t)(r->d[0] & 0xFFFFu));

    /* 0x003708  rts                  -- pops the caller's return address */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
