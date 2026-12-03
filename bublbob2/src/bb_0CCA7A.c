/* ROM 0x0CCA7A: when the low nibble of A5+0x6EE1 is zero, spawn effect 0x32 at A6 via 0x042694 (0x0C5AB0). */
#include "bb_auto.h"

/* ROM 0x042694: dispatch effect 0x32 via descriptor table 0x0426DE. */
static int h_042694(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];
    uint16_t command;
    uint32_t descriptor, extra;
    uint16_t count;

    push_movem(m, r, 0x471Fu);                 /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                /* 0x042698 */
    command = rd16(m, sp + 4u);                /* 0x04269C */
    r->d[0] = set_word(r->d[0], command);
    descriptor = 0x000426DEu + (uint32_t)((int32_t)(int16_t)command * 8); /* 0x0426A0 */
    r->a[1] = rd32(m, descriptor);             /* 0x0426A4 */
    r->a[0] = descriptor + 4u;
    r->d[1] = rd32(m, sp + 14u);               /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);               /* 0x0426AA */
    extra = sp + 20u;                          /* 0x0426AE */
    count = rd16(m, sp + 18u);                 /* 0x0426B6 */
    r->a[2] = extra;
    for (unsigned i = count; i != 0u; --i)     /* 0x0426B8-0x0426C4 */
        push_word(m, r, rd16(m, extra + (i - 1u) * 2u));
    r->d[3] = set_word(r->d[3], 0xFFFFu);
    r->d[4] = set_word(r->d[4], (uint16_t)(18u + 2u * count));
    push_long(m, r, r->a[6]);                  /* 0x0426C8 */
    push_long(m, r, r->a[1]);                  /* 0x0426CA */
    push_long(m, r, r->d[1]);                  /* 0x0426CC */
    push_long(m, r, r->d[2]);                  /* 0x0426CE */
    push_word(m, r, command);                  /* 0x0426D0 */
    push_long(m, r, 0x000426D6u);              /* 0x0426D2 */
    if (rd32(m, r->a[0]) != 0x000C5AB0u)
        return -1;
    if (Bb_0C5AB0(m, r) < 0)
        return -1;
    for (unsigned i = 0; i < 5; ++i)           /* 0x0426D6-0x0426D8 */
        r->d[i] = saved.d[i];
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;                         /* 0x0426DC rts */
    return 0;
}

int Bb_0CCA7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t val = rd8(m, a5 + 0x6EE1u);        /* 0x0CCA7C */
    uint8_t masked = (uint8_t)(val & 0xF0u);   /* 0x0CCA80 */

    r->d[0] = (uint32_t)masked;                /* 0x0CCA7A-0x0CCA80 */
    if (masked == val) {                       /* 0x0CCA84-0x0CCA88 */
        push_word(m, r, 0u);                   /* 0x0CCA8A */
        push_long(m, r, rd32(m, a6 + 6u));     /* 0x0CCA8E */
        push_long(m, r, rd32(m, a6 + 0x0Au));  /* 0x0CCA92 */
        push_long(m, r, a6);                   /* 0x0CCA96 */
        push_word(m, r, 0x32u);                /* 0x0CCA98 */
        push_long(m, r, 0x000CCAA2u);          /* 0x0CCA9C jsr 0x042694 */
        if (h_042694(m, r) < 0)
            return -1;
        r->a[7] += 16u;                        /* 0x0CCAA2 lea $10(a7),a7 */
    }
    r->a[7] += 4u;                             /* 0x0CCAA6 rts */
    return 0;
}
