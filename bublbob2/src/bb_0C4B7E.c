/* ROM 0x0C4B7E: spawn an arcing effect, choosing direction and vertical offset
 * from the target X and the previous X in the allocated slot. */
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

int Bb_0C4B7E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t saved_a0 = r->a[0], saved_a1 = r->a[1], saved_a6 = r->a[6];
    uint32_t parent = rd32(m, sp + 0x12u);      /* 0x0C4B82 */
    uint32_t effect, vertical_offset;

    for (unsigned i = 0; i < 3; ++i)           /* 0x0C4B7E movem.l */
        wr32(m, sp - 28u + i * 4u, r->d[i]);
    wr32(m, sp - 16u, saved_a0);
    wr32(m, sp - 12u, saved_a1);
    wr32(m, sp - 8u, r->a[2]);
    wr32(m, sp - 4u, saved_a6);
    r->a[7] = sp - 28u;
    r->a[0] = parent;
    effect = allocate_effect(m, r, 0x0C4B9Eu); /* 0x0C4B86-0x0C4BA0 */
    r->a[6] = effect;
    if (effect == 0u) {                        /* 0x0C4BA4-0x0C4BB2 */
        wr8(m, parent + 2u, rd8(m, parent + 2u) | 0x20u);
        goto out;
    }

    wr8(m, effect, 0x8Cu);                     /* 0x0C4BB6 */
    wr8(m, effect + 1u, 0u);                   /* 0x0C4BBA */
    wr8(m, effect + 2u, 0u);                   /* 0x0C4BC0 */
    wr16(m, effect + 4u, 0u);                  /* 0x0C4BC6 */
    wr16(m, effect + 0x10u, 0u);               /* 0x0C4BCC */
    wr16(m, effect + 0x12u, 0u);               /* 0x0C4BD2 */
    wr16(m, effect + 0x18u, 0u);               /* 0x0C4BD8 */
    wr16(m, effect + 0x16u, 0u);               /* 0x0C4BDE */
    wr8(m, effect + 0x0Eu, 0u);                /* 0x0C4BE4 */
    wr32(m, effect + 0x38u, 0x0C32B8u);        /* 0x0C4BEA */
    wr16(m, effect + 0x3Eu, 0xFFFFu);          /* 0x0C4BF2 */
    wr16(m, effect + 0x3Cu, 0u);               /* 0x0C4BF8 */
    wr32(m, effect + 0x30u, parent);           /* 0x0C4BFE */
    wr32(m, effect + 0x34u, rd32(m, sp + 0x0Eu)); /* 0x0C4C02 */
    wr8(m, effect + 0x14u, rd8(m, sp + 5u));   /* 0x0C4C08 */
    wr8(m, effect + 0x22u, 7u);                /* 0x0C4C0E */
    push_long(m, r, effect);                    /* 0x0C4C14 */
    push_long(m, r, 0x0C4C1Cu);                 /* 0x0C4C16 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0C4C1C */

    r->a[1] = rd32(m, parent + 0x7Cu);         /* 0x0C4C20 */
    wr8(m, effect + 0x23u, 0x40u);            /* 0x0C4C24 */
    vertical_offset = 0x80000u;                /* 0x0C4C2A */
    /* 0x0C4C30 / 0x0C4C4C: D2 is set and possibly negated before being restored. */
    wr8(m, effect + 0x24u, 1u);                /* 0x0C4C36 */
    if (rd16(m, r->a[1] + 6u) <= rd16(m, effect + 6u)) { /* 0x0C4C3C-0x0C4C44 */
        wr8(m, effect + 0x24u, 0u);            /* 0x0C4C46 */
        vertical_offset = 0u - vertical_offset; /* 0x0C4C4A */
    }
    wr32(m, effect + 6u, rd32(m, sp + 10u));   /* 0x0C4C4E */
    wr32(m, effect + 10u, rd32(m, sp + 6u) + vertical_offset); /* 0x0C4C54-0x0C4C58 */
out:
    r->a[0] = saved_a0; r->a[1] = saved_a1; r->a[6] = saved_a6; /* 0x0C4C5C movem.l */
    r->a[7] = sp + 4u;                         /* 0x0C4C60 rts */
    return 0;
}
