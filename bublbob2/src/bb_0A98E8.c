/* ROM 0x0A98E8: bonus sparkles on the stage-clear timer: before stage 0x15,
 * with no freeze and no A5+0x6A63, when the stage timer A5+0x1A4 reaches
 * 0x78 (0x1D on the second loop, A5+0x6CF0 >= 1) a sparkle with value
 * A5+0x6CA8 appears at the first cell of the stage's point list
 * *(A5+0x6A48); during play, at 0x1A4 (0x1E) and with at least 60 at
 * A5+0x1B4, one with value A5+0x6A50 at the second. Spawned by 0x0AFC24. */
#include "bb_auto.h"

static void spark(const f3mem_t *m, f3regs_t *r, uint16_t val, uint32_t a1, uint32_t ret)
{
    r->d[0] = (uint32_t)rd8(m, a1) << 3;       /* clr.l d0 ; move.b ; lsl.l #3 */
    r->d[1] = (uint32_t)rd8(m, a1 + 1u) << 3;
    r->a[1] = a1;
    r->a[7] -= 2u; wr16(m, r->a[7], val);      /* move.w val,-(a7) */
    r->a[7] -= 2u; wr16(m, r->a[7], (uint16_t)r->d[0]);
    r->a[7] -= 2u; wr16(m, r->a[7], (uint16_t)r->d[1]);
    push_long(m, r, ret);                      /* jsr 0x0AFC24 */
    Bb_0AFC24(m, r);
    r->a[7] += 6u;                             /* lea 6(a7),a7 */
}

int Bb_0A98E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int second = (int8_t)rd8(m, a5 + 0x6CF0u) >= 1;

    if ((int16_t)rd16(m, a5 + 0xF6u) >= 0x15 || rd8(m, a5 + 0x6A63u) != 0u || (rd8(m, a5 + 0x6A61u) & 1u)) /* 0x0A98E8-0x0A98FA */
        goto out;
    r->d[0] = second ? 0x1Du : 0x78u;          /* 0x0A9904-0x0A990E */
    if (r->d[0] == rd32(m, a5 + 0x1A4u)) {     /* 0x0A9910 */
        if (rd16(m, a5 + 0x6CA8u) != 0u)       /* 0x0A9916 */
            spark(m, r, rd16(m, a5 + 0x6CA8u), rd32(m, a5 + 0x6A48u), 0x000A993Cu); /* 0x0A991C-0x0A993C */
        goto out;
    }
    if ((rd8(m, a5 + 0x6A61u) & 1u) || rd8(m, a5 - 0x326Bu) != 2u) /* 0x0A9942 / 0x0A994A */
        goto out;
    r->d[0] = second ? 0x1Eu : 0x1A4u;         /* 0x0A9952-0x0A9960 */
    if (r->d[0] != rd32(m, a5 + 0x1A4u) || rd16(m, a5 + 0x6A50u) == 0u || rd16(m, a5 + 0x1B4u) < 0x3Cu) /* 0x0A9962-0x0A996E */
        goto out;
    spark(m, r, rd16(m, a5 + 0x6A50u), rd32(m, a5 + 0x6A48u) + 2u, 0x000A9998u); /* 0x0A9976-0x0A9998 */
out:
    r->a[7] += 4u;                             /* rts */
    return 0;
}
