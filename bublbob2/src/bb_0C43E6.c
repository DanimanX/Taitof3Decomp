/* ROM 0x0C43E6: spawn an animated effect positioned along an offset from the
 * supplied coordinates, using the parent's facing and interpolation byte. */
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

int Bb_0C43E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t saved_a0 = r->a[0], saved_a6 = r->a[6];
    uint32_t parent = rd32(m, sp + 0x12u);      /* 0x0C43EA */
    uint32_t effect, scale, dx, dy;

    for (unsigned i = 0; i < 5; ++i)           /* 0x0C43E6 movem.l */
        wr32(m, sp - 28u + i * 4u, r->d[i]);
    wr32(m, sp - 8u, saved_a0);
    wr32(m, sp - 4u, saved_a6);
    r->a[7] = sp - 28u;
    r->a[0] = parent;
    effect = allocate_effect(m, r, 0x0C4406u);  /* 0x0C43EE-0x0C4408 */
    r->a[6] = effect;
    if (effect == 0u) {                        /* 0x0C440C-0x0C441A */
        wr8(m, parent + 2u, rd8(m, parent + 2u) | 0x20u);
        goto out;
    }

    wr8(m, effect, 0x8Cu);                     /* 0x0C441E */
    wr8(m, effect + 1u, 0u);                   /* 0x0C4422 */
    wr8(m, effect + 2u, 0u);                   /* 0x0C4428 */
    wr16(m, effect + 4u, 0u);                  /* 0x0C442E */
    wr16(m, effect + 0x10u, 0u);               /* 0x0C4434 */
    wr16(m, effect + 0x12u, 0u);               /* 0x0C443A */
    wr16(m, effect + 0x18u, 0u);               /* 0x0C4440 */
    wr8(m, effect + 0x0Eu, 0u);                /* 0x0C4446 */
    wr32(m, effect + 0x38u, 0x0C3244u);        /* 0x0C444C */
    wr16(m, effect + 0x3Eu, 0xFFFFu);          /* 0x0C4454 */
    wr16(m, effect + 0x3Cu, 0u);               /* 0x0C445A */
    wr32(m, effect + 0x30u, parent);           /* 0x0C4460 */
    wr32(m, effect + 0x34u, rd32(m, sp + 0x0Eu)); /* 0x0C4464 */
    wr8(m, effect + 0x14u, rd8(m, sp + 5u));   /* 0x0C446A */
    wr8(m, effect + 0x22u, 0u);                /* 0x0C4470 */
    push_long(m, r, effect);                    /* 0x0C4476 */
    push_long(m, r, 0x0C447Eu);                 /* 0x0C4478 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0C447E */

    dx = rd8(m, parent + 3u) & 1u ? 0x130000u : 0xFFED0000u; /* 0x0C4482-0x0C4496 */
    dy = 0xFFE60000u;                          /* 0x0C4488 */
    wr32(m, effect + 6u, rd32(m, sp + 10u) + dx); /* 0x0C4498 / 0x0C44A4 */
    wr32(m, effect + 10u, rd32(m, sp + 6u) + dy); /* 0x0C449E / 0x0C44A8 */
    scale = 0xFFu - rd8(m, parent + 0x11u);    /* 0x0C44AC-0x0C44B2 */
    wr32(m, effect + 6u, rd32(m, sp + 10u) + (uint32_t)((int32_t)(scale * dx) >> 8)); /* 0x0C44B6-0x0C44C0 */
    scale = 0xFFu - rd8(m, parent + 0x11u);    /* 0x0C44C4-0x0C44CA */
    wr32(m, effect + 10u, rd32(m, sp + 6u) + (uint32_t)((int32_t)(scale * dy) >> 8)); /* 0x0C44CE-0x0C44D8 */
    wr8(m, effect + 0x11u, rd8(m, parent + 0x11u)); /* 0x0C44DC */
    wr8(m, effect + 0x10u, rd8(m, parent + 0x10u)); /* 0x0C44E2 */
out:
    r->a[0] = saved_a0; r->a[6] = saved_a6;     /* 0x0C44E8 movem.l */
    r->a[7] = sp + 4u;                         /* 0x0C44EC rts */
    return 0;
}
