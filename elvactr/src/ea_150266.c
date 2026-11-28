/* ROM 0x150266: rebuild the A5+0x3776..0x377C box from object A4: the base
 * comes from A4+0x70 (A4+0x72 when A4+0xAC is set) and A4+0x74, extended by
 * A4+0x76 / A4+0x78, then offset by the object position A4+0x46/A4+0x4A plus
 * the deltas A4+0x52/A4+0x54. */
#include "ea_auto.h"

int Ea_150266(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t d2, d1;

    if (rd16(m, a4 + 0x00ACu) != 0u)                /* 0x150266 tst.w $ac(a4) */
        d2 = set_word(r->d[2], rd16(m, a4 + 0x0072u)); /* 0x150272 */
    else
        d2 = set_word(r->d[2], rd16(m, a4 + 0x0070u)); /* 0x15026C */
    wr16(m, a5 + 0x3776u, (uint16_t)d2);            /* 0x150276 */

    d2 = set_word(d2, (uint16_t)(d2 + rd16(m, a4 + 0x0076u))); /* 0x15027A */
    wr16(m, a5 + 0x3778u, (uint16_t)d2);            /* 0x15027E */

    d2 = set_word(d2, rd16(m, a4 + 0x0074u));       /* 0x150282 */
    wr16(m, a5 + 0x377Au, (uint16_t)d2);            /* 0x150286 */
    d2 = set_word(d2, (uint16_t)(d2 + rd16(m, a4 + 0x0078u))); /* 0x15028A */
    wr16(m, a5 + 0x377Cu, (uint16_t)d2);            /* 0x15028E */

    d2 = set_word(d2, rd16(m, a4 + 0x0046u));       /* 0x150292 */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));  /* 0x150296 */
    d2 = set_word(d2, (uint16_t)(d2 + rd16(m, a4 + 0x0052u))); /* 0x15029A */
    d1 = set_word(d1, (uint16_t)(d1 + rd16(m, a4 + 0x0054u))); /* 0x15029E */

    wr16(m, a5 + 0x3776u, (uint16_t)(rd16(m, a5 + 0x3776u) + (uint16_t)d2)); /* 0x1502A2 */
    wr16(m, a5 + 0x3778u, (uint16_t)(rd16(m, a5 + 0x3778u) + (uint16_t)d2)); /* 0x1502A6 */
    wr16(m, a5 + 0x377Au, (uint16_t)(rd16(m, a5 + 0x377Au) + (uint16_t)d1)); /* 0x1502AA */
    wr16(m, a5 + 0x377Cu, (uint16_t)(rd16(m, a5 + 0x377Cu) + (uint16_t)d1)); /* 0x1502AE */

    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] += 4u;                                  /* 0x1502B2 rts */
    return 0;
}
