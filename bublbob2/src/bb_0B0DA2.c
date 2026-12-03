/* ROM 0x0B0DA2: deactivate all active effects in the effect pool. */
#include "bb_auto.h"

int Bb_0B0DA2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0480u);                       /* 0x0B0DA2 */
    uint32_t effect = 0x401F48u;                     /* 0x0B0DA6 */
    for (unsigned i = 0; i < 44u; ++i, effect += 0x40u) { /* 0x0B0DAC, 0x0B0DBC-0x0B0DC2 */
        if (rd8(m, effect) & 0x80u) {                 /* 0x0B0DB0-0x0B0DB4 */
            wr8(m, effect + 0x22u, 0u);              /* 0x0B0DB6 */
            wr32(m, effect, 0u);                     /* 0x0B0DBA */
        }
    }
    r->a[7] = sp + 4u;                               /* 0x0B0DC6-0x0B0DCA */
    return 0;
}
