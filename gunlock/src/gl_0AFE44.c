/* ROM 0x0AFE44: Compute scaled offsets from 0x4000D2 (with flip flag 0x4022AF) to 0x4000C0/C4. */
#include "gl_auto.h"

int Gl_0AFE44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t val = rd8(m, 0x004000D2u);
    int32_t d0, d1;

    r->d[0] = 0u;                                           /* 0x0AFE44 moveq #$0, d0 */
    r->d[1] = 0u;                                           /* 0x0AFE46 moveq #$0, d1 */

    if (rd8(m, a5 - 0x5D51u) == 0u) {                       /* 0x0AFE48..0x0AFE4C */
        d1 = (int32_t)(int16_t)(0x00FEu & val) * (int16_t)0x0071; /* 0x0AFE50..0x0AFE5C */
        d0 = (int32_t)(int16_t)val * (int16_t)0x00AB;             /* 0x0AFE60..0x0AFE66 */
    } else {
        /* 0x0AFE70..0x0AFE86 (no capture reaches it yet, not counted) */
        return -1;
    }

    r->d[0] = (uint32_t)d0 << 8;                            /* 0x0AFE8A lsl.l #$8, d0 */
    r->d[1] = (uint32_t)d1 << 8;                            /* 0x0AFE8C lsl.l #$8, d1 */
    wr32(m, 0x004000C4u, r->d[0]);                          /* 0x0AFE8E */
    wr32(m, 0x004000C0u, r->d[1]);                          /* 0x0AFE94 */
    r->a[7] += 4u;                                          /* 0x0AFE9A rts */
    return 0;
}
