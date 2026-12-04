/* ROM 0x0DA4F2: enter the pause state or continue with jump and attack updates. */
#include "bb_auto.h"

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

int Bb_0DA4F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    if (rd8(m, obj + 0x66u) == 0u)              /* 0x0DA4F2-0x0DA4F6 */
        return h_0DA262(m, r);                 /* 0x0DA538 tail call */
    wr16(m, obj + 0x64u, rd16(m, obj + 0xAu));  /* 0x0DA4F8 */
    wr32(m, r->a[4], 0x000DA544u);             /* 0x0DA4FE / 0x0DA53C */
    r->a[7] += 4u;                             /* 0x0DA542 */
    return 0;
}
