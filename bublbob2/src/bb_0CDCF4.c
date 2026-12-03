/* ROM 0x0CDCF4: fire shot 0x0D via 0x042694 and switch to walk action 1 (+0x72 = 1) when +0x6D is set and bit 7 of +0x2 is set. */
#include "bb_auto.h"

/* ROM 0x042694: dispatch a shot by its ROM descriptor and marshal its extra words. */
static int h_042694(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];

    push_movem(m, r, 0x471Fu);                 /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                /* 0x042698 */
    uint16_t command = rd16(m, sp + 4u);       /* 0x04269C */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | command;
    uint32_t desc = 0x0426DEu + (uint32_t)((int32_t)(int16_t)command * 8); /* 0x0426A0 */
    r->a[1] = rd32(m, desc);                   /* 0x0426A4 */
    r->a[0] = desc + 4u;
    r->d[1] = rd32(m, sp + 14u);               /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);               /* 0x0426AA */
    uint32_t extra = sp + 20u;                 /* 0x0426AE, 0x0426B6 */
    uint16_t count = rd16(m, sp + 18u);
    r->a[2] = extra;
    for (unsigned i = count; i != 0u; --i)     /* 0x0426B8-0x0426C4 */
        push_word(m, r, rd16(m, extra + (i - 1u) * 2u));
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0xFFFFu; /* 0x0426B6-0x0426C4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(18u + 2u * count);
    push_long(m, r, r->a[6]);                  /* 0x0426C8 */
    push_long(m, r, r->a[1]);                  /* 0x0426CA */
    push_long(m, r, r->d[1]);                  /* 0x0426CC */
    push_long(m, r, r->d[2]);                  /* 0x0426CE */
    push_word(m, r, command);                  /* 0x0426D0 */
    push_long(m, r, 0x0426D6u);                /* 0x0426D2 */
    if (rd32(m, r->a[0]) != 0x000C3A0Eu)
        return -1;
    if (Bb_0C3A0E(m, r) < 0)
        return -1;
    for (unsigned i = 0; i < 5u; ++i)          /* 0x0426D6-0x0426D8 */
        r->d[i] = saved.d[i];
    for (unsigned i = 0; i < 3u; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;                         /* 0x0426DC */
    return 0;
}

int Bb_0CDCF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x6Du) != 0u && (rd8(m, a6 + 2u) & 0x80u)) { /* 0x0CDCF4-0x0CDD00 */
        push_long(m, r, a6);                   /* 0x0CDD02 */
        push_word(m, r, 1u);                   /* 0x0CDD04 */
        push_long(m, r, 0x000CDD0Eu);          /* 0x0CDD08 */
        if (Bb_01B308(m, r) < 0)
            return -1;
        r->a[7] += 6u;                         /* 0x0CDD0E */
        wr8(m, a6 + 0x6Du, 0u);                /* 0x0CDD12 */
        wr8(m, a6 + 0x72u, 1u);                /* 0x0CDD16 */
        push_word(m, r, 0u);                   /* 0x0CDD1C */
        push_long(m, r, rd32(m, a6 + 6u));     /* 0x0CDD20 */
        push_long(m, r, rd32(m, a6 + 0x0Au));  /* 0x0CDD24 */
        push_long(m, r, a6);                   /* 0x0CDD28 */
        push_word(m, r, 0x0Du);                /* 0x0CDD2A */
        push_long(m, r, 0x000CDD34u);          /* 0x0CDD2E */
        if (h_042694(m, r) < 0)
            return -1;
        r->a[7] += 0x10u;                      /* 0x0CDD34 */
    }
    r->a[7] += 4u;                             /* 0x0CDD38 rts */
    return 0;
}
