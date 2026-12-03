/* ROM 0x0A5BEC: initialize the two ending sprites with a common tile and palette. */
#include "bb_auto.h"

int Bb_0A5BEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = a5 - 0x6BB8u;                           /* 0x0A5BEC */

    wr8(m, a2, 0x84u);                                   /* 0x0A5BF0 */
    wr16(m, a2 + 4u, 0x0E47u);                           /* 0x0A5BF4 */
    wr16(m, a2 + 6u, 0x50u);                             /* 0x0A5BFA */
    wr16(m, a2 + 0x0Au, 0x3Fu);                          /* 0x0A5C00 */
    wr8(m, a2 + 0x0Eu, rd8(m, a5 + 0x6998u));           /* 0x0A5C06 */
    wr16(m, a2 + 0x12u, 0u);                             /* 0x0A5C0C */

    a2 += 0x20u;                                         /* 0x0A5C12 */
    wr8(m, a2, 0x86u);                                   /* 0x0A5C16 */
    wr16(m, a2 + 4u, 0x0E47u);                           /* 0x0A5C1A */
    wr16(m, a2 + 6u, 0xF0u);                             /* 0x0A5C20 */
    wr16(m, a2 + 0x0Au, 0x3Fu);                          /* 0x0A5C26 */
    wr8(m, a2 + 0x0Eu, rd8(m, a5 + 0x6998u));           /* 0x0A5C2C */
    wr16(m, a2 + 0x12u, 0u);                             /* 0x0A5C32 */

    r->a[2] = a2;
    r->a[7] += 4u;                                       /* 0x0A5C38 */
    return 0;
}
