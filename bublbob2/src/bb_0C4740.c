/* ROM 0x0C4740: spawn up to eight fragments around the effect and switch the
 * original effect to its ending handler. */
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

int Bb_0C4740(const f3mem_t *m, f3regs_t *r)
{
    uint32_t source = r->a[6], sp = r->a[7], saved_a0 = r->a[0];
    uint32_t saved_d2 = r->d[2], saved_d3 = r->d[3];

    for (unsigned i = 0; i < 5; ++i)            /* 0x0C4740 movem.l */
        wr32(m, sp - 32u + 4u * i, r->d[i]);
    wr32(m, sp - 12u, saved_a0);
    wr32(m, sp - 8u, r->a[1]);
    wr32(m, sp - 4u, source);
    r->a[7] = sp - 32u;
    r->a[0] = source;                          /* 0x0C4744 */
    wr32(m, r->a[4], 0x0C48B0u);               /* 0x0C4746 */
    r->d[2] = 0u;                              /* 0x0C474C */
    r->d[3] = 7u;                              /* 0x0C474E */
    for (unsigned i = 0; i < 8; ++i) {
        uint32_t effect = allocate_effect(m, r, 0x0C4768u); /* 0x0C4750-0x0C476A */
        uint32_t offset = i * 8u;

        r->a[6] = effect;
        if (effect == 0u) {                    /* 0x0C476E-0x0C477C */
            wr8(m, source + 2u, rd8(m, source + 2u) | 0x20u);
            break;
        }
        wr8(m, effect, 0x8Cu);                 /* 0x0C4780 */
        wr8(m, effect + 1u, 0u);               /* 0x0C4784 */
        wr8(m, effect + 2u, 0u);               /* 0x0C478A */
        wr16(m, effect + 4u, 0u);              /* 0x0C4790 */
        wr16(m, effect + 0x10u, 0u);           /* 0x0C4796 */
        wr16(m, effect + 0x12u, 0u);           /* 0x0C479C */
        wr8(m, effect + 0x0Eu, 0u);            /* 0x0C47A2 */
        wr16(m, effect + 0x18u, 0x2828u);      /* 0x0C47A8 */
        wr32(m, effect + 0x34u, 0x0C48C8u);    /* 0x0C47AE */
        wr8(m, effect + 0x14u, rd8(m, source + 0x14u)); /* 0x0C47B6 */
        wr8(m, effect + 0x22u, 4u);            /* 0x0C47BC */
        if (rd16(m, 0x0C4830u + offset) != 0u) /* 0x0C47C2-0x0C47CC */
            wr8(m, effect + 3u, rd8(m, effect + 3u) | 1u);
        wr32(m, effect + 0x38u, rd32(m, 0x0C4834u + offset)); /* 0x0C47D2 */
        wr32(m, effect + 0x2Cu, rd32(m, 0x0C4870u + offset)); /* 0x0C47DC */
        wr32(m, effect + 0x28u, rd32(m, 0x0C4874u + offset)); /* 0x0C47E6 */
        wr16(m, effect + 6u, rd16(m, source + 6u)); /* 0x0C47F0 */
        wr16(m, effect + 10u, rd16(m, source + 10u)); /* 0x0C47F6 */
        if (i >= 5u)                          /* 0x0C47FC-0x0C4800 */
            wr16(m, effect + 10u, rd16(m, effect + 10u) - 16u); /* 0x0C4802 */
        wr16(m, effect + 0x24u, 8u);           /* 0x0C4808 */
        wr8(m, effect + 0x23u, (uint8_t)i);    /* 0x0C480E */
        wr8(m, effect + 2u, rd8(m, effect + 2u) | 0x40u); /* 0x0C4812 */
        push_long(m, r, effect);                /* 0x0C4818 */
        push_long(m, r, 0x0C4820u);             /* 0x0C481A */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                         /* 0x0C4820 */
        ++r->d[2];                            /* 0x0C4824 */
        r->d[3] = (uint16_t)(r->d[3] - 1u);    /* 0x0C4826 dbra */
    }
    r->d[2] = saved_d2; r->d[3] = saved_d3;     /* 0x0C482A movem.l */
    r->a[0] = saved_a0; r->a[6] = source;
    r->a[7] = sp + 4u;                         /* 0x0C482E rts */
    return 0;
}
