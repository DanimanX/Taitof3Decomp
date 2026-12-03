/* ROM 0x0CA256: decrement timer +0x73 while +0x6B is active and spawn shot 0x15 via 0x042694. */
#include "bb_auto.h"

/* ROM 0x042694: dispatch a shot by its ROM descriptor and marshal its extra words. */
static int h_042694(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];

    push_movem(m, r, 0x471Fu);                         /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                        /* 0x042698 */
    uint16_t command = rd16(m, sp + 4u);               /* 0x04269C */
    r->d[0] = set_word(r->d[0], command);
    uint32_t descriptor = 0x000426DEu + (uint32_t)((int32_t)(int16_t)command * 8); /* 0x0426A0 */
    r->a[1] = rd32(m, descriptor);                     /* 0x0426A4 */
    r->a[0] = descriptor + 4u;
    r->d[1] = rd32(m, sp + 14u);                       /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);                       /* 0x0426AA */
    uint32_t extra = sp + 20u;                         /* 0x0426AE */
    uint16_t count = rd16(m, sp + 18u);                /* 0x0426B6 */
    r->a[2] = extra;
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
    if (rd32(m, r->a[0]) != 0x000C7116u)
        return -1;
    if (Bb_0C7116(m, r) < 0)
        return -1;
    for (unsigned i = 0; i < 5; ++i)                   /* 0x0426D6-0x0426D8 */
        r->d[i] = saved.d[i];
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;                                 /* 0x0426DC rts */
    return 0;
}

int Bb_0CA256(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x6Bu) != 0u) {                    /* 0x0CA256-0x0CA25A */
        if (rd8(m, a6 + 2u) & 0x80u)                   /* 0x0CA25C-0x0CA262 */
            wr8(m, a6 + 0x6Bu, 0u);                    /* 0x0CA264 */
        uint8_t t = (uint8_t)(rd8(m, a6 + 0x73u) - 1u);
        wr8(m, a6 + 0x73u, t);                         /* 0x0CA268 */
        if ((int8_t)t < 0) {                           /* 0x0CA26C bpl */
            wr8(m, a6 + 0x73u, 0x7Fu);                 /* 0x0CA26E */
            push_word(m, r, 0u);                       /* 0x0CA274 */
            push_long(m, r, rd32(m, a6 + 6u));         /* 0x0CA278 */
            push_long(m, r, rd32(m, a6 + 0x0Au));      /* 0x0CA27C */
            push_long(m, r, a6);                       /* 0x0CA280 */
            push_word(m, r, 0x15u);                    /* 0x0CA282 */
            push_long(m, r, 0x000CA28Cu);              /* 0x0CA286 jsr $42694 */
            if (h_042694(m, r) < 0)
                return -1;
            r->a[7] += 16u;                            /* 0x0CA28C lea $10(a7),a7 */
        }
    }
    r->a[7] += 4u;                                     /* 0x0CA290 rts */
    return 0;
}
