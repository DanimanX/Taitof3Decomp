/* ROM 0x0C6626: move the horizontal effect, emit periodic trail effects and start its ending animation on impact. */
#include "bb_auto.h"

static void animate(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, r->a[6]);
    push_long(m, r, ret);
    Bb_0431AE(m, r);
    r->a[7] += 4u;
}

/* ROM 0x042694: dispatch the effect command through its ROM descriptor. */
static int dispatch_effect(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x471Fu); /* 0x042694 */

    r->a[6] = rd32(m, sp + 6u); /* 0x042698 */
    uint16_t command = rd16(m, sp + 4u);
    r->d[0] = set_word(r->d[0], command); /* 0x04269C */
    uint32_t descriptor = 0x0426DEu + (uint32_t)((int32_t)(int16_t)command * 8); /* 0x0426A0 */
    r->a[1] = rd32(m, descriptor); /* 0x0426A4 */
    r->a[0] = descriptor + 4u;
    r->d[1] = rd32(m, sp + 14u); /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u); /* 0x0426AA */
    uint16_t count = rd16(m, sp + 18u); /* 0x0426AE–0x0426B8 */
    uint32_t extra = sp + 20u;
    r->a[2] = extra;
    r->d[3] = set_word(r->d[3], 0xFFFFu);
    r->d[4] = set_word(r->d[4], 18u + 2u * count); /* 0x0426B2–0x0426C4 */
    for (uint32_t i = count; i > 0; --i) /* 0x0426BA–0x0426C4 */
        push_word(m, r, rd16(m, extra + (i - 1u) * 2u));

    push_long(m, r, r->a[6]); /* 0x0426C8 */
    push_long(m, r, r->a[1]); /* 0x0426CA */
    push_long(m, r, r->d[1]); /* 0x0426CC */
    push_long(m, r, r->d[2]); /* 0x0426CE */
    push_word(m, r, command); /* 0x0426D0 */
    push_long(m, r, 0x0426D6u); /* 0x0426D2 */
    if (rd32(m, r->a[0]) != 0x0C6FF2u || Bb_0C6FF2(m, r) < 0)
        return -1;

    /* 0x0426D6–0x0426DC discard arguments and restore the caller's registers. */
    for (int i = 0; i < 5; ++i)
        r->d[i] = saved.d[i];
    for (int i = 0; i < 3; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;
    return 0;
}

int Bb_0C6626(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0001u); /* 0x0C6626 */
    uint32_t effect = r->a[6];

    if ((rd8(m, effect + 3u) & 8u) || (rd8(m, effect + 1u) & 2u)) { /* 0x0C662A–0x0C6638 */
        wr32(m, r->a[4], 0x0C66A0u); /* 0x0C663A */
        wr8(m, effect + 0x1u, rd8(m, effect + 0x1u) | 0x80u); /* 0x0C6640 */
        wr8(m, effect + 0xEu, 0u); /* 0x0C6646 */
        wr32(m, effect + 0x38u, 0x0C3424u); /* 0x0C664A */
        wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C6652 */
        wr16(m, effect + 0x3Cu, 0u); /* 0x0C6658–0x0C665C */
    } else {
        r->d[0] = rd32(m, effect + 0x2Cu); /* 0x0C665E */
        wr32(m, effect + 6u, rd32(m, effect + 6u) + r->d[0]); /* 0x0C6662 */
        uint8_t timer = (uint8_t)(rd8(m, effect + 0x27u) - 1u);
        wr8(m, effect + 0x27u, timer); /* 0x0C6666 */
        if (timer & 0x80u) { /* 0x0C666A */
            wr8(m, effect + 0x27u, 3u); /* 0x0C666C */
            push_word(m, r, 0u); 
            push_long(m, r, rd32(m, effect + 6u));
            push_long(m, r, rd32(m, effect + 0xAu));
            push_long(m, r, effect);
            push_word(m, r, 0x14u); /* 0x0C6672–0x0C6684 */
            push_long(m, r, 0x0C668Au);
            if (dispatch_effect(m, r) < 0)
                return -1;
            r->a[7] += 16u; /* 0x0C668A */
        }
    }
    animate(m, r, 0x0C6696u); /* 0x0C668E–0x0C6696 */
    /* 0x0C669A restore saved registers and return. */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[7] = sp + 4u;
    return 0;
}
