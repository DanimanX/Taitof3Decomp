/* ROM 0x0CEF2E: dispatch the attached object's setup or approach to its parent. */
#include "bb_auto.h"

/* ROM 0x0CEFA8: place the object above the screen and initialize its animation. */
static void prepare(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr8(m, a6, (uint8_t)(rd8(m, a6) | 4u));          /* 0x0CEFA8 bset */
    wr16(m, a6 + 6u, 0x006Au);                      /* 0x0CEFAC move.w */
    wr16(m, a6 + 0x0Au, 0xFFE0u);                   /* 0x0CEFB2 move.w */
    wr32(m, a6 + 0x26u, 0x000CDF04u);                /* 0x0CEFB8 move.l */
    wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));       /* 0x0CEFC0 move.l */
    wr16(m, a6 + 0x2Eu, 0u);                        /* 0x0CEFC6 clr.w */
    wr32(m, a6 + 0x66u, rd32(m, a6 + 0x26u));       /* 0x0CEFCA move.l */
    r->a[7] += 4u;                                   /* 0x0CEFD0 rts */
}

/* ROM 0x0CEFD2: steer toward the parent offset and signal arrival within 10 pixels. */
static int approach_parent(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t x, y, distance;

    wr8(m, a6, (uint8_t)(rd8(m, a6) | 4u));          /* 0x0CEFD2 bset */
    push_long(m, r, 0x000CEFDAu);                   /* 0x0CEFD6 bsr */
    if (Bb_0D15D2(m, r) < 0)
        return -1;

    x = (uint16_t)(rd16(m, r->a[0] + 6u) + rd16(m, a6 + 0x62u)); /* 0x0CEFDA, 0x0CEFDE */
    r->d[1] = set_word(r->d[1], x);
    y = (uint16_t)(rd16(m, r->a[0] + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0CEFE2, 0x0CEFE6 */
    r->d[2] = set_word(r->d[2], y);
    distance = (uint16_t)(rd16(m, a6 + 6u) - x);     /* 0x0CEFEA, 0x0CEFEE */
    if (distance & 0x8000u)                         /* 0x0CEFF0 bpl, 0x0CEFF2 neg.w */
        distance = (uint16_t)(0u - distance);
    r->d[0] = set_word(r->d[0], distance);
    if ((int16_t)distance > 10)                     /* 0x0CEFF4 cmpi.w, 0x0CEFF8 bgt */
        goto done;

    distance = (uint16_t)(rd16(m, a6 + 0x0Au) - y);  /* 0x0CEFFA, 0x0CEFFE */
    if (distance & 0x8000u)                         /* 0x0CF000 bpl, 0x0CF002 neg.w */
        distance = (uint16_t)(0u - distance);
    r->d[0] = set_word(r->d[0], distance);
    if ((int16_t)distance <= 10) {                   /* 0x0CF004 cmpi.w, 0x0CF008 bgt */
        uint32_t flags = r->a[5] + 0x6F01u;

        wr8(m, flags, (uint8_t)(rd8(m, flags) | 1u)); /* 0x0CF00A bset */
        wr16(m, a6 + 6u, x);                        /* 0x0CF010 move.w */
        wr16(m, a6 + 0x0Au, y);                     /* 0x0CF014 move.w */
        wr32(m, a6 + 0x26u, 0x000CDE20u);            /* 0x0CF018 move.l */
        wr32(m, a6 + 0x2Au, 0x000CDE20u);            /* 0x0CF020 move.l */
        wr16(m, a6 + 0x2Eu, 0u);                    /* 0x0CF028 clr.w */
        wr32(m, a6 + 0x66u, rd32(m, a6 + 0x26u));   /* 0x0CF02C move.l */
    }
done:
    r->a[7] += 4u;                                   /* 0x0CF032 rts */
    return 0;
}

int Bb_0CEF2E(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[0] + 0x6Cu);               /* 0x0CEF2E moveq, 0x0CEF30 move.b */
    push_long(m, r, 0x000CEF3Au);                    /* 0x0CEF34 jsr via table 0x0CEF3E */
    switch (r->d[0]) {
    case 0u:                                        /* ROM 0x0CEFA6: return immediately. */
        r->a[7] += 4u;                               /* 0x0CEFA6 rts */
        break;
    case 1u:
        prepare(m, r);
        break;
    case 2u:
        if (approach_parent(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                                    /* 0x0CEF3A nop, 0x0CEF3C rts */
    return 0;
}
