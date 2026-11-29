/* ROM 0x0AEE1C: draw the RNG word from 0x001338, and on its low bit arm the
 * script at A4+0x1C (0xAF73A odd / 0xAF716 even), point A4+0x20 at the
 * A4+0x34 buffer and clear the mode word at A4+0x44. */
#include "ea_auto.h"

int Ea_0AEE1C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0, d0;

    push_long(m, r, 0x0AEE22u);                     /* 0x0AEE1C jsr $1338 */
    Ea_001338(m, r);
    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0001u)); /* 0x0AEE22 andi.w #1 */
    if ((uint16_t)d0 == 0u) {                       /* 0x0AEE26 beq */
        wr32(m, a4 + 0x1Cu, 0x000AF716u);           /* 0x0AEE32 */
    } else {
        wr32(m, a4 + 0x1Cu, 0x000AF73Au);           /* 0x0AEE28 */
    }

    a0 = a4 + 0x34u;                                /* 0x0AEE3A lea.l $34(a4),a0 */
    wr32(m, a4 + 0x20u, a0);                        /* 0x0AEE3E */
    wr16(m, a4 + 0x44u, 0u);                        /* 0x0AEE42 clr.w */
    r->a[0] = a0;
    r->d[0] = d0;
    r->a[7] += 4u;                                  /* 0x0AEE46 rts */
    return 0;
}
