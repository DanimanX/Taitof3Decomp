/* ROM 0x0DA222: update enemy movement, its action state and attack. */
#include "bb_auto.h"

/* ROM 0x0DA6C4: restore the regular action script after the attack. */
static int h_0DA6C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    if ((rd8(m, obj + 0x6Du) & 0x11u) == 0x11u) { /* 0x0DA6C4-0x0DA6D2 */
        wr32(m, obj + 0x22u, 0x000D9F68u);     /* 0x0DA6D4 */
        push_long(m, r, obj);                   /* 0x0DA6DC */
        push_word(m, r, 1u);                    /* 0x0DA6DE */
        push_long(m, r, 0x000DA6E8u);          /* 0x0DA6E2 */
        if (Bb_01B308(m, r) < 0)
            return -1;
        r->a[7] += 6u;                          /* 0x0DA6E8 */
        wr8(m, obj + 0x6Du, rd8(m, obj + 0x6Du) & ~0x19u); /* 0x0DA6EC-0x0DA6F8 */
    }
    r->a[7] += 4u;                             /* 0x0DA6FE */
    return 0;
}

/* ROM 0x0DA2B0: classify the target height and step the movement timer. */
static int h_0DA2B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    r->a[0] = rd32(m, obj + 0x7Cu);             /* 0x0DA2B0 */
    uint16_t target_y = rd16(m, r->a[0] + 0xAu); /* 0x0DA2B4 */
    if (rd8(m, obj + 0x6Du) & 8u)               /* 0x0DA2B8-0x0DA2BE */
        target_y = rd16(m, obj + 0x70u);       /* 0x0DA2C0 */
    uint16_t delta = (uint16_t)(target_y - rd16(m, obj + 0xAu)); /* 0x0DA2C4 */
    r->d[0] = set_word(r->d[0], delta);

    if (delta == 0u) {                          /* 0x0DA2C8 */
        wr8(m, obj + 0x6Cu, 0u);               /* 0x0DA2CA */
        wr8(m, obj + 0x66u, 0u);               /* 0x0DA2CE */
        wr8(m, obj + 0x6Fu, 2u);               /* 0x0DA2D2-0x0DA2D8 */
    } else if (delta & 0x8000u) {               /* 0x0DA2DA-0x0DA2DC */
        wr8(m, obj + 0x6Fu, 0u);               /* 0x0DA2DE-0x0DA2E2 */
    } else {
        wr8(m, obj + 0x66u, 0u);               /* 0x0DA2E4 */
        wr8(m, obj + 0x6Fu, 1u);               /* 0x0DA2E8 */
    }

    uint16_t timer = (uint16_t)(rd16(m, obj + 0x60u) - 1u);
    wr16(m, obj + 0x60u, timer);                /* 0x0DA2EE */
    if (timer & 0x8000u) {                      /* 0x0DA2F2 */
        uint16_t reload = rd16(m, obj + 0x7Au); /* 0x0DA2F4 */
        r->d[1] = set_word(r->d[1], reload);
        wr16(m, obj + 0x60u, reload);           /* 0x0DA2F8 */
        wr8(m, obj + 0x66u, 0u);               /* 0x0DA2FC */
        wr8(m, obj + 0x69u, rd8(m, obj + 0x69u) ^ 1u); /* 0x0DA300 */
    }
    r->a[7] += 4u;                             /* 0x0DA306 */
    return 0;
}

/* ROM 0x0DA27C: load the enemy's horizontal speed from its speed index. */
static int h_0DA27C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t index = rd16(m, r->a[6] + 0x4Cu); /* 0x0DA27C */
    r->d[0] = set_word(r->d[0], index);
    r->d[5] = rd32(m, 0x0001BCE0u + (uint32_t)((int32_t)(int16_t)index * 4)); /* 0x0DA280 */
    r->a[7] += 4u;                             /* 0x0DA288 */
    return 0;
}

/* ROM 0x0DA308: undo horizontal movement at a wall and turn the enemy. */
static int h_0DA308(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint8_t flags = rd8(m, obj + 1u);

    if (flags & 4u) {                           /* 0x0DA308-0x0DA30E */
        wr32(m, obj + 6u, rd32(m, obj + 6u) - r->d[5]); /* 0x0DA310 */
        wr8(m, obj + 0x68u, rd8(m, obj + 0x68u) ^ 1u); /* 0x0DA314 */
        wr8(m, obj + 0x6Cu, (uint8_t)(rd8(m, obj + 0x6Cu) + 1u)); /* 0x0DA31A */
    } else if (flags & 8u) {                    /* 0x0DA320-0x0DA326 */
        wr32(m, obj + 6u, rd32(m, obj + 6u) + r->d[5]); /* 0x0DA328 */
        wr8(m, obj + 0x68u, rd8(m, obj + 0x68u) ^ 1u); /* 0x0DA32C */
        wr8(m, obj + 0x6Cu, (uint8_t)(rd8(m, obj + 0x6Cu) + 1u)); /* 0x0DA332 */
    }
    r->a[7] += 4u;                             /* 0x0DA31E / 0x0DA336 */
    return 0;
}

/* ROM 0x002160: read the indexed tile into the caller's result word. */
static int h_002160(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    wr32(m, sp - 8u, r->d[0]);                  /* 0x002160 movem.l */
    wr32(m, sp - 4u, r->a[0]);
    uint32_t map = rd32(m, sp + 4u);            /* 0x002164 */
    uint16_t index = (uint16_t)(rd16(m, sp + 10u) * 36u +
                                rd16(m, sp + 12u)); /* 0x002168-0x002170 */
    wr16(m, sp + 8u, rd8(m, map + (uint32_t)(int32_t)(int16_t)index)); /* 0x002174-0x00217C */
    r->a[7] = sp + 4u;                         /* 0x002180-0x002184 */
    return 0;
}

/* Push the caller's tile coordinates and retrieve the word returned on the stack. */
static uint16_t map_tile(const f3mem_t *m, f3regs_t *r, uint16_t col, uint16_t row, uint32_t ret)
{
    push_word(m, r, col);                       /* 0x0DA36C / 0x0DA3CC / 0x0DA460 / 0x0DA4BC / 0x0DA5F4 */
    push_word(m, r, row);                       /* 0x0DA376 / 0x0DA3D6 / 0x0DA46C / 0x0DA4C8 / 0x0DA5F6 */
    push_word(m, r, 0u);                        /* 0x0DA378 / 0x0DA3D8 / 0x0DA46E / 0x0DA4CA / 0x0DA5F8 */
    push_long(m, r, r->a[5] - 0xAD8u);         /* 0x0DA37C / 0x0DA3DC / 0x0DA472 / 0x0DA4CE / 0x0DA5FC */
    push_long(m, r, ret);                       /* 0x0DA380 / 0x0DA3E0 / 0x0DA476 / 0x0DA4D2 / 0x0DA600 */
    h_002160(m, r);
    uint16_t tile = rd16(m, r->a[7] + 4u);     /* 0x0DA386 / 0x0DA3E6 / 0x0DA47C / 0x0DA4D8 / 0x0DA606 */
    r->a[7] += 10u;                             /* 0x0DA38A / 0x0DA3EA / 0x0DA480 / 0x0DA4DC / 0x0DA60A */
    return tile;
}

/* ROM 0x0DA338: turn at walls or scan map tiles for a jump. */
static int h_0DA340(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    int left = rd8(m, obj + 0x68u) != 0u;       /* 0x0DA340-0x0DA344 */
    uint8_t wall = left ? 8u : 4u;

    if (rd8(m, obj + 1u) & wall) {              /* 0x0DA348-0x0DA34E / 0x0DA3AA-0x0DA3B0 */
        wr8(m, obj + 0x68u, rd8(m, obj + 0x68u) ^ 1u); /* 0x0DA350 / 0x0DA3B2 */
        wr8(m, obj + 0x6Cu, (uint8_t)(rd8(m, obj + 0x6Cu) + 1u)); /* 0x0DA356 / 0x0DA3B8 */
    } else if (rd8(m, obj + 0x6Eu) != 0u) {    /* 0x0DA35C-0x0DA360 / 0x0DA3BE-0x0DA3C2 */
        wr8(m, obj + 0x6Eu, (uint8_t)(rd8(m, obj + 0x6Eu) - 1u)); /* 0x0DA40A */
    } else {
        uint16_t col = (uint16_t)((rd16(m, obj + 6u) >> 3) - 2u); /* 0x0DA364-0x0DA36A / 0x0DA3C4-0x0DA3CA */
        uint16_t row = (uint16_t)((rd16(m, obj + 0xAu) >> 3) - 1u); /* 0x0DA36E-0x0DA374 / 0x0DA3CE-0x0DA3D4 */
        r->d[0] = set_word(r->d[0], row);
        uint16_t tile = map_tile(m, r, col, row, left ? 0x000DA3E6u : 0x000DA386u);
        r->d[0] = set_word(r->d[0], tile);
        if (tile != 0u || !(rd8(m, obj + 2u) & 2u)) { /* 0x0DA38E-0x0DA398 / 0x0DA3EE-0x0DA3F8 */
            wr8(m, obj + 0x6Du, rd8(m, obj + 0x6Du) | 4u); /* 0x0DA39C / 0x0DA3FC */
            wr8(m, obj + 0x6Eu, 10u);          /* 0x0DA3A2 / 0x0DA402 */
        }
    }
    r->a[7] += 4u;                             /* 0x0DA35A / 0x0DA39A / 0x0DA3A8 / 0x0DA3BC / 0x0DA3FA / 0x0DA408 / 0x0DA40E */
    return 0;
}

static int h_0DA338(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    if (rd8(m, obj + 0x69u) == 0u)              /* 0x0DA338-0x0DA33C */
        return h_0DA340(m, r);

    uint16_t y = rd16(m, obj + 0xAu);
    if (rd8(m, obj + 0x66u) == 1u) {           /* 0x0DA410-0x0DA416 */
        uint16_t saved_y = rd16(m, obj + 0x64u); /* 0x0DA418 */
        r->d[0] = set_word(r->d[0], saved_y);
        if ((int16_t)saved_y <= (int16_t)y) {   /* 0x0DA41C-0x0DA420 */
            wr8(m, obj + 0x66u, 2u);            /* 0x0DA422 */
            goto done;                         /* 0x0DA428 */
        }
        wr8(m, obj + 0x66u, 0u);                /* 0x0DA42A */
    }

    int left = rd8(m, obj + 0x68u) != 0u;       /* 0x0DA42E-0x0DA432 */
    uint8_t wall = left ? 8u : 4u;
    if (rd8(m, obj + 1u) & wall) {              /* 0x0DA434-0x0DA43A / 0x0DA490-0x0DA496 */
        uint32_t x = rd32(m, obj + 6u);
        wr32(m, obj + 6u, left ? x + r->d[5] : x - r->d[5]); /* 0x0DA43C / 0x0DA498 */
        wr8(m, obj + 0x68u, rd8(m, obj + 0x68u) ^ 1u); /* 0x0DA440 / 0x0DA49C */
        wr8(m, obj + 0x6Cu, (uint8_t)(rd8(m, obj + 0x6Cu) + 1u)); /* 0x0DA446 / 0x0DA4A2 */
    } else if ((int16_t)y > 0x38) {             /* 0x0DA44C-0x0DA452 / 0x0DA4A8-0x0DA4AE */
        uint16_t col = (uint16_t)((rd16(m, obj + 6u) >> 3) - 2u); /* 0x0DA454-0x0DA45A / 0x0DA4B0-0x0DA4B6 */
        r->d[1] = set_word(r->d[1], col);
        for (int offset = 4; offset >= 0; --offset) { /* 0x0DA45C, 0x0DA48A / 0x0DA4B8, 0x0DA4E4 */
            r->d[2] = set_word(r->d[2], (uint16_t)offset);
            uint16_t row = (uint16_t)((rd16(m, obj + 0xAu) >> 3) - offset - 2);
            r->d[0] = set_word(r->d[0], row);   /* 0x0DA462-0x0DA46A / 0x0DA4BE-0x0DA4C6 */
            uint16_t tile = map_tile(m, r, col, row, left ? 0x000DA4D8u : 0x000DA47Cu);
            r->d[0] = set_word(r->d[0], tile);
            if (tile == 0u) {                   /* 0x0DA484-0x0DA486 / 0x0DA4E0-0x0DA4E2 */
                wr8(m, obj + 0x66u, 1u);       /* 0x0DA4EA */
                goto done;                    /* 0x0DA4F0 */
            }
        }
        r->d[2] = set_word(r->d[2], 0xFFFFu);  /* 0x0DA48A / 0x0DA4E4 */
    }

done:
    r->a[7] += 4u;                             /* 0x0DA44A / 0x0DA48E / 0x0DA4A6 / 0x0DA4E8 / 0x0DA4F0 */
    return 0;
}

/* ROM 0x0DA28A: move horizontally by D5 and update the facing bits. */
static int h_0DA28A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint32_t x = rd32(m, obj + 6u);

    if (rd8(m, obj + 0x68u) == 0u) {            /* 0x0DA28A-0x0DA28E */
        wr32(m, obj + 6u, x + r->d[5]);         /* 0x0DA290 */
        wr8(m, obj, rd8(m, obj) & ~2u);         /* 0x0DA294 */
        wr8(m, obj + 3u, rd8(m, obj + 3u) & ~1u); /* 0x0DA298 */
    } else {
        wr32(m, obj + 6u, x - r->d[5]);         /* 0x0DA2A0 */
        wr8(m, obj, rd8(m, obj) | 2u);          /* 0x0DA2A4 */
        wr8(m, obj + 3u, rd8(m, obj + 3u) | 1u); /* 0x0DA2A8 */
    }

    r->a[7] += 4u;                             /* 0x0DA29E / 0x0DA2AE */
    return 0;
}

/* ROM 0x0DA6AA: activate movement state 3 after thirty turns. */
static int h_0DA6AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    if (rd8(m, obj + 0x66u) == 0u && rd8(m, obj + 0x6Cu) == 0x1Eu) { /* 0x0DA6AA-0x0DA6B6 */
        wr8(m, obj + 0x6Cu, 0u);               /* 0x0DA6B8 */
        wr8(m, obj + 0x66u, 3u);               /* 0x0DA6BC */
    }
    r->a[7] += 4u;                             /* 0x0DA6C2 */
    return 0;
}

/* ROM 0x01C1A6: start the jump, save launch height and set movement direction. */
static int h_01C1A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], old_d0 = r->d[0], old_a6 = r->a[6];
    push_movem(m, r, 0x4001u);                  /* 0x01C1A6 */
    uint32_t obj = rd32(m, sp + 10u);           /* 0x01C1AA */
    r->a[6] = obj;
    wr8(m, obj + 1u, rd8(m, obj + 1u) | 0x20u); /* 0x01C1AE */
    wr32(m, obj + 0x40u, rd32(m, sp + 4u));     /* 0x01C1B4 */
    push_long(m, r, obj);                       /* 0x01C1BA */
    push_word(m, r, 2u);                        /* 0x01C1BC */
    push_long(m, r, 0x0001C1C4u);              /* 0x01C1C0 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                              /* 0x01C1C4 */
    wr16(m, obj + 0x48u, rd16(m, obj + 0xAu));  /* 0x01C1C8 */
    uint16_t direction = rd16(m, sp + 8u);      /* 0x01C1CE */
    wr8(m, obj + 0x52u, (uint8_t)direction);    /* 0x01C1D2 */
    wr8(m, obj + 0x53u, (uint8_t)direction);    /* 0x01C1D6 */
    wr16(m, obj + 0x56u, 0u);                   /* 0x01C1DA */
    r->d[0] = old_d0;                           /* 0x01C1E0 */
    r->a[6] = old_a6;
    r->a[7] = sp + 4u;                          /* 0x01C1E4 */
    return 0;
}

/* ROM 0x01C16C: launch the enemy with its speed-class jump velocity. */
static int h_01C16C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], old_d0 = r->d[0], old_d1 = r->d[1], old_a6 = r->a[6];
    push_movem(m, r, 0x4003u);                  /* 0x01C16C */
    uint32_t obj = rd32(m, sp + 6u);            /* 0x01C170 */
    uint16_t direction = rd16(m, sp + 4u);      /* 0x01C174 */
    int16_t speed = (int16_t)rd16(m, obj + 0x4Cu); /* 0x01C178 */
    r->a[6] = obj;
    r->d[0] = set_word(r->d[0], direction);
    r->d[1] = rd32(m, 0x0001BDACu + (uint32_t)((int32_t)speed * 4)); /* 0x01C17C */
    push_long(m, r, obj);                       /* 0x01C184 */
    push_word(m, r, direction);                 /* 0x01C186 */
    push_long(m, r, r->d[1]);                   /* 0x01C188 */
    push_long(m, r, 0x0001C18Eu);              /* 0x01C18A */
    if (h_01C1A6(m, r) < 0)
        return -1;
    r->a[7] += 10u;                             /* 0x01C18E */
    push_long(m, r, obj);                       /* 0x01C192 */
    push_word(m, r, 2u);                        /* 0x01C194 */
    push_long(m, r, 0x0001C19Cu);              /* 0x01C198 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                              /* 0x01C19C */
    r->d[0] = old_d0;                           /* 0x01C1A0 */
    r->d[1] = old_d1;
    r->a[6] = old_a6;
    r->a[7] = sp + 4u;                          /* 0x01C1A4 */
    return 0;
}

/* ROM 0x0DA67E: consume the pending jump bit and launch in the facing direction. */
static int h_0DA67E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    if (rd8(m, obj + 0x6Du) & 4u) {            /* 0x0DA67E-0x0DA684 */
        push_long(m, r, obj);                   /* 0x0DA686 */
        uint16_t direction = rd8(m, obj + 0x68u) ? 0xFFFFu : 1u; /* 0x0DA688-0x0DA694 */
        push_word(m, r, direction);
        push_long(m, r, 0x000DA69Eu);          /* 0x0DA698 */
        if (h_01C16C(m, r) < 0)
            return -1;
        r->a[7] += 6u;                          /* 0x0DA69E */
        wr8(m, obj + 0x6Du, rd8(m, obj + 0x6Du) & ~4u); /* 0x0DA6A2 */
    }
    r->a[7] += 4u;                             /* 0x0DA6A8 */
    return 0;
}

/* ROM 0x0DA586: check target proximity and two tiles before arming the attack. */
static int h_0DA586(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6], target = r->a[0];
    if (rd8(m, obj + 0x6Du) & 2u)              /* 0x0DA586-0x0DA58C */
        goto done;

    uint16_t timer = (uint16_t)(rd16(m, obj + 0x62u) - 1u);
    wr16(m, obj + 0x62u, timer);                /* 0x0DA590 */
    if (!(timer & 0x8000u))                     /* 0x0DA594 */
        goto done;
    wr16(m, obj + 0x62u, rd16(m, obj + 0x78u)); /* 0x0DA598 */

    uint16_t dy = (uint16_t)(rd16(m, obj + 0xAu) - rd16(m, target + 0xAu)); /* 0x0DA59E-0x0DA5A2 */
    if (dy & 0x8000u)                           /* 0x0DA5A6 */
        dy = (uint16_t)(0u - dy);               /* 0x0DA5A8 */
    r->d[0] = set_word(r->d[0], dy);
    uint16_t dx = (uint16_t)(rd16(m, obj + 6u) - rd16(m, target + 6u)); /* 0x0DA5AA-0x0DA5AE */
    if (dx & 0x8000u)                           /* 0x0DA5B2 */
        dx = (uint16_t)(0u - dx);               /* 0x0DA5B4 */
    r->d[1] = set_word(r->d[1], dx);
    if ((int16_t)dy > 0x10 || (dy == 0u && (int16_t)dx <= 0x40)) /* 0x0DA5B6-0x0DA5C6 */
        goto done;
    if ((rd8(m, obj + 2u) & 0x80u) || (rd8(m, obj + 0x6Du) & 1u)) /* 0x0DA5C8-0x0DA5D6 */
        goto done;

    uint16_t col = (uint16_t)((rd16(m, obj + 6u) >> 3) - 1u); /* 0x0DA5D8-0x0DA5DE */
    uint16_t row = (uint16_t)((rd16(m, obj + 0xAu) >> 3) - 2u); /* 0x0DA5E0-0x0DA5E6 */
    r->d[1] = set_word(r->d[1], row);
    if (rd8(m, obj + 3u) & 1u)                 /* 0x0DA5E8-0x0DA5EE */
        col = (uint16_t)(col - 3u);             /* 0x0DA5F0 */

    r->d[3] = 1u;                              /* 0x0DA5F2 */
    for (;;) {
        r->d[0] = set_word(r->d[0], col);
        uint16_t tile = map_tile(m, r, col, row, 0x000DA606u);
        r->d[2] = set_word(r->d[2], tile);
        if (tile == 0u)                        /* 0x0DA60E-0x0DA610 */
            goto done;
        r->d[0] = set_word(r->d[0], ++col);     /* 0x0DA612 */
        uint16_t count = (uint16_t)r->d[3];     /* 0x0DA614 */
        r->d[3] = set_word(r->d[3], (uint16_t)(count - 1u));
        if (count == 0u)
            break;
    }
    wr8(m, obj + 0x6Du, rd8(m, obj + 0x6Du) | 3u); /* 0x0DA618-0x0DA61E */
    wr32(m, obj + 0x2Au, 0x000DA024u);         /* 0x0DA624 */
    wr16(m, obj + 0x2Eu, 0u);                  /* 0x0DA62C */

done:
    r->a[7] += 4u;                             /* 0x0DA630 */
    return 0;
}

/* ROM 0x042694: dispatch effect 0x24 through its ROM descriptor. */
static int h_042694(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t type = rd16(m, sp + 4u);
    uint32_t descriptor = 0x000426DEu + (uint32_t)((int32_t)(int16_t)type * 8);
    f3regs_t saved = *r;

    push_movem(m, r, 0x471Fu);                  /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                /* 0x042698 */
    r->d[0] = set_word(r->d[0], type);          /* 0x04269C */
    r->a[1] = rd32(m, descriptor);             /* 0x0426A0-0x0426A4 */
    r->a[0] = descriptor + 4u;
    r->d[1] = rd32(m, sp + 14u);               /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);               /* 0x0426AA */
    r->a[2] = sp + 20u;                        /* 0x0426AE, 0x0426B6 */
    r->d[4] = set_word(r->d[4], 18u);          /* 0x0426B2 */
    uint16_t count = rd16(m, sp + 18u);         /* 0x0426B6 */
    r->d[3] = set_word(r->d[3], (uint16_t)(count - 1u)); /* 0x0426B8 */
    /* 0x0426BC-0x0426C4 (no capture reaches it yet, not counted): extra words. */
    if (count != 0u)
        return -1;
    push_long(m, r, r->a[6]);                  /* 0x0426C8 */
    push_long(m, r, r->a[1]);                  /* 0x0426CA */
    push_long(m, r, r->d[1]);                  /* 0x0426CC */
    push_long(m, r, r->d[2]);                  /* 0x0426CE */
    push_word(m, r, type);                      /* 0x0426D0 */
    push_long(m, r, 0x000426D6u);              /* 0x0426D2 */
    if (rd32(m, r->a[0]) != 0x000C7614u || Bb_0C7614(m, r) < 0)
        return -1;
    r->a[7] += (uint32_t)(int32_t)(int16_t)r->d[4]; /* 0x0426D6 */
    for (unsigned i = 0; i < 5u; ++i)           /* 0x0426D8 movem.l */
        r->d[i] = saved.d[i];
    for (unsigned i = 0; i < 3u; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;                          /* 0x0426DC */
    return 0;
}

/* ROM 0x0DA632: switch the attack script and spawn effect 0x24 when ready. */
static int h_0DA632(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint8_t flags = rd8(m, obj + 0x6Du);
    if ((flags & 2u) && (rd8(m, obj + 2u) & 0x80u)) { /* 0x0DA632-0x0DA640 */
        wr8(m, obj + 0x6Du, flags & ~2u);       /* 0x0DA642 */
        wr32(m, obj + 0x22u, 0x000D9FACu);     /* 0x0DA648 */
        push_long(m, r, obj);                   /* 0x0DA650 */
        push_word(m, r, 1u);                    /* 0x0DA652 */
        push_long(m, r, 0x000DA65Cu);          /* 0x0DA656 */
        if (Bb_01B308(m, r) < 0)
            return -1;
        r->a[7] += 6u;                          /* 0x0DA65C */
        push_word(m, r, 0u);                    /* 0x0DA660 */
        push_long(m, r, rd32(m, obj + 6u));     /* 0x0DA664 */
        push_long(m, r, rd32(m, obj + 0xAu));   /* 0x0DA668 */
        push_long(m, r, obj);                   /* 0x0DA66C */
        push_word(m, r, 0x24u);                 /* 0x0DA66E */
        push_long(m, r, 0x000DA678u);          /* 0x0DA672 */
        if (h_042694(m, r) < 0)
            return -1;
        r->a[7] += 16u;                         /* 0x0DA678 */
    }
    r->a[7] += 4u;                             /* 0x0DA67C */
    return 0;
}

/* ROM 0x0DA262: process the pending jump, then update the enemy's attack. */
static int h_0DA266(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000DA26Au);              /* 0x0DA266 */
    if (h_0DA586(m, r) < 0)
        return -1;
    push_long(m, r, 0x000DA26Eu);              /* 0x0DA26A */
    if (h_0DA632(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0DA26E */
    return 0;
}

static int h_0DA262(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000DA266u);              /* 0x0DA262 */
    if (h_0DA67E(m, r) < 0)
        return -1;
    return h_0DA266(m, r);                     /* 0x0DA266 */
}

/* ROM 0x0DA4F2: enter the pause state or continue with jump and attack updates. */
static int h_0DA4F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    if (rd8(m, obj + 0x66u) == 0u)              /* 0x0DA4F2-0x0DA4F6 */
        return h_0DA262(m, r);                 /* 0x0DA538 tail call */
    wr16(m, obj + 0x64u, rd16(m, obj + 0xAu));  /* 0x0DA4F8 */
    wr32(m, r->a[4], 0x000DA544u);             /* 0x0DA4FE / 0x0DA53C */
    r->a[7] += 4u;                             /* 0x0DA542 */
    return 0;
}

int Bb_0DA222(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    wr8(m, obj + 2u, rd8(m, obj + 2u) & ~0x18u); /* 0x0DA222-0x0DA228 */
    if (rd8(m, obj + 0x6Du) & 2u)              /* 0x0DA22E-0x0DA234 */
        return h_0DA266(m, r);

    push_long(m, r, 0x000DA23Au);              /* 0x0DA236 */
    if (h_0DA6C4(m, r) < 0)
        return -1;
    push_long(m, r, 0x000DA23Eu);              /* 0x0DA23A */
    h_0DA2B0(m, r);
    push_long(m, r, 0x000DA242u);              /* 0x0DA23E */
    h_0DA27C(m, r);
    r->d[0] = rd8(m, obj + 0x6Fu);             /* 0x0DA242-0x0DA244 */
    uint32_t fn = rd32(m, 0x000DA270u + r->d[0] * 4u); /* 0x0DA248 */
    push_long(m, r, 0x000DA24Eu);
    switch (fn) {
    case 0x000DA338u: h_0DA338(m, r); break;
    case 0x000DA308u: h_0DA308(m, r); break;
    case 0x000DA340u: h_0DA340(m, r); break;
    default: return -1;
    }
    push_long(m, r, 0x000DA254u);              /* 0x0DA250 */
    h_0DA28A(m, r);
    wr32(m, r->a[4], 0x000DA222u);             /* 0x0DA254 */
    push_long(m, r, 0x000DA25Eu);              /* 0x0DA25A */
    h_0DA6AA(m, r);
    return h_0DA4F2(m, r);                     /* 0x0DA25E */
}
