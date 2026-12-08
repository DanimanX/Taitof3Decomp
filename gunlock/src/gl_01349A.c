/* ROM 0x01349A: write the 11-word command table for the sound/IO device at
 * A5-0x7F2C (0x4000D4): 0x0055, 0x0000, 0x7000, 0x0000, 0x700F, 0x0300,
 * 0x3579, 0x7002, 0x7004, 0x7006, 0x7008. No registers change. */
#include "gl_auto.h"

int Gl_01349A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 - 0x7F2Cu, 0x0055u);                /* 0x01349A */
    wr16(m, a5 - 0x7F2Au, 0x0000u);                /* 0x0134A0 */
    wr16(m, a5 - 0x7F28u, 0x7000u);                /* 0x0134A6 */
    wr16(m, a5 - 0x7F26u, 0x0000u);                /* 0x0134AC */
    wr16(m, a5 - 0x7F24u, 0x700Fu);                /* 0x0134B2 */
    wr16(m, a5 - 0x7F22u, 0x0300u);                /* 0x0134B8 */
    wr16(m, a5 - 0x7F20u, 0x3579u);                /* 0x0134BE */
    wr16(m, a5 - 0x7F1Eu, 0x7002u);                /* 0x0134C4 */
    wr16(m, a5 - 0x7F1Cu, 0x7004u);                /* 0x0134CA */
    wr16(m, a5 - 0x7F1Au, 0x7006u);                /* 0x0134D0 */
    wr16(m, a5 - 0x7F18u, 0x7008u);                /* 0x0134D6 */

    r->a[7] = r->a[7] + 4u;                        /* 0x0134DC rts */
    return 0;
}
