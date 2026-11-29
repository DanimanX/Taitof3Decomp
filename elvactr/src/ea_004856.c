/* ROM 0x004856: fill the 4-point box at the object (A4+4) with the source
 * pair at A4+0x86/A4+0x88 (picked by the flag at A4+0xAC), add the base
 * offset A4+0x46/0x4A plus the per-point delta A4+0x52/0x54 to every point,
 * mirror the pair at A4+0x8A to A4+0xAA and set the object byte at 0x13. */
#include "ea_auto.h"

int Ea_004856(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint32_t d0, d1 = r->d[1];

    /* 0x004856: object pointer; a null pointer skips the whole body */
    a0 = rd32(m, a4 + 0x0004u);
    d0 = a0;
    if (d0 == 0u) {                                /* 0x00485A beq.w 0x48F4 */
        r->d[0] = 0u;
        r->a[7] += 4u;                             /* 0x0048F4 rts */
        return 0;
    }

    /* 0x004860: two source variants selected by the word at A4+0xAC */
    if ((rd16(m, a4 + 0x00ACu) & 0xFFFFu) == 0u) {
        wr16(m, a4 + 0x00A8u, rd16(m, a4 + 0x0086u));   /* 0x004866 */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0070u); /* 0x00486C */
        d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0x007Au); /* 0x004870 */
    } else {
        wr16(m, a4 + 0x00A8u, rd16(m, a4 + 0x0088u));   /* 0x004876 */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0072u); /* 0x00487C */
        d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0x007Cu); /* 0x004880 */
    }

    /* 0x004884: first point pair (x, x+A4+0x76, y, y+A4+0x78) */
    wr16(m, a0 + 0x0000u, (uint16_t)d0);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + rd16(m, a4 + 0x0076u));
    wr16(m, a0 + 0x0002u, (uint16_t)d0);           /* 0x00488A */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0074u); /* 0x00488E */
    wr16(m, a0 + 0x0004u, (uint16_t)d0);           /* 0x004892 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + rd16(m, a4 + 0x0078u));
    wr16(m, a0 + 0x0006u, (uint16_t)d0);           /* 0x00489A */

    /* 0x00489E: second point pair (y, y+A4+0x80, x2, x2+A4+0x82) */
    wr16(m, a0 + 0x0008u, (uint16_t)d1);
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 + rd16(m, a4 + 0x0080u));
    wr16(m, a0 + 0x000Au, (uint16_t)d1);           /* 0x0048A6 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x007Eu); /* 0x0048AA */
    wr16(m, a0 + 0x000Cu, (uint16_t)d0);           /* 0x0048AE */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + rd16(m, a4 + 0x0082u));
    wr16(m, a0 + 0x000Eu, (uint16_t)d0);           /* 0x0048B6 */

    /* 0x0048BA: mirror the third source word */
    wr16(m, a4 + 0x00AAu, rd16(m, a4 + 0x008Au));

    /* 0x0048C0: base offset (x,y) = A4+0x46/0x4A + A4+0x52/0x54 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0046u);
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0x004Au);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + rd16(m, a4 + 0x0052u));
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 + rd16(m, a4 + 0x0054u));

    /* 0x0048D0: shift every point by that offset, in ROM write order */
    wr16(m, a0 + 0x0000u, (uint16_t)(rd16(m, a0 + 0x0000u) + d0));
    wr16(m, a0 + 0x0002u, (uint16_t)(rd16(m, a0 + 0x0002u) + d0));
    wr16(m, a0 + 0x0004u, (uint16_t)(rd16(m, a0 + 0x0004u) + d1));
    wr16(m, a0 + 0x0006u, (uint16_t)(rd16(m, a0 + 0x0006u) + d1));
    wr16(m, a0 + 0x0008u, (uint16_t)(rd16(m, a0 + 0x0008u) + d0));
    wr16(m, a0 + 0x000Au, (uint16_t)(rd16(m, a0 + 0x000Au) + d0));
    wr16(m, a0 + 0x000Cu, (uint16_t)(rd16(m, a0 + 0x000Cu) + d1));
    wr16(m, a0 + 0x000Eu, (uint16_t)(rd16(m, a0 + 0x000Eu) + d1));
    wr8(m, a0 + 0x0013u, 1u);                      /* 0x0048EE */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x0048F4 rts */
    return 0;
}
