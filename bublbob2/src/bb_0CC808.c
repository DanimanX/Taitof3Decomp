/* ROM 0x0CC808: boss phase-2 state 0 dispatcher: run substate +0x73 (0x0CC8C6,
 * 0x0CC9FA, 0x0CCAA8, 0x0CCBBE, 0x0CCC52); when HP +0x60 drops below A5+0x6EF2
 * inside X=[0x60..0xE0], advance +0x70, play sound 0x5A, spawn shot 0x31, and
 * reset +0x73 = 0.
 * Fixed (stack compare): the 0x0CC80E jsr pushes return 0x0CC814, not 0x0CC816. */
#include "bb_auto.h"

/* ROM 0x042694: dispatch a shot by its ROM descriptor and marshal its extra words. */
static int h_042694(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];
    uint16_t command = rd16(m, sp + 4u);
    uint32_t descriptor = 0x000426DEu + (uint32_t)((int32_t)(int16_t)command * 8);
    uint32_t extra = sp + 20u;
    uint16_t count = rd16(m, sp + 18u);
    uint32_t fn;

    push_movem(m, r, 0x471Fu);                         /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                        /* 0x042698 */
    r->d[0] = set_word(r->d[0], command);              /* 0x04269C */
    r->a[1] = rd32(m, descriptor);                     /* 0x0426A4 */
    r->a[0] = descriptor + 4u;
    r->d[1] = rd32(m, sp + 14u);                       /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);                       /* 0x0426AA */
    r->a[2] = extra;                                   /* 0x0426AE */
    for (unsigned i = count; i != 0u; --i)             /* 0x0426B8-0x0426C4 */
        push_word(m, r, rd16(m, extra + (i - 1u) * 2u));
    r->d[3] = set_word(r->d[3], 0xFFFFu);
    r->d[4] = set_word(r->d[4], (uint16_t)(18u + 2u * count));
    push_long(m, r, r->a[6]);                          /* 0x0426C8 */
    push_long(m, r, r->a[1]);                          /* 0x0426CA */
    push_long(m, r, r->d[1]);                          /* 0x0426CC */
    push_long(m, r, r->d[2]);                          /* 0x0426CE */
    push_word(m, r, command);                          /* 0x0426D0 */
    push_long(m, r, 0x000426D6u);                      /* 0x0426D2 */
    fn = rd32(m, r->a[0]);
    if (fn == 0x000C3EFEu) {
        if (Bb_0C3EFE(m, r) < 0) return -1;
    } else if (fn == 0x000C5994u) {
        if (Bb_0C5994(m, r) < 0) return -1;
    } else if (fn == 0x000C5AB0u) {
        if (Bb_0C5AB0(m, r) < 0) return -1;
    } else {
        return -1;
    }
    for (unsigned i = 0; i < 5; ++i)                   /* 0x0426D6-0x0426D8 */
        r->d[i] = saved.d[i];
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;                                 /* 0x0426DC rts */
    return 0;
}

/* ROM 0x0CC8C6: boss phase-2 circular sweep (+0x73 == 0). */
static int h_0CC8C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t d0, d1;
    uint16_t spd, thresh;

    d1 = r->d[5];
    d1 = (d1 >> 16) | (d1 << 16);
    spd = (uint16_t)((uint16_t)d1 << 5);
    d1 = (d1 & 0xFFFF0000u) | spd;
    d0 = rd8(m, a6 + 0x62u);
    r->d[0] = d0;
    r->d[1] = d1;

    push_word(m, r, (uint16_t)d0);
    push_word(m, r, spd);
    push_long(m, r, 0u);
    push_long(m, r, 0u);
    push_long(m, r, 0x000CC8E8u);
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    d0 = rd32(m, r->a[7] + 4u);
    d1 = rd32(m, r->a[7]);
    r->a[7] += 0x0Cu;
    r->d[0] = d0;
    r->d[1] = d1;

    if (rd8(m, a6 + 0x71u) != 0u)
        wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) - 2u));
    else
        wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) + 2u));
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d0);
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d1);

    thresh = rd16(m, a5 + 0x6EE2u);
    r->d[0] = set_word(r->d[0], thresh);
    if ((int16_t)thresh >= (int16_t)rd16(m, a6 + 0x60u)) {
        wr16(m, a5 + 0x6EE2u, (uint16_t)(thresh - 3u));
        wr8(m, a6 + 0x73u, (uint8_t)(rd8(m, a6 + 0x73u) + 1u));
        wr32(m, a6 + 0x26u, 0x000CC358u);
        wr32(m, a6 + 0x2Au, 0x000CC358u);
        wr16(m, a6 + 0x2Eu, 0u);
        wr8(m, a5 + 0x6EE1u, 0x3Cu);
        push_word(m, r, 0u);
        push_long(m, r, rd32(m, a6 + 6u));
        push_long(m, r, rd32(m, a6 + 0x0Au));
        push_long(m, r, a6);
        push_word(m, r, 0x32u);
        push_long(m, r, 0x000CC94Eu);
        if (h_042694(m, r) < 0)
            return -1;
        r->a[7] += 0x10u;
    } else {
        uint8_t ang, b;
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 1u));
        ang = rd8(m, a6 + 0x62u);
        b = (uint8_t)(ang - 0x40u);
        r->d[0] = b;
        if (b & 0x80u)
            wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~1u));
    }

    if ((rd8(m, a6 + 0x76u) & 0x0Cu) != 0u &&
        (int8_t)rd8(m, a5 + 0x6EF6u) >= 10) {
        uint16_t t = (uint16_t)(rd16(m, a5 + 0x6EE6u) - 1u);
        wr16(m, a5 + 0x6EE6u, t);
        if (t & 0x8000u) {
            uint16_t idx = rd8(m, a5 + 0x6EF6u);
            uint16_t reload = rd16(m, 0x000CC9BAu + (uint32_t)(idx * 2u));
            r->d[0] = reload;
            wr16(m, a5 + 0x6EE6u, reload);
            push_word(m, r, 0u);
            push_long(m, r, rd32(m, a6 + 6u));
            push_long(m, r, rd32(m, a6 + 0x0Au));
            push_long(m, r, a6);
            push_word(m, r, 0x17u);
            push_long(m, r, 0x000CC9B4u);
            if (h_042694(m, r) < 0)
                return -1;
            r->a[7] += 0x10u;
        }
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0CC9FA: boss phase-2 windup (+0x73 == 1). */
static int h_0CC9FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t t = (uint8_t)(rd8(m, a5 + 0x6EE1u) - 1u);

    wr8(m, a5 + 0x6EE1u, t);
    if (t & 0x80u) {
        uint32_t a0 = rd32(m, a6 + 0x7Cu);
        uint16_t ang;
        uint8_t b;

        r->a[0] = a0;
        r->d[0] = 0u;
        push_long(m, r, rd32(m, a0 + 6u));
        push_long(m, r, rd32(m, a0 + 0x0Au));
        push_long(m, r, rd32(m, a6 + 6u));
        push_long(m, r, rd32(m, a6 + 0x0Au));
        push_word(m, r, 0u);
        push_long(m, r, 0u);
        push_long(m, r, 0x000CCA26u);
        if (Bb_0BDC16(m, r) < 0)
            return -1;
        ang = (uint16_t)((rd16(m, r->a[7] + 4u) >> 8) & 0xFFu);
        r->d[1] = rd32(m, r->a[7]);
        r->a[7] += 0x16u;
        r->d[0] = ang;

        push_word(m, r, ang);
        push_word(m, r, 0x0040u);
        push_long(m, r, 0u);
        push_long(m, r, 0u);
        push_long(m, r, 0x000CCA4Eu);
        if (Bb_0BDD3E(m, r) < 0)
            return -1;
        wr32(m, a6 + 0x68u, rd32(m, r->a[7] + 4u));
        wr32(m, a6 + 0x6Cu, rd32(m, r->a[7]));
        r->a[7] += 0x0Cu;

        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~1u));
        b = (uint8_t)(r->d[0] + 0x40u);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if (b & 0x80u)
            wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 1u));
        wr8(m, a6 + 0x73u, (uint8_t)(rd8(m, a6 + 0x73u) + 1u));
        wr16(m, a5 + 0x6EE4u, 0u);
    } else {
        uint32_t d0 = t;
        if ((t & 0xF0u) == t) {
            r->d[0] = d0;
            push_word(m, r, 0u);
            push_long(m, r, rd32(m, a6 + 6u));
            push_long(m, r, rd32(m, a6 + 0x0Au));
            push_long(m, r, a6);
            push_word(m, r, 0x32u);
            push_long(m, r, 0x000CCAA2u);
            if (h_042694(m, r) < 0)
                return -1;
            r->a[7] += 0x10u;
        } else {
            r->d[0] = (uint32_t)(uint8_t)(t & 0xF0u);
        }
    }
    r->a[7] += 4u;
    return 0;
}

int Bb_0CC808(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t d0 = rd8(m, a6 + 0x73u);                 /* 0x0CC808-0x0CC80A */
    uint16_t thresh;

    r->d[0] = d0;
    push_long(m, r, 0x000CC814u);                      /* 0x0CC80E jsr ([$cc8b2,pc,d0.w*4]) */
    switch (d0) {
    case 0:
        if (h_0CC8C6(m, r) < 0) return -1;
        break;
    case 1:
        if (h_0CC9FA(m, r) < 0) return -1;
        break;
    case 2:
        if (Bb_0CCAA8(m, r) < 0) return -1;
        break;
    case 3:
        if (Bb_0CCBBE(m, r) < 0) return -1;
        break;
    case 4:
        if (Bb_0CCC52(m, r) < 0) return -1;
        break;
    default:
        return -1;
    }

    thresh = rd16(m, a5 + 0x6EF2u);                    /* 0x0CC816 */
    r->d[0] = set_word(r->d[0], thresh);
    if ((int16_t)rd16(m, a6 + 0x60u) < (int16_t)thresh && /* 0x0CC81A-0x0CC81E ble */
        (int16_t)rd16(m, a6 + 6u) >= 0x0060 &&         /* 0x0CC822-0x0CC828 blt */
        (int16_t)rd16(m, a6 + 6u) <= 0x00E0) {         /* 0x0CC82C-0x0CC832 bgt */
        wr8(m, a6 + 0x70u, (uint8_t)(rd8(m, a6 + 0x70u) + 1u)); /* 0x0CC834 */
        if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x021Cu) == 0u ||
            rd8(m, a5 - 0x326Bu) == 2u) {              /* 0x0CC838-0x0CC858 */
            wr16(m, a5 - 0x32B4u, 0x005Au);            /* 0x0CC85A */
            push_word(m, r, 0x005Au);                  /* 0x0CC860 */
            push_long(m, r, 0x000CC86Au);              /* 0x0CC864 jsr 0x0F42E6 */
            if (Bb_0F42E6(m, r) < 0)
                return -1;
            r->a[7] += 2u;                             /* 0x0CC86A */
        }
        wr8(m, a6 + 0x62u, 0u);                        /* 0x0CC86C */
        wr16(m, a5 + 0x6EE4u, 0x00B4u);                /* 0x0CC870 */
        push_word(m, r, 0u);                           /* 0x0CC876 */
        push_long(m, r, rd32(m, a6 + 6u));             /* 0x0CC87A */
        push_long(m, r, rd32(m, a6 + 0x0Au));          /* 0x0CC87E */
        push_long(m, r, a6);                           /* 0x0CC882 */
        push_word(m, r, 0x31u);                        /* 0x0CC884 */
        push_long(m, r, 0x000CC88Eu);                  /* 0x0CC888 jsr 0x042694 */
        if (h_042694(m, r) < 0)
            return -1;
        r->a[7] += 0x10u;                              /* 0x0CC88E */
        wr32(m, a6 + 0x26u, 0x000CC358u);              /* 0x0CC892 */
        wr32(m, a6 + 0x2Au, 0x000CC358u);              /* 0x0CC89A */
        wr16(m, a6 + 0x2Eu, 0u);                       /* 0x0CC8A2 */
        wr16(m, a5 + 0x6EE2u, rd16(m, a6 + 0x60u));    /* 0x0CC8A6 */
        wr8(m, a6 + 0x73u, 0u);                        /* 0x0CC8AC */
    }
    r->a[7] += 4u;                                     /* 0x0CC8B0 rts */
    return 0;
}
