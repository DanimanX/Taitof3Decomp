/* ROM 0x0C3A0E: spawn a directional effect at the supplied position. */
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

int Bb_0C3A0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_a0 = r->a[0], saved_a6 = r->a[6];
    uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1];

    push_movem(m, r, 0x4103u);                              /* 0x0C3A0E */
    uint32_t parent = rd32(m, sp + 0x12u);                  /* 0x0C3A12 */
    r->a[0] = parent;
    uint32_t effect = allocate_effect(m, r, 0x0C3A2Eu); /* 0x0C3A16-0x0C3A30 */
    r->a[6] = effect;
    if (effect == 0u) {                                    /* 0x0C3A34-0x0C3A3A */
        wr8(m, parent + 2u, rd8(m, parent + 2u) | 0x20u);  /* 0x0C3A3C-0x0C3A42 */
        goto out;
    }
    wr8(m, effect, 0x8Cu);                                 /* 0x0C3A46 */
    wr8(m, effect + 1u, 0u);                               /* 0x0C3A4A */
    wr8(m, effect + 2u, 0u);                               /* 0x0C3A50 */
    wr16(m, effect + 4u, 0u);                              /* 0x0C3A56 */
    wr16(m, effect + 0x10u, 0u);                           /* 0x0C3A5C */
    wr16(m, effect + 0x12u, 0u);                           /* 0x0C3A62 */
    wr16(m, effect + 0x18u, 0x2828u);                      /* 0x0C3A68 */
    wr16(m, effect + 0x16u, 0u);                           /* 0x0C3A6E */
    wr8(m, effect + 0x0Eu, 0u);                           /* 0x0C3A74 */
    wr32(m, effect + 0x30u, parent);                        /* 0x0C3A7A */
    wr32(m, effect + 0x34u, rd32(m, sp + 14u));             /* 0x0C3A7E */
    wr8(m, effect + 0x14u, rd8(m, sp + 5u));                /* 0x0C3A84 */
    wr8(m, effect + 0x22u, 7u);                            /* 0x0C3A8A */
    wr8(m, effect + 0x23u, 0x16u);                         /* 0x0C3A90 */
    wr32(m, effect + 0x38u, 0x0C31B8u);                     /* 0x0C3A96 */
    /* 0x0C3AA6 (no capture reaches it yet, not counted): 0x0C3A74 sets the byte tested at 0x0C3A9E to zero. */
    if (rd8(m, effect + 0x0Eu) == 0x98u) {                 /* 0x0C3A9E-0x0C3AA4 */
        wr8(m, effect + 0x23u, 0x0Bu);                     /* 0x0C3AA6 */
        wr32(m, effect + 0x38u, 0x0C31C8u);                 /* 0x0C3AAC */
    }
    wr16(m, effect + 0x3Eu, 0xFFFFu);                       /* 0x0C3AB4 */
    wr16(m, effect + 0x3Cu, 0u);                            /* 0x0C3ABA */
    int16_t index = (int16_t)rd16(m, parent + 0x4Cu);        /* 0x0C3ABE */
    r->d[0] = rd32(m, 0x01BCE0u + (uint32_t)(index * 4)) + 0x30000u; /* 0x0C3AC2-0x0C3ACA */
    r->d[1] = 0x80000u;                                     /* 0x0C3AD0 */
    if (rd8(m, parent + 3u) & 1u) {                        /* 0x0C3AD6-0x0C3ADC */
        r->d[0] = 0u - r->d[0];                             /* 0x0C3ADE */
        r->d[1] = 0u - r->d[1];                             /* 0x0C3AE0 */
        wr8(m, effect + 3u, rd8(m, effect + 3u) | 1u);       /* 0x0C3AE2 */
    }
    wr32(m, effect + 0x2Cu, r->d[0]);                       /* 0x0C3AE8 */
    wr32(m, effect + 6u, rd32(m, sp + 10u));                /* 0x0C3AEC */
    wr32(m, effect + 0xAu, rd32(m, sp + 6u));               /* 0x0C3AF2 */
    wr16(m, effect + 0xAu, rd16(m, effect + 0xAu) - 2u);    /* 0x0C3AF8 */
    push_long(m, r, effect);                                /* 0x0C3AFC */
    push_long(m, r, 0x0C3B04u);                             /* 0x0C3AFE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                          /* 0x0C3B04 */

out:
    r->d[0] = saved_d0;                                     /* 0x0C3B08 */
    r->d[1] = saved_d1;
    r->a[0] = saved_a0;
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                                      /* 0x0C3B0C */
    return 0;
}
