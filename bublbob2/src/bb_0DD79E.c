/* ROM 0x0DD79E: on animation completion, create the four attack effects. */
#include "bb_auto.h"

/* ROM 0x042694: dispatch an effect descriptor with zero extra argument words. */
static int dispatch_effect(const f3mem_t *m, f3regs_t *r,
                           uint16_t effect_id, uint32_t x, uint32_t y,
                           uint32_t caller_return, int (*effect)(const f3mem_t *, f3regs_t *))
{
    uint32_t sp = r->a[7];
    uint32_t boss = r->a[6];
    uint32_t saved_d[] = {r->d[0], r->d[1], r->d[2], r->d[3], r->d[4]};
    uint32_t saved_a[] = {r->a[0], r->a[1], r->a[2], r->a[6]};
    uint32_t descriptor = 0x0426DEu + 8u * effect_id; /* 0x0426A0 */

    /* Caller arguments: extra count, x, y, parent, ID. */
    push_word(m, r, 0u);
    push_long(m, r, x);
    push_long(m, r, y);
    push_long(m, r, boss);
    push_word(m, r, effect_id);
    push_long(m, r, caller_return);
    push_movem(m, r, 0x471Fu); /* 0x042694 */
    r->a[6] = boss; /* 0x042698 */
    r->d[0] = set_word(r->d[0], effect_id); /* 0x04269C */
    r->a[1] = rd32(m, descriptor); /* 0x0426A4 */
    r->a[0] = descriptor + 4u;
    r->d[1] = x; /* 0x0426A6 */
    r->d[2] = y; /* 0x0426AA */
    r->a[2] = r->a[7] + 0x38u; /* 0x0426AE, 0x0426B6 */
    r->d[4] = set_word(r->d[4], 0x12u); /* 0x0426B2 */
    r->d[3] = set_word(r->d[3], 0xFFFFu); /* 0x0426B6–0x0426BA */
    push_long(m, r, boss); /* 0x0426C8 */
    push_long(m, r, r->a[1]); /* 0x0426CA */
    push_long(m, r, x); /* 0x0426CC */
    push_long(m, r, y); /* 0x0426CE */
    push_word(m, r, effect_id); /* 0x0426D0 */
    push_long(m, r, 0x0426D6u); /* 0x0426D2 */
    if (effect(m, r) < 0)
        return -1;
    for (unsigned i = 0; i < 5u; ++i) /* 0x0426D6–0x0426D8 */
        r->d[i] = saved_d[i];
    for (unsigned i = 0; i < 3u; ++i)
        r->a[i] = saved_a[i];
    r->a[6] = saved_a[3];
    r->a[7] = sp; /* 0x0426DC and caller argument cleanup */
    return 0;
}

int Bb_0DD79E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t boss = r->a[6], globals = r->a[5];
    if (!(rd8(m, boss + 2u) & 0x80u)) /* 0x0DD79E–0x0DD7A4 */
        goto out; /* 0x0DD862 */
    wr16(m, boss + 0x64u, 0x20u); /* 0x0DD7A8 */
    wr8(m, boss + 2u, rd8(m, boss + 2u) | 0x10u); /* 0x0DD7AE */
    r->d[0] = rd32(m, boss + 0xAu) - 0x500000u; /* 0x0DD7B4–0x0DD7B8 */
    if (dispatch_effect(m, r, 0x63u, rd32(m, boss + 6u), r->d[0],
                        0x0DD7D4u, Bb_0C87FE) < 0) /* 0x0DD7BE–0x0DD7D4 */
        return -1;
    wr8(m, boss + 2u, rd8(m, boss + 2u) & ~0x20u); /* 0x0DD7D8 */
    if (dispatch_effect(m, r, 0x67u, rd32(m, boss + 6u), rd32(m, boss + 0xAu),
                        0x0DD7F6u, Bb_0C88DA) < 0) /* 0x0DD7DE–0x0DD7F6 */
        return -1;
    r->d[0] = rd32(m, boss + 6u) + 0x400000u; /* 0x0DD7FA, 0x0DD802 */
    r->d[1] = rd32(m, boss + 0xAu) - 0x180000u; /* 0x0DD7FE, 0x0DD808 */
    wr8(m, globals + 0x6EA2u, 1u); /* 0x0DD80E */
    if (dispatch_effect(m, r, 0x68u, r->d[0], r->d[1],
                        0x0DD828u, Bb_0C8A12) < 0) /* 0x0DD814–0x0DD828 */
        return -1;
    r->d[0] = rd32(m, boss + 6u) - 0x400000u; /* 0x0DD82C, 0x0DD834 */
    r->d[1] = rd32(m, boss + 0xAu) - 0x180000u; /* 0x0DD830, 0x0DD83A */
    wr8(m, globals + 0x6EA2u, 0u); /* 0x0DD840 */
    if (dispatch_effect(m, r, 0x68u, r->d[0], r->d[1],
                        0x0DD85Au, Bb_0C8A12) < 0) /* 0x0DD846–0x0DD85A */
        return -1;
    wr8(m, boss + 0x74u, rd8(m, boss + 0x74u) + 1u); /* 0x0DD85E */
out:
    r->a[7] += 4u; /* 0x0DD862 */
    return 0;
}
