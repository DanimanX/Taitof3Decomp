/* ROM 0x0C3B6C: move the effect or reverse it on horizontal collision. */
#include "bb_auto.h"

int Bb_0C3B6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], effect = r->a[6];
    uint32_t saved_d0 = r->d[0], saved_a0 = r->a[0];
    push_movem(m, r, 0x0101u);                              /* 0x0C3B6C */
    if (rd8(m, effect + 1u) & 2u) {                        /* 0x0C3B70-0x0C3B76 */
        uint32_t a5 = r->a[5];
        wr32(m, r->a[4], 0x0C3C0Au);                        /* 0x0C3B78 */
        wr8(m, effect + 2u, rd8(m, effect + 2u) | 0x40u);  /* 0x0C3B7E */
        uint32_t speed = rd32(m, effect + 0x2Cu);           /* 0x0C3B84 */
        uint32_t animation = speed & 0x80000000u
            ? 0x0C31D8u : 0x0C320Cu;                      /* 0x0C3B88-0x0C3B94 */
        wr32(m, effect + 0x38u, animation);
        wr32(m, effect + 0x2Cu, 0u - speed);                /* 0x0C3B9C */
        wr16(m, effect + 0x3Eu, 0xFFFFu);                   /* 0x0C3BA0 */
        wr16(m, effect + 0x3Cu, 0u);                       /* 0x0C3BA6 */

        if (rd8(m, a5 - 0x7E62u) != 0u ||                  /* 0x0C3BAC-0x0C3BB0 */
            rd8(m, a5 + 0x21Cu) == 0u ||                   /* 0x0C3BB2-0x0C3BB6 */
            rd8(m, a5 - 0x326Bu) == 2u) {                  /* 0x0C3BB8-0x0C3BBE */
            wr16(m, a5 - 0x32B4u, 0x67u);                  /* 0x0C3BCE */
            push_word(m, r, 0x67u);                        /* 0x0C3BD4 */
            push_long(m, r, 0x0C3BDEu);                    /* 0x0C3BD8 */
            if (Bb_0F42E6(m, r) < 0)
                return -1;
            r->a[7] += 2u;                                 /* 0x0C3BDE */
        } else {
            /* 0x0C3BC0-0x0C3BCC: the constant 0x67 always differs from 0x8B. */
            wr16(m, r->a[7] - 2u, 0x67u);
        }
        /* 0x0C3BE0 */
    } else {
        r->d[0] = rd32(m, effect + 0x2Cu);                 /* 0x0C3BE2 */
        wr32(m, effect + 6u, rd32(m, effect + 6u) + r->d[0]); /* 0x0C3BE6 */
    }
    r->a[0] = rd32(m, effect + 0x30u);                     /* 0x0C3BEA */
    if (rd16(m, r->a[0] + 0x3Eu) == 0u)                   /* 0x0C3BEE-0x0C3BF4 */
        wr32(m, effect, 0u);                              /* 0x0C3BF6 */
    push_long(m, r, effect);                                /* 0x0C3BF8 */
    push_long(m, r, 0x0C3C00u);                             /* 0x0C3BFA */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                         /* 0x0C3C00 */
    r->d[0] = saved_d0;                                     /* 0x0C3C04 */
    r->a[0] = saved_a0;
    r->a[7] = sp + 4u;                                      /* 0x0C3C08 */
    return 0;
}
