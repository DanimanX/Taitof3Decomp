/* ROM 0x0A587A: draw the ending tile block selected by bit 2 of A5+0x698D. */
#include "bb_auto.h"

int Bb_0A587A(const f3mem_t *m, f3regs_t *r)
{
    int alternate = (rd8(m, r->a[5] + 0x698Du) & 4u) != 0u;   /* 0x0A587A-0x0A5880 */

    push_long(m, r, alternate ? 0x0A5A22u : 0x0A5A18u);      /* 0x0A5882 / 0x0A58A0 */
    r->a[7] -= 2u;                                           /* 0x0A5888 / 0x0A58A6 */
    wr16(m, r->a[7], 0x88u);
    push_long(m, r, 0x612728u);                              /* 0x0A588C / 0x0A58AA */
    push_long(m, r, alternate ? 0x0A5898u : 0x0A58B6u);      /* 0x0A5892 / 0x0A58B0 */
    Bb_01B434_copy(m, r);
    r->a[7] += 10u;                                          /* 0x0A5898 / 0x0A58B6 */
    /* 0x0A589C / 0x0A58BA: nop. */
    r->a[7] += 4u;                                          /* 0x0A589E / 0x0A58BC */
    return 0;
}
