/* ROM 0x094110: Queue the object's projection on even ticks and advance the tick counter. */
#include "gl_auto.h"

int Gl_094110(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    uint16_t tick = rd16(m, object + 0x78u);
    if ((tick & 1u) == 0u) {                              /* 0x094110..0x094116 */
        r->a[0] = 0x0C45B4u;                              /* 0x094118 */
        r->d[0] = rd32(m, object + 8u);                   /* 0x09411E */
        r->d[1] = rd32(m, object + 0xCu);                 /* 0x094122 */
        r->d[3] = set_word(r->d[3], 0x22u);               /* 0x094126 */
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, object + 0x45u); /* 0x09412A */
        r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] << 8)); /* 0x09412E */
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | 0xFEu;       /* 0x094130 */
        push_long(m, r, 0x09413Au);                       /* 0x094134 */
        if (Gl_02D084(m, r) != 0)
            return -1;
        wr16(m, object + 0x24u, (uint16_t)r->d[0]);        /* 0x09413A */
        wr16(m, object + 0x26u, (uint16_t)r->d[1]);        /* 0x09413E */
    }
    wr16(m, object + 0x78u, (uint16_t)(tick + 1u));         /* 0x094142 */
    r->a[7] += 4u;                                        /* 0x094146 */
    return 0;
}
