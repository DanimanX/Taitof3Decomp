/* ROM 0x043DF4: dispatch a special bubble tick by the state byte at A6+0x2B. */
#include "bb_auto.h"

static int floating_transition(const f3mem_t *m, f3regs_t *r)
{
    uint32_t bubble = r->a[6];
    uint32_t globals = r->a[5];

    if (rd8(m, bubble + 3u) & 0x20u) {                        /* 0x043EB2-0x043EB8 */
        wr8(m, globals + 0x1FEu, rd8(m, globals + 0x1FEu) - 1u); /* 0x043ECE */
        wr16(m, globals + 0x35Au, rd16(m, globals + 0x35Au) - 1u); /* 0x043ED2 */
        wr8(m, bubble, 0u);                                   /* 0x043ED6 */
    } else {
        push_long(m, r, 0x043EC0u);                            /* 0x043EBC */
        if (Bb_04322E(m, r) < 0)
            return -1;
        push_long(m, r, bubble);                               /* 0x043EC0 */
        push_long(m, r, 0x043EC6u);                            /* 0x043EC2 */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                        /* 0x043EC6 */
    }
    r->a[7] += 4u;                                            /* 0x043EDA / 0x043ECA -> 0x043FCE */
    return 0;
}

/* ROM 0x042694: dispatch the burst effect, forwarding the player word. */
static int spawn_effect(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];
    uint16_t command = rd16(m, sp + 4u);                       /* 0x04269C */
    uint32_t descriptor = 0x0426DEu + (int32_t)(int16_t)command * 8; /* 0x0426A0 */
    int result;

    push_movem(m, r, 0x471Fu);                                 /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                                /* 0x042698 */
    r->d[0] = set_word(r->d[0], command);                      /* 0x04269C */
    r->a[1] = rd32(m, descriptor);                             /* 0x0426A4 */
    r->a[0] = descriptor + 4u;                                 /* 0x0426A4 */
    r->d[1] = rd32(m, sp + 14u);                               /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);                               /* 0x0426AA */
    r->a[2] = sp + 20u;                                       /* 0x0426AE-0x0426BC: one extra word */
    push_word(m, r, rd16(m, r->a[2]));                         /* 0x0426C0 */
    r->d[3] = set_word(r->d[3], 0xFFFFu);                      /* 0x0426B6-0x0426C4 */
    r->d[4] = set_word(r->d[4], 20u);                          /* 0x0426B2 / 0x0426C2 */
    push_long(m, r, r->a[6]);                                  /* 0x0426C8 */
    push_long(m, r, r->a[1]);                                  /* 0x0426CA */
    push_long(m, r, r->d[1]);                                  /* 0x0426CC */
    push_long(m, r, r->d[2]);                                  /* 0x0426CE */
    push_word(m, r, command);                                 /* 0x0426D0 */
    push_long(m, r, 0x0426D6u);                                /* 0x0426D2 */
    switch (rd32(m, descriptor + 4u)) {                        /* 0x0426D2 */
    case 0x0B1138u: result = Bb_0B1138(m, r); break;
    case 0x0B168Cu: result = Bb_0B168C(m, r); break;
    case 0x0B1BE8u: result = Bb_0B1BE8(m, r); break;
    case 0x0B1234u: result = Bb_0B1234(m, r); break;
    case 0x0B1FC6u: result = Bb_0B1FC6(m, r); break;
    case 0x0B2276u: result = Bb_0B2276(m, r); break;
    default: return -1;
    }
    if (result < 0)
        return -1;
    for (unsigned i = 0; i < 5; ++i)                           /* 0x0426D6-0x0426D8 */
        r->d[i] = saved.d[i];
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;                                        /* 0x0426DC */
    return 0;
}

static int burst_tick(const f3mem_t *m, f3regs_t *r)
{
    uint32_t bubble = r->a[6];

    push_long(m, r, bubble);                                   /* 0x043F88 */
    push_long(m, r, 0x043F8Eu);                                /* 0x043F8A */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                            /* 0x043F8E */
    if (rd8(m, bubble + 2u) & 0x80u) {                        /* 0x043F92-0x043F98 */
        uint32_t globals = r->a[5];
        int32_t index = (int16_t)r->d[7] * 2;

        r->d[0] = rd8(m, bubble + 0x15u);                     /* 0x043F9A-0x043F9C */
        push_word(m, r, (uint16_t)r->d[0]);                    /* 0x043FA0 */
        push_word(m, r, 1u);                                  /* 0x043FA2 */
        push_long(m, r, rd32(m, bubble + 6u));                /* 0x043FA6 */
        push_long(m, r, rd32(m, bubble + 0xAu));               /* 0x043FAA */
        push_long(m, r, bubble);                              /* 0x043FAE */
        r->d[0] = rd16(m, globals + 0x3D2u + index);           /* 0x043FB0 */
        push_word(m, r, rd16(m, 0x043FD0u + (int32_t)(int16_t)r->d[0] * 2)); /* 0x043FB6 */
        push_long(m, r, 0x043FBEu);                           /* 0x043FBA */
        if (spawn_effect(m, r) < 0)
            return -1;
        r->a[7] += 18u;                                       /* 0x043FBE */
        wr8(m, bubble, rd8(m, bubble) & 0x7Fu);                /* 0x043FC2 */
        wr8(m, globals + 0x1FEu, rd8(m, globals + 0x1FEu) - 1u); /* 0x043FC6 */
        wr16(m, globals + 0x35Au, rd16(m, globals + 0x35Au) - 1u); /* 0x043FCA */
    }
    r->a[7] += 4u;                                            /* 0x043FCE */
    return 0;
}

int Bb_043DF4(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[6] + 0x2Bu);                        /* 0x043DF4-0x043DF6 */
    switch (rd32(m, 0x043E00u + r->d[0] * 4u)) {              /* 0x043DFA */
    case 0x043E1Cu:
        return Bb_043E1C(m, r);
    case 0x043EB2u:
        return floating_transition(m, r);
    case 0x043EDCu:
        return Bb_043EDC(m, r);
    case 0x043F5Eu:
        return Bb_043F5E(m, r);
    case 0x043F88u:
        return burst_tick(m, r);
    default:
        return -1;
    }
}
