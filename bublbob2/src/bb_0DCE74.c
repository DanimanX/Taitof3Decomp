/* ROM 0x0DCE74: launch a spread when no player is in range and the timer expires. */ /* Fixed (stack pass 2): 0x0DDF0A movem.l d1-d5/a0-a1 frame written and popped. */
#include "bb_auto.h"

/* ROM 0x0DDF0A: test the four player slots for a player in the facing direction. */
static void check_players(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t player = r->a[5] - 0x36B8u;              /* 0x0DDF12 */
    uint32_t state = r->a[5] - 0x3280u;               /* 0x0DDF0E */

    /* Whalefix: write the 0x0DDF0A movem.l d1-d5/a0-a1,-(a7) frame. */
    push_movem(m, r, 0x033Eu);                        /* 0x0DDF0A d1-d5/a0-a1 */
    r->d[0] = UINT32_MAX;                             /* 0x0DDF62 */
    for (unsigned i = 0; i < 4; ++i, ++state, player += 0x80u) { /* 0x0DDF16, 0x0DDF56-0x0DDF5E */
        if (rd8(m, state) != 2u)                      /* 0x0DDF18-0x0DDF1C */
            continue;
        uint16_t dx = (uint16_t)(rd16(m, player + 6u) - rd16(m, a6 + 6u));
        if (rd8(m, a6) & 2u)                         /* 0x0DDF1E-0x0DDF32 */
            dx = (uint16_t)(0u - dx);
        if (dx >= 0x78u)                             /* 0x0DDF36-0x0DDF3E */
            continue;
        uint16_t dy = (uint16_t)(rd16(m, a6 + 0xAu) - rd16(m, player + 0xAu));
        if (dy & 0x8000u)                            /* 0x0DDF40-0x0DDF4A */
            dy = (uint16_t)(0u - dy);
        if ((int16_t)dy < 0x78) {                     /* 0x0DDF4C-0x0DDF54 */
            r->d[0] = 0u;
            break;
        }
    }
    r->d[1] = rd32(m, r->a[7] + 0u);                  /* 0x0DDF64 movem.l (a7)+,d1-d5/a0-a1 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->d[4] = rd32(m, r->a[7] + 12u);
    r->d[5] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[1] = rd32(m, r->a[7] + 24u);
    r->a[7] += 28u;
    r->a[7] += 4u;                                   /* 0x0DDF68 rts */
}

/* ROM 0x042694: dispatch effect 0x17, which takes zero extra words. */
static int spawn_spread(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x471Fu);                        /* 0x042694 */
    uint32_t sp = r->a[7];
    r->a[6] = rd32(m, sp + 0x2Au);                    /* 0x042698 */
    r->d[0] = set_word(r->d[0], rd16(m, sp + 0x28u));  /* 0x04269C */
    r->a[0] = 0x0426DEu + (uint16_t)r->d[0] * 8u;     /* 0x0426A0 */
    r->a[1] = rd32(m, r->a[0]);                       /* 0x0426A4 */
    r->a[0] += 4u;
    r->d[1] = rd32(m, sp + 0x32u);                    /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 0x2Eu);                    /* 0x0426AA */
    r->a[2] = sp + 0x38u;                             /* 0x0426AE, 0x0426B6 */
    r->d[4] = set_word(r->d[4], 0x12u);               /* 0x0426B2 */
    r->d[3] = set_word(r->d[3], 0xFFFFu);             /* 0x0426B6-0x0426BA */
    push_long(m, r, r->a[6]);                         /* 0x0426C8 */
    push_long(m, r, r->a[1]);                         /* 0x0426CA */
    push_long(m, r, r->d[1]);                         /* 0x0426CC */
    push_long(m, r, r->d[2]);                         /* 0x0426CE */
    push_word(m, r, (uint16_t)r->d[0]);               /* 0x0426D0 */
    push_long(m, r, 0x0426D6u);                       /* 0x0426D2 */
    if (Bb_0C3EFE(m, r) < 0)
        return -1;
    r->a[7] += 0x12u;                                /* 0x0426D6 */
    for (unsigned i = 0; i < 5; ++i)                   /* 0x0426D8 */
        r->d[i] = rd32(m, sp + i * 4u);
    r->a[0] = rd32(m, sp + 20u);
    r->a[1] = rd32(m, sp + 24u);
    r->a[2] = rd32(m, sp + 28u);
    r->a[6] = rd32(m, sp + 32u);
    r->a[7] += 40u;                                  /* 0x0426D8-0x0426DC */
    return 0;
}

int Bb_0DCE74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    push_long(m, r, 0x0DCE78u);                       /* 0x0DCE74 */
    check_players(m, r);
    if ((uint16_t)r->d[0] != 0u) {                    /* 0x0DCE78-0x0DCE7A */
        uint16_t timer = (uint16_t)(rd16(m, a6 + 0x64u) - 1u);
        wr16(m, a6 + 0x64u, timer);                   /* 0x0DCE7C */
        if (timer & 0x8000u) {                       /* 0x0DCE80 */
            wr16(m, a6 + 0x64u, rd16(m, a6 + 0x78u)); /* 0x0DCE82 */
            wr8(m, r->a[5] + 0x6F2Cu, 0x1Eu);        /* 0x0DCE88 */
            wr8(m, r->a[5] + 0x6EF6u, 0x0Au);        /* 0x0DCE8E */
            wr8(m, a6 + 0x76u, rd8(m, a6 + 0x76u) | 8u); /* 0x0DCE94 */
            push_word(m, r, 0u);                     /* 0x0DCE9A */
            push_long(m, r, rd32(m, a6 + 6u));        /* 0x0DCE9E */
            push_long(m, r, rd32(m, a6 + 0xAu));      /* 0x0DCEA2 */
            push_long(m, r, a6);                     /* 0x0DCEA6 */
            push_word(m, r, 0x17u);                  /* 0x0DCEA8 */
            push_long(m, r, 0x0DCEB2u);              /* 0x0DCEAC */
            if (spawn_spread(m, r) < 0)
                return -1;
            r->a[7] += 0x10u;                        /* 0x0DCEB2 */
        }
    }
    r->a[7] += 4u;                                   /* 0x0DCEB6 */
    return 0;
}
