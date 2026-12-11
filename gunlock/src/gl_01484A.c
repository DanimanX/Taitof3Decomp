/* ROM 0x01484A: initialize the layer record and run its first update. */
#include "gl_auto.h"

int Gl_01484A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t layer = r->a[4];

    r->d[0] = 0u;                              /* 0x01484A */
    wr32(m, layer + 0x08u, r->d[0]);            /* 0x01484C */
    wr32(m, layer + 0x0Cu, r->d[0]);            /* 0x014850 */
    wr32(m, layer + 0x10u, r->d[0]);            /* 0x014854 */
    wr16(m, layer + 0x14u, (uint16_t)r->d[0]);  /* 0x014858 */
    wr16(m, layer + 0x16u, 0x0101u);            /* 0x01485C */
    wr32(m, layer, 0x014868u);                  /* 0x014862 */

    uint32_t script = rd32(m, r->a[5] - 0x4108u); /* 0x014868 */
    if (rd32(m, script + 4u) == 0x0D2B86u) {     /* 0x014874 */
        /* 0x014884 (no capture reaches it yet, not counted) */
        wr16(m, layer + 0x44u, 0x01FFu);         /* 0x014884 */
        wr32(m, layer, 0x014890u);               /* 0x01488A */
        return Gl_014890(m, r);                  /* 0x014890 fallthrough */
    }
    return Gl_014868(m, r);                     /* 0x014868 fallthrough */
}
