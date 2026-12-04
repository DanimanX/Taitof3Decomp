/* ROM 0x0DD3AC: update the boss's movement or attack phase, then handle hits and defeat. */
#include "bb_auto.h"

/* ROM 0x0DD5AC: load the attack threshold from the difficulty table. */
static void load_threshold(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd16(m, r->a[5] + 0x6D3Cu);      /* 0x0DD5AC-0x0DD5AE */
    wr8(m, r->a[5] + 0x6F3Du,
        rd8(m, 0x0DD5BAu + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x0DD5B2 */
}                                               /* 0x0DD5B8 */

/* ROM 0x0DDA26: update the palette, blink timer, hit counters, and defeat animation. */
static void update_damage(const f3mem_t *m, const f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint32_t base = r->a[5];
    uint8_t blink = rd8(m, obj + 0x72u);

    wr8(m, obj + 0x0Eu, (rd8(m, obj + 0x76u) & 1u) ? 0xAEu : 0xAAu); /* 0x0DDA26-0x0DDA36 */
    if (blink != 0u) {                          /* 0x0DDA3C-0x0DDA40 */
        wr8(m, obj + 0x72u, blink - 1u);       /* 0x0DDA42 */
        wr8(m, obj, rd8(m, obj) ^ 4u);         /* 0x0DDA46-0x0DDA4A */
    } else {
        wr8(m, obj, rd8(m, obj) | 4u);         /* 0x0DDA4C */
    }
    if (rd8(m, obj + 3u) & 0x10u) {            /* 0x0DDA50-0x0DDA56 */
        if (!(rd8(m, obj + 0x76u) & 2u)) {     /* 0x0DDA58-0x0DDA5E */
            wr16(m, obj + 0x60u, rd16(m, obj + 0x60u) - 1u); /* 0x0DDA60 */
            wr16(m, base + 0x6F0Cu, rd16(m, base + 0x6F0Cu) - 1u); /* 0x0DDA64 */
        }
        wr8(m, obj + 3u, rd8(m, obj + 3u) & ~0x10u); /* 0x0DDA68 */
        if (rd8(m, obj + 0x72u) == 0u)         /* 0x0DDA6E-0x0DDA72 */
            wr8(m, obj + 0x0Eu, 0x78u);        /* 0x0DDA74 */
        wr8(m, obj + 0x72u, 4u);               /* 0x0DDA7A */
    }
    if ((int16_t)rd16(m, obj + 0x60u) <= 0) {  /* 0x0DDA80-0x0DDA86 */
        wr32(m, r->a[4], 0x0DCC24u);           /* 0x0DDA88 */
        wr32(m, obj + 0x26u, 0x0DC668u);       /* 0x0DDA8E */
        wr32(m, obj + 0x2Au, 0x0DC668u);       /* 0x0DDA96 */
        wr16(m, obj + 0x2Eu, 0u);              /* 0x0DDA9E */
        wr8(m, obj + 2u, rd8(m, obj + 2u) | 0x20u); /* 0x0DDAA2 */
        wr8(m, obj + 0x70u, 0u);               /* 0x0DDAA8 */
        wr8(m, obj + 0x73u, 0u);               /* 0x0DDAAC */
        wr8(m, obj + 0x0Eu, 0xACu);            /* 0x0DDAB0 */
    }                                           /* 0x0DDAB6 */
}

/* ROM 0x0174B2: find and clear the first inactive effect slot. */
static uint32_t find_effect_slot(const f3mem_t *m, uint32_t base)
{
    uint32_t slot = base - 0x60B8u;            /* 0x0174B6-0x0174C2 */

    for (unsigned i = 0; i < 44u; ++i) {
        if (!(rd8(m, slot) & 0x80u)) {          /* 0x0174C4-0x0174C8 */
            wr32(m, slot, 0u);                /* 0x0174CA-0x0174DA */
            wr8(m, slot + 0xFu, 0u);          /* 0x0174E0 */
            return slot;                       /* 0x0174E6-0x0174EE */
        }
        slot += 0x40u;                         /* 0x0174F0-0x0174F4 */
    }
    return 0u;                                 /* 0x0174F8-0x0174FC */
}

/* ROM 0x0C8014: initialize the effect for command 0x5B and apply its first animation frame. */
static int spawn_charge(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t parent = rd32(m, sp + 0x12u);      /* 0x0C8014-0x0C8018 */
    uint32_t obj = find_effect_slot(m, r->a[5]); /* 0x0C801C-0x0C803A */

    if (obj == 0u) {                            /* 0x0C8040 */
        wr8(m, parent + 2u, rd8(m, parent + 2u) | 0x20u); /* 0x0C8042-0x0C8048 */
    } else {
        wr8(m, obj, 0x8Cu);                    /* 0x0C804C */
        wr8(m, obj + 1u, 0u);                  /* 0x0C8050 */
        wr8(m, obj + 2u, 0u);                  /* 0x0C8056 */
        wr16(m, obj + 4u, 0u);                 /* 0x0C805C */
        wr16(m, obj + 0x10u, 0u);              /* 0x0C8062 */
        wr16(m, obj + 0x18u, 0x2828u);         /* 0x0C8068 */
        wr16(m, obj + 0x16u, 0u);              /* 0x0C806E */
        wr16(m, obj + 0x12u, rd16(m, parent + 0x12u) - 2u); /* 0x0C8074-0x0C807A */
        wr8(m, obj + 0xEu, 0xAAu);             /* 0x0C807E */
        wr8(m, obj + 1u, rd8(m, obj + 1u) | 0x80u); /* 0x0C8084 */
        wr8(m, obj + 2u, rd8(m, obj + 2u) | 0x40u); /* 0x0C808A */
        wr8(m, obj + 3u, rd8(m, obj + 3u) | 0x40u); /* 0x0C8090 */
        wr32(m, obj + 0x38u, 0x0C36B0u);       /* 0x0C8096 */
        wr16(m, obj + 0x3Eu, 0xFFFFu);         /* 0x0C809E */
        wr16(m, obj + 0x3Cu, 0u);              /* 0x0C80A4 */
        wr32(m, obj + 0x30u, parent);          /* 0x0C80A8 */
        wr32(m, obj + 0x34u, rd32(m, sp + 0xEu)); /* 0x0C80AC */
        wr8(m, obj + 0x14u, rd8(m, sp + 5u));  /* 0x0C80B2 */
        wr8(m, obj + 0x22u, 7u);               /* 0x0C80B8 */
        r->a[7] -= 16u;                        /* 0x0C8014 saved registers */
        push_long(m, r, obj);                  /* 0x0C80BE */
        push_long(m, r, 0x0C80C6u);            /* 0x0C80C0 */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        wr32(m, obj + 6u, rd32(m, sp + 0xAu)); /* 0x0C80CA */
        wr32(m, obj + 0xAu, rd32(m, sp + 6u)); /* 0x0C80D0 */
        wr16(m, obj + 0xAu, rd16(m, obj + 0xAu) - 0x24u); /* 0x0C80D6 */
    }
    r->a[7] = sp + 4u;                         /* 0x0C80DC-0x0C80E0 */
    return 0;
}

/* ROM 0x042694: dispatch the fixed, zero-extra-word effect command from 0x0DD440. */
static int dispatch_charge(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t descriptor = 0x0426DEu + 0x5Bu * 8u;

    push_movem(m, r, 0x471Fu);                 /* 0x042694 */
    push_long(m, r, rd32(m, sp + 6u));         /* 0x042698, 0x0426C8 */
    push_long(m, r, rd32(m, descriptor));      /* 0x0426A0-0x0426A4, 0x0426CA */
    push_long(m, r, rd32(m, sp + 14u));        /* 0x0426A6, 0x0426CC */
    push_long(m, r, rd32(m, sp + 10u));        /* 0x0426AA, 0x0426CE */
    push_word(m, r, rd16(m, sp + 4u));         /* 0x04269C, 0x0426D0 */
    push_long(m, r, 0x0426D6u);                /* 0x0426D2 */
    if (spawn_charge(m, r) < 0)
        return -1;
    r->a[7] = sp + 4u;                         /* 0x0426D6-0x0426DC */
    return 0;
}

static int launch_toward_center(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint16_t angle;

    r->a[7] += 0x10u;                          /* 0x0DD446 */
    wr32(m, obj + 0x26u, 0x0DC684u);            /* 0x0DD44A */
    wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u)); /* 0x0DD452 */
    wr16(m, obj + 0x2Eu, 0u);                  /* 0x0DD458 */
    push_long(m, r, 0x00A00000u);               /* 0x0DD45C */
    push_long(m, r, 0x00800000u);               /* 0x0DD462 */
    push_long(m, r, rd32(m, obj + 6u));         /* 0x0DD468 */
    push_long(m, r, rd32(m, obj + 0xAu));       /* 0x0DD46C */
    push_word(m, r, 0u);                       /* 0x0DD470 */
    push_long(m, r, 0u);                       /* 0x0DD474 */
    push_long(m, r, 0x0DD480u);                /* 0x0DD47A */
    if (Bb_0BDC16(m, r) < 0)
        return -1;
    angle = rd16(m, r->a[7] + 4u);             /* 0x0DD480 */
    r->a[7] += 0x16u;                          /* 0x0DD484 */
    angle >>= 8;                               /* 0x0DD488 */
    r->d[0] = set_word(r->d[0], angle);
    push_word(m, r, angle);                    /* 0x0DD48A */
    push_word(m, r, 0x10u);                    /* 0x0DD48C */
    push_long(m, r, 0u);                       /* 0x0DD490 */
    push_long(m, r, 0u);                       /* 0x0DD496 */
    push_long(m, r, 0x0DD4A2u);                /* 0x0DD49C */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    wr32(m, obj + 0x68u, rd32(m, r->a[7] + 4u)); /* 0x0DD4A2 */
    wr32(m, obj + 0x6Cu, rd32(m, r->a[7]));      /* 0x0DD4A8 */
    r->a[7] += 0xCu;                           /* 0x0DD4AC */
    wr8(m, obj + 0x73u, rd8(m, obj + 0x73u) + 1u); /* 0x0DD4B0 */
    r->a[7] += 4u;                             /* 0x0DD4B4 */
    return 0;
}

static int orbit(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint32_t base = r->a[5];
    uint16_t timer;
    uint8_t angle;

    r->d[0] = rd8(m, obj + 0x62u);             /* 0x0DD52E-0x0DD530 */
    push_word(m, r, r->d[0]);                  /* 0x0DD534 */
    push_word(m, r, 0x20u);                    /* 0x0DD536 */
    push_long(m, r, 0u);                       /* 0x0DD53A */
    push_long(m, r, 0u);                       /* 0x0DD540 */
    push_long(m, r, 0x0DD54Cu);                /* 0x0DD546 */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7] + 4u);           /* 0x0DD54C */
    r->d[1] = rd32(m, r->a[7]);                /* 0x0DD550 */
    r->a[7] += 0xCu;                           /* 0x0DD552 */
    wr32(m, obj + 6u, rd32(m, obj + 6u) + r->d[0]); /* 0x0DD556 */
    wr32(m, obj + 0xAu, rd32(m, obj + 0xAu) + r->d[1]); /* 0x0DD55A */
    angle = (uint8_t)(rd8(m, obj + 0x62u) + (rd8(m, base + 0x6F3Cu) ? -2 : 2)); /* 0x0DD55E-0x0DD56A */
    wr8(m, obj + 0x62u, angle);
    if (angle == 0x40u || angle == 0xC0u)      /* 0x0DD56E-0x0DD57C */
        wr8(m, obj + 3u, rd8(m, obj + 3u) ^ 1u); /* 0x0DD57E */
    timer = (uint16_t)(rd16(m, obj + 0x64u) - 1u);
    wr16(m, obj + 0x64u, timer);                /* 0x0DD584 */
    if (timer & 0x8000u) {                      /* 0x0DD588 */
        uint8_t threshold = rd8(m, base + 0x6F3Du);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | threshold; /* 0x0DD58A */
        if ((int8_t)threshold > (int8_t)rd8(m, base + 0x6E97u)) { /* 0x0DD58E-0x0DD592 */
            timer = rd16(m, obj + 0x78u) >> 3;
            r->d[0] = set_word(r->d[0], timer); /* 0x0DD594-0x0DD598 */
            wr16(m, obj + 0x64u, timer);        /* 0x0DD59A */
            wr8(m, obj + 0x74u, 0u);           /* 0x0DD59E */
            wr8(m, obj + 0x76u, rd8(m, obj + 0x76u) | 0x40u); /* 0x0DD5A2 */
        }
    }
    r->a[7] += 4u;                             /* 0x0DD5A8 */
    return 0;
}

/* ROM 0x0DD5DA: dispatch the action phase indexed by object byte +0x74. */
static int update_action(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint32_t base = r->a[5];
    uint16_t timer;

    r->d[0] = rd8(m, obj + 0x74u);              /* 0x0DD5DA-0x0DD5DC */
    switch (r->d[0]) {                          /* 0x0DD5E0: table at 0x0DD5EA */
    case 0:
        wr32(m, obj + 0x26u, 0x0DC674u);       /* 0x0DD5FA */
        wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u)); /* 0x0DD602 */
        wr16(m, obj + 0x2Eu, 0u);              /* 0x0DD608 */
        wr32(m, base + 0x6E98u, rd32(m, obj + 6u)); /* 0x0DD60C */
        wr32(m, base + 0x6E9Cu, rd32(m, obj + 0xAu)); /* 0x0DD612 */
        wr8(m, obj + 0x74u, rd8(m, obj + 0x74u) + 1u); /* 0x0DD618-0x0DD61C */
        break;
    case 1:                                     /* 0x0DD61E-0x0DD624 */
        if (rd8(m, obj + 2u) & 0x80u) {
            wr8(m, obj + 2u, rd8(m, obj + 2u) | 0x10u); /* 0x0DD626 */
            wr16(m, obj + 0x64u, 0u);          /* 0x0DD62C */
            wr8(m, obj + 0x74u, rd8(m, obj + 0x74u) + 1u); /* 0x0DD630 */
        }                                       /* 0x0DD634 */
        break;
    case 2:
        wr8(m, obj + 2u, rd8(m, obj + 2u) | 0x10u); /* 0x0DD636 */
        timer = (uint16_t)(rd16(m, obj + 0x64u) - 1u);
        wr16(m, obj + 0x64u, timer);            /* 0x0DD63C */
        if (timer & 0x8000u)                   /* 0x0DD640 */
            return -1;                         /* 0x0DD642 (no capture reaches it yet, not counted) */
        break;                                  /* 0x0DD6A8 */
    case 3:                                     /* 0x0DD6AA-0x0DD6B0 */
        if (rd8(m, obj + 2u) & 0x80u) {
            wr32(m, obj + 0x26u, 0x0DC630u);   /* 0x0DD6B2 */
            wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u)); /* 0x0DD6BA */
            wr16(m, obj + 0x2Eu, 0u);          /* 0x0DD6C0 */
            wr8(m, obj + 0x74u, 0u);           /* 0x0DD6C4 */
            wr8(m, obj + 0x76u, rd8(m, obj + 0x76u) & ~0x40u); /* 0x0DD6C8 */
        }                                       /* 0x0DD6CE */
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                             /* 0x0DD5E6-0x0DD5E8 */
    return 0;
}
/* ROM 0x0DD3E6: initialize the orbit heading, animation, and timer. */
static void initialize_orbit(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    wr8(m, obj + 0x62u, 0u);                  /* 0x0DD3E6 */
    wr8(m, r->a[5] + 0x6F3Cu, 1u);            /* 0x0DD3EA */
    if (rd8(m, obj) & 2u) {                    /* 0x0DD3F0-0x0DD3F4 */
        wr8(m, obj + 0x62u, 0x80u);            /* 0x0DD3F6 */
        wr8(m, r->a[5] + 0x6F3Cu, 0u);        /* 0x0DD3FC */
    }
    wr32(m, obj + 0x26u, 0x0DC674u);           /* 0x0DD400 */
    wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u)); /* 0x0DD408 */
    wr16(m, obj + 0x2Eu, 0u);                 /* 0x0DD40E */
    wr16(m, obj + 0x64u, rd16(m, obj + 0x78u)); /* 0x0DD412 */
    wr8(m, obj + 0x73u, rd8(m, obj + 0x73u) + 1u); /* 0x0DD418 */
}                                               /* 0x0DD41C */

/* ROM 0x0DD4B6: move toward (160, 128) and switch animation when within eight pixels on both axes. */
static void approach_center(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint16_t dx = (uint16_t)(rd16(m, obj + 6u) - 0xA0u); /* 0x0DD4B6-0x0DD4BA */
    uint16_t dy;

    if (dx & 0x8000u)                         /* 0x0DD4BE */
        dx = (uint16_t)(0u - dx);             /* 0x0DD4C0 */
    if ((int16_t)dx <= 8) {                    /* 0x0DD4C2-0x0DD4C6 */
        dy = (uint16_t)(rd16(m, obj + 0xAu) - 0x80u); /* 0x0DD4C8-0x0DD4CC */
        if (dy & 0x8000u)                     /* 0x0DD4D0 */
            dy = (uint16_t)(0u - dy);         /* 0x0DD4D2 */
        if ((int16_t)dy <= 8) {                /* 0x0DD4D4-0x0DD4D8 */
            r->d[0] = set_word(r->d[0], dy);
            wr8(m, obj + 0x73u, rd8(m, obj + 0x73u) + 1u); /* 0x0DD4DA */
            wr32(m, obj + 0x6Cu, 0u);          /* 0x0DD4DE */
            wr8(m, obj + 2u, rd8(m, obj + 2u) | 0x20u); /* 0x0DD4E2 */
            wr32(m, obj + 0x26u, 0x0DC6A4u);   /* 0x0DD4E8 */
            wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u)); /* 0x0DD4F0 */
            wr16(m, obj + 0x2Eu, 0u);          /* 0x0DD4F6 */
            return;                             /* 0x0DD4FA */
        }
    }
    r->d[0] = rd32(m, obj + 0x68u);             /* 0x0DD4FC */
    wr32(m, obj + 6u, rd32(m, obj + 6u) + r->d[0]); /* 0x0DD500 */
    r->d[0] = rd32(m, obj + 0x6Cu);             /* 0x0DD504 */
    wr32(m, obj + 0xAu, rd32(m, obj + 0xAu) + r->d[0]); /* 0x0DD508 */
}                                               /* 0x0DD50C */

/* ROM 0x0DD50E: advance the movement phase when the animation finishes. */
static void finish_animation(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    if (rd8(m, obj + 2u) & 0x80u) {             /* 0x0DD50E-0x0DD514 */
        wr32(m, obj + 0x26u, 0x0DC630u);        /* 0x0DD516 */
        wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u)); /* 0x0DD51E */
        wr16(m, obj + 0x2Eu, 0u);               /* 0x0DD524 */
        wr8(m, obj + 0x73u, rd8(m, obj + 0x73u) + 1u); /* 0x0DD528 */
    }
}                                               /* 0x0DD52C */

int Bb_0DD3AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    load_threshold(m, r);                       /* 0x0DD3AC */
    if (rd8(m, obj + 0x76u) & 0x40u) {          /* 0x0DD3B0-0x0DD3B6 */
        push_long(m, r, 0x0DD3BCu);             /* 0x0DD3B8 */
        if (update_action(m, r) < 0)
            return -1;
    } else {
        r->d[0] = rd8(m, obj + 0x73u);          /* 0x0DD3BE-0x0DD3C0 */
        switch (r->d[0]) {                       /* 0x0DD3C4: table at 0x0DD3D2 */
        case 0:
            initialize_orbit(m, r);
            break;
        case 1:                                  /* 0x0DD41E-0x0DD424 */
            if (rd8(m, obj + 2u) & 0x80u) {
                push_long(m, r, 0x0DD3CAu);    /* 0x0DD3C4 */
                wr8(m, obj + 2u, rd8(m, obj + 2u) & ~0x20u); /* 0x0DD428 */
                push_word(m, r, 0u);           /* 0x0DD42E */
                push_long(m, r, rd32(m, obj + 6u)); /* 0x0DD432 */
                push_long(m, r, rd32(m, obj + 0xAu)); /* 0x0DD436 */
                push_long(m, r, obj);          /* 0x0DD43A */
                push_word(m, r, 0x5Bu);        /* 0x0DD43C */
                push_long(m, r, 0x0DD446u);    /* 0x0DD440 */
                if (dispatch_charge(m, r) < 0 || launch_toward_center(m, r) < 0)
                    return -1;
            }
            break;
        case 2:
            approach_center(m, r);
            break;
        case 3:
            finish_animation(m, r);
            break;
        case 4:
            push_long(m, r, 0x0DD3CAu);        /* 0x0DD3C4 */
            if (orbit(m, r) < 0)
                return -1;
            break;
        default:
            return -1;
        }
    }                                            /* 0x0DD3BC, 0x0DD3CA */
    update_damage(m, r);                        /* 0x0DD3CC */
    r->a[7] += 4u;                              /* 0x0DD3D0 */
    return 0;
}
