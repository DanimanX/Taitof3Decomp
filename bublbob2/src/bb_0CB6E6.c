/* ROM 0x0CB6E6: initialize flash counter (+0x10 = 0xFFFF) and timer
 * (+0x70 = 0x3C), clear velocity (+0x68/+0x6C), and advance phase +0x74. */
#include "bb_auto.h"

int Bb_0CB6E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr16(m, a6 + 0x10u, 0xFFFFu);              /* 0x0CB6E6 */
    wr16(m, a6 + 0x70u, 0x003Cu);              /* 0x0CB6EC */
    wr32(m, a6 + 0x68u, 0u);                   /* 0x0CB6F2 */
    wr32(m, a6 + 0x6Cu, 0u);                   /* 0x0CB6F6 */
    wr8(m, a6 + 0x74u, (uint8_t)(rd8(m, a6 + 0x74u) + 1u)); /* 0x0CB6FA */
    r->a[7] += 4u;                             /* 0x0CB6FE rts */
    return 0;
}
