/* ROM 0x0A9DF8: check if the bonus stage-clear condition is active (stage
 * A5+0xF6 < 0x15, A5+0x206 != 0 or A5+0x6A66 == 0, and round A5+0xF8 + 2 ==
 * A5+0x1E2): if so, store 0x00FB in A5+0x6A50 and return with carry set;
 * otherwise return with carry clear. */
#include "bb_auto.h"

int Bb_0A9DF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d1;

    r->d[0] = r->d[0] & 0xFFFF0000u;                    /* 0x0A9DF8 clr.w d0 */
    if ((int16_t)rd16(m, a5 + 0x00F6u) >= 0x15)        /* 0x0A9DFA-0x0A9E00 */
        goto clear_c;
    if (rd8(m, a5 + 0x0206u) == 0u &&                   /* 0x0A9E04-0x0A9E08 */
        rd8(m, a5 + 0x6A66u) != 0u)                     /* 0x0A9E0A-0x0A9E0E */
        goto clear_c;
    d1 = (uint16_t)(rd16(m, a5 + 0x00F8u) + 2u);        /* 0x0A9E12-0x0A9E16 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    if (d1 != rd16(m, a5 + 0x01E2u))                    /* 0x0A9E18-0x0A9E1C */
        goto clear_c;
    wr16(m, a5 + 0x6A50u, 0x00FBu);                     /* 0x0A9E1E */
    r->sr = (uint16_t)(r->sr | 1u);                     /* 0x0A9E24 ori.b #1,ccr */
    r->a[7] += 4u;                                      /* 0x0A9E28 rts */
    return 0;

clear_c:
    r->sr = (uint16_t)(r->sr & ~1u);                    /* 0x0A9E2E andi.b #$fe,ccr */
    r->a[7] += 4u;                                      /* 0x0A9E32 rts */
    return 0;
}
