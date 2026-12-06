/* ROM 0x0CD1B0: boss defeat trigger (when +3(A6) bit 1 is set); switches *(A4)
 * to 0xCC7AC, sets A5+0x6ED8=1 and +1(A6) bit 7, plays SFX 0x47, spawns two
 * explosion bursts via 0x042694 (0x21, 0x29), clears boss GFX area 0x610108
 * (0x0D18DC), triggers enemy clear 0x0C97C8, and awards round bonus via 0x0A9F54
 * if A5+0x1E0 != 0.
 * Fixed (stack check): added movem saves/pops in h_005FE6 and h_0C97C8, updated
 * D3/D4/A2 in h_042694 and D0/A1/A2 in h_0A9F54, and wrote muted sound check word. */
#include "bb_auto.h"

/* ROM 0x005FE6: add long SP+4 to player SP+8 score A5+0x230+4p during play. */
static void h_005FE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv0 = r->d[0], sv1 = r->d[1];
    uint32_t p, d1;
    uint16_t d2;

    push_movem(m, r, 0x0003u);                 /* 0x005FE6 movem.l d0-d1,-(a7) */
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
    r->a[7] += 8u;                             /* 0x006034 movem.l (a7)+,d0-d1 */
    r->a[7] += 4u;                             /* 0x006038 rts */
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
        r->a[2] = a2;
        if ((int16_t)d2 > 0x17)                /* 0x0A9F8E-0x0A9F92 */
            d2 = 0x000Fu;                      /* 0x0A9F94 */
        r->d[2] = set_word(r->d[2], d2);
        if ((int16_t)d2 > 0x0F) {              /* 0x0A9F98-0x0A9F9C */
            uint16_t sfx = rd16(m, 0x000AA024u + (uint32_t)(int16_t)d3 * 2u); /* 0x0A9FA8 */

            r->d[0] = set_word(r->d[0], sfx);
            if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x021Cu) == 0u ||
                rd8(m, a5 - 0x326Bu) == 2u) { /* 0x0A9FAE-0x0A9FC0 */
                wr16(m, a5 - 0x32B4u, sfx);    /* 0x0A9FCE */
                push_word(m, r, sfx);          /* 0x0A9FD2 */
                push_long(m, r, 0x000A9FDAu);  /* 0x0A9FD4 jsr 0x0F42E6 */
                if (Bb_0F42E6(m, r) < 0)
                    return -1;
                r->a[7] += 2u;                 /* 0x0A9FDA */
            } else {
                wr16(m, r->a[7] - 2u, sfx);    /* 0x0A9FC2 move.w d0,-(a7) ; cmpi.w #$8b,(a7) */
                if (sfx == 0x008Bu) {
                    wr16(m, a5 - 0x32B4u, sfx);
                    push_word(m, r, sfx);
                    push_long(m, r, 0x000A9FDAu);
                    if (Bb_0F42E6(m, r) < 0)
                        return -1;
                    r->a[7] += 2u;
                }
            }
        }
        wr16(m, a3 + 4u, rd16(m, a2 + (uint32_t)(int16_t)d2 * 4u)); /* 0x0A9FDC */
        a1 = (a5 - 0x36B8u) + ((uint32_t)d3 << 7); /* 0x0A9FE2-0x0A9FEC */
        off = (uint16_t)(rd16(m, a1 + 0x6Eu) + rd16(m, a1 + 0x66u)); /* 0x0A9FEE-0x0A9FF2 */
        r->a[1] = a1;
        r->d[0] = (uint32_t)off;
        wr8(m, a3 + 0x0Eu, rd8(m, 0x000A9EA4u + (uint32_t)(int16_t)off)); /* 0x0A9FF6 */
    } else {
        a2 = r->a[2];
    }
    pts = (uint32_t)rd16(m, a2 + 2u + (uint32_t)(int16_t)d2 * 4u); /* 0x0A9FFE-0x0AA000 */
    if (pts == 0xFFFFu)                        /* 0x0AA004-0x0AA008 */
        pts = 0x000186A0u;                     /* 0x0AA00A */
    r->d[0] = pts;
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

/* ROM 0x042694: dispatch effect constructors 0x21 (Bb_0C4B7E) and 0x29 (Bb_0C5018). */
static int h_042694(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d[5] = { r->d[0], r->d[1], r->d[2], r->d[3], r->d[4] };
    uint32_t sv_a[4] = { r->a[0], r->a[1], r->a[2], r->a[6] };
    uint16_t d0 = rd16(m, sp + 4u), d3;
    uint32_t a6 = rd32(m, sp + 6u);
    uint32_t d2 = rd32(m, sp + 0x0Au);
    uint32_t d1 = rd32(m, sp + 0x0Eu);
    uint32_t a0 = 0x000426DEu + (uint32_t)d0 * 8u;
    uint32_t a1 = rd32(m, a0);
    uint32_t target = rd32(m, a0 + 4u);
    uint32_t extra_a2 = sp + 0x12u;
    uint16_t d4 = 0x0012u;
    int i;

    r->a[7] -= 36u;
    for (i = 0; i < 5; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv_d[i]);
    for (i = 0; i < 4; i++)
        wr32(m, r->a[7] + 20u + (uint32_t)i * 4u, sv_a[i]);

    d3 = rd16(m, extra_a2);
    extra_a2 += 2u;
    if (d3 > 0u) {
        uint16_t cnt = (uint16_t)(d3 - 1u);
        uint32_t src = extra_a2 + (uint32_t)cnt * 2u + 2u;
        for (;;) {
            src -= 2u;
            r->a[7] -= 2u; wr16(m, r->a[7], rd16(m, src));
            d4 = (uint16_t)(d4 + 2u);
            if (cnt-- == 0u)
                break;
        }
        r->d[3] = set_word(r->d[3], cnt);
    } else {
        r->d[3] = set_word(r->d[3], 0xFFFFu);
    }
    r->d[4] = set_word(r->d[4], d4);
    r->a[2] = extra_a2;
    r->a[6] = a6;
    r->a[0] = a0 + 4u;
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;
    r->d[2] = d2;
    push_long(m, r, a6);
    push_long(m, r, a1);
    push_long(m, r, d1);
    push_long(m, r, d2);
    push_word(m, r, d0);
    push_long(m, r, 0x000426D6u);
    if (target == 0x000C4B7Eu) {
        if (Bb_0C4B7E(m, r) < 0)
            return -1;
    } else if (target == 0x000C5018u) {
        if (Bb_0C5018(m, r) < 0)
            return -1;
    } else {
        return -1;
    }
    r->a[7] += (uint32_t)d4;
    for (i = 0; i < 5; i++)
        r->d[i] = sv_d[i];
    r->a[0] = sv_a[0];
    r->a[1] = sv_a[1];
    r->a[2] = sv_a[2];
    r->a[6] = sv_a[3];
    r->a[7] += 36u;
    r->a[7] += 4u;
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
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0];
    uint32_t a0 = r->a[5] - 0x43B8u;           /* 0x0C97CC */
    uint16_t d0 = 3u;                          /* 0x0C97D0 */

    push_movem(m, r, 0x0101u);                 /* 0x0C97C8 movem.l d0/a0,-(a7) */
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
    r->d[0] = sv_d0;
    r->a[0] = sv_a0;
    r->a[7] += 8u;                             /* 0x0C97F2 movem.l (a7)+,d0/a0 */
    r->a[7] += 4u;                             /* 0x0C97F6 rts */
}

int Bb_0CD1B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a6 = r->a[6];
    uint16_t idx, val, pmask;

    if (!(rd8(m, a6 + 3u) & 0x02u)) {          /* 0x0CD1B0-0x0CD1B6 */
        r->a[7] += 4u;                         /* 0x0CD292 rts */
        return 0;
    }
    wr32(m, a4, 0x000CC7ACu);                  /* 0x0CD1BA */
    wr8(m, a5 + 0x6ED8u, 1u);                  /* 0x0CD1C0 */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u)); /* 0x0CD1C6 */

    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x021Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u) {          /* 0x0CD1CC-0x0CD1DE */
        wr16(m, a5 - 0x32B4u, 0x0047u);        /* 0x0CD1EE */
        push_word(m, r, 0x0047u);              /* 0x0CD1F4 */
        push_long(m, r, 0x000CD1FEu);          /* 0x0CD1F8 jsr 0x0F42E6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                         /* 0x0CD1FE */
    } else {
        wr16(m, r->a[7] - 2u, 0x0047u);        /* 0x0CD1E0 move.w #$47,-(a7) ; cmpi.w #$8b,(a7) */
    }

    push_word(m, r, 0u);                       /* 0x0CD200 */
    push_long(m, r, rd32(m, a6 + 6u));         /* 0x0CD204 */
    push_long(m, r, rd32(m, a6 + 0x0Au));      /* 0x0CD208 */
    push_long(m, r, a6);                       /* 0x0CD20C */
    push_word(m, r, 0x0021u);                  /* 0x0CD20E */
    push_long(m, r, 0x000CD218u);              /* 0x0CD212 jsr 0x042694 */
    if (h_042694(m, r) < 0)
        return -1;
    r->a[7] += 0x10u;                          /* 0x0CD218 */

    push_word(m, r, 0u);                       /* 0x0CD21C */
    push_long(m, r, rd32(m, a6 + 6u));         /* 0x0CD220 */
    push_long(m, r, rd32(m, a6 + 0x0Au));      /* 0x0CD224 */
    push_long(m, r, a6);                       /* 0x0CD228 */
    push_word(m, r, 0x0029u);                  /* 0x0CD22A */
    push_long(m, r, 0x000CD234u);              /* 0x0CD22E jsr 0x042694 */
    if (h_042694(m, r) < 0)
        return -1;
    r->a[7] += 0x10u;                          /* 0x0CD234 */

    wr32(m, a6 + 0x26u, 0x000CC308u);          /* 0x0CD238 */
    wr32(m, a6 + 0x2Au, 0x000CC308u);          /* 0x0CD240 */
    wr16(m, a6 + 0x2Eu, 0u);                   /* 0x0CD248 */
    wr8(m, a6 + 0x70u, 0u);                    /* 0x0CD24C */

    push_long(m, r, 0x000CD256u);              /* 0x0CD250 jsr 0x0D18DC */
    h_0D18DC(m, r);
    push_long(m, r, 0x000CD25Cu);              /* 0x0CD256 jsr 0x0C97C8 */
    h_0C97C8(m, r);

    idx = rd16(m, a5 + 0x00F6u);               /* 0x0CD260 */
    val = (uint16_t)(rd16(m, 0x000CD294u + (uint32_t)(int16_t)idx * 2u) + 0x000Fu); /* 0x0CD264-0x0CD26C */
    r->d[0] = (uint32_t)val;
    r->d[1] = 0u;                              /* 0x0CD25E */
    pmask = rd16(m, a5 + 0x01E0u);             /* 0x0CD270 */
    if (pmask != 0u) {                         /* 0x0CD274 */
        uint16_t p = (uint16_t)(pmask - 1u);   /* 0x0CD276-0x0CD27A */

        r->d[1] = (uint32_t)p;
        push_word(m, r, p);                    /* 0x0CD27C */
        push_word(m, r, val);                  /* 0x0CD27E */
        push_word(m, r, rd16(m, a6 + 6u));     /* 0x0CD280 */
        push_word(m, r, rd16(m, a6 + 0x0Au));  /* 0x0CD284 */
        push_long(m, r, 0x000CD28Eu);          /* 0x0CD288 jsr 0x0A9F54 */
        if (h_0A9F54(m, r) < 0)
            return -1;
        r->a[7] += 8u;                         /* 0x0CD28E */
    }
    r->a[7] += 4u;                             /* 0x0CD292 rts */
    return 0;
}
