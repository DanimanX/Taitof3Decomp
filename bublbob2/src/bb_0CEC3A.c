/* ROM 0x0CEC3A: if +3(A6) bit 1 set, play sound 0x47, enter defeat state 0x0CE590, spawn effect 0x29, clear boss sub-sprites/hazards, and award bonus item via 0x0A9F54.
 * Fixed (stack check): write movem saves in h_0C97C8 (d0/a0) and h_0A9F54 (d0-d3/a1-a3), plus 0x0CEC58/0x0A9FC2 stack word check. */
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
    if (fn == 0x000C5018u) {
        if (Bb_0C5018(m, r) < 0)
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

/* ROM 0x0D18DC: clear 21 longs of boss sub-sprite VRAM at 0x610108. */
static void h_0D18DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00610108u;                 /* 0x0D18DC */
    int i;

    for (i = 0x14; i >= 0; i--) {              /* 0x0D18E2-0x0D18E8 */
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->a[7] += 4u;                             /* 0x0D18EC rts */
}

/* ROM 0x0C97C8: mark active hazards at A5-0x43B8 for removal. */
static void h_0C97C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x43B8u;           /* 0x0C97CC */
    int i;

    push_movem(m, r, 0x0101u);                 /* 0x0C97C8 movem.l d0/a0,-(a7) */
    for (i = 3; i >= 0; i--) {                 /* 0x0C97D0-0x0C97EE */
        if (rd8(m, a0) & 0x80u) {
            wr8(m, a0 + 0x36u, 0u);            /* 0x0C97DA */
            wr8(m, a0 + 0x31u, 1u);            /* 0x0C97DE */
            wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) | 0x80u)); /* 0x0C97E4 */
        }
        a0 += 0x40u;                           /* 0x0C97EA */
    }
    r->a[7] += 8u;                             /* 0x0C97F2 movem.l (a7)+,d0/a0 */
    r->a[7] += 4u;                             /* 0x0C97F6 rts */
}

/* ROM 0x005FE6: add points at SP+4 (long) to player SP+8 (word) and update high score. */
static void h_005FE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv0 = r->d[0], sv1 = r->d[1];

    wr32(m, sp - 8u, sv0);                     /* 0x005FE6 movem.l d0-d1,-(a7) */
    wr32(m, sp - 4u, sv1);
    r->a[7] = sp - 8u;

    if (rd8(m, a5 - 0x326Bu) == 2u) {          /* 0x005FEA-0x005FF0 */
        uint16_t d0 = rd16(m, sp + 8u);        /* 0x005FF2 */
        int32_t idx4 = (int32_t)(int16_t)d0 * 4;
        int32_t idx2 = (int32_t)(int16_t)d0 * 2;
        uint32_t d1 = rd32(m, (uint32_t)(a5 + 0x0230u + idx4)) + rd32(m, sp + 4u); /* 0x005FF6-0x005FFC */
        if ((int32_t)d1 < 0x05F5E0FF)          /* 0x006000-0x006006 cmpi.l #$5f5e0ff,d1 ; bmi */
            ;
        else
            d1 = 0x05F5E0FFu;                  /* 0x006008 */
        wr32(m, (uint32_t)(a5 + 0x0230u + idx4), d1); /* 0x00600E */
        if ((int32_t)d1 >= (int32_t)rd32(m, a5 + 0x0220u)) { /* 0x006014-0x006018 */
            if (d1 == rd32(m, a5 + 0x0220u)) { /* 0x00601A */
                uint16_t d2 = rd16(m, (uint32_t)(a5 + 0x0242u + idx2)); /* 0x00601C */
                r->d[2] = set_word(r->d[2], d2);
                if ((int16_t)(d2 - rd16(m, a5 + 0x0240u)) < 0) /* 0x006022-0x006026 */
                    goto done;
            }
            wr32(m, a5 + 0x0220u, d1);         /* 0x006028 */
            wr16(m, a5 + 0x0240u, rd16(m, (uint32_t)(a5 + 0x0242u + idx2))); /* 0x00602C */
        }
    }
done:
    r->d[0] = sv0;                             /* 0x006034 movem.l (a7)+,d0-d1 */
    r->d[1] = sv1;
    r->a[7] = sp + 4u;                         /* 0x006038 rts */
}

/* ROM 0x0A9F54: spawn score/chain bonus sparkle at (y=SP+4, x=SP+6, idx=SP+8, player=SP+0xA). */
static int h_0A9F54(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint16_t d1 = rd16(m, sp + 4u);            /* 0x0A9F58 */
    uint16_t d0 = rd16(m, sp + 6u);            /* 0x0A9F5C */
    uint16_t d2 = rd16(m, sp + 8u);            /* 0x0A9F60 */
    uint16_t d3 = rd16(m, sp + 10u);           /* 0x0A9F64 */
    uint32_t a2 = 0u, a1, a3;
    uint32_t score;

    push_movem(m, r, 0x0E0Fu);                 /* 0x0A9F54 movem.l d0-d3/a1-a3,-(a7) */
    r->d[1] = set_word(r->d[1], d1);
    r->d[0] = set_word(r->d[0], d0);
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);

    push_word(m, r, 0x00ECu);                  /* 0x0A9F68 */
    push_word(m, r, d0);                       /* 0x0A9F6C */
    push_word(m, r, d1);                       /* 0x0A9F6E */
    push_long(m, r, 0x000A9F76u);              /* 0x0A9F70 jsr 0x0AFC24 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0A9F76 */
    a3 = r->a[3];
    if (r->sr & 1u)                            /* 0x0A9F7A bcs $a9ffe */
        goto give_score;

    a2 = (rd8(m, a5 + 0x6A60u) == 0u) ? 0x000AA03Cu : 0x000AA09Cu; /* 0x0A9F7E-0x0A9F8A */
    if ((int16_t)d2 > 0x0017)                  /* 0x0A9F8E-0x0A9F92 */
        d2 = 0x000Fu;                          /* 0x0A9F94 */
    if ((int16_t)d2 > 0x000F) {                /* 0x0A9F98-0x0A9F9C */
        uint16_t s = rd16(m, (uint32_t)(0x000AA024u + (int32_t)(int16_t)d3 * 2)); /* 0x0A9FA8 */
        int play = 1;
        r->d[0] = set_word(r->d[0], s);
        if (rd8(m, a5 - 0x7E62u) == 0u && rd8(m, a5 + 0x021Cu) != 0u && rd8(m, a5 - 0x326Bu) != 2u) {
            push_word(m, r, s);                /* 0x0A9FC2 */
            r->a[7] += 2u;                     /* 0x0A9FC8 */
            play = (s == 0x008Bu);
        }
        if (play) {
            wr16(m, a5 - 0x32B4u, s);          /* 0x0A9FCE */
            push_word(m, r, s);                /* 0x0A9FD2 */
            push_long(m, r, 0x000A9FDAu);      /* 0x0A9FD4 jsr 0x0F42E6 */
            if (Bb_0F42E6(m, r) < 0)
                return -1;
            r->a[7] += 2u;                     /* 0x0A9FDA */
        }
    }
    wr16(m, a3 + 4u, rd16(m, (uint32_t)(a2 + (int32_t)(int16_t)d2 * 4))); /* 0x0A9FDC */
    a1 = a5 - 0x36B8u + ((uint32_t)d3 << 7);   /* 0x0A9FE2-0x0A9FEC */
    d0 = (uint16_t)(rd16(m, a1 + 0x6Eu) + rd16(m, a1 + 0x66u)); /* 0x0A9FEE-0x0A9FF2 */
    wr8(m, a3 + 0x0Eu, rd8(m, (uint32_t)(0x000A9EA4u + (int16_t)d0))); /* 0x0A9FF6 */

give_score:
    score = rd16(m, (uint32_t)(a2 + (int32_t)(int16_t)d2 * 4 + 2)); /* 0x0A9FFE-0x0AA000 */
    if (score == 0xFFFFu)                      /* 0x0AA004 */
        score = 0x000186A0u;                   /* 0x0AA00A */
    r->d[0] = (score == 0x000186A0u) ? score : set_word(r->d[0], (uint16_t)score);
    push_word(m, r, d3);                       /* 0x0AA010 */
    push_long(m, r, score);                    /* 0x0AA012 */
    push_long(m, r, 0x000AA01Au);              /* 0x0AA014 jsr 0x005FE6 */
    h_005FE6(m, r);
    r->a[7] += 6u;                             /* 0x0AA01A */

    for (int i = 0; i < 4; i++)                /* 0x0AA01E movem.l (a7)+,d0-d3/a1-a3 */
        r->d[i] = saved.d[i];
    for (int i = 1; i < 4; i++)
        r->a[i] = saved.a[i];
    r->a[7] = sp + 4u;                         /* 0x0AA022 rts */
    return 0;
}

int Bb_0CEC3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t d1, d0;

    if (!(rd8(m, a6 + 3u) & 2u)) {             /* 0x0CEC3A-0x0CEC40 */
        r->a[7] += 4u;
        return 0;
    }

    /* 0x0CEC44-0x0CEC64: 0x0047 != 0x008B, so sound only plays on the bypass branch. */
    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x021Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) {
        wr16(m, a5 - 0x32B4u, 0x0047u);        /* 0x0CEC66 */
        push_word(m, r, 0x0047u);              /* 0x0CEC6C */
        push_long(m, r, 0x000CEC76u);          /* 0x0CEC70 jsr 0x0F42E6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                         /* 0x0CEC76 */
    } else {
        push_word(m, r, 0x0047u);              /* 0x0CEC58 */
        r->a[7] += 2u;                         /* 0x0CEC60 */
    }

    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u)); /* 0x0CEC78 */
    wr8(m, a5 + 0x6ED8u, 1u);                  /* 0x0CEC7E */
    wr32(m, r->a[4], 0x000CE590u);             /* 0x0CEC84 */
    wr8(m, a6 + 0x6Cu, 0u);                    /* 0x0CEC8A */

    push_word(m, r, 0u);                       /* 0x0CEC8E */
    push_long(m, r, rd32(m, a6 + 6u));         /* 0x0CEC92 */
    push_long(m, r, rd32(m, a6 + 0x0Au));      /* 0x0CEC96 */
    push_long(m, r, a6);                       /* 0x0CEC9A */
    push_word(m, r, 0x0029u);                  /* 0x0CEC9C */
    push_long(m, r, 0x000CECA6u);              /* 0x0CECA0 jsr 0x042694 */
    if (h_042694(m, r) < 0)
        return -1;
    r->a[7] += 0x10u;                          /* 0x0CECA6 */

    push_long(m, r, 0x000CECB0u);              /* 0x0CECAA jsr 0x0D18DC */
    h_0D18DC(m, r);
    push_long(m, r, 0x000CECB6u);              /* 0x0CECB0 jsr 0x0C97C8 */
    h_0C97C8(m, r);

    wr8(m, a5 + 0x6EFFu, 0u);                  /* 0x0CECB6 */
    d1 = rd16(m, a5 + 0x00F6u);                /* 0x0CECBA-0x0CECBE */
    d1 = rd16(m, (uint32_t)(0x000CECF2u + (int32_t)(int16_t)d1 * 2)); /* 0x0CECC2 */
    d1 = (uint16_t)(d1 + 0x000Fu);             /* 0x0CECCA */
    r->d[1] = (uint32_t)d1;
    r->d[0] = 0u;                              /* 0x0CECBC */

    if (rd16(m, a5 + 0x01E0u) != 0u) {         /* 0x0CECCE-0x0CECD2 */
        d0 = (uint16_t)(rd16(m, a5 + 0x01E0u) - 1u); /* 0x0CECD4-0x0CECD8 */
        r->d[0] = (uint32_t)d0;
        push_word(m, r, d0);                   /* 0x0CECDA */
        push_word(m, r, d1);                   /* 0x0CECDC */
        push_word(m, r, rd16(m, a6 + 6u));      /* 0x0CECDE */
        push_word(m, r, rd16(m, a6 + 0x0Au));  /* 0x0CECE2 */
        push_long(m, r, 0x000CECECu);          /* 0x0CECE6 jsr 0x0A9F54 */
        if (h_0A9F54(m, r) < 0)
            return -1;
        r->a[7] += 8u;                         /* 0x0CECEC */
    }
    r->a[7] += 4u;                             /* 0x0CECF0 rts */
    return 0;
}
