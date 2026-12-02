/* ROM 0x0C451C: spawn an effect with a parent-dependent animation and horizontal velocity. */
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

int Bb_0C451C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t saved_a0 = r->a[0], saved_a6 = r->a[6];
    uint32_t parent = rd32(m, sp + 0x12u);      /* 0x0C4520 */
    uint32_t effect, animation, velocity, index;

    wr32(m, sp - 16u, r->d[0]);                /* 0x0C451C movem.l */
    wr32(m, sp - 12u, r->d[1]);
    wr32(m, sp - 8u, saved_a0);
    wr32(m, sp - 4u, saved_a6);
    r->a[7] = sp - 16u;
    r->a[0] = parent;
    effect = allocate_effect(m, r, 0x0C453Cu);  /* 0x0C4524-0x0C453E */
    r->a[6] = effect;
    if (effect == 0u) {                        /* 0x0C4542-0x0C4550 */
        wr8(m, parent + 2u, rd8(m, parent + 2u) | 0x20u);
        goto out;
    }

    wr8(m, effect, 0x8Cu);                     /* 0x0C4554 */
    wr8(m, effect + 1u, 0u);                   /* 0x0C4558 */
    wr8(m, effect + 2u, 0u);                   /* 0x0C455E */
    wr16(m, effect + 4u, 0u);                  /* 0x0C4564 */
    wr16(m, effect + 0x10u, 0u);               /* 0x0C456A */
    wr16(m, effect + 0x12u, 0u);               /* 0x0C4570 */
    wr16(m, effect + 0x18u, 0x2828u);          /* 0x0C4576 */
    wr16(m, effect + 0x16u, 0u);               /* 0x0C457C */
    wr8(m, effect + 0x0Eu, 0u);                /* 0x0C4582 */
    wr32(m, effect + 0x30u, parent);           /* 0x0C4588 */
    wr32(m, effect + 0x34u, rd32(m, sp + 0x0Eu)); /* 0x0C458C */
    wr8(m, effect + 0x14u, rd8(m, sp + 5u));   /* 0x0C4592 */
    wr8(m, effect + 0x22u, 4u);                /* 0x0C4598 */
    animation = rd8(m, parent + 0x0Eu) == 0x98u ? 0x0C30C0u : 0x0C30A8u; /* 0x0C459E-0x0C45AE */
    wr32(m, effect + 0x38u, animation);
    wr16(m, effect + 0x3Eu, 0xFFFFu);          /* 0x0C45B6 */
    wr16(m, effect + 0x3Cu, 0u);               /* 0x0C45BC */

    index = (uint32_t)(int32_t)(int16_t)rd16(m, parent + 0x4Cu); /* 0x0C45C2 */
    velocity = rd32(m, 0x01BCE0u + index * 4u) + 0x20000u; /* 0x0C45C6-0x0C45CE */
    if (rd8(m, parent + 3u) & 1u) {            /* 0x0C45D4-0x0C45DA */
        velocity = 0u - velocity;             /* 0x0C45DC */
        wr8(m, effect + 3u, rd8(m, effect + 3u) | 1u); /* 0x0C45DE */
    }
    wr16(m, effect + 0x24u, 0x60u);            /* 0x0C45E4 */
    wr32(m, effect + 0x2Cu, velocity);         /* 0x0C45EA */
    wr32(m, effect + 6u, rd32(m, sp + 10u));   /* 0x0C45EE */
    wr32(m, effect + 10u, rd32(m, sp + 6u));   /* 0x0C45F4 */
    wr16(m, effect + 10u, rd16(m, effect + 10u) - 2u); /* 0x0C45FA */
    push_long(m, r, effect);                    /* 0x0C45FE */
    push_long(m, r, 0x0C4606u);                 /* 0x0C4600 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0C4606 */
out:
    r->a[0] = saved_a0; r->a[6] = saved_a6;     /* 0x0C460A movem.l */
    r->a[7] = sp + 4u;                         /* 0x0C460E rts */
    return 0;
}
