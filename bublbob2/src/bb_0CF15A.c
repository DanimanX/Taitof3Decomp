/* ROM 0x0CF15A: move boss sub-part at speed 0x40 toward parent + offset, spawn trail 0x37 every 9 ticks, and snap/lock on arrival. */ /* Fixed (stack pass 2): (x,y)<<16 kept in d0/d1 for the 0x0BDC16 frame. */
#include "bb_auto.h"

/* ROM 0x042694: dispatch effect spawner by ROM descriptor table 0x0426DE[d0]. */
static int h_042694(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];
    uint16_t command = rd16(m, sp + 4u);
    uint32_t descriptor = 0x000426DEu + (uint32_t)((int32_t)(int16_t)command * 8);
    uint32_t extra = sp + 20u;
    uint16_t count = rd16(m, sp + 18u);
    uint32_t fn;

    push_movem(m, r, 0x471Fu);                 /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                /* 0x042698 */
    r->d[0] = set_word(r->d[0], command);      /* 0x04269C */
    r->a[1] = rd32(m, descriptor);             /* 0x0426A4 */
    r->a[0] = descriptor + 4u;
    r->d[1] = rd32(m, sp + 14u);               /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);               /* 0x0426AA */
    r->a[2] = extra;                           /* 0x0426AE */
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
    fn = rd32(m, r->a[0]);
    if (fn == 0x000C5C2Au) {
        if (Bb_0C5C2A(m, r) < 0)
            return -1;
    } else {
        return -1;
    }
    for (unsigned i = 0; i < 5; ++i)           /* 0x0426D8 movem.l (a7)+ */
        r->d[i] = saved.d[i];
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;                         /* 0x0426DC rts */
    return 0;
}

int Bb_0CF15A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], a0 = r->a[0];
    uint16_t d0, t;
    uint32_t d1, vx, vy;

    if (rd8(m, a6 + 0x6Au) & 8u) {             /* 0x0CF15A-0x0CF160 */
        r->a[7] += 4u;
        return 0;
    }

    if (rd8(m, a6 + 1u) & 3u) {                /* 0x0CF164-0x0CF172 */
        wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u)); /* 0x0CF174 */
        d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u)); /* 0x0CF17A-0x0CF17E */
        d1 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0CF182-0x0CF186 */
        r->d[0] = (uint32_t)d0 << 16;          /* Whalefix: (x,y)<<16 live in d0/d1 */
        r->d[1] = (uint32_t)d1 << 16;
        push_long(m, r, r->d[0]);              /* 0x0CF18A-0x0CF192 */
        push_long(m, r, r->d[1]);              /* 0x0CF18E-0x0CF194 */
        push_long(m, r, rd32(m, a6 + 6u));     /* 0x0CF196 */
        push_long(m, r, rd32(m, a6 + 0x0Au));  /* 0x0CF19A */
        push_word(m, r, 0u);                   /* 0x0CF19E */
        push_long(m, r, 0u);                   /* 0x0CF1A2 */
        push_long(m, r, 0x000CF1AEu);          /* 0x0CF1A8 jsr 0x0BDC16 */
        if (Bb_0BDC16(m, r) < 0)
            return -1;
        d0 = rd16(m, r->a[7] + 4u);            /* 0x0CF1AE */
        r->d[1] = rd32(m, r->a[7]);            /* 0x0CF1B2 */
        r->a[7] += 0x16u;                      /* 0x0CF1B4 */
        d0 >>= 8;                              /* 0x0CF1B8 */
        wr8(m, a5 + 0x6F08u, (uint8_t)d0);     /* 0x0CF1BA */
        wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) | 0x20u)); /* 0x0CF1BE */
    }

    d0 = rd8(m, a5 + 0x6F08u);                 /* 0x0CF1C4-0x0CF1C6 */
    r->d[0] = (uint32_t)d0;
    push_word(m, r, d0);                       /* 0x0CF1CA */
    push_word(m, r, 0x0040u);                  /* 0x0CF1CC */
    push_long(m, r, 0u);                       /* 0x0CF1D0 */
    push_long(m, r, 0u);                       /* 0x0CF1D6 */
    push_long(m, r, 0x000CF1E2u);              /* 0x0CF1DC jsr 0x0BDD3E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    vx = rd32(m, r->a[7] + 4u);                /* 0x0CF1E2 */
    vy = rd32(m, r->a[7]);                     /* 0x0CF1E6 */
    r->a[7] += 0x0Cu;                          /* 0x0CF1E8 */
    r->d[0] = vx;
    r->d[1] = vy;
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + vx);   /* 0x0CF1EC */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + vy); /* 0x0CF1F0 */

    t = (uint16_t)(rd16(m, a6 + 0x6Cu) - 1u);
    wr16(m, a6 + 0x6Cu, t);                    /* 0x0CF1F4 subq.w #1,$6c(a6) ; bpl */
    if (t & 0x8000u) {
        wr16(m, a6 + 0x6Cu, 8u);               /* 0x0CF1FA */
        push_word(m, r, 0u);                   /* 0x0CF200 */
        push_long(m, r, rd32(m, a6 + 6u));     /* 0x0CF204 */
        push_long(m, r, rd32(m, a6 + 0x0Au));  /* 0x0CF208 */
        push_long(m, r, a6);                   /* 0x0CF20C */
        push_word(m, r, 0x0037u);              /* 0x0CF20E */
        push_long(m, r, 0x000CF218u);          /* 0x0CF212 jsr 0x042694 */
        if (h_042694(m, r) < 0)
            return -1;
        r->a[7] += 0x10u;                      /* 0x0CF218 */
    }

    if (!(rd8(m, a6 + 0x6Au) & 0x20u)) {       /* 0x0CF21C-0x0CF222 */
        r->a[7] += 4u;
        return 0;
    }

    d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u) - rd16(m, a6 + 6u)); /* 0x0CF224-0x0CF22C */
    if (d0 & 0x8000u)                          /* 0x0CF230 */
        d0 = (uint16_t)(-(int16_t)d0);         /* 0x0CF232 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 > 8) {                     /* 0x0CF234-0x0CF238 */
        r->a[7] += 4u;
        return 0;
    }

    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u) - rd16(m, a6 + 0x0Au)); /* 0x0CF23A-0x0CF242 */
    if (d0 & 0x8000u)                          /* 0x0CF246 */
        d0 = (uint16_t)(-(int16_t)d0);         /* 0x0CF248 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 > 8) {                     /* 0x0CF24A-0x0CF24E */
        r->a[7] += 4u;
        return 0;
    }

    d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u)); /* 0x0CF250-0x0CF254 */
    wr16(m, a6 + 6u, d0);                      /* 0x0CF258 */
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0CF25C-0x0CF260 */
    wr16(m, a6 + 0x0Au, d0);                   /* 0x0CF264 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) | 8u)); /* 0x0CF268 */
    wr8(m, a5 + 0x6F00u, (uint8_t)(rd8(m, a5 + 0x6F00u) | 4u)); /* 0x0CF26E */
    wr32(m, a6 + 0x26u, 0x000CDE20u);          /* 0x0CF274 */
    wr32(m, a6 + 0x2Au, 0x000CDE20u);          /* 0x0CF27C */
    wr16(m, a6 + 0x2Eu, 0u);                   /* 0x0CF282 */
    wr32(m, a6 + 0x66u, 0x000CDE20u);          /* 0x0CF286 */
    r->a[7] += 4u;                             /* 0x0CF28C rts */
    return 0;
}
