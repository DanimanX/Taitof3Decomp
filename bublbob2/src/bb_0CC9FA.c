/* ROM 0x0CC9FA: boss phase-2 windup (+0x73 == 1): count down A5+0x6EE1
 * (spawning shot 0x32 every 16 frames); on underflow aim at target player
 * *(A6+0x7C) via 0x0BDC16/0x0BDD3E, set velocity +0x68/+0x6C, advance +0x73,
 * and clear A5+0x6EE4. */
#include "bb_auto.h"

/* ROM 0x042694: dispatch a shot by its ROM descriptor and marshal its extra words. */
static int h_042694(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];
    uint16_t command = rd16(m, sp + 4u);
    uint32_t descriptor = 0x000426DEu + (uint32_t)((int32_t)(int16_t)command * 8);
    uint32_t extra = sp + 20u;
    uint16_t count = rd16(m, sp + 18u);

    push_movem(m, r, 0x471Fu);                         /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                        /* 0x042698 */
    r->d[0] = set_word(r->d[0], command);              /* 0x04269C */
    r->a[1] = rd32(m, descriptor);                     /* 0x0426A4 */
    r->a[0] = descriptor + 4u;
    r->d[1] = rd32(m, sp + 14u);                       /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);                       /* 0x0426AA */
    r->a[2] = extra;                                   /* 0x0426AE */
    for (unsigned i = count; i != 0u; --i)             /* 0x0426B8-0x0426C4 */
        push_word(m, r, rd16(m, extra + (i - 1u) * 2u));
    r->d[3] = set_word(r->d[3], 0xFFFFu);
    r->d[4] = set_word(r->d[4], (uint16_t)(18u + 2u * count));
    push_long(m, r, r->a[6]);                          /* 0x0426C8 */
    push_long(m, r, r->a[1]);                          /* 0x0426CA */
    push_long(m, r, r->d[1]);                          /* 0x0426CC */
    push_long(m, r, r->d[2]);                          /* 0x0426CE */
    push_word(m, r, command);                          /* 0x0426D0 */
    push_long(m, r, 0x000426D6u);                      /* 0x0426D2 */
    if (rd32(m, r->a[0]) != 0x000C5AB0u)
        return -1;
    if (Bb_0C5AB0(m, r) < 0)
        return -1;
    for (unsigned i = 0; i < 5; ++i)                   /* 0x0426D6-0x0426D8 */
        r->d[i] = saved.d[i];
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;                                 /* 0x0426DC rts */
    return 0;
}

int Bb_0CC9FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t t = (uint8_t)(rd8(m, a5 + 0x6EE1u) - 1u);  /* 0x0CC9FA */

    wr8(m, a5 + 0x6EE1u, t);
    if (t & 0x80u) {                                   /* 0x0CC9FE bpl */
        uint32_t a0 = rd32(m, a6 + 0x7Cu);             /* 0x0CCA00 */
        uint16_t ang;
        uint8_t b;

        r->a[0] = a0;
        r->d[0] = 0u;                                  /* 0x0CCA04 */
        push_long(m, r, rd32(m, a0 + 6u));             /* 0x0CCA06 */
        push_long(m, r, rd32(m, a0 + 0x0Au));          /* 0x0CCA0A */
        push_long(m, r, rd32(m, a6 + 6u));             /* 0x0CCA0E */
        push_long(m, r, rd32(m, a6 + 0x0Au));          /* 0x0CCA12 */
        push_word(m, r, 0u);                           /* 0x0CCA16 */
        push_long(m, r, 0u);                           /* 0x0CCA1A */
        push_long(m, r, 0x000CCA26u);                  /* 0x0CCA20 jsr 0x0BDC16 */
        if (Bb_0BDC16(m, r) < 0)
            return -1;
        ang = (uint16_t)((rd16(m, r->a[7] + 4u) >> 8) & 0xFFu); /* 0x0CCA26, 0x0CCA30-0x0CCA32 */
        r->d[1] = rd32(m, r->a[7]);                    /* 0x0CCA2A */
        r->a[7] += 0x16u;                              /* 0x0CCA2C */
        r->d[0] = ang;

        push_word(m, r, ang);                          /* 0x0CCA36 */
        push_word(m, r, 0x0040u);                      /* 0x0CCA38 */
        push_long(m, r, 0u);                           /* 0x0CCA3C */
        push_long(m, r, 0u);                           /* 0x0CCA42 */
        push_long(m, r, 0x000CCA4Eu);                  /* 0x0CCA48 jsr 0x0BDD3E */
        if (Bb_0BDD3E(m, r) < 0)
            return -1;
        wr32(m, a6 + 0x68u, rd32(m, r->a[7] + 4u));    /* 0x0CCA4E */
        wr32(m, a6 + 0x6Cu, rd32(m, r->a[7]));         /* 0x0CCA54 */
        r->a[7] += 0x0Cu;                              /* 0x0CCA58 */

        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~1u)); /* 0x0CCA5C */
        b = (uint8_t)(r->d[0] + 0x40u);                /* 0x0CCA62 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if (b & 0x80u)                                 /* 0x0CCA66-0x0CCA68 bpl */
            wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 1u)); /* 0x0CCA6A */
        wr8(m, a6 + 0x73u, (uint8_t)(rd8(m, a6 + 0x73u) + 1u)); /* 0x0CCA70 */
        wr16(m, a5 + 0x6EE4u, 0u);                     /* 0x0CCA74 */
    } else {
        /* 0x0CCA7A (no capture reaches it yet, not counted) */
        uint32_t d0 = t;
        if ((t & 0xF0u) == t) {
            r->d[0] = d0;
            push_word(m, r, 0u);
            push_long(m, r, rd32(m, a6 + 6u));
            push_long(m, r, rd32(m, a6 + 0x0Au));
            push_long(m, r, a6);
            push_word(m, r, 0x32u);
            push_long(m, r, 0x000CCAA2u);
            if (h_042694(m, r) < 0)
                return -1;
            r->a[7] += 0x10u;
        } else {
            r->d[0] = (uint32_t)(uint8_t)(t & 0xF0u);
        }
    }
    r->a[7] += 4u;                                     /* 0x0CCAA6 rts */
    return 0;
}
