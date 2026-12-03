/* ROM 0x0B843A: tick projectile/effect A6: decrement delay +0x27 while >= 0
 * (reloading to 5 when bit 3 of +3 is set), advance 16.16 position (+6, +0xA)
 * by velocity (+0x2C, +0x28), step animation via 0x0431AE while inside x
 * [-0x10..0x150] and bit 5 of +3 is clear, else deactivate (+0x22 = 0, long +0 = 0). */
#include "bb_auto.h"

int Bb_0B843A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t t = rd8(m, a6 + 0x27u);                            /* 0x0B843A */

    if (!(t & 0x80u)) {                                        /* 0x0B843E bmi 0x0B8446 */
        uint8_t next = (uint8_t)(t - 1u);                      /* 0x0B8440 subq.b #1 */

        wr8(m, a6 + 0x27u, next);
        if (next != 0xFFu)                                     /* 0x0B8444 bcc 0x0B847C */
            goto anim;
    }
    if (rd8(m, a6 + 3u) & 0x08u)                               /* 0x0B8446 */
        wr8(m, a6 + 0x27u, 5u);                                /* 0x0B844E */
    r->d[0] = rd32(m, a6 + 0x2Cu);                             /* 0x0B8454 */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[0]);              /* 0x0B8458 */
    r->d[0] = rd32(m, a6 + 0x28u);                             /* 0x0B845C */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + r->d[0]);        /* 0x0B8460 */
    if ((int16_t)rd16(m, a6 + 6u) < (int16_t)0xFFF0u ||        /* 0x0B8464-0x0B846A */
        (int16_t)rd16(m, a6 + 6u) > 0x0150 ||                  /* 0x0B846C-0x0B8472 */
        (rd8(m, a6 + 3u) & 0x20u)) {                           /* 0x0B8474-0x0B847A */
        wr8(m, a6 + 0x22u, 0u);                                /* 0x0B848A */
        wr32(m, a6, 0u);                                       /* 0x0B848E */
        r->a[7] += 4u;                                         /* 0x0B8490 rts */
        return 0;
    }
anim:
    push_long(m, r, a6);                                       /* 0x0B847C pea (a6) */
    push_long(m, r, 0x000B8484u);                              /* 0x0B847E jsr 0x0431AE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                             /* 0x0B8484 lea 4(a7),a7 */
    r->a[7] += 4u;                                             /* 0x0B8488 rts */
    return 0;
}
