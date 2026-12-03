/* ROM 0x0B0EA4: update the effect's horizontal movement, event flags,
 * animation and lifetime. */
#include "bb_auto.h"

/* ROM 0x0B05E2: increment an event counter with saturation during play. */
static void increment_event(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[5] - 0x326Bu) == 2u) {           /* 0x0B05E2-0x0B05E8 */
        uint8_t count = rd8(m, r->a[0]);
        wr8(m, r->a[0], (uint8_t)(count + 1u));      /* 0x0B05EA */
        if (count == 0xFFu)                          /* 0x0B05EC */
            wr8(m, r->a[0], 0xFFu);                   /* 0x0B05EE */
    }
    r->a[7] += 4u;                                   /* 0x0B05F0 */
}

int Bb_0B0EA4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6], base = r->a[5];
    uint32_t sp = r->a[7];
    uint8_t events = rd8(m, effect + 3u);

    if (events & 4u) {                               /* 0x0B0EA4-0x0B0EAA */
        wr8(m, effect + 0x2Au, events);               /* 0x0B0EAC */
        r->a[0] = base + 0x6A8Eu;                    /* 0x0B0EB2 */
        push_long(m, r, 0x0B0EBCu);                  /* 0x0B0EB6 */
        increment_event(m, r);
    }
    if (events & 0x10u) {                            /* 0x0B0EBC-0x0B0EC2 */
        /* 0x0B0ED8-0x0B0EE4: the constant 0x7A fails the 0x8B exception. */
        if (rd8(m, base - 0x7E62u) != 0u || rd8(m, base + 0x21Cu) == 0u ||
            rd8(m, base - 0x326Bu) == 2u) {           /* 0x0B0EC4-0x0B0ED6 */
            wr16(m, base - 0x32B4u, 0x7Au);          /* 0x0B0EE6 */
            push_word(m, r, 0x7Au);                  /* 0x0B0EEC */
            push_long(m, r, 0x0B0EF6u);              /* 0x0B0EF0 */
            if (Bb_0F42E6(m, r) < 0)
                return -1;
            r->a[7] += 2u;                           /* 0x0B0EF6 */
        }
        wr8(m, effect + 0x2Au, rd8(m, effect + 3u));  /* 0x0B0EF8 */
        wr8(m, effect + 0x22u, rd8(m, effect + 0x22u) & 0xC7u); /* 0x0B0EFE */
        wr32(m, effect + 0x38u, 0x0B29C4u);          /* 0x0B0F04-0x0B0F0C */
        goto begin_transition;
    }
    if (events & 8u) {                               /* 0x0B0F10-0x0B0F16 */
        wr8(m, effect + 0x2Au, rd8(m, effect + 3u));  /* 0x0B0F18 */
        wr8(m, effect + 0x22u, rd8(m, effect + 0x22u) & 0xF8u); /* 0x0B0F1E */
        wr32(m, effect + 0x38u, 0x0B29B6u);          /* 0x0B0F24-0x0B0F2C */
        goto begin_transition;
    }
    uint16_t ticks = rd16(m, effect + 0x28u);         /* 0x0B0F2E */
    if (ticks & 0x8000u)                             /* 0x0B0F32 */
        goto move_and_check_bounds;
    wr16(m, effect + 0x28u, (uint16_t)(ticks - 1u));   /* 0x0B0F34 */
    if (ticks != 0u)                                 /* 0x0B0F38 */
        goto animate;
    r->d[0] = rd32(m, effect + 0x2Cu);                /* 0x0B0F3C */
    wr32(m, effect + 6u, rd32(m, effect + 6u) + r->d[0]); /* 0x0B0F40 */
    if (rd16(m, base + 0xF6u) == 0x10u) {            /* 0x0B0F44-0x0B0F4A */
        uint16_t round = rd16(m, base + 0x1E2u);     /* 0x0B0F4C */
        r->d[0] = set_word(r->d[0], round);
        if (round == rd16(m, base + 0xF8u)) {        /* 0x0B0F50-0x0B0F54 */
            uint8_t repeats = rd8(m, effect + 0x30u);
            wr8(m, effect + 0x30u, (uint8_t)(repeats - 1u)); /* 0x0B0F62 */
            if (repeats == 0u)                       /* 0x0B0F66 */
                goto deactivate;
            wr32(m, effect + 0x38u, 0x0B299Au);      /* 0x0B0F68 */
            wr16(m, effect + 0x3Eu, 0xFFFFu);         /* 0x0B0F70 */
            wr16(m, effect + 0x3Cu, 0u);             /* 0x0B0F76 */
            goto restart;
        }
    }
    if (rd8(m, effect + 0x2Au) & 0x10u)              /* 0x0B0F56-0x0B0F5C */
        goto deactivate;
restart:
    wr8(m, effect + 0x22u, 8u);                      /* 0x0B0F7A */
    wr32(m, effect + 0x38u, 0x0B299Au);              /* 0x0B0F80 */
    wr16(m, effect + 0x3Eu, 0xFFFFu);                 /* 0x0B0F88 */
    wr16(m, effect + 0x3Cu, 0u);                     /* 0x0B0F8E-0x0B0F92 */
    goto animate;

begin_transition:
    wr16(m, effect + 0x28u, 0x18u);                  /* 0x0B0F96 */
    wr16(m, effect + 0x3Eu, 0xFFFFu);                 /* 0x0B0F9C */
    wr16(m, effect + 0x3Cu, 0u);                     /* 0x0B0FA2 */
move_and_check_bounds:
    r->d[0] = rd32(m, effect + 0x2Cu);                /* 0x0B0FA6 */
    wr32(m, effect + 6u, rd32(m, effect + 6u) + r->d[0]); /* 0x0B0FAA-0x0B0FAE */
    int16_t x = (int16_t)rd16(m, effect + 6u);
    int16_t y = (int16_t)rd16(m, effect + 0xAu);
    if (x < -16 || x > 0x150 || y < -16 || y > 0xF0) { /* 0x0B104C-0x0B106A */
        wr8(m, effect + 0x22u, 0u);                  /* 0x0B1082 */
        goto deactivate;
    }
animate:
    if (!(rd8(m, effect + 0x26u) & 2u)) {             /* 0x0B106C-0x0B1072 */
        push_long(m, r, effect);                     /* 0x0B1074 */
        push_long(m, r, 0x0B107Cu);                  /* 0x0B1076 */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                               /* 0x0B107C */
    }
    r->a[7] = sp + 4u;                               /* 0x0B1080 */
    return 0;

deactivate:
    wr32(m, effect, 0u);                             /* 0x0B0F5E or 0x0B1086 */
    r->a[7] = sp + 4u;                               /* 0x0B0F60 or 0x0B1088 */
    return 0;
}
