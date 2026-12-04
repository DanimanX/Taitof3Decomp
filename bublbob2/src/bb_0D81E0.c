/* ROM 0x0D81E0: launch shot 2 when the target is close or horizontal
 * collision forces the attack, then advance the enemy's attack state. */
#include "bb_auto.h"

/* ROM 0x042694: marshal the descriptor and coordinates for shot 2. */
static int shot_2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t descriptor = 0x000426EEu;              /* 0x04269C-0x0426A0 */

    push_movem(m, r, 0x471Fu);                      /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                     /* 0x042698 */
    r->d[0] = set_word(r->d[0], rd16(m, sp + 4u));  /* 0x04269C */
    r->a[1] = rd32(m, descriptor);                  /* 0x0426A4 */
    r->a[0] = descriptor + 4u;
    r->d[1] = rd32(m, sp + 14u);                    /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);                    /* 0x0426AA */
    r->a[2] = sp + 20u;                             /* 0x0426AE-0x0426B6 */
    r->d[4] = set_word(r->d[4], 18u);               /* 0x0426B2 */
    r->d[3] = set_word(r->d[3], 0xFFFFu);           /* 0x0426B6-0x0426BA: zero extra words */
    push_long(m, r, r->a[6]);                       /* 0x0426C8 */
    push_long(m, r, r->a[1]);                       /* 0x0426CA */
    push_long(m, r, r->d[1]);                       /* 0x0426CC */
    push_long(m, r, r->d[2]);                       /* 0x0426CE */
    push_word(m, r, (uint16_t)r->d[0]);             /* 0x0426D0 */
    push_long(m, r, 0x000426D6u);                   /* 0x0426D2 */
    if (Bb_0C6D50(m, r) < 0)
        return -1;
    for (unsigned i = 0; i < 5; ++i)                /* 0x0426D6-0x0426D8 */
        r->d[i] = rd32(m, sp - 36u + i * 4u);
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = rd32(m, sp - 16u + i * 4u);
    r->a[6] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                              /* 0x0426DC */
    return 0;
}

int Bb_0D81E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint16_t distance;

    r->a[0] = rd32(m, enemy + 0x7Cu);               /* 0x0D81E0 */
    distance = (uint16_t)(rd16(m, enemy + 6u) -
                          rd16(m, r->a[0] + 6u));   /* 0x0D81E4-0x0D81E8 */
    if (distance & 0x8000u)                         /* 0x0D81EC */
        distance = (uint16_t)(0u - distance);       /* 0x0D81EE */
    r->d[0] = set_word(r->d[0], distance);
    if ((rd8(m, enemy + 1u) & 2u) || (int16_t)distance <= 0x18) { /* 0x0D81F0-0x0D81FC */
        push_word(m, r, 0u);                        /* 0x0D81FE */
        push_long(m, r, rd32(m, enemy + 6u));       /* 0x0D8202 */
        push_long(m, r, rd32(m, enemy + 0xAu));     /* 0x0D8206 */
        push_long(m, r, enemy);                     /* 0x0D820A */
        push_word(m, r, 2u);                        /* 0x0D820C */
        push_long(m, r, 0x000D8216u);               /* 0x0D8210 */
        if (shot_2(m, r) < 0)
            return -1;
        r->a[7] += 16u;                             /* 0x0D8216 */
        wr32(m, enemy + 0x2Au, 0x000D7B94u);        /* 0x0D821A */
        wr16(m, enemy + 0x2Eu, 0u);                 /* 0x0D8222 */
        wr8(m, enemy + 0x6Eu, rd8(m, enemy + 0x6Eu) + 1u); /* 0x0D8226 */
    }
    r->a[7] += 4u;                                  /* 0x0D822A */
    return 0;
}
