/* ROM 0x0C49C0: spawn a vertically moving effect and request sound 0x44 when enabled. */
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

int Bb_0C49C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t saved_d1 = r->d[1], saved_a0 = r->a[0], saved_a6 = r->a[6];
    uint32_t parent = rd32(m, sp + 0x12u);      /* 0x0C49C4 */
    uint32_t effect;

    wr32(m, sp - 16u, r->d[0]);                /* 0x0C49C0 movem.l */
    wr32(m, sp - 12u, saved_d1);
    wr32(m, sp - 8u, saved_a0);
    wr32(m, sp - 4u, saved_a6);
    r->a[7] = sp - 16u;
    r->a[0] = parent;
    effect = allocate_effect(m, r, 0x0C49E0u);  /* 0x0C49C8-0x0C49E2 */
    r->a[6] = effect;
    if (effect == 0u) {                        /* 0x0C49E6-0x0C49F4 */
        wr8(m, parent + 2u, rd8(m, parent + 2u) | 0x20u);
        goto out;
    }

    wr8(m, effect, 0x8Cu);                     /* 0x0C49F8 */
    wr8(m, effect + 1u, 0u);                   /* 0x0C49FC */
    wr8(m, effect + 2u, 0u);                   /* 0x0C4A02 */
    wr16(m, effect + 4u, 0u);                  /* 0x0C4A08 */
    wr16(m, effect + 0x10u, 0u);               /* 0x0C4A0E */
    wr16(m, effect + 0x12u, 0u);               /* 0x0C4A14 */
    wr16(m, effect + 0x18u, 0x2626u);          /* 0x0C4A1A */
    wr16(m, effect + 0x16u, 0u);               /* 0x0C4A20 */
    wr8(m, effect + 0x0Eu, rd8(m, parent + 0x5Eu)); /* 0x0C4A26 */
    wr32(m, effect + 0x38u, 0x0C3290u);        /* 0x0C4A2C */
    wr16(m, effect + 0x3Eu, 0xFFFFu);          /* 0x0C4A34 */
    wr16(m, effect + 0x3Cu, 0u);               /* 0x0C4A3A */
    wr32(m, effect + 0x30u, parent);           /* 0x0C4A40 */
    wr32(m, effect + 0x34u, rd32(m, sp + 0x0Eu)); /* 0x0C4A44 */
    wr8(m, effect + 0x14u, rd8(m, sp + 5u));   /* 0x0C4A4A */
    wr8(m, effect + 0x22u, 4u);                /* 0x0C4A50 */
    push_long(m, r, effect);                    /* 0x0C4A56 */
    push_long(m, r, 0x0C4A5Eu);                 /* 0x0C4A58 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0C4A5E */

    r->d[1] = 0xC0000u;                       /* 0x0C4A62 */
    wr32(m, effect + 0x2Cu, 0x10000u);         /* 0x0C4A68 */
    wr32(m, effect + 6u, rd32(m, sp + 10u));   /* 0x0C4A70 */
    r->d[1] += rd32(m, sp + 6u);               /* 0x0C4A76 */
    wr32(m, effect + 10u, r->d[1]);            /* 0x0C4A7A */
    if (rd8(m, a5 - 0x7E62u) == 0u && rd8(m, a5 + 0x21Cu) != 0u &&
        rd8(m, a5 - 0x326Bu) != 2u) {          /* 0x0C4A7E-0x0C4A90 */
        wr16(m, r->a[7] - 2u, 0x44u);         /* 0x0C4A92-0x0C4A9E compares 0x44 with 0x8B */
        goto out;
    }
    wr16(m, a5 - 0x32B4u, 0x44u);             /* 0x0C4AA0 */
    r->a[7] -= 2u; wr16(m, r->a[7], 0x44u);   /* 0x0C4AA6 */
    push_long(m, r, 0x0C4AB0u);                 /* 0x0C4AAA */
    if (Bb_0F42E6(m, r) < 0)
        return -1;
    r->a[7] += 2u;                             /* 0x0C4AB0 */
out:
    r->d[1] = saved_d1;                        /* 0x0C4AB2 movem.l */
    r->a[0] = saved_a0; r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                         /* 0x0C4AB6 rts */
    return 0;
}
