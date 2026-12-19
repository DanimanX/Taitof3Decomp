/* ROM 0x02EB04: select the fighter AI's attack or approach, up to the scheduler handoff. */
#include "kk_auto.h"

/* ROM 0x02A8A2: schedule the next AI frame. */
static int yield_frame(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                           /* 0x02A8A2 */
    push_long(m, r, 0x0002A8AAu);                   /* 0x02A8A6 */
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x02AA22: set the requested input and start its frame countdown. */
static int start_input(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);    /* 0x02AA22 */
    r->d[1] = 7u;                                /* 0x02AA26..0x02AA2A */
    push_long(m, r, 0x0002AA32u);                   /* 0x02AA2E */
    return yield_frame(m, r);
}

/* ROM 0x02AAB8: save the attack parameters and start the initial input. */
static int start_attack(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[0]);             /* 0x02AAB8 */
    push_long(m, r, r->d[1]);                      /* 0x02AABA */
    push_long(m, r, r->d[4]);                      /* 0x02AABC */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);   /* 0x02AABE */
    push_long(m, r, 0x0002AAC4u);                   /* 0x02AAC0 */
    return start_input(m, r);
}

/* ROM 0x02ABB0: set approach input and yield while the opponent is still close. */
static int approach(const f3mem_t *m, f3regs_t *r)
{
    /* 0x02ABB0..0x02ABB4: the caller already established distance < target. */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);   /* 0x02ABB8 */
    push_long(m, r, r->d[0]);                      /* 0x02ABBA */
    wr16(m, r->a[2] + 0x58u, 2u);                  /* 0x02ABBC */
    push_long(m, r, 0x0002ABC6u);                   /* 0x02ABC2 */
    return yield_frame(m, r);
}

int Kk_02EB04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t distance = (uint16_t)r->d[2];

    if (rd16(m, r->a[3] + 0x1Au) == 0u) {         /* 0x02EB04..0x02EB08 */
        if (distance < 0x98u) {                    /* 0x02EB0A..0x02EB0E */
            r->d[0] = 0x01000096u;                 /* 0x02EB10 */
            push_long(m, r, 0x0002EB1Cu);           /* 0x02EB16 */
            /* 0x02AC20..0x02AC2C: the unsigned range check excludes negative D2.w. */
            if (distance < 0x96u)
                return approach(m, r);
            if (Kk_02AC20(m, r) < 0)
                return -1;
        }
        wr8(m, a2 + 0x67u, 0xFBu);                 /* 0x02EB1C */
        r->d[0] = distance > 0xC8u ? 0x22u : 0x13u; /* 0x02EB22..0x02EB2A */
        r->d[0] |= 0x50000u;                       /* 0x02EB2C */
        r->d[1] = 0x00900030u;                     /* 0x02EB32 */
        r->d[4] = 0x00740048u;                     /* 0x02EB38 */
        push_long(m, r, 0x0002EB44u);               /* 0x02EB3E */
        return start_attack(m, r);
    }

    if (distance <= 0xC0u) {                        /* 0x02EB5C..0x02EB60 */
        r->d[0] = 0x60022u;                        /* 0x02EB62..0x02EB64 */
        r->d[1] = 0x00900030u;                     /* 0x02EB6A */
        r->d[4] = 0x00740048u;                     /* 0x02EB70 */
        push_long(m, r, 0x0002EB7Cu);               /* 0x02EB76 */
        return start_attack(m, r);
    }

    r->d[0] = 5u;                                 /* 0x02EB80 */
    push_long(m, r, 0x0002EB88u);                   /* 0x02EB82 */
    /* 0x02EB88 (no capture reaches it yet, not counted). */
    return start_input(m, r);
}
