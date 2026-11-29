/* ROM 0x150B26: on-screen test for the object at A4. Both the x offset
 * (A4+0x46 - A5+0x1BC4) and the y offset (A4+0x4A - A5+0x1BC6) must fall in
 * their CMP2 window, x in [-16,0x150] (0x150B52) and y in [-16,0xEF]
 * (0x150B56); D0.w = 0 when both do and -1 as soon as one does not. */
#include "ea_auto.h"

/* CMP2: true when v lies inside the signed bound pair at ea. */
static int b_in(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea);
    int16_t hi = (int16_t)rd16(m, ea + 2u);
    int16_t w = (int16_t)v;

    return (lo <= hi) ? (w >= lo && w <= hi) : (w > hi || w < lo);
}

int Ea_150B26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d0;

    d0 = (uint16_t)(rd16(m, a4 + 0x0046u) - rd16(m, a5 + 0x1BC4u)); /* 0x150B26 */
    r->d[0] = set_word(r->d[0], d0);
    if (!b_in(m, 0x150B52u, d0)) {                  /* 0x150B2E cmp2 ; bcs */
        r->d[0] = 0xFFFFFFFFu;                      /* 0x150B4E moveq #$ff */
        r->a[7] = sp + 4u;
        return 0;
    }

    d0 = (uint16_t)(rd16(m, a4 + 0x004Au) - rd16(m, a5 + 0x1BC6u)); /* 0x150B38 */
    r->d[0] = set_word(r->d[0], d0);
    if (!b_in(m, 0x150B56u, d0)) {                  /* 0x150B40 cmp2 ; bcs */
        r->d[0] = 0xFFFFFFFFu;
        r->a[7] = sp + 4u;
        return 0;
    }

    r->d[0] = 0u;                                   /* 0x150B4A moveq #$0 */
    r->a[7] = sp + 4u;                              /* 0x150B50 rts */
    return 0;
}
