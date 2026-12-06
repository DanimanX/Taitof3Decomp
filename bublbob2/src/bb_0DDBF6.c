/* ROM 0x0DDBF6: trigger the boss defeat, clear graphics and helpers, and award the round bonus. 
 * Fixed: 0x005FE6 movem.l d0-d1 save and d0 = points before the push.
 */
#include "bb_auto.h"

/* ROM 0x005FE6: add long SP+4 to player SP+8 score A5+0x230+4p during play. */
static void h_005FE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv0 = r->d[0], sv1 = r->d[1];
    uint32_t p, d1;
    uint16_t d2;

    wr32(m, sp - 8u, sv0);                     /* 0x005FE6 movem.l d0-d1,-(a7) */
    wr32(m, sp - 4u, sv1);
    if (rd8(m, a5 - 0x326Bu) != 2u)            /* 0x005FEA */
        goto out;
    p = (uint32_t)(int32_t)(int16_t)rd16(m, sp + 8u); /* 0x005FF2 */
    d1 = rd32(m, a5 + 0x230u + p * 4u) + rd32(m, sp + 4u); /* 0x005FF6-0x005FFC */
    if (!((d1 - 0x05F5E0FFu) & 0x80000000u))   /* 0x006000 */
        d1 = 0x05F5E0FFu;
    wr32(m, a5 + 0x230u + p * 4u, d1);         /* 0x00600E */
    if ((d1 - rd32(m, a5 + 0x220u)) & 0x80000000u) /* 0x006014 */
        goto out;
    if (d1 == rd32(m, a5 + 0x220u)) {          /* 0x00601A */
        d2 = rd16(m, a5 + 0x242u + p * 2u);    /* 0x00601C */
        r->d[2] = set_word(r->d[2], d2);
        if ((uint16_t)(d2 - rd16(m, a5 + 0x240u)) & 0x8000u) /* 0x006022 */
            goto out;
    }
    wr32(m, a5 + 0x220u, d1);                  /* 0x006028 */
    wr16(m, a5 + 0x240u, rd16(m, a5 + 0x242u + p * 2u)); /* 0x00602C */
out:
    r->d[0] = sv0;
    r->d[1] = sv1;
    r->a[7] += 4u;                             /* 0x006034 movem.l (a7)+,d0-d1 ; rts */
}

/* ROM 0x0A9F54: spawn score/chain sparkle at (x, y) and award player points. */
static int h_0A9F54(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv[7] = {
        r->d[0], r->d[1], r->d[2], r->d[3], r->a[1], r->a[2], r->a[3]
    };
    uint16_t d1 = rd16(m, sp + 4u);            /* 0x0A9F58 y */
    uint16_t d0 = rd16(m, sp + 6u);            /* 0x0A9F5C x */
    uint16_t d2 = rd16(m, sp + 8u);            /* 0x0A9F60 idx */
    uint16_t d3 = rd16(m, sp + 0x0Au);         /* 0x0A9F64 player */
    uint32_t a2, pts;

    r->a[7] = sp - 28u;                        /* 0x0A9F54 movem.l d0-d3/a1-a3,-(a7) */
    for (int i = 0; i < 7; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv[i]);

    push_word(m, r, 0x00ECu);                  /* 0x0A9F68 */
    push_word(m, r, d0);                       /* 0x0A9F6C */
    push_word(m, r, d1);                       /* 0x0A9F6E */
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);
    push_long(m, r, 0x000A9F76u);              /* 0x0A9F70 jsr 0x0AFC24 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0A9F76 */
    if (!(r->sr & 1u)) {                       /* 0x0A9F7A bcs $a9ffe */
        uint32_t a3 = r->a[3];
        uint32_t a1;
        uint16_t off;

        a2 = (rd8(m, a5 + 0x6A60u) == 0u) ? 0x000AA03Cu : 0x000AA09Cu; /* 0x0A9F7E-0x0A9F8A */
        if ((int16_t)d2 > 0x17)                /* 0x0A9F8E-0x0A9F92 */
            d2 = 0x000Fu;                      /* 0x0A9F94 */
        if ((int16_t)d2 > 0x0F) {              /* 0x0A9F98-0x0A9F9C */
            uint16_t sfx = rd16(m, 0x000AA024u + (uint32_t)(int16_t)d3 * 2u); /* 0x0A9FA8 */

            if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x021Cu) == 0u ||
                rd8(m, a5 - 0x326Bu) == 2u || sfx == 0x008Bu) { /* 0x0A9FAE-0x0A9FCC */
                wr16(m, a5 - 0x32B4u, sfx);    /* 0x0A9FCE */
                push_word(m, r, sfx);          /* 0x0A9FD2 */
                push_long(m, r, 0x000A9FDAu);  /* 0x0A9FD4 jsr 0x0F42E6 */
                if (Bb_0F42E6(m, r) < 0)
                    return -1;
                r->a[7] += 2u;                 /* 0x0A9FDA */
            }
        }
        wr16(m, a3 + 4u, rd16(m, a2 + (uint32_t)(int16_t)d2 * 4u)); /* 0x0A9FDC */
        a1 = (a5 - 0x36B8u) + ((uint32_t)d3 << 7); /* 0x0A9FE2-0x0A9FEC */
        off = (uint16_t)(rd16(m, a1 + 0x6Eu) + rd16(m, a1 + 0x66u)); /* 0x0A9FEE-0x0A9FF2 */
        wr8(m, a3 + 0x0Eu, rd8(m, 0x000A9EA4u + (uint32_t)(int16_t)off)); /* 0x0A9FF6 */
    } else {
        a2 = r->a[2];
    }
    pts = (uint32_t)rd16(m, a2 + 2u + (uint32_t)(int16_t)d2 * 4u); /* 0x0A9FFE-0x0AA000 */
    if (pts == 0xFFFFu)                        /* 0x0AA004-0x0AA008 */
        pts = 0x000186A0u;                     /* 0x0AA00A */
    r->d[0] = set_word(r->d[0], (uint16_t)pts); /* 0x0A9FFE-0x0AA00A */
    push_word(m, r, d3);                       /* 0x0AA010 */
    push_long(m, r, pts);                      /* 0x0AA012 */
    push_long(m, r, 0x000AA01Au);              /* 0x0AA014 jsr 0x005FE6 */
    h_005FE6(m, r);
    r->a[7] += 6u;                             /* 0x0AA01A */

    r->d[0] = sv[0];                           /* 0x0AA01E movem.l (a7)+ */
    r->d[1] = sv[1];
    r->d[2] = sv[2];
    r->d[3] = sv[3];
    r->a[1] = sv[4];
    r->a[2] = sv[5];
    r->a[3] = sv[6];
    r->a[7] = sp + 4u;                         /* 0x0AA022 rts */
    return 0;
}

/* ROM 0x042694: dispatch an effect descriptor with zero extra argument words. */
static int dispatch_effect(const f3mem_t *m, f3regs_t *r,
                           uint16_t effect_id, uint32_t x, uint32_t y,
                           uint32_t caller_return, int (*effect)(const f3mem_t *, f3regs_t *))
{
    uint32_t sp = r->a[7];
    uint32_t boss = r->a[6];
    uint32_t saved_d[] = {r->d[0], r->d[1], r->d[2], r->d[3], r->d[4]};
    uint32_t saved_a[] = {r->a[0], r->a[1], r->a[2], r->a[6]};
    uint32_t descriptor = 0x0426DEu + 8u * effect_id; /* 0x0426A0 */

    /* Caller arguments: extra count, x, y, parent, ID. */
    push_word(m, r, 0u);
    push_long(m, r, x);
    push_long(m, r, y);
    push_long(m, r, boss);
    push_word(m, r, effect_id);
    push_long(m, r, caller_return);
    push_movem(m, r, 0x471Fu); /* 0x042694 */
    r->a[6] = boss; /* 0x042698 */
    r->d[0] = set_word(r->d[0], effect_id); /* 0x04269C */
    r->a[1] = rd32(m, descriptor); /* 0x0426A4 */
    r->a[0] = descriptor + 4u;
    r->d[1] = x; /* 0x0426A6 */
    r->d[2] = y; /* 0x0426AA */
    r->a[2] = r->a[7] + 0x38u; /* 0x0426AE, 0x0426B6 */
    r->d[4] = set_word(r->d[4], 0x12u); /* 0x0426B2 */
    r->d[3] = set_word(r->d[3], 0xFFFFu); /* 0x0426B6–0x0426BA */
    push_long(m, r, boss); /* 0x0426C8 */
    push_long(m, r, r->a[1]); /* 0x0426CA */
    push_long(m, r, x); /* 0x0426CC */
    push_long(m, r, y); /* 0x0426CE */
    push_word(m, r, effect_id); /* 0x0426D0 */
    push_long(m, r, 0x0426D6u); /* 0x0426D2 */
    if (effect(m, r) < 0)
        return -1;
    for (unsigned i = 0; i < 5u; ++i) /* 0x0426D6–0x0426D8 */
        r->d[i] = saved_d[i];
    for (unsigned i = 0; i < 3u; ++i)
        r->a[i] = saved_a[i];
    r->a[6] = saved_a[3];
    r->a[7] = sp; /* 0x0426DC and caller argument cleanup */
    return 0;
}

/* ROM 0x0D18DC: clear 21 longs at GFX RAM 0x610108..0x61015B. */
static void h_0D18DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00610108u;                 /* 0x0D18DC */
    uint16_t d0 = 0x0014u;                     /* 0x0D18E2 */

    for (;;) {
        wr32(m, a0, 0u);                       /* 0x0D18E6 */
        a0 += 4u;
        d0 = (uint16_t)(d0 - 1u);              /* 0x0D18E8 dbra */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0);
    r->a[7] += 4u;                             /* 0x0D18EC rts */
}

/* ROM 0x0C97C8: mark active bubbles/helpers in 4-entry pool A5-0x43B8 for clear. */
static void h_0C97C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x43B8u;           /* 0x0C97CC */
    uint16_t d0 = 3u;                          /* 0x0C97D0 */

    for (;;) {
        if (rd8(m, a0) & 0x80u) {              /* 0x0C97D4-0x0C97D8 */
            wr8(m, a0 + 0x36u, 0u);            /* 0x0C97DA */
            wr8(m, a0 + 0x31u, 1u);            /* 0x0C97DE */
            wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) | 0x80u)); /* 0x0C97E4 */
        }
        a0 += 0x40u;                           /* 0x0C97EA */
        d0 = (uint16_t)(d0 - 1u);              /* 0x0C97EE dbra */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                             /* 0x0C97F2-0x0C97F6 */
}

int Bb_0DDBF6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t boss = r->a[6], globals = r->a[5];
    if (!(rd8(m, boss + 3u) & 2u)) /* 0x0DDBF6–0x0DDBFC */
        goto out;

    wr32(m, r->a[4], 0x0DCC6Cu); /* 0x0DDC00 */
    wr8(m, globals + 0x6ED8u, 1u); /* 0x0DDC06 */
    wr8(m, boss + 1u, rd8(m, boss + 1u) | 0x80u); /* 0x0DDC0C */
    if (rd8(m, globals - 0x7E62u) != 0u || /* 0x0DDC12–0x0DDC32 */
        rd8(m, globals + 0x21Cu) == 0u ||
        rd8(m, globals - 0x326Bu) == 2u) {
        wr16(m, globals - 0x32B4u, 0x47u); /* 0x0DDC34 */
        push_word(m, r, 0x47u); /* 0x0DDC3A */
        push_long(m, r, 0x0DDC44u); /* 0x0DDC3E */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u; /* 0x0DDC44 */
    }
    if (dispatch_effect(m, r, 0x29u, rd32(m, boss + 6u), rd32(m, boss + 0xAu),
                        0x0DDC5Eu, Bb_0C5018) < 0) /* 0x0DDC46–0x0DDC5E */
        return -1;
    wr32(m, boss + 0x26u, 0x0DC63Cu); /* 0x0DDC62 */
    wr32(m, boss + 0x2Au, 0x0DC63Cu); /* 0x0DDC6A */
    wr16(m, boss + 0x2Eu, 0u); /* 0x0DDC70 */
    wr8(m, boss + 0x70u, 0u); /* 0x0DDC74 */
    push_long(m, r, 0x0DDC7Eu); /* 0x0DDC78 */
    h_0D18DC(m, r);
    push_long(m, r, 0x0DDC84u); /* 0x0DDC7E */
    h_0C97C8(m, r);
    int16_t round = (int16_t)rd16(m, globals + 0xF6u); /* 0x0DDC84–0x0DDC88 */
    r->d[0] = (uint16_t)(rd16(m, 0x0DDCBCu + (uint32_t)((int32_t)round * 2)) + 0xFu); /* 0x0DDC8C–0x0DDC94 */
    r->d[1] = 0u; /* 0x0DDC86 */
    uint16_t players = rd16(m, globals + 0x1E0u); /* 0x0DDC98 */
    if (players != 0u) { /* 0x0DDC9C */
        r->d[1] = (uint16_t)(players - 1u); /* 0x0DDC9E–0x0DDCA2 */
        push_word(m, r, (uint16_t)r->d[1]); /* 0x0DDCA4 */
        push_word(m, r, (uint16_t)r->d[0]); /* 0x0DDCA6 */
        push_word(m, r, rd16(m, boss + 6u)); /* 0x0DDCA8 */
        push_word(m, r, rd16(m, boss + 0xAu)); /* 0x0DDCAC */
        push_long(m, r, 0x0DDCB6u); /* 0x0DDCB0 */
        if (h_0A9F54(m, r) < 0)
            return -1;
        r->a[7] += 8u; /* 0x0DDCB6 */
    }
out:
    r->a[7] += 4u; /* 0x0DDCBA */
    return 0;
}
