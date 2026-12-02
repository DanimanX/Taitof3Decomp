/* ROM 0x00D244: initialize the HUD object slot at A5-0x7138 (A6 on return)
 * as active sprite 0x84 with tile 0x10CB at position (0, 0x14). */
#include "bb_auto.h"

int Bb_00D244(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[5] - 0x7138u;           /* 0x00D244 lea -$7138(a5),a6 */

    r->a[6] = a6;
    wr8(m, a6, 0x84u);                         /* 0x00D248 */
    wr16(m, a6 + 6u, 0u);                      /* 0x00D24C */
    wr16(m, a6 + 0x0Au, 0x14u);                /* 0x00D252 */
    wr16(m, a6 + 4u, 0x10CBu);                 /* 0x00D258 */
    wr8(m, a6 + 0x0Eu, 0u);                    /* 0x00D25E */
    wr16(m, a6 + 0x10u, 0u);                   /* 0x00D264 */
    wr16(m, a6 + 0x12u, 0u);                   /* 0x00D26A */
    r->a[7] += 4u;                             /* 0x00D270 rts */
    return 0;
}
