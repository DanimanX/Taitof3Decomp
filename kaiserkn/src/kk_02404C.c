/* ROM 0x02404C: Initialize the companion and run its opening animation task. */

/*
 * Capture each entry/resume with:
 * seg.py cap 02404C <PC> N=8 MAXF=80 STATES=P_s11_22000 EXIT=000A86,0241DC
 *     F3_INJECT=<PC> F3_INJECT_AT=000276 F3_INJECT_ABORT=1 F3_NOIRQ=1
 *
 * 02404C:
 *   F3_INJECT_REGS=SP=41FFE0,A0=41FFFE|4133D8
 *   F3_POKE32=41FFE0=413A8C,413AB8=4133CC
 *   F3_POKE8=4133D8=00 F3_POKEA0B=0=01
 * 0240B4:
 *   F3_INJECT_REGS=A2=413A8C,A3=4133CC,A0=41FFFE|413427
 *   F3_POKE16=413426=0000,413A90=0100,413A98=0100,4133D8=0000,4133D0=0080,41FFE0=0000,41FFE4=0040
 *   F3_POKE32=413438=41FFE0 F3_POKEA0B=0=14
 * 024748:
 *   F3_COND=sp==41FFD0
 *   F3_INJECT_REGS=SP=41FFD0,A2=413A8C,A3=4133CC,A4=24A4E,A0=41FFFE|41342F
 *   F3_POKE32=41FFD0=00010002,41FFD4=41000000
 *   F3_POKE16=41342E=0000,413A94=0010,413AA2=0241,413AEE=0001,413AF0=0000
 *   F3_POKE8=4113A9=00 F3_POKEA0B=0=0A
 * 02476E:
 *   F3_COND=sp==41FFD0
 *   F3_INJECT_REGS=SP=41FFD0,A2=413A8C,A3=4133CC,A4=24BCA,A0=41FFFE|413AF1,D7=0
 *   F3_POKE32=41FFD0=00010002,41FFD4=44D60002,41FFD8=41BE0000
 *   F3_POKE16=413AA2=0241,413AF0=0001
 *   F3_POKE8=4113A9=00 F3_POKEA0B=0=02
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

/* ROM 0x024688: Advance the animation and integrate the object's velocities to the next yield. */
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
        r->a[4] += rd32(m, r->a[4] + 0x0Cu) ? 0x1Au : 0x10u;          /* 0x0246A2–0x0246B2 */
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

int Kk_02404C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t caller;
    uint16_t count;
    uint16_t x;
    switch (r->pc) {
    case 0x024100u:
    case 0x024130u:
    case 0x02415Eu:
    case 0x024186u:
    case 0x0244D6u: caller = r->pc; goto returned;
    case 0x02418Eu: goto L_02418E;                                    /* from the state restart in Kk_0241DC */
    case 0x0241BEu: goto L_0241BE;
    case 0x02404Cu: break;
    case 0x0240B4u: goto L_0240B4;
    case 0x024748u: goto L_024748;
    case 0x02476Eu: goto L_02476E;
    default: return -1;
    }

    a2 = r->a[2] = rd32(m, r->a[7]);                                  /* 0x02404C */
    r->a[7] += 4u;
    wr16(m, a2 + 0x14u, 0x1Eu);                                       /* 0x02404E */
    wr8(m, a2 + 1u, 0);                                               /* 0x024054 */
    a3 = r->a[3] = rd32(m, a2 + 0x2Cu);                               /* 0x024058 */
    wr16(m, a2 + 0x0Cu, rd16(m, a3 + 0x0Cu));                         /* 0x02405C */
    wr16(m, a2 + 4u, rd16(m, a3 + 4u));                               /* 0x024062 */
    r->d[0] = set_word(r->d[0], 0x20u);                               /* 0x024068 */
    if (!(rd8(m, a2 + 0x0Cu) & 1u))                                   /* 0x02406C, 0x024072 */
        r->d[0] = set_word(r->d[0], (uint16_t)(0u - r->d[0]));        /* 0x024074 */
    wr16(m, a2 + 4u, (uint16_t)(rd16(m, a2 + 4u) + r->d[0]));         /* 0x024076 */
    wr32(m, a2 + 8u, rd32(m, a3 + 8u));                               /* 0x02407A */
    r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x14u));                 /* 0x024080 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 6u));            /* 0x024084 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] * 2u));            /* 0x024086 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x14u));         /* 0x024088 */
    wr16(m, a2 + 0x12u, (uint16_t)r->d[0]);                           /* 0x02408C */
    wr16(m, a2 + 0x16u, 0x241u);                                      /* 0x024090 */
    wr16(m, a2 + 0x58u, 0);                                           /* 0x024096 */
    wr16(m, a2 + 0x5Au, 0);                                           /* 0x02409A */
    wr16(m, a2 + 0x62u, 0);                                           /* 0x02409E */
    wr8(m, a2 + 0x66u, 0);                                            /* 0x0240A2 */
    wr16(m, a2 + 0x4Cu, 0xFFF8u);                                     /* 0x0240A6 */
    return yield_frame(m, r, 0x0240B4u);                              /* 0x0240AC, 0x0240B0 */

L_0240B4:
    r->a[7] += 2u;                                                    /* 0x0240B4 */
    if (rd16(m, a3 + 0x5Au) != 0x14u) goto L_02418E;                  /* 0x0240B6, 0x0240BC */
    r->a[4] = 0x024A4Eu;                                              /* 0x0240C0 */
    wr16(m, a2 + 4u, rd16(m, a3 + 4u));                               /* 0x0240C4 */
    wr32(m, a2 + 0x34u, 0);                                           /* 0x0240CA */
    wr32(m, a2 + 0x38u, 0);                                           /* 0x0240CE */
    wr32(m, a2 + 0x3Cu, 0);                                           /* 0x0240D2 */
    wr32(m, a2 + 0x40u, 0);                                           /* 0x0240D6 */
    wr16(m, a2 + 0x62u, 0);                                           /* 0x0240DA */
    wr16(m, a2 + 0x10u, 0x0Fu);                                       /* 0x0240DE */
    wr16(m, a2 + 0x0Cu, rd16(m, a3 + 0x0Cu));                         /* 0x0240E4 */
    r->d[0] = set_word(r->d[0], 0x18u);                               /* 0x0240EA */
    if (rd8(m, a2 + 0x0Cu) & 1u)                                      /* 0x0240EE, 0x0240F4 */
        r->d[0] = set_word(r->d[0], (uint16_t)(0u - r->d[0]));        /* 0x0240F6 */
    wr16(m, a2 + 4u, (uint16_t)(rd16(m, a2 + 4u) + r->d[0]));         /* 0x0240F8 */
L_0240FC:
    return animate(m, r, 0x024100u);                                  /* 0x0240FC */

L_024100:
    if ((int16_t)rd16(m, a3 + 0x62u) < 10) goto L_0240FC;             /* 0x024100, 0x024106 */
    r->a[4] = 0x02500Eu;                                              /* 0x024108 */
    wr16(m, a2 + 8u, (uint16_t)(rd16(m, a2 + 8u) + 1u));              /* 0x02410C */
    wr32(m, a2 + 0x3Cu, 0x30000u);                                    /* 0x024110 */
    wr32(m, a2 + 0x40u, 0xFFFFF000u);                                 /* 0x024118 */
    wr16(m, a2 + 0x62u, 0);                                           /* 0x024120 */
L_024124:
    if ((int16_t)rd16(m, a2 + 8u) < 0x28)                             /* 0x024124, 0x02412A */
        return animate(m, r, 0x024130u);                              /* 0x02412C */
    r->a[4] = 0x025044u;                                              /* 0x024132 */
    wr32(m, a2 + 8u, rd32(m, a3 + 8u));                               /* 0x024136 */
    wr32(m, a2 + 8u, rd32(m, a2 + 8u) + 0x280000u);                   /* 0x02413C */
    wr32(m, a2 + 0x3Cu, 0);                                           /* 0x024144 */
    wr32(m, a2 + 0x40u, 0);                                           /* 0x024148 */
    wr16(m, a2 + 0x10u, 9u);                                          /* 0x02414C */
    wr16(m, a2 + 0x62u, 0);                                           /* 0x024152 */
    r->d[7] = set_word(r->d[7], 0x45u);                               /* 0x024156 */
L_02415A:
    return animate(m, r, 0x02415Eu);                                  /* 0x02415A */
L_02415E:
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));            /* 0x02415E */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_02415A;
    r->a[4] = 0x02508Au;                                              /* 0x024162 */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                 /* 0x024166 */
    wr16(m, a2 + 0x10u, 0x0Fu);                                       /* 0x02416E */
    wr16(m, a2 + 0x62u, 0);                                           /* 0x024174 */
L_024178:
    r->d[0] = rd32(m, a3 + 8u);                                       /* 0x024178 */
    if ((int32_t)r->d[0] > (int32_t)rd32(m, a2 + 8u))                 /* 0x02417C, 0x024180 */
        return animate(m, r, 0x024186u);                              /* 0x024182 */
    wr32(m, a2 + 8u, rd32(m, a3 + 8u));                               /* 0x024188 */

L_02418E:
    r->d[0] = set_word(r->d[0], rd16(m, a3 + 4u));                    /* 0x02418E */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] -                  /* 0x024192 */
                         rd16(m, rd32(m, a3 + 0x6Cu) + 4u)));
    x = rd16(m, a3 + 4u);                                             /* 0x02419C, 0x0241AC */
    if ((int16_t)r->d[0] >= 0) {                                      /* 0x02419A */
        r->d[0] = set_word(r->d[0], (uint16_t)(x + 0x20u));           /* 0x0241A0 */
        if ((int16_t)r->d[0] > (int16_t)rd16(m, a2 + 4u))             /* 0x0241A4, 0x0241A8 */
            goto L_0241BE;
        goto L_0241BA;                                                /* 0x0241AA bra.b $241ba */
    } else {
        r->d[0] = set_word(r->d[0], (uint16_t)(x - 0x20u));           /* 0x0241B0 */
        if ((int16_t)r->d[0] < (int16_t)rd16(m, a2 + 4u))             /* 0x0241B4, 0x0241B8 */
            goto L_0241BE;
    }

    /* ROM 0x02449E: Turn toward the parent when the facing words differ. */
L_0241BA:
    push_long(m, r, 0x0241BEu);                                       /* 0x0241BA */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x0Cu));                 /* 0x02449E */
    r->d[1] = set_word(r->d[1], rd16(m, a3 + 0x0Cu));                 /* 0x0244A2 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] ^ r->d[1]));       /* 0x0244A6 */
    if (!(uint16_t)r->d[0]) goto L_0244E0;                            /* 0x0244A8 */
    r->a[4] = 0x024BCAu;                                              /* 0x0244AA, 0x0244B8 */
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
    caller = rd32(m, r->a[7]);                                        /* 0x0244E0 rts */
    r->a[7] += 4u;
    if (caller != 0x0241BEu) { r->pc = caller; return 0; }            /* called from 0x024282 or 0x024388 (Kk_0241DC) */
L_0241BE:
    r->a[4] = 0x024A4Eu;                                              /* 0x0241BE */
    wr32(m, a2 + 0x34u, 0);                                           /* 0x0241C2 */
    wr32(m, a2 + 0x38u, 0);                                           /* 0x0241C6 */
    wr32(m, a2 + 0x3Cu, 0);                                           /* 0x0241CA */
    wr32(m, a2 + 0x40u, 0);                                           /* 0x0241CE */
    wr16(m, a2 + 0x62u, 0);                                           /* 0x0241D2 */
    wr16(m, a2 + 0x10u, 0x0Fu);                                       /* 0x0241D6 */
    r->pc = 0x0241DCu;
    return 0;

L_024748:
    r->a[7] += 2u;                                                    /* 0x024748 */
    count = rd16(m, a2 + 0x64u);                                      /* 0x02474A */
    if (count) {                                                      /* 0x02474E */
        r->d[0] = set_word(r->d[0],                                   /* 0x024750 */
                         rd16(m, rd32(m, a3 + 0x6Cu) + 0x64u));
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
    caller = rd32(m, r->a[7]);                                        /* 0x02477E */
    r->a[7] += 4u;
returned:
    switch (caller) {
    case 0x024100u: goto L_024100;
    case 0x024130u: goto L_024124;                                    /* 0x024130 */
    case 0x02415Eu: goto L_02415E;
    case 0x024186u: goto L_024178;                                    /* 0x024186 */
    case 0x0244D6u: goto L_0244D6;
    default: r->pc = caller; return 0;                                /* back to another task loop, such as Kk_0241DC */
    }
}
