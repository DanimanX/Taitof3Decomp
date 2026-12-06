/* ROM 0x0B099A: grant the round-dependent bonus at A6's position when
 * A5+0x1E0 selects a recipient.
 * Fixed (round 3): d0 = the points value before the 0x005FE6 call, so the
 * d0 saved in 0x005FE6's movem frame is the score (0x9C40/0xC8). */
#include "bb_auto.h"

/* ROM 0x005FE6: add points and update the high score and its tie-break. */
static void add_score(const f3mem_t *m, f3regs_t *r)
{
    uint32_t base = r->a[5], sp = r->a[7];
    push_movem(m, r, 0x0003u);                        /* 0x005FE6 */
    if (rd8(m, base - 0x326Bu) == 2u) {               /* 0x005FEA-0x005FF0 */
        int32_t player = (int16_t)rd16(m, sp + 8u);    /* 0x005FF2 */
        uint32_t score_addr = base + 0x230u + (uint32_t)(4 * player);
        uint32_t score = rd32(m, score_addr) + rd32(m, sp + 4u); /* 0x005FF6-0x005FFC */
        if (!((score - 99999999u) & 0x80000000u))     /* 0x006000-0x006008 */
            score = 99999999u;
        wr32(m, score_addr, score);                  /* 0x00600E */
        uint32_t diff = score - rd32(m, base + 0x220u); /* 0x006014 */
        if (!(diff & 0x80000000u)) {                 /* 0x006018 */
            uint16_t tie = rd16(m, base + 0x242u + (uint32_t)(2 * player));
            if (diff == 0u)                           /* 0x00601A-0x006026 */
                r->d[2] = set_word(r->d[2], tie);
            if (diff != 0u || !((uint16_t)(tie - rd16(m, base + 0x240u)) & 0x8000u)) {
                wr32(m, base + 0x220u, score);        /* 0x006028 */
                wr16(m, base + 0x240u, tie);          /* 0x00602C */
            }
        }
    }
    r->a[7] = sp + 4u;                               /* 0x006034-0x006038 */
}

/* ROM 0x0A9F54: allocate a score sparkle, choose its graphic and sound,
 * and add the corresponding bonus. */
static int award_bonus(const f3mem_t *m, f3regs_t *r)
{
    uint32_t base = r->a[5], sp = r->a[7];
    uint32_t d[4] = {r->d[0], r->d[1], r->d[2], r->d[3]};
    uint32_t a[3] = {r->a[1], r->a[2], r->a[3]};
    push_movem(m, r, 0x0E0Fu);                       /* 0x0A9F54 */
    r->d[1] = set_word(r->d[1], rd16(m, sp + 4u));    /* 0x0A9F58 */
    r->d[0] = set_word(r->d[0], rd16(m, sp + 6u));    /* 0x0A9F5C */
    r->d[2] = set_word(r->d[2], rd16(m, sp + 8u));    /* 0x0A9F60 */
    r->d[3] = set_word(r->d[3], rd16(m, sp + 10u));   /* 0x0A9F64 */
    int32_t kind = (int16_t)r->d[2];
    uint16_t player = (uint16_t)r->d[3];
    push_word(m, r, 0xECu);                           /* 0x0A9F68 */
    push_word(m, r, (uint16_t)r->d[0]);               /* 0x0A9F6C */
    push_word(m, r, (uint16_t)r->d[1]);               /* 0x0A9F6E */
    push_long(m, r, 0x0A9F76u);                      /* 0x0A9F70 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                   /* 0x0A9F76 */
    if (!(r->sr & 1u)) {                             /* 0x0A9F7A */
        r->a[2] = rd8(m, base + 0x6A60u) == 0u ? 0x0AA03Cu : 0x0AA09Cu; /* 0x0A9F7E-0x0A9F8A */
        if (kind > 0x17)                             /* 0x0A9F8E-0x0A9F94 */
            kind = 0xF;
        if (kind > 0xF) {                            /* 0x0A9F98-0x0A9F9C */
            uint16_t sound = rd16(m, 0x0AA024u + (uint32_t)((int16_t)player * 2)); /* 0x0A9F9E-0x0A9FAC */
            r->d[0] = set_word(r->d[0], sound);
            r->d[2] = set_word(r->d[2], (uint16_t)kind);
            if (rd8(m, base - 0x7E62u) != 0u || rd8(m, base + 0x21Cu) == 0u ||
                rd8(m, base - 0x326Bu) == 2u || sound == 0x8Bu) { /* 0x0A9FAE-0x0A9FCC */
                wr16(m, base - 0x32B4u, sound);       /* 0x0A9FCE */
                push_word(m, r, sound);               /* 0x0A9FD2 */
                push_long(m, r, 0x0A9FDAu);          /* 0x0A9FD4 */
                if (Bb_0F42E6(m, r) < 0)
                    return -1;
                r->a[7] += 2u;                       /* 0x0A9FDA */
            }
        }
        uint32_t obj = r->a[3];
        wr16(m, obj + 4u, rd16(m, r->a[2] + (uint32_t)(4 * kind))); /* 0x0A9FDC */
        uint32_t actor = base - 0x36B8u + 0x80u * player; /* 0x0A9FE2-0x0A9FEC */
        uint16_t color = (uint16_t)(rd16(m, actor + 0x6Eu) + rd16(m, actor + 0x66u));
        wr8(m, obj + 0xEu, rd8(m, 0x0A9EA4u + (uint32_t)(int32_t)(int16_t)color)); /* 0x0A9FEE-0x0A9FF6 */
    }
    uint32_t points = rd16(m, r->a[2] + 2u + (uint32_t)(4 * kind)); /* 0x0A9FFE-0x0AA000 */
    if (points == 0xFFFFu)                           /* 0x0AA004-0x0AA00A */
        points = 100000u;
    r->d[0] = points;                                /* 0x0AA000 clr.l d0 ; move.w (a2,d2),d0 */
    push_word(m, r, player);                         /* 0x0AA010 move.w d3,-(a7) */
    push_long(m, r, points);                         /* 0x0AA012 */
    push_long(m, r, 0x0AA01Au);                      /* 0x0AA014 */
    add_score(m, r);
    for (unsigned i = 0; i < 4u; ++i)
        r->d[i] = d[i];                              /* 0x0AA01E */
    for (unsigned i = 0; i < 3u; ++i)
        r->a[1u + i] = a[i];
    r->a[7] = sp + 4u;                               /* 0x0AA01A-0x0AA022 */
    return 0;
}

int Bb_0B099A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t base = r->a[5], sp = r->a[7], d0 = r->d[0];
    push_long(m, r, d0);                             /* 0x0B099A */
    uint16_t recipient = rd16(m, base + 0x1E0u);      /* 0x0B099C */
    if (recipient != 0u) {                           /* 0x0B09A0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(recipient - 1u)); /* 0x0B09A2-0x0B09A6 */
        push_word(m, r, (uint16_t)r->d[0]);           /* 0x0B09A8 */
        uint16_t round = rd16(m, base + 0xF6u) & 0x1Fu; /* 0x0B09AA-0x0B09AE */
        r->d[0] = set_word(r->d[0], round);
        push_word(m, r, rd16(m, 0x0B09CEu + 2u * round)); /* 0x0B09B2 */
        push_word(m, r, rd16(m, r->a[6] + 6u));       /* 0x0B09B8 */
        push_word(m, r, rd16(m, r->a[6] + 0xAu));     /* 0x0B09BC */
        push_long(m, r, 0x0B09C6u);                  /* 0x0B09C0 */
        if (award_bonus(m, r) < 0)
            return -1;
        r->a[7] += 8u;                               /* 0x0B09C6 */
    }
    r->d[0] = d0;                                    /* 0x0B09CA */
    r->a[7] = sp + 4u;                               /* 0x0B09CC */
    return 0;
}
