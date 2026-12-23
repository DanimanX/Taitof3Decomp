/* ROM 0x0244AC: when facing the same way as the partner, turn around, playing 6 animation ticks (task segments). */
/*
 * seg.py cap 0244AC all EXIT=000A86,0244E0
 */
#include "kk_auto.h"

static int yield_frame(const f3mem_t *m, f3regs_t *r, uint32_t resume)
{
    push_word(m, r, 1u);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

static int draw_frame(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    push_long(m, r, 0x024724u);                                       /* 0x024720 */
    if (Kk_024780(m, r) != 0) return -1;
    if (rd32(m, a4 + 0x0Cu)) {                                        /* 0x024724, 0x024728 */
        r->a[0] = a4;                                                 /* 0x02472A */
        push_long(m, r, 0x024732u);                                   /* 0x02472C */
        if (Kk_03C5CC(m, r) != 0) return -1;
    }
    if (rd32(m, a4 + 8u)) {                                           /* 0x024732, 0x024736 */
        r->a[0] = a4;                                                 /* 0x024738 */
        push_long(m, r, 0x024740u);                                   /* 0x02473A */
        if (Kk_03C546(m, r) != 0) return -1;
    }
    return yield_frame(m, r, 0x024748u);                              /* 0x024740, 0x024744 */
}

/* ROM 0x024688: advance the animation script and integrate velocities up to the next yield. */
static int animate(const f3mem_t *m, f3regs_t *r, uint32_t caller)
{
    const uint32_t a2 = r->a[2];
    push_long(m, r, caller);

next_tick:
    wr16(m, a2 + 0x62u, (uint16_t)(rd16(m, a2 + 0x62u) + 1u));        /* 0x024688 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                 /* 0x02468C */
    for (;;) {
        r->d[1] = set_word(r->d[1], rd16(m, r->a[4]));                /* 0x024690 */
        if ((int16_t)r->d[1] < 0) {                                   /* 0x024692 */
            r->a[4] = rd32(m, r->a[4] + 2u);                          /* 0x024694 */
            wr16(m, a2 + 0x62u, 0);                                   /* 0x024698 */
            goto next_tick;                                           /* 0x02469C */
        }
        if ((int16_t)r->d[0] <= (int16_t)r->d[1]) break;              /* 0x02469E, 0x0246A0 */
        r->a[4] += rd32(m, r->a[4] + 0x0Cu) ? 0x1Au : 0x10u;          /* 0x0246A2..0x0246B2 */
    }

    r->d[1] = rd32(m, a2 + 0x34u);                                    /* 0x0246B4 */
    wr32(m, a2 + 4u, rd32(m, a2 + 4u) + r->d[1]);                     /* 0x0246B8 */
    r->d[1] = rd32(m, a2 + 0x38u);                                    /* 0x0246BC */
    wr32(m, a2 + 0x34u, rd32(m, a2 + 0x34u) + r->d[1]);               /* 0x0246C0 */
    r->d[1] = rd32(m, a2 + 0x3Cu);                                    /* 0x0246C4 */
    uint32_t y = rd32(m, a2 + 8u) + r->d[1];                          /* 0x0246C8 */
    wr32(m, a2 + 8u, (y & 0x80000000u) ? 0 : y);                      /* 0x0246CC, 0x0246CE */
    r->d[1] = rd32(m, a2 + 0x40u);                                    /* 0x0246D2 */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x3Cu) + r->d[1]);               /* 0x0246D6 */
    if (rd16(m, a2 + 0x14u) == 0x1Du &&                               /* 0x0246DA, 0x0246E0 */
        (int16_t)rd16(m, a2 + 0x58u) > 3 &&                           /* 0x0246E2, 0x0246E8 */
        rd8(m, a2 + 1u)) {                                            /* 0x0246EA, 0x0246EE */
        wr16(m, a2 + 0x4Au, rd16(m, a2 + 0x48u));                     /* 0x0246F0 */
        wr16(m, a2 + 0x48u, rd16(m, a2 + 0x46u));                     /* 0x0246F6 */
        wr16(m, a2 + 0x46u, rd16(m, a2 + 0x44u));                     /* 0x0246FC */
        wr16(m, a2 + 0x44u, rd16(m, a2 + 4u));                        /* 0x024702 */
        wr16(m, a2 + 0x2Au, rd16(m, a2 + 0x28u));                     /* 0x024708 */
        wr16(m, a2 + 0x28u, rd16(m, a2 + 0x26u));                     /* 0x02470E */
        wr16(m, a2 + 0x26u, rd16(m, a2 + 0x24u));                     /* 0x024714 */
        wr16(m, a2 + 0x24u, rd16(m, a2 + 8u));                        /* 0x02471A */
    }
    return draw_frame(m, r);
}

static int draw_held_frame(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x024766u);                                       /* 0x024762 */
    if (Kk_024780(m, r) != 0) return -1;
    return yield_frame(m, r, 0x02476Eu);                              /* 0x024766, 0x02476A */
}

int Kk_0244AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t count;

    switch (r->pc) {
    case 0x0244D6u: goto L_0244D6;
    case 0x0244ACu: break;
    case 0x024748u: goto L_024748;
    case 0x02476Eu: goto L_02476E;
    default: return -1;
    }

    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x0Cu));                 /* 0x0244AC */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[3] + 0x0Cu));            /* 0x0244B0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] ^ r->d[1]));       /* 0x0244B4 */
    if ((uint16_t)r->d[0]) goto L_0244E0;                             /* 0x0244B6 */
    r->a[4] = 0x024BCAu;                                              /* 0x0244B8 */
    wr32(m, a2 + 0x34u, 0);                                           /* 0x0244BC */
    wr32(m, a2 + 0x38u, 0);                                           /* 0x0244C0 */
    wr32(m, a2 + 0x3Cu, 0);                                           /* 0x0244C4 */
    wr32(m, a2 + 0x40u, 0);                                           /* 0x0244C8 */
    wr16(m, a2 + 0x62u, 0);                                           /* 0x0244CC */
    r->d[7] = 5u;                                                     /* 0x0244D0 */
L_0244D2:
    return animate(m, r, 0x0244D6u);                                  /* 0x0244D2 */
L_0244D6:
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));            /* 0x0244D6 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0244D2;
    wr16(m, a2 + 0x0Cu, rd16(m, a2 + 0x0Cu) ^ 0x100u);                /* 0x0244DA */
L_0244E0:
    r->pc = rd32(m, r->a[7]);                                      /* 0x0244E0 rts */
    r->a[7] += 4u;
    return 0;

/* Resumes 024748 / 02476E and what follows (gap_0244AC_back). */
L_024748:
    r->a[7] += 2u;                                                    /* 0x024748 */
    count = rd16(m, a2 + 0x64u);                                      /* 0x02474A */
    if (count) {                                                      /* 0x02474E */
        r->d[0] = set_word(r->d[0],                                   /* 0x024750 */
                           rd16(m, rd32(m, r->a[3] + 0x6Cu) + 0x64u));
        if ((int16_t)r->d[0] > (int16_t)count)                        /* 0x024758, 0x02475C */
            wr16(m, a2 + 0x64u, (uint16_t)r->d[0]);                   /* 0x02475E */
        return draw_held_frame(m, r);
    }
    goto L_024776;
L_02476E:
    r->a[7] += 2u;                                                    /* 0x02476E */
    count = (uint16_t)(rd16(m, a2 + 0x64u) - 1u);
    wr16(m, a2 + 0x64u, count);                                       /* 0x024770 */
    if (count) return draw_held_frame(m, r);                          /* 0x024774 */
L_024776:
    if (rd8(m, r->a[5] + 0x13A9u) & 1u) return draw_frame(m, r);      /* 0x024776, 0x02477C */
    r->pc = rd32(m, r->a[7]);                                         /* 0x02477E rts */
    r->a[7] += 4u;
    if (r->pc == 0x0244D6u) goto L_0244D6;
    return 0;                                                         /* another caller of 0x024688 */
}
