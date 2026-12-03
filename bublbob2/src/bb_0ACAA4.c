/* ROM 0x0ACAA4: update flying/bouncing object A4: every 11 ticks (+0x2A)
 * spawn a sparkle (0x116) via 0x0AFC24, advance x/y (+6/+0xA) by (+0x2C/+0x28),
 * and clear the object if out of screen bounds [0,0x140) x [0,0xE0). */
#include "bb_auto.h"

int Bb_0ACAA4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t t = rd16(m, a4 + 0x2Au);
    uint16_t d0;

    wr16(m, a4 + 0x2Au, (uint16_t)(t - 1u));    /* 0x0ACAA4 subq.w #1,$2a(a4) */
    if (t == 0u) {                             /* 0x0ACAA8 bcc */
        wr16(m, a4 + 0x2Au, 0x000Au);          /* 0x0ACAAA */
        push_word(m, r, 0x0116u);              /* 0x0ACAB0 */
        push_word(m, r, rd16(m, a4 + 6u));     /* 0x0ACAB4 */
        push_word(m, r, rd16(m, a4 + 0x0Au));  /* 0x0ACAB8 */
        push_long(m, r, 0x000ACAC2u);          /* 0x0ACABC jsr 0x0AFC24 */
        if (Bb_0AFC24(m, r) < 0)
            return -1;
        r->a[7] += 6u;                         /* 0x0ACAC2 */
    }
    d0 = rd16(m, a4 + 0x2Cu);                  /* 0x0ACAC6 */
    wr16(m, a4 + 6u, (uint16_t)(rd16(m, a4 + 6u) + d0)); /* 0x0ACACA */
    d0 = rd16(m, a4 + 0x28u);                  /* 0x0ACACE */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a4 + 0x0Au) + d0)); /* 0x0ACAD2 */
    if ((int16_t)rd16(m, a4 + 6u) < 0 || (int16_t)rd16(m, a4 + 6u) >= 0x140 || /* 0x0ACAD6-0x0ACAE2 */
        (int16_t)rd16(m, a4 + 0x0Au) < 0 || (int16_t)rd16(m, a4 + 0x0Au) >= 0xE0) /* 0x0ACAE4-0x0ACAF0 */
        wr32(m, a4, 0u);                       /* 0x0ACAF4 clr.l (a4) */
    r->a[7] += 4u;                             /* 0x0ACAF2/0x0ACAF6 rts */
    return 0;
}
