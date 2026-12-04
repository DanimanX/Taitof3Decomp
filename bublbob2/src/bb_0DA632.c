/* ROM 0x0DA632: switch the attack script and spawn effect 0x24 when ready. */
#include "bb_auto.h"

/* ROM 0x042694: dispatch effect 0x24 through its ROM descriptor. */
static int h_042694(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t type = rd16(m, sp + 4u);
    uint32_t descriptor = 0x000426DEu + (uint32_t)((int32_t)(int16_t)type * 8);
    f3regs_t saved = *r;

    push_movem(m, r, 0x471Fu);                  /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                /* 0x042698 */
    r->d[0] = set_word(r->d[0], type);          /* 0x04269C */
    r->a[1] = rd32(m, descriptor);             /* 0x0426A0-0x0426A4 */
    r->a[0] = descriptor + 4u;
    r->d[1] = rd32(m, sp + 14u);               /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);               /* 0x0426AA */
    r->a[2] = sp + 20u;                        /* 0x0426AE, 0x0426B6 */
    r->d[4] = set_word(r->d[4], 18u);          /* 0x0426B2 */
    uint16_t count = rd16(m, sp + 18u);         /* 0x0426B6 */
    r->d[3] = set_word(r->d[3], (uint16_t)(count - 1u)); /* 0x0426B8 */
    /* 0x0426BC-0x0426C4 (no capture reaches it yet, not counted): extra words. */
    if (count != 0u)
        return -1;
    push_long(m, r, r->a[6]);                  /* 0x0426C8 */
    push_long(m, r, r->a[1]);                  /* 0x0426CA */
    push_long(m, r, r->d[1]);                  /* 0x0426CC */
    push_long(m, r, r->d[2]);                  /* 0x0426CE */
    push_word(m, r, type);                      /* 0x0426D0 */
    push_long(m, r, 0x000426D6u);              /* 0x0426D2 */
    if (rd32(m, r->a[0]) != 0x000C7614u || Bb_0C7614(m, r) < 0)
        return -1;
    r->a[7] += (uint32_t)(int32_t)(int16_t)r->d[4]; /* 0x0426D6 */
    for (unsigned i = 0; i < 5u; ++i)           /* 0x0426D8 movem.l */
        r->d[i] = saved.d[i];
    for (unsigned i = 0; i < 3u; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;                          /* 0x0426DC */
    return 0;
}

int Bb_0DA632(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint8_t flags = rd8(m, obj + 0x6Du);
    if ((flags & 2u) && (rd8(m, obj + 2u) & 0x80u)) { /* 0x0DA632-0x0DA640 */
        wr8(m, obj + 0x6Du, flags & ~2u);       /* 0x0DA642 */
        wr32(m, obj + 0x22u, 0x000D9FACu);     /* 0x0DA648 */
        push_long(m, r, obj);                   /* 0x0DA650 */
        push_word(m, r, 1u);                    /* 0x0DA652 */
        push_long(m, r, 0x000DA65Cu);          /* 0x0DA656 */
        if (Bb_01B308(m, r) < 0)
            return -1;
        r->a[7] += 6u;                          /* 0x0DA65C */
        push_word(m, r, 0u);                    /* 0x0DA660 */
        push_long(m, r, rd32(m, obj + 6u));     /* 0x0DA664 */
        push_long(m, r, rd32(m, obj + 0xAu));   /* 0x0DA668 */
        push_long(m, r, obj);                   /* 0x0DA66C */
        push_word(m, r, 0x24u);                 /* 0x0DA66E */
        push_long(m, r, 0x000DA678u);          /* 0x0DA672 */
        if (h_042694(m, r) < 0)
            return -1;
        r->a[7] += 16u;                         /* 0x0DA678 */
    }
    r->a[7] += 4u;                             /* 0x0DA67C */
    return 0;
}
