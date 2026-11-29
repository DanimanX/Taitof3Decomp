/* ROM 0x0BC282: seed the object at A4 (mode-0C packet: +0x64=0, +0x4E=1,
 * +0x58=0, +0x54=0x10, handler +0x1C=0x0BC3FA, +0x20=&+0x34, +0x44=0). */
#include "ea_auto.h"

int Ea_0BC282(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    wr16(m, a4 + 0x0064u, 0x0000u);      /* 0x0BC282 */
    wr16(m, a4 + 0x004Eu, 0x0001u);      /* 0x0BC288 */
    wr16(m, a4 + 0x0058u, 0x0000u);      /* 0x0BC28E */
    wr16(m, a4 + 0x0054u, 0x0010u);      /* 0x0BC294 */
    wr32(m, a4 + 0x001Cu, 0x000BC3FAu);  /* 0x0BC29A */
    r->a[0] = a4 + 0x0034u;              /* 0x0BC2A2 lea */
    wr32(m, a4 + 0x0020u, r->a[0]);      /* 0x0BC2A6 */
    wr16(m, a4 + 0x0044u, 0x0000u);      /* 0x0BC2AA clr.w */

    r->a[7] = sp + 4u;                   /* 0x0BC2AE rts */
    return 0;
}
