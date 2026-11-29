/* ROM 0x004D70: install the four fixed handler slots on the object at A4
 * (0x3FD8 / 0x3FDE / 0x3FE4 / 0x3FEA at +0xC..+0x18) and clear the five words
 * at +0x70..+0x78:
 *
 *   004D70  long[+0xC]  = 0x3FD8 ; long[+0x10] = 0x3FDE
 *   004D80  long[+0x14] = 0x3FE4 ; long[+0x18] = 0x3FEA
 *   004D90  clr.w +0x70 ; +0x72 ; +0x74 ; +0x76 ; +0x78 ; rts
 */
#include "ea_auto.h"

int Ea_004D70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x0Cu, 0x00003FD8u);              /* 0x004D70 */
    wr32(m, a4 + 0x10u, 0x00003FDEu);              /* 0x004D78 */
    wr32(m, a4 + 0x14u, 0x00003FE4u);              /* 0x004D80 */
    wr32(m, a4 + 0x18u, 0x00003FEAu);              /* 0x004D88 */
    wr16(m, a4 + 0x70u, 0u);                       /* 0x004D90 */
    wr16(m, a4 + 0x72u, 0u);                       /* 0x004D94 */
    wr16(m, a4 + 0x74u, 0u);                       /* 0x004D98 */
    wr16(m, a4 + 0x76u, 0u);                       /* 0x004D9C */
    wr16(m, a4 + 0x78u, 0u);                       /* 0x004DA0 */

    r->a[7] += 4u;                                 /* 0x004DA4 rts */
    return 0;
}
