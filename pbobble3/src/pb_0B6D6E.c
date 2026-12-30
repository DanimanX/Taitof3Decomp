/* ROM 0x0B6D6E: draw two-digit name-entry countdown timer (20..00 seconds from 0x41F7FC) at (288, 8) using Pb_0A9326 and Pb_002A70. */
#include "pb_auto.h"

static void draw_digit(const f3mem_t *m, f3regs_t *r, uint8_t digit, uint16_t x,
                       uint32_t ret_9326, uint32_t ret_2a70)
{
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(digit + 0x30u);
    r->d[1] = (r->d[1] & 0xFFFFFF00u);
    push_long(m, r, ret_9326);
    Pb_0A9326(m, r);

    push_word(m, r, 0x0000u);
    push_word(m, r, 0x0126u);
    push_word(m, r, 0x0008u);
    push_word(m, r, x);
    push_word(m, r, 0x0000u);
    push_long(m, r, r->a[1]);
    push_long(m, r, ret_2a70);
    Pb_002A70(m, r);
    r->a[7] += 14u;
}

int Pb_0B6D6E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t elapsed = rd16(m, 0x0041F7FCu);             /* 0x0B6D6E..0x0B6D78 */
    uint16_t d0w = (elapsed > 0x04B0u) ? 0u : (uint16_t)(0x04B0u - elapsed);
    uint16_t d1w = 0u;                                  /* 0x0B6D7C */

    while (d0w >= 0x3Cu) {                              /* 0x0B6D7E..0x0B6D8C */
        d0w = (uint16_t)(d0w - 0x3Cu);
        d1w = (uint16_t)(d1w + 1u);
    }
    if (d1w >= 0x14u) {                                 /* 0x0B6D8E..0x0B6D94 */
        d1w = 0x14u;
    }
    d0w = 0u;                                           /* 0x0B6D98 */
    while (d1w >= 0x0Au) {                              /* 0x0B6D9A..0x0B6DA8 */
        d1w = (uint16_t)(d1w - 0x0Au);
        d0w = (uint16_t)(d0w + 1u);
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    push_long(m, r, r->d[1]);                           /* 0x0B6DAA movem.l d1, -(a7) */

    draw_digit(m, r, (uint8_t)d0w, 0x0120u,             /* 0x0B6DAE..0x0B6DD8 */
               0x000B6DBCu, 0x000B6DD8u);

    r->d[1] = rd32(m, r->a[7]);                         /* 0x0B6DDC movem.l (a7)+, d1 */
    r->a[7] += 4u;

    draw_digit(m, r, (uint8_t)(r->d[1] & 0xFFu), 0x0128u, /* 0x0B6DE0..0x0B6E0C */
               0x000B6DF0u, 0x000B6E0Cu);

    r->a[7] += 4u;                                      /* 0x0B6E10 rts */
    return 0;
}
