/* ROM 0x0CED62: load boss parameters A5+0x6F04 and A5+0x6F06 from round-indexed ROM tables. */
#include "bb_auto.h"

int Bb_0CED62(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 + 0x6D3Cu);       /* 0x0CED62-0x0CED64 moveq #0,d0 ; move.w $6d3c(a5),d0 */
    int32_t idx = (int32_t)(int16_t)d0 * 2;

    r->d[0] = (uint32_t)d0;
    wr16(m, a5 + 0x6F04u, rd16(m, (uint32_t)(0x000CED7Eu + idx))); /* 0x0CED68 */
    wr16(m, a5 + 0x6F06u, rd16(m, (uint32_t)(0x000CEDBEu + idx))); /* 0x0CED72 */
    r->a[7] += 4u;                             /* 0x0CED7C rts */
    return 0;
}
