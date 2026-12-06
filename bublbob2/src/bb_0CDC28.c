/* ROM 0x0CDC28: if +0x66 is non-zero, latch Y into +0x64 and switch callback *A4 to 0x0CDC7A; otherwise tail-call 0x0CD96E.
 * Fixed (stack compare): D0 = dir / D1 = vy in the 0x01C16C helper (the callee saved the stale D0). */
#include "bb_auto.h"

/* ROM 0x01C1A6: install vertical speed, set airborne mode and initialize takeoff height/direction. */
static int h_01C1A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_d0 = r->d[0], saved_a6 = r->a[6];
    uint32_t enemy = rd32(m, sp + 10u);

    r->a[7] -= 8u;                             /* 0x01C1A6 */
    wr32(m, sp - 8u, saved_d0);
    wr32(m, sp - 4u, saved_a6);
    r->a[6] = enemy;                           /* 0x01C1AA */
    wr8(m, enemy + 1u, rd8(m, enemy + 1u) | 0x20u); /* 0x01C1AE */
    wr32(m, enemy + 0x40u, rd32(m, sp + 4u));  /* 0x01C1B4 */
    r->a[7] -= 6u;                             /* 0x01C1BA-0x01C1BC */
    wr32(m, r->a[7] + 2u, enemy);
    wr16(m, r->a[7], 2u);
    push_long(m, r, 0x0001C1C4u);              /* 0x01C1C0 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x01C1C4 */
    wr16(m, enemy + 0x48u, rd16(m, enemy + 0x0Au)); /* 0x01C1C8 */
    uint16_t dir = rd16(m, sp + 8u);           /* 0x01C1CE */
    wr8(m, enemy + 0x52u, (uint8_t)dir);       /* 0x01C1D2 */
    wr8(m, enemy + 0x53u, (uint8_t)dir);       /* 0x01C1D6 */
    wr16(m, enemy + 0x56u, 0u);                /* 0x01C1DA */
    r->d[0] = saved_d0;                        /* 0x01C1E0 */
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                         /* 0x01C1E4 */
    return 0;
}

/* ROM 0x01C16C: launch enemy SP+6 with vertical speed from 0x01BDAC[+0x4C] and direction SP+4, then set mode 2. */
static int h_01C16C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv0 = r->d[0], sv1 = r->d[1], sva6 = r->a[6];
    uint32_t enemy = rd32(m, sp + 6u);
    uint16_t dir = rd16(m, sp + 4u);

    r->a[7] -= 12u;                            /* 0x01C16C */
    wr32(m, sp - 12u, sv0);
    wr32(m, sp - 8u, sv1);
    wr32(m, sp - 4u, sva6);
    r->a[6] = enemy;                           /* 0x01C170 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | dir;   /* 0x01C174 move.w $10(a7),d0 */
    int16_t sc = (int16_t)rd16(m, enemy + 0x4Cu); /* 0x01C178 */
    uint32_t vy = rd32(m, 0x0001BDACu + (uint32_t)(int32_t)sc * 4u); /* 0x01C17C */
    r->d[1] = vy;                              /* 0x01C17C move.l ...,d1 */
    r->a[7] -= 10u;                            /* 0x01C184-0x01C188 */
    wr32(m, r->a[7] + 6u, enemy);
    wr16(m, r->a[7] + 4u, dir);
    wr32(m, r->a[7], vy);
    push_long(m, r, 0x0001C18Eu);              /* 0x01C18A */
    if (h_01C1A6(m, r) < 0)
        return -1;
    r->a[7] += 10u;                            /* 0x01C18E */
    r->a[7] -= 6u;                             /* 0x01C192-0x01C194 */
    wr32(m, r->a[7] + 2u, enemy);
    wr16(m, r->a[7], 2u);
    push_long(m, r, 0x0001C19Cu);              /* 0x01C198 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x01C19C */
    r->d[0] = sv0;                             /* 0x01C1A0 */
    r->d[1] = sv1;
    r->a[6] = sva6;
    r->a[7] = sp + 4u;                         /* 0x01C1A4 */
    return 0;
}

/* ROM 0x0CDD3A: launch a vertical jump when +0x6D is 0 and +0x71 is set. */
static int h_0CDD3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x6Du) == 0u && rd8(m, a6 + 0x71u) != 0u) { /* 0x0CDD3A-0x0CDD44 */
        uint16_t dir = rd8(m, a6 + 0x68u) ? 0xFFFFu : 1u; /* 0x0CDD48-0x0CDD54 */

        push_long(m, r, a6);                   /* 0x0CDD46 */
        push_word(m, r, dir);                  /* 0x0CDD4E/0x0CDD54 */
        push_long(m, r, 0x000CDD5Eu);          /* 0x0CDD58 */
        if (h_01C16C(m, r) < 0)
            return -1;
        r->a[7] += 6u;                         /* 0x0CDD5E */
        wr8(m, a6 + 0x71u, 0u);                /* 0x0CDD62 */
    }
    r->a[7] += 4u;                             /* 0x0CDD66 rts */
    return 0;
}

/* ROM 0x0CDCBC: decrement attack timer +0x62 and arm shot state +0x6D. */
static void h_0CDCBC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x6Du) == 0u && rd8(m, a6 + 0x69u) == 0u) { /* 0x0CDCBC-0x0CDCC6 */
        uint16_t t = (uint16_t)(rd16(m, a6 + 0x62u) - 1u);

        wr16(m, a6 + 0x62u, t);                /* 0x0CDCC8 */
        if (t & 0x8000u) {                     /* 0x0CDCCC */
            uint16_t d0 = (uint16_t)(rd16(m, a6 + 0x78u) << 1); /* 0x0CDCCE-0x0CDCD2 */

            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            wr16(m, a6 + 0x62u, d0);           /* 0x0CDCD4 */
            if (!(rd8(m, a6 + 2u) & 0x80u)) {  /* 0x0CDCD8-0x0CDCDE */
                wr8(m, a6 + 0x6Du, 1u);        /* 0x0CDCE0 */
                wr32(m, a6 + 0x2Au, 0x000CD718u); /* 0x0CDCE6 */
                wr16(m, a6 + 0x2Eu, 0u);       /* 0x0CDCEE */
            }
        }
    }
    r->a[7] += 4u;                             /* 0x0CDCF2 rts */
}

/* ROM 0x042694: dispatch shot 0x0D to Bb_0C3A0E. */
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
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0xFFFFu;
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

/* ROM 0x0CDCF4: fire shot 0x0D and switch to walk action 1 when +0x6D and bit 7 of +0x2 are set. */
static int h_0CDCF4(const f3mem_t *m, f3regs_t *r)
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

/* ROM 0x0CD96E: run jump trigger (0x0CDD3A), attack timer (0x0CDCBC), and shot trigger (0x0CDCF4). */
static int h_0CD96E(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000CD972u);              /* 0x0CD96E */
    if (h_0CDD3A(m, r) < 0)
        return -1;
    push_long(m, r, 0x000CD976u);              /* 0x0CD972 */
    h_0CDCBC(m, r);
    push_long(m, r, 0x000CD97Au);              /* 0x0CD976 */
    if (h_0CDCF4(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0CD97A rts */
    return 0;
}

int Bb_0CDC28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x66u) == 0u)              /* 0x0CDC28-0x0CDC2C */
        return h_0CD96E(m, r);                 /* 0x0CDC6E bra.w 0x0CD96E */
    wr16(m, a6 + 0x64u, rd16(m, a6 + 0x0Au));  /* 0x0CDC2E */
    wr32(m, r->a[4], 0x000CDC7Au);             /* 0x0CDC34 -> 0x0CDC72 */
    r->a[7] += 4u;                             /* 0x0CDC78 rts */
    return 0;
}
