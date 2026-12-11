/* ROM 0x003380: initialize coinage settings and switch state. */
#include "gl_auto.h"

int Gl_003380(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x003380..0x00339E: widen the four coinage settings. */
    for (unsigned i = 0; i < 4; ++i) {
        r->d[0] = rd8(m, a5 - 0x5D4Au + i);
        wr16(m, a5 - 0x5D94u + 2u * i, (uint16_t)r->d[0]);
    }

    /* 0x0033A2..0x0033CC: reset the switch states. */
    for (unsigned i = 0; i < 7; ++i)
        wr16(m, a5 - 0x5D86u + 2u * i, 0xFFFFu);
    wr16(m, a5 - 0x5D8Cu, 0xFFFFu);

    r->a[0] = 0x00348Au;                         /* 0x0033D2 */
    r->d[0] = rd8(m, a5 - 0x5D1Bu);              /* 0x0033D6..0x0033D8 */
    wr32(m, a5 - 0x5D5Au, rd32(m, r->a[0] + 4u * r->d[0])); /* 0x0033DC */
    wr16(m, a5 - 0x5D8Cu, 0xFFFFu);              /* 0x0033E2 */
    wr16(m, a5 - 0x5D8Au, 0xFFFFu);              /* 0x0033E8 */
    r->d[0] = rd16(m, 0x0FFFFEu) & 7u;           /* 0x0033EE..0x0033F4 */
    wr16(m, a5 - 0x5D5Cu, rd16(m, 0x003408u + 2u * r->d[0])); /* 0x0033F8 */
    /* 0x0033FE, 0x003400: nop. */

    push_long(m, r, 0x003406u);                   /* 0x003402 */
    if (Gl_0039D4(m, r) != 0)
        return -1;
    r->a[7] += 4u;                               /* 0x003406 */
    return 0;
}
