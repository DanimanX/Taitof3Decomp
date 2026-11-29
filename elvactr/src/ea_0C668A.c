/* ROM 0x0C668A: derive the camera window words A5+0x1BC4/0x1BC6/0x1BC8/
 * 0x1BCA/0x1BCC from the A5+0x1BF6/0x1BF8 origins plus the five A5+0x1C0A..
 * 0x1C12 offsets (X adds twice, Y adds three times). */
#include "ea_auto.h"

int Ea_0C668A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0, d1;
    uint16_t w;

    d0 = set_word(r->d[0], rd16(m, a5 + 0x1BF6u));          /* 0x0C668A */
    d1 = set_word(r->d[1], rd16(m, a5 + 0x1BF8u));          /* 0x0C668E */

    w = (uint16_t)((uint16_t)d0 + rd16(m, a5 + 0x1C0Au));   /* 0x0C6692 */
    d0 = set_word(d0, w);
    wr16(m, a5 + 0x1BC8u, w);                               /* 0x0C6696 */
    w = (uint16_t)((uint16_t)d0 + rd16(m, a5 + 0x1C0Eu));   /* 0x0C669A */
    d0 = set_word(d0, w);
    wr16(m, a5 + 0x1BC4u, w);                               /* 0x0C669E */

    w = (uint16_t)((uint16_t)d1 + rd16(m, a5 + 0x1C0Cu));   /* 0x0C66A2 */
    d1 = set_word(d1, w);
    wr16(m, a5 + 0x1BCAu, w);                               /* 0x0C66A6 */
    w = (uint16_t)((uint16_t)d1 + rd16(m, a5 + 0x1C12u));   /* 0x0C66AA */
    d1 = set_word(d1, w);
    wr16(m, a5 + 0x1BCCu, w);                               /* 0x0C66AE */
    w = (uint16_t)((uint16_t)d1 + rd16(m, a5 + 0x1C10u));   /* 0x0C66B2 */
    d1 = set_word(d1, w);
    wr16(m, a5 + 0x1BC6u, w);                               /* 0x0C66B6 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                          /* 0x0C66BA rts */
    return 0;
}
