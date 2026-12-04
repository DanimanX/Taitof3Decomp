/* ROM 0x0DCEB8: process the boss hit, blink timer, and defeat transition. */
#include "bb_auto.h"

/* ROM 0x042694: dispatch effect 0x5E with zero extra words. */
static int spawn_defeat_effect(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x471Fu);                        /* 0x042694 */
    uint32_t sp = r->a[7];
    r->a[6] = rd32(m, sp + 0x2Au);                    /* 0x042698 */
    r->d[0] = set_word(r->d[0], rd16(m, sp + 0x28u));  /* 0x04269C */
    r->a[0] = 0x0426DEu + (uint16_t)r->d[0] * 8u;     /* 0x0426A0 */
    r->a[1] = rd32(m, r->a[0]);                       /* 0x0426A4 */
    r->a[0] += 4u;
    r->d[1] = rd32(m, sp + 0x32u);                    /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 0x2Eu);                    /* 0x0426AA */
    r->a[2] = sp + 0x38u;                             /* 0x0426AE, 0x0426B6 */
    r->d[4] = set_word(r->d[4], 0x12u);               /* 0x0426B2 */
    r->d[3] = set_word(r->d[3], 0xFFFFu);             /* 0x0426B6-0x0426BA */
    push_long(m, r, r->a[6]);                         /* 0x0426C8 */
    push_long(m, r, r->a[1]);                         /* 0x0426CA */
    push_long(m, r, r->d[1]);                         /* 0x0426CC */
    push_long(m, r, r->d[2]);                         /* 0x0426CE */
    push_word(m, r, (uint16_t)r->d[0]);               /* 0x0426D0 */
    push_long(m, r, 0x0426D6u);                       /* 0x0426D2 */
    if (Bb_0C831E(m, r) < 0)
        return -1;
    r->a[7] += 0x12u;                                /* 0x0426D6 */
    for (unsigned i = 0; i < 5; ++i)                   /* 0x0426D8 */
        r->d[i] = rd32(m, sp + i * 4u);
    r->a[0] = rd32(m, sp + 20u);
    r->a[1] = rd32(m, sp + 24u);
    r->a[2] = rd32(m, sp + 28u);
    r->a[6] = rd32(m, sp + 32u);
    r->a[7] += 40u;                                  /* 0x0426D8-0x0426DC */
    return 0;
}

int Bb_0DCEB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], health = r->a[5] + 0x6F0Cu;
    uint8_t blink = rd8(m, a6 + 0x72u);               /* 0x0DCEBC */
    uint8_t flags = rd8(m, a6 + 3u);

    wr8(m, a6 + 0xEu, 0u);                           /* 0x0DCEB8 */
    if (blink != 0u) {                               /* 0x0DCEC0 */
        wr8(m, a6 + 0x72u, --blink);                 /* 0x0DCEC2 */
        wr8(m, a6, rd8(m, a6) ^ 4u);                 /* 0x0DCEC6-0x0DCECA */
    } else {
        wr8(m, a6, rd8(m, a6) | 4u);                 /* 0x0DCECC */
    }
    if (flags & 0x10u) {                             /* 0x0DCED0-0x0DCED6 */
        if (!(rd8(m, a6 + 0x76u) & 2u)) {            /* 0x0DCED8-0x0DCEDE */
            wr16(m, a6 + 0x60u, rd16(m, a6 + 0x60u) - 1u); /* 0x0DCEE0 */
            wr16(m, health, rd16(m, health) - 1u);   /* 0x0DCEE4 */
        }
        wr8(m, a6 + 3u, flags & ~0x10u);             /* 0x0DCEE8 */
        if (blink == 0u)                             /* 0x0DCEEE-0x0DCEF2 */
            wr8(m, a6 + 0xEu, 0x78u);               /* 0x0DCEF4 */
        wr8(m, a6 + 0x72u, 4u);                     /* 0x0DCEFA */
    }
    if ((int16_t)rd16(m, a6 + 0x60u) <= 0) {         /* 0x0DCF00-0x0DCF06 */
        wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x80u);   /* 0x0DCF08 */
        wr8(m, a6 + 0x70u, rd8(m, a6 + 0x70u) + 1u); /* 0x0DCF0E */
        wr8(m, a6 + 0xEu, 0u);                       /* 0x0DCF12 */
        wr8(m, a6, rd8(m, a6) | 4u);                 /* 0x0DCF16 */
        wr32(m, a6 + 0x26u, 0x0DC5B8u);             /* 0x0DCF1A */
        wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));   /* 0x0DCF22 */
        wr16(m, a6 + 0x2Eu, 0u);                    /* 0x0DCF28 */
        push_word(m, r, 0u);                         /* 0x0DCF2C */
        push_long(m, r, rd32(m, a6 + 6u));            /* 0x0DCF30 */
        push_long(m, r, rd32(m, a6 + 0xAu));         /* 0x0DCF34 */
        push_long(m, r, a6);                         /* 0x0DCF38 */
        push_word(m, r, 0x5Eu);                      /* 0x0DCF3A */
        push_long(m, r, 0x0DCF44u);                  /* 0x0DCF3E */
        if (spawn_defeat_effect(m, r) < 0)
            return -1;
        r->a[7] += 0x10u;                            /* 0x0DCF44 */
        wr32(m, a6 + 0x68u, 0u);                    /* 0x0DCF48 */
        wr32(m, a6 + 0x6Cu, 0u);                    /* 0x0DCF4C */
        wr8(m, a6 + 0x73u, 0u);                     /* 0x0DCF50 */
    }
    r->a[7] += 4u;                                   /* 0x0DCF54 */
    return 0;
}
