/* ROM 0x00C76E: input poll of a fighter (A2): action 3 (crouch). ROM 0x00C778: blocked-press actions
 * 0x24 (airborne without a kick), 0x29 / 0x2A (standing without / with down). Both go on at 0x00C4DE. */
#include "kk_auto.h"

int Kk_00C76E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if (r->pc == 0x00C778u) {
        if (!(rd8(m, a2) & 0x80u)) {                            /* 0x00C778..0x00C77E */
            wr16(m, a2 + 0x58u, 0x29u);                         /* 0x00C780 */
            if (!(rd8(m, a2 + 0x67u) & 2u))                     /* 0x00C786..0x00C78C */
                wr16(m, a2 + 0x58u, 0x2Au);                     /* 0x00C790..0x00C796 */
        } else {
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (rd8(m, a2 + 0x69u) & 7u); /* 0x00C79A..0x00C79E */
            if ((uint8_t)r->d[0] == 0u)                         /* 0x00C7A2 */
                wr16(m, a2 + 0x58u, 0x24u);                     /* 0x00C7A6..0x00C7AC */
        }
    } else {
        wr16(m, a2 + 0x58u, 3u);                                /* 0x00C76E */
    }
    r->pc = 0x00C4DEu;                                          /* 0x00C774 */
    return 0;
}
