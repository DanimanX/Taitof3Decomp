/* ROM 0x0028D0: clear the 0x4000A8..0x4000D3 input/controller staging block
 * (two longs per entry zeroed, plus a trailing word) and arm the four
 * "not yet read" flags at 0x4000CC..0x4000D2 with 0x0080. */
#include "gl_auto.h"

int Gl_0028D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];                 /* 0x00408000 */
    uint32_t base = a5 - 0x7F58u;          /* 0x004000A8 */

    r->d[0] = 0u;                          /* 0x0028D0 moveq #$0,d0 */

    wr32(m, base + 0x00u, 0u);             /* 0x0028D2  -$7f58(a5) = 0x4000A8 */
    wr32(m, base + 0x08u, 0u);             /* 0x0028D6  -$7f50(a5) = 0x4000B0 */
    wr32(m, base + 0x10u, 0u);             /* 0x0028DA  -$7f48(a5) = 0x4000B8 */
    wr32(m, base + 0x18u, 0u);             /* 0x0028DE  -$7f40(a5) = 0x4000C0 */
    wr16(m, base + 0x20u, 0u);             /* 0x0028E2  -$7f38(a5) = 0x4000C8 */
    wr32(m, base + 0x04u, 0u);             /* 0x0028E6  -$7f54(a5) = 0x4000AC */
    wr32(m, base + 0x0Cu, 0u);             /* 0x0028EA  -$7f4c(a5) = 0x4000B4 */
    wr32(m, base + 0x14u, 0u);             /* 0x0028EE  -$7f44(a5) = 0x4000BC */
    wr32(m, base + 0x1Cu, 0u);             /* 0x0028F2  -$7f3c(a5) = 0x4000C4 */
    wr16(m, base + 0x22u, 0u);             /* 0x0028F6  -$7f36(a5) = 0x4000CA */

    wr16(m, base + 0x24u, 0x0080u);        /* 0x0028FA  -$7f34(a5) = 0x4000CC */
    wr16(m, base + 0x26u, 0x0080u);        /* 0x002900  -$7f32(a5) = 0x4000CE */
    wr16(m, base + 0x28u, 0x0080u);        /* 0x002906  -$7f30(a5) = 0x4000D0 */
    wr16(m, base + 0x2Au, 0x0080u);        /* 0x00290C  -$7f2e(a5) = 0x4000D2 */

    r->a[7] = r->a[7] + 4u;                /* 0x002912 rts pops the caller's PC */
    return 0;
}
