/* ROM 0x0B0FB2: update the effect's vertical movement, event flags,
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

int Bb_0B0FB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6], base = r->a[5];
    uint8_t events = rd8(m, effect + 3u);
    if (events & 4u) {                               /* 0x0B0FB2-0x0B0FB8 */
        r->a[0] = base + 0x6A8Fu;                    /* 0x0B0FBA */
        push_long(m, r, 0x0B0FC4u);                  /* 0x0B0FBE */
        increment_event(m, r);
    }
    if (events & 0x10u) {                            /* 0x0B0FC4-0x0B0FCA */
        wr8(m, effect + 0x22u, rd8(m, effect + 0x22u) & 0xC7u); /* 0x0B0FCC */
        wr8(m, effect + 0x26u, rd8(m, effect + 0x26u) | 8u); /* 0x0B0FD2 */
        /* 0x0B0FEC-0x0B0FF8: the constant 0x7A fails the 0x8B exception. */
        if (rd8(m, base - 0x7E62u) != 0u || rd8(m, base + 0x21Cu) == 0u ||
            rd8(m, base - 0x326Bu) == 2u) {           /* 0x0B0FD8-0x0B0FEA */
            wr16(m, base - 0x32B4u, 0x7Au);          /* 0x0B0FFA */
            push_word(m, r, 0x7Au);                  /* 0x0B1000 */
            push_long(m, r, 0x0B100Au);              /* 0x0B1004 */
            if (Bb_0F42E6(m, r) < 0)
                return -1;
            r->a[7] += 2u;                           /* 0x0B100A */
        }
    }
    if (rd8(m, effect + 2u) & 0x80u) {              /* 0x0B100C-0x0B1012 */
        uint8_t flags = rd8(m, effect + 0x26u);
        wr8(m, effect + 0x26u, flags & 0xF7u);       /* 0x0B1014 */
        if (flags & 8u)                              /* 0x0B101A */
            goto deactivate;
        wr8(m, effect + 0x26u, 3u);                  /* 0x0B101C */
    }
    if (rd8(m, effect + 0x26u) & 1u) {              /* 0x0B1022-0x0B1028 */
        r->d[0] = rd32(m, effect + 0x2Cu);            /* 0x0B102A */
        wr32(m, effect + 0xAu, rd32(m, effect + 0xAu) + r->d[0]); /* 0x0B102E-0x0B1032 */
        int16_t x = (int16_t)rd16(m, effect + 6u);
        int16_t y = (int16_t)rd16(m, effect + 0xAu);
        if (x < -16 || x > 0x150 || y < -16 || y > 0xF0) /* 0x0B104C-0x0B106A */
            goto deactivate;
    }
    if (!(rd8(m, effect + 0x26u) & 2u)) {             /* 0x0B106C-0x0B1072 */
        push_long(m, r, effect);                     /* 0x0B1074 */
        push_long(m, r, 0x0B107Cu);                  /* 0x0B1076 */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                               /* 0x0B107C */
    }
    r->a[7] += 4u;                                   /* 0x0B1080 */
    return 0;

deactivate:
    wr8(m, effect + 0x22u, 0u);                      /* 0x0B1034 or 0x0B1082 */
    wr32(m, effect, 0u);                             /* 0x0B1038 or 0x0B1086 */
    r->a[7] += 4u;                                   /* 0x0B103A or 0x0B1088 */
    return 0;
}
