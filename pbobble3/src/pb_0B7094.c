/* ROM 0x0B7094: draw the active letter-cursor sprite for the high-score name entry slot. */
#include "pb_auto.h"

int Pb_0B7094(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = 0x000B6C08u;                          /* 0x0B7094 */
    uint16_t d0, d1, d2;

    d0 = (uint16_t)(((uint16_t)rd8(m, 0x0041F870u) - 1u) << 4); /* 0x0B709A..0x0B70A6 */
    a1 += (uint32_t)(int32_t)(int16_t)d0;                /* 0x0B70A8 */

    d0 = rd16(m, a1 + 0x0Cu);                           /* 0x0B70AA */
    d2 = (uint16_t)((uint16_t)rd8(m, 0x0041F86Fu) << 4); /* 0x0B70AE..0x0B70B6 */
    d0 = (uint16_t)(d0 + d2);                           /* 0x0B70B8 */

    d1 = (uint16_t)(rd16(m, a1 + 0x0Eu) + 0x001Du);     /* 0x0B70BA..0x0B70BE */

    push_word(m, r, 0x0000u);                           /* 0x0B70C2 */
    push_word(m, r, 0x0128u);                           /* 0x0B70C6 */
    push_word(m, r, d1);                                /* 0x0B70CA */
    push_word(m, r, d0);                                /* 0x0B70CC */
    push_word(m, r, 0x0000u);                           /* 0x0B70CE */
    push_long(m, r, 0x000183A2u);                       /* 0x0B70D2 */

    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], d2);

    push_long(m, r, 0x000B70DEu);                       /* 0x0B70D8 jsr $2a70.l */
    Pb_002A70(m, r);

    r->a[7] += 0x0Eu;                                   /* 0x0B70DE */
    r->a[7] += 4u;                                      /* 0x0B70E2 rts */
    return 0;
}
