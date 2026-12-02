/* ROM 0x0BF108: release a queued projectile once the enemy's animation signals completion. */
#include "bb_auto.h"

/* ROM 0x0174B2: find a free object in the supplied pool and return its address and index. */
static void find_free_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0107u);                            /* 0x0174B2 */
    uint32_t object = rd32(m, sp + 12u);                  /* 0x0174B6 */
    unsigned last = rd16(m, sp + 8u);                    /* 0x0174BA */
    int stride = (int16_t)rd16(m, sp + 10u);             /* 0x0174BE */
    for (unsigned i = 0; i <= last; ++i) {               /* 0x0174C2, 0x0174F2–0x0174F4 */
        if ((rd8(m, object) & 0x80u) == 0u) {            /* 0x0174C4–0x0174C8 */
            wr8(m, object, 0u);                          /* 0x0174CA */
            wr8(m, object + 1u, 0u);                     /* 0x0174CE */
            wr8(m, object + 2u, 0u);                     /* 0x0174D4 */
            wr8(m, object + 3u, 0u);                     /* 0x0174DA */
            wr8(m, object + 0x0Fu, 0u);                  /* 0x0174E0 */
            wr32(m, sp + 4u, object);                    /* 0x0174E6 */
            wr16(m, sp + 8u, (uint16_t)i);               /* 0x0174EA–0x0174EE */
            break;
        }
        object += (uint32_t)stride;                      /* 0x0174F0 */
    }
    r->a[7] = sp + 4u;                                   /* 0x0174F8–0x0174FC */
}

/* ROM 0x0C49C0: allocate and initialize a projectile attached to its parent. */
static int spawn_projectile(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    push_movem(m, r, 0x4103u);                            /* 0x0C49C0 */
    uint32_t parent = rd32(m, sp + 18u);                  /* 0x0C49C4 */
    r->a[0] = parent;
    push_long(m, r, a5 - 0x60B8u);                       /* 0x0C49C8 */
    push_word(m, r, 0x40u);                               /* 0x0C49CC */
    push_word(m, r, 0x2Bu);                               /* 0x0C49D0 */
    push_long(m, r, 0u);                                  /* 0x0C49D4 */
    push_long(m, r, 0x0C49E0u);                           /* 0x0C49DA */
    find_free_effect(m, r);
    uint32_t effect = rd32(m, r->a[7]);                  /* 0x0C49E0 */
    r->a[6] = effect;
    r->a[7] += 12u;                                       /* 0x0C49E2 */
    if (effect == 0u) {                                   /* 0x0C49E6–0x0C49EC */
        wr8(m, parent + 2u, rd8(m, parent + 2u) | 0x20u); /* 0x0C49EE–0x0C49F4 */
        goto restore;
    }

    wr8(m, effect, 0x8Cu);                                /* 0x0C49F8 */
    wr8(m, effect + 1u, 0u);                              /* 0x0C49FC */
    wr8(m, effect + 2u, 0u);                              /* 0x0C4A02 */
    wr16(m, effect + 4u, 0u);                             /* 0x0C4A08 */
    wr16(m, effect + 0x10u, 0u);                          /* 0x0C4A0E */
    wr16(m, effect + 0x12u, 0u);                          /* 0x0C4A14 */
    wr16(m, effect + 0x18u, 0x2626u);                     /* 0x0C4A1A */
    wr16(m, effect + 0x16u, 0u);                          /* 0x0C4A20 */
    wr8(m, effect + 0x0Eu, rd8(m, parent + 0x5Eu));       /* 0x0C4A26 */
    wr32(m, effect + 0x38u, 0x0C3290u);                  /* 0x0C4A2C */
    wr16(m, effect + 0x3Eu, 0xFFFFu);                     /* 0x0C4A34 */
    wr16(m, effect + 0x3Cu, 0u);                          /* 0x0C4A3A */
    wr32(m, effect + 0x30u, parent);                      /* 0x0C4A40 */
    wr32(m, effect + 0x34u, rd32(m, sp + 14u));           /* 0x0C4A44 */
    wr8(m, effect + 0x14u, rd8(m, sp + 5u));             /* 0x0C4A4A */
    wr8(m, effect + 0x22u, 4u);                           /* 0x0C4A50 */
    push_long(m, r, effect);                             /* 0x0C4A56 */
    push_long(m, r, 0x0C4A5Eu);                           /* 0x0C4A58 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                       /* 0x0C4A5E */
    wr32(m, effect + 0x2Cu, 0x10000u);                   /* 0x0C4A68 */
    wr32(m, effect + 6u, rd32(m, sp + 10u));            /* 0x0C4A70 */
    r->d[1] = 0xC0000u + rd32(m, sp + 6u);              /* 0x0C4A62, 0x0C4A76 */
    wr32(m, effect + 0xAu, r->d[1]);                     /* 0x0C4A7A */

    if (rd8(m, a5 - 0x7E62u) != 0u ||
        rd8(m, a5 + 0x21Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) { /* 0x0C4A7E–0x0C4A9E */
        wr16(m, a5 - 0x32B4u, 0x44u);                     /* 0x0C4AA0 */
        push_word(m, r, 0x44u);                           /* 0x0C4AA6 */
        push_long(m, r, 0x0C4AB0u);                      /* 0x0C4AAA */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                   /* 0x0C4AB0 */
    }

restore:
    r->d[0] = rd32(m, sp - 16u);                          /* 0x0C4AB2 */
    r->d[1] = rd32(m, sp - 12u);
    r->a[0] = rd32(m, sp - 8u);
    r->a[6] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                                   /* 0x0C4AB6 */
    return 0;
}

/* ROM 0x042694: dispatch effect group 0x1F with no extra words, as used by this caller. */
static int dispatch_projectile(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t group = rd16(m, sp + 4u);                    /* 0x04269C */
    uint32_t record = 0x0426DEu + 8u * group;             /* 0x0426A0 */
    uint32_t behavior = rd32(m, record);                 /* 0x0426A4 */
    if (rd16(m, sp + 18u) != 0u || rd32(m, record + 4u) != 0x0C49C0u)
        return -1; /* 0x0426B6–0x0426C4, 0x0426D2: other callers can dispatch other recipes. */

    push_movem(m, r, 0x471Fu);                            /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                          /* 0x042698 */
    r->d[0] = set_word(r->d[0], group);                   /* 0x04269C */
    r->a[0] = record + 4u;                                /* 0x0426A0–0x0426A4 */
    r->a[1] = behavior;
    r->d[1] = rd32(m, sp + 14u);                         /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);                         /* 0x0426AA */
    r->a[2] = sp + 20u;                                   /* 0x0426AE, 0x0426B6 */
    r->d[4] = set_word(r->d[4], 0x12u);                  /* 0x0426B2 */
    r->d[3] = set_word(r->d[3], 0xFFFFu);                /* 0x0426B6–0x0426BA */
    push_long(m, r, r->a[6]);                             /* 0x0426C8 */
    push_long(m, r, behavior);                           /* 0x0426CA */
    push_long(m, r, r->d[1]);                             /* 0x0426CC */
    push_long(m, r, r->d[2]);                             /* 0x0426CE */
    push_word(m, r, group);                              /* 0x0426D0 */
    push_long(m, r, 0x0426D6u);                           /* 0x0426D2 */
    if (spawn_projectile(m, r) < 0)
        return -1;
    r->a[7] += 18u;                                       /* 0x0426D6 */

    for (unsigned i = 0; i < 5; ++i)
        r->d[i] = rd32(m, sp - 36u + 4u * i);             /* 0x0426D8 */
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = rd32(m, sp - 16u + 4u * i);
    r->a[6] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                                   /* 0x0426DC */
    return 0;
}

int Bb_0BF108(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    if (rd8(m, enemy + 0x63u) != 0u && (rd8(m, enemy + 2u) & 0x80u)) { /* 0x0BF108–0x0BF114 */
        wr8(m, enemy + 0x63u, 0u);                        /* 0x0BF116 */
        push_word(m, r, 0u);                              /* 0x0BF11A */
        push_long(m, r, rd32(m, enemy + 6u));            /* 0x0BF11E */
        push_long(m, r, rd32(m, enemy + 0xAu));          /* 0x0BF122 */
        push_long(m, r, enemy);                           /* 0x0BF126 */
        push_word(m, r, 0x1Fu);                           /* 0x0BF128 */
        push_long(m, r, 0x0BF132u);                       /* 0x0BF12C */
        if (dispatch_projectile(m, r) < 0)
            return -1;
        r->a[7] += 16u;                                   /* 0x0BF132 */
    }
    r->a[7] += 4u;                                       /* 0x0BF136 */
    return 0;
}
