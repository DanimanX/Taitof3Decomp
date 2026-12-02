/* ROM 0x0C4ECE: spawn three effects with reversed horizontal velocity and distinct
 * vertical velocities, then request sound 0x5C when enabled. */
#include "bb_auto.h"

/* ROM 0x0174B2: find a free slot: the first of count+1 records (word SP+8,
 * stride word SP+0xA, base SP+0xC) with bit 7 of byte 0 clear gets bytes
 * 0-3 and 0xF cleared; its address goes to SP+4 and its index to SP+8.
 * d0-d2/a0 are saved and restored. */
static void h_0174B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 0x0Cu);         /* 0x0174B6 */
    uint16_t d0 = rd16(m, sp + 8u), d1 = rd16(m, sp + 0x0Au); /* 0x0174BA-0x0174BE */
    uint32_t d2 = 0u;                          /* 0x0174C2 moveq #0,d2 */

    wr32(m, sp - 16u, r->d[0]);                /* 0x0174B2 movem.l d0-d2/a0,-(a7) */
    wr32(m, sp - 12u, r->d[1]);
    wr32(m, sp - 8u, r->d[2]);
    wr32(m, sp - 4u, r->a[0]);
    for (;;) {
        if (!(rd8(m, a0) & 0x80u)) {           /* 0x0174C4 btst #7,(a0) */
            wr8(m, a0, 0u);                    /* 0x0174CA-0x0174E0 */
            wr8(m, a0 + 1u, 0u);
            wr8(m, a0 + 2u, 0u);
            wr8(m, a0 + 3u, 0u);
            wr8(m, a0 + 0x0Fu, 0u);
            wr32(m, sp + 4u, a0);              /* 0x0174E6 */
            wr16(m, sp + 8u, (uint16_t)d2);    /* 0x0174EA */
            break;
        }
        a0 += (uint32_t)(int32_t)(int16_t)d1;  /* 0x0174F0 adda.w d1,a0 */
        d2 += 1u;                              /* 0x0174F2 */
        d0 = (uint16_t)(d0 - 1u);              /* 0x0174F4 dbra */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                             /* 0x0174F8 movem.l (a7)+ ; 0x0174FC rts */
}

static uint32_t allocate_effect(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t args = r->a[7] - 12u;

    wr32(m, args + 8u, r->a[5] - 0x60B8u);
    wr16(m, args + 6u, 0x40u);
    wr16(m, args + 4u, 0x2Bu);
    wr32(m, args, 0u);
    r->a[7] = args;
    push_long(m, r, ret);
    h_0174B2(m, r);
    r->a[7] += 12u;
    return rd32(m, args);
}

int Bb_0C4ECE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t saved_d2 = r->d[2], saved_a0 = r->a[0], saved_a6 = r->a[6];
    uint32_t parent = rd32(m, sp + 0x12u);      /* 0x0C4ED2 */

    for (unsigned i = 0; i < 3; ++i)           /* 0x0C4ECE movem.l */
        wr32(m, sp - 28u + i * 4u, r->d[i]);
    wr32(m, sp - 16u, saved_a0);
    wr32(m, sp - 12u, r->a[1]);
    wr32(m, sp - 8u, r->a[2]);
    wr32(m, sp - 4u, saved_a6);
    r->a[7] = sp - 28u;
    r->a[0] = parent;
    r->d[2] = (saved_d2 & 0xFFFF0000u) | 2u;  /* 0x0C4ED6 */
    for (int i = 2; i >= 0; --i) {
        uint32_t effect = allocate_effect(m, r, 0x0C4EF2u); /* 0x0C4EDA-0x0C4EF4 */

        r->a[6] = effect;
        if (effect == 0u) {                    /* 0x0C4EF8-0x0C4F06 */
            wr8(m, parent + 2u, rd8(m, parent + 2u) | 0x20u);
            goto out;
        }
        wr8(m, effect, 0x8Cu);                 /* 0x0C4F0A */
        wr8(m, effect + 1u, 0u);               /* 0x0C4F0E */
        wr8(m, effect + 2u, 0u);               /* 0x0C4F14 */
        wr16(m, effect + 4u, 0u);              /* 0x0C4F1A */
        wr16(m, effect + 0x10u, 0u);           /* 0x0C4F20 */
        wr16(m, effect + 0x12u, 0u);           /* 0x0C4F26 */
        wr16(m, effect + 0x18u, 0x2828u);      /* 0x0C4F2C */
        wr16(m, effect + 0x16u, 0u);           /* 0x0C4F32 */
        wr8(m, effect + 0x0Eu, 0u);            /* 0x0C4F38 */
        wr32(m, effect + 0x38u, 0x0C331Cu);    /* 0x0C4F3E */
        wr16(m, effect + 0x3Eu, 0xFFFFu);      /* 0x0C4F46 */
        wr16(m, effect + 0x3Cu, 0u);           /* 0x0C4F4C */
        wr32(m, effect + 0x30u, parent);       /* 0x0C4F52 */
        wr32(m, effect + 0x34u, rd32(m, sp + 0x0Eu)); /* 0x0C4F56 */
        wr8(m, effect + 0x14u, rd8(m, sp + 5u)); /* 0x0C4F5C */
        wr8(m, effect + 0x22u, 0u);            /* 0x0C4F62 */
        wr8(m, effect + 1u, rd8(m, effect + 1u) | 0x80u); /* 0x0C4F68 */
        wr8(m, effect + 2u, rd8(m, effect + 2u) | 0x40u); /* 0x0C4F6E */
        push_long(m, r, effect);                /* 0x0C4F74 */
        push_long(m, r, 0x0C4F7Cu);             /* 0x0C4F76 */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                         /* 0x0C4F7C */

        wr32(m, effect + 6u, rd32(m, sp + 10u)); /* 0x0C4F80 */
        wr32(m, effect + 10u, rd32(m, sp + 6u)); /* 0x0C4F86 */
        wr32(m, effect + 0x2Cu, rd32(m, parent + 0x2Cu)); /* 0x0C4F8C */
        wr32(m, effect + 0x2Cu, 0u - rd32(m, effect + 0x2Cu)); /* 0x0C4F92 */
        wr32(m, effect + 0x28u, 0u);           /* 0x0C4F96 */
        wr16(m, effect + 0x28u, rd16(m, 0x0C4FE2u + (uint32_t)i * 2u)); /* 0x0C4F9A */
        r->d[2] = (saved_d2 & 0xFFFF0000u) | (uint16_t)(i - 1); /* 0x0C4FA4 dbra */
    }
    if (rd8(m, a5 - 0x7E62u) == 0u && rd8(m, a5 + 0x21Cu) != 0u &&
        rd8(m, a5 - 0x326Bu) != 2u) {          /* 0x0C4FA8-0x0C4FBA */
        wr16(m, r->a[7] - 2u, 0x5Cu);         /* 0x0C4FBC-0x0C4FC8 compares 0x5C with 0x8B */
        goto out;
    }
    wr16(m, a5 - 0x32B4u, 0x5Cu);             /* 0x0C4FCA */
    r->a[7] -= 2u; wr16(m, r->a[7], 0x5Cu);   /* 0x0C4FD0 */
    push_long(m, r, 0x0C4FDAu);                 /* 0x0C4FD4 */
    if (Bb_0F42E6(m, r) < 0)
        return -1;
    r->a[7] += 2u;                             /* 0x0C4FDA */
out:
    r->d[2] = saved_d2;                        /* 0x0C4FDC movem.l */
    r->a[0] = saved_a0; r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                         /* 0x0C4FE0 rts */
    return 0;
}
