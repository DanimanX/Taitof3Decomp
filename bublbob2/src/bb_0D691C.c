/* ROM 0x0D691C: update target range, walking direction and jump profile. */
#include "bb_auto.h"

/* ROM 0x0D69A8: switch to leftward movement at a right wall or move right. */
static int walk_right(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    if (rd8(m, object + 1u) & 4u) { /* 0x0D69A8-0x0D69AE */
        wr8(m, object + 0x60u, 1u); /* 0x0D69B0-0x0D69B6 */
    } else {
        wr32(m, object + 6u, rd32(m, object + 6u) + 0x10000u); /* 0x0D69B8 */
        wr8(m, object + 3u, rd8(m, object + 3u) & ~1u); /* 0x0D69C0 */
    }
    r->a[7] += 4u; /* 0x0D69C6 */
    return 0;
}

/* 0x0D69C8: switch to rightward movement at a left wall or move left. */
static void walk_left(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    if (rd8(m, object + 1u) & 8u) { /* 0x0D69C8-0x0D69CE */
        wr8(m, object + 0x60u, 0u); /* 0x0D69D0-0x0D69D4 */
    } else {
        wr32(m, object + 6u, rd32(m, object + 6u) - 0x10000u); /* 0x0D69D6 */
        wr8(m, object + 3u, rd8(m, object + 3u) | 1u); /* 0x0D69DE */
    }
    r->a[7] += 4u; /* 0x0D69E4 */
}

int Bb_0D691C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    wr32(m, r->a[4], 0x0D6922u); /* 0x0D691C */
    wr8(m, object + 2u, rd8(m, object + 2u) & ~0x18u); /* 0x0D6922-0x0D6928 */
    push_long(m, r, 0x0D6932u); /* 0x0D692E */
    if (Bb_0D6B1E(m, r) < 0)
        return -1;
    if (rd16(m, object + 0x3Eu) != 4u) { /* 0x0D6932-0x0D6938 */
        push_long(m, r, 0x0D693Eu); /* 0x0D693A */
        if (Bb_0D69E6(m, r) < 0)
            return -1;
        r->d[0] = rd8(m, object + 0x60u); /* 0x0D693E-0x0D6940 */
        uint32_t state = rd32(m, 0x0D6952u + 4u * r->d[0]); /* 0x0D6944 */
        push_long(m, r, 0x0D694Au);
        switch (state) {
        case 0x0D69A8u: walk_right(m, r); break;
        case 0x0D69C8u: walk_left(m, r); break;
        default: return -1;
        }
        push_long(m, r, 0x0D6950u); /* 0x0D694C */
        if (Bb_0D6A88(m, r) < 0)
            return -1;
    }
    r->a[7] += 4u; /* 0x0D6950 */
    return 0;
}
