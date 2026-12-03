/* ROM 0x0C219C: initialize enemy slot with palette group 6, timers (0x0C95AA), and mode 1 (0x01BE54). */
#include "bb_auto.h"

/* ROM 0x01BC70: return cached palette slot for group SP+4, or 0 if cache is full. */
static int h_01BC70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint16_t group = rd16(m, sp + 4u);
    uint8_t slot = rd8(m, a5 + 0x32Bu + (uint32_t)(int32_t)(int16_t)group);

    if (slot == 0u) {
        if (((uint8_t)(rd8(m, a5 + 0x32Au) - 8u) & 0x80u) != 0u)
            return -1;                         /* 0x01BCC0 Line-A 0xA01F */
        wr16(m, sp + 4u, 0u);
    } else {
        wr16(m, sp + 4u, slot);
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0C95AA: cycle enemy timer tables into +0x7A and +0x78. */
static void h_0C95AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t i1 = rd8(m, a5 + 0x6EC8u), i2 = rd8(m, a5 + 0x6EC9u);
    uint16_t v;

    if ((int8_t)i1 > 0x14) i1 = 0u;
    if ((int8_t)i2 > 0x14) i2 = 0u;
    v = rd16(m, 0x000C94F4u + 2u * i1);
    if (v & 0x80u) { v = rd16(m, 0x000C94F4u); i1 = 0u; }
    wr16(m, a6 + 0x7Au, v);
    v = rd16(m, 0x000C951Eu + 2u * i2);
    if (v & 0x80u) { v = rd16(m, 0x000C951Eu); i2 = 0u; }
    wr16(m, a6 + 0x78u, v);
    wr8(m, a5 + 0x6EC8u, (uint8_t)(i1 + 1u));
    wr8(m, a5 + 0x6EC9u, (uint8_t)(i2 + 1u));
    r->a[7] += 4u;
}

int Bb_0C219C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], saved_d0 = r->d[0];
    uint16_t slot, seq, t7a;
    uint32_t off;

    push_long(m, r, saved_d0);                 /* 0x0C219C movem.l d0,-(a7) */
    push_long(m, r, 0x000C22ACu);              /* 0x0C21A0 pea $c22ac(pc) */
    push_word(m, r, 6u);                       /* 0x0C21A4 move.w #6,-(a7) */
    push_long(m, r, 0x000C21AEu);              /* 0x0C21A8 jsr $1bc70 */
    if (h_01BC70(m, r) < 0)
        return -1;
    slot = rd16(m, r->a[7]);                   /* 0x0C21AE */
    r->a[7] += 6u;                             /* 0x0C21B0 */
    if (slot == 0u) {                          /* 0x0C21B4-0x0C21B6 */
        wr32(m, a6, 0u);                       /* 0x0C21BA clr.l (a6) */
        goto out;
    }
    wr8(m, a6 + 0x0Eu, (uint8_t)slot);         /* 0x0C21C0 */
    wr8(m, a6 + 0x5Eu, (uint8_t)slot);         /* 0x0C21C4 */
    wr16(m, a6 + 4u, 0x14u);                   /* 0x0C21C8 */
    wr16(m, a6 + 0x10u, 0u);                   /* 0x0C21CE */
    seq = rd16(m, a5 + 0x6E7Au);               /* 0x0C21E6 */
    wr16(m, a6 + 0x12u, (uint16_t)(0x100u + (seq & 0x3Fu))); /* 0x0C21D4, 0x0C21EA-0x0C21EE */
    wr8(m, a6 + 0x0Eu, 0u);                    /* 0x0C21DA */
    wr16(m, a6 + 0x18u, 0x7F81u);              /* 0x0C21E0 */
    wr16(m, a5 + 0x6E7Au, (uint16_t)(seq + 2u)); /* 0x0C21F2 */
    push_long(m, r, 0x000C21FCu);              /* 0x0C21F6 jsr $c95aa */
    h_0C95AA(m, r);
    wr16(m, a6 + 0x76u, 0u);                   /* 0x0C21FC */
    for (off = 0x60u; off <= 0x71u; ++off)
        wr8(m, a6 + off, 0u);                  /* 0x0C2200-0x0C2238 */
    wr8(m, a6 + 0x69u, 0u);                    /* 0x0C223C */
    wr16(m, a6 + 0x64u, 0u);                   /* 0x0C2242 */
    wr8(m, a6 + 0x66u, 0u);                    /* 0x0C2246-0x0C224C */
    wr8(m, a6 + 0x68u, (rd8(m, a6) & 2u) ? 1u : 0u); /* 0x0C2250-0x0C225A */
    wr8(m, a6 + 0x67u, 0x40u);                 /* 0x0C2260 */
    wr8(m, a6 + 0x6Au, 0x10u);                 /* 0x0C2266 */
    wr8(m, a6 + 0x6Bu, 0u);                    /* 0x0C226C */
    wr8(m, a6 + 0x6Cu, 0u);                    /* 0x0C2270 */
    wr8(m, a6 + 0x6Fu, 0u);                    /* 0x0C2274 */
    wr8(m, a6 + 0x70u, 0u);                    /* 0x0C2278 */
    wr16(m, a6 + 0x62u, rd16(m, a6 + 0x78u));  /* 0x0C227C */
    t7a = rd16(m, a6 + 0x7Au);                 /* 0x0C2282 */
    wr16(m, a6 + 0x60u, (uint16_t)(t7a << 2)); /* 0x0C2286-0x0C2288 */
    wr16(m, a6 + 0x72u, (uint16_t)(t7a >> 1)); /* 0x0C228C-0x0C2292 */
    push_long(m, r, a6);                       /* 0x0C2296 */
    push_word(m, r, 1u);                       /* 0x0C2298 */
    push_long(m, r, 0x000C22A2u);              /* 0x0C229C jsr $1be54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0C22A2 */
out:
    r->d[0] = saved_d0;                        /* 0x0C22A6 movem.l (a7)+,d0 */
    r->a[7] += 8u;                             /* +4 movem +4 rts */
    return 0;
}
