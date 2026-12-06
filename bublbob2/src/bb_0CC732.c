/* ROM 0x0CC732: main boss AI tick: clear +2 bits 3/4/6, set hitbox +0x16=6,
 * attr +0x18=0x3033, handler A4=0x0CC732; update shot speed +0x78 (0x0CD4B0),
 * rank/anger flags +0x76/A5+0x6EF6 (0x0CD502), movement speed D5 (0x0CC7DE),
 * dispatch phase +0x70 (0x0CC7EC: 0x0CC808 / 0x0CCCBC / 0x0CCD30), handle hit/HP
 * transition (0x0CCFE2), and update GFX HP bar / indicator (0x0D1788). */
/* Fixed (stack check): fix movem mask 0x1F3Fu, bsr/jsr return frames, and A0/A1 before 0x01B434 in 0x0CC732/0x0D1788. */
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

    push_movem(m, r, 0x471Fu);
    r->a[6] = rd32(m, sp + 6u);
    r->d[0] = set_word(r->d[0], command);
    r->a[1] = rd32(m, descriptor);
    r->a[0] = descriptor + 4u;
    r->d[1] = rd32(m, sp + 14u);
    r->d[2] = rd32(m, sp + 10u);
    r->a[2] = extra;
    for (unsigned i = count; i != 0u; --i)
        push_word(m, r, rd16(m, extra + (i - 1u) * 2u));
    r->d[3] = set_word(r->d[3], 0xFFFFu);
    r->d[4] = set_word(r->d[4], (uint16_t)(18u + 2u * count));
    push_long(m, r, r->a[6]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[2]);
    push_word(m, r, command);
    push_long(m, r, 0x000426D6u);
    fn = rd32(m, r->a[0]);
    if (fn == 0x000C3EFEu) {
        if (Bb_0C3EFE(m, r) < 0) return -1;
    } else if (fn == 0x000C5994u) {
        if (Bb_0C5994(m, r) < 0) return -1;
    } else if (fn == 0x000C5AB0u) {
        if (Bb_0C5AB0(m, r) < 0) return -1;
    } else if (fn == 0x000C8DEAu) {
        if (Bb_0C8DEA(m, r) < 0) return -1;
    } else {
        return -1;
    }
    for (unsigned i = 0; i < 5; ++i)
        r->d[i] = saved.d[i];
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x0CD4B0: load shot cooldown +0x78 from table 0x0CD4C2 indexed by A5+0x6D3C. */
static void h_0CD4B0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = rd16(m, r->a[5] + 0x6D3Cu);           /* 0x0CD4B2 */

    r->d[0] = d0;
    wr16(m, r->a[6] + 0x78u, rd16(m, 0x000CD4C2u + (uint32_t)((int32_t)(int16_t)d0 * 2))); /* 0x0CD4B6 */
    r->a[7] += 4u;                                     /* 0x0CD4C0 rts */
}

/* ROM 0x0CD502: update boss player-count flags (+0x76 bits 2/3) and anger level A5+0x6EF6. */
static void h_0CD502(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t a0 = a5 - 0x3280u;                        /* 0x0CD50E */
    uint16_t d0, d1 = 0u;

    wr8(m, a6 + 0x76u, (uint8_t)(rd8(m, a6 + 0x76u) & ~0x0Cu)); /* 0x0CD502-0x0CD508 */
    for (d0 = 3u; d0 != 0xFFFFu; d0--) {               /* 0x0CD514-0x0CD520 */
        if (rd8(m, a0 + (uint32_t)d0) == 2u)
            d1++;
    }
    if (d1 == 1u)                                      /* 0x0CD524 */
        wr8(m, a6 + 0x76u, (uint8_t)(rd8(m, a6 + 0x76u) | 0x04u)); /* 0x0CD52A */
    else if (d1 == 2u)                                 /* 0x0CD532 */
        wr8(m, a6 + 0x76u, (uint8_t)(rd8(m, a6 + 0x76u) | 0x08u)); /* 0x0CD538 */

    if (!(rd8(m, a6 + 0x76u) & 0x10u)) {               /* 0x0CD53E */
        wr16(m, a5 + 0x6EE8u, (uint16_t)(rd16(m, a5 + 0x6EE8u) + 1u)); /* 0x0CD546 */
        r->a[0] = a0;
        r->d[0] = 0x0000FFFFu;
        r->d[1] = d1;
        r->a[7] += 4u;                                 /* 0x0CD550 beq -> rts */
        return;
    }

    wr8(m, a6 + 0x76u, (uint8_t)(rd8(m, a6 + 0x76u) & ~0x20u)); /* 0x0CD554 */
    a0 = a5 + 0x024Au;                                 /* 0x0CD55A */
    d1 = 0u;                                           /* 0x0CD55E */
    for (d0 = 3u; d0 != 0xFFFFu; d0--) {               /* 0x0CD560-0x0CD572 */
        if (rd8(m, a0 + (uint32_t)d0) == 1u) {
            wr8(m, a6 + 0x76u, (uint8_t)(rd8(m, a6 + 0x76u) | 0x20u)); /* 0x0CD56A */
            break;
        }
    }
    wr8(m, a5 + 0x6EF6u, 0u);                          /* 0x0CD576 */
    if (rd8(m, a6 + 0x76u) & 0x20u)                    /* 0x0CD57A */
        wr8(m, a5 + 0x6EF6u, 4u);                      /* 0x0CD582 */

    d0 = rd16(m, a5 + 0x6EE8u) >> 4;                   /* 0x0CD588-0x0CD58C */
    if ((int16_t)d0 >= 0x20)                           /* 0x0CD58E-0x0CD592 blt */
        d0 = 0x1Fu;                                    /* 0x0CD594 */
    d1 = (0x1Fu - (uint8_t)d0) & 0xFFu;                /* 0x0CD598-0x0CD59C */
    wr8(m, a5 + 0x6EF6u, (uint8_t)(rd8(m, a5 + 0x6EF6u) + (uint8_t)d1)); /* 0x0CD59E */
    if ((int8_t)rd8(m, a5 + 0x6EF6u) > 0x1F)           /* 0x0CD5A2-0x0CD5A8 ble */
        wr8(m, a5 + 0x6EF6u, 0x1Fu);                   /* 0x0CD5AA */

    a0 = a5 - 0x3280u;                                 /* 0x0CD5B0 */
    uint32_t a1 = a5 + 0x0272u;                        /* 0x0CD5B4 */
    uint32_t a2 = a5 + 0x6EEAu;                        /* 0x0CD5B8 */
    for (d0 = 3u; d0 != 0xFFFFu; d0--) {               /* 0x0CD5BC-0x0CD5DE */
        if (rd8(m, a0) == 2u) {                        /* 0x0CD5BE */
            uint8_t prev = rd8(m, a2);                 /* 0x0CD5C4 */
            d1 = (d1 & 0xFF00u) | prev;
            if ((int8_t)prev > (int8_t)rd8(m, a1))     /* 0x0CD5C6-0x0CD5C8 ble */
                wr16(m, a5 + 0x6EE8u, (uint16_t)(rd16(m, a5 + 0x6EE8u) + 0x80u)); /* 0x0CD5CA */
            wr8(m, a2, rd8(m, a1));                    /* 0x0CD5D0 */
        }
        a0 += 1u; a1 += 1u; a2 += 1u;
    }
    if ((int16_t)rd16(m, a5 + 0x6EE8u) > 0x7000)       /* 0x0CD5E2-0x0CD5E8 ble */
        wr16(m, a5 + 0x6EE8u, 0x7000u);                /* 0x0CD5EA */
    if ((int8_t)rd8(m, a5 + 0x6EF6u) < 0)              /* 0x0CD5F0-0x0CD5F4 bpl */
        wr8(m, a5 + 0x6EF6u, 0u);                      /* 0x0CD5F6 */
    r->a[0] = a0; r->a[1] = a1; r->a[2] = a2;
    r->d[0] = 0x0000FFFFu; r->d[1] = d1;
    r->a[7] += 4u;                                     /* 0x0CD5FA rts */
}

/* ROM 0x0CC8C6: boss phase-2 circular sweep. */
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
    if (Bb_0BDD3E(m, r) < 0) return -1;
    d0 = rd32(m, r->a[7] + 4u);
    d1 = rd32(m, r->a[7]);
    r->a[7] += 0x0Cu;
    r->d[0] = d0; r->d[1] = d1;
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
        if (h_042694(m, r) < 0) return -1;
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

    if ((rd8(m, a6 + 0x76u) & 0x0Cu) != 0u && (int8_t)rd8(m, a5 + 0x6EF6u) >= 10) {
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
            if (h_042694(m, r) < 0) return -1;
            r->a[7] += 0x10u;
        }
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0CC9FA: boss phase-2 windup. */
static int h_0CC9FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t t = (uint8_t)(rd8(m, a5 + 0x6EE1u) - 1u);

    wr8(m, a5 + 0x6EE1u, t);
    if (t & 0x80u) {
        uint32_t a0 = rd32(m, a6 + 0x7Cu);
        uint16_t ang;
        uint8_t b;
        r->a[0] = a0; r->d[0] = 0u;
        push_long(m, r, rd32(m, a0 + 6u));
        push_long(m, r, rd32(m, a0 + 0x0Au));
        push_long(m, r, rd32(m, a6 + 6u));
        push_long(m, r, rd32(m, a6 + 0x0Au));
        push_word(m, r, 0u);
        push_long(m, r, 0u);
        push_long(m, r, 0x000CCA26u);
        if (Bb_0BDC16(m, r) < 0) return -1;
        ang = (uint16_t)((rd16(m, r->a[7] + 4u) >> 8) & 0xFFu);
        r->d[1] = rd32(m, r->a[7]);
        r->a[7] += 0x16u;
        r->d[0] = ang;
        push_word(m, r, ang);
        push_word(m, r, 0x0040u);
        push_long(m, r, 0u);
        push_long(m, r, 0u);
        push_long(m, r, 0x000CCA4Eu);
        if (Bb_0BDD3E(m, r) < 0) return -1;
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
            if (h_042694(m, r) < 0) return -1;
            r->a[7] += 0x10u;
        } else {
            r->d[0] = (uint32_t)(uint8_t)(t & 0xF0u);
        }
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0CC808: boss phase-2 state 0 dispatcher. */
static int h_0CC808(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t d0 = rd8(m, a6 + 0x73u);
    uint16_t thresh;

    r->d[0] = d0;
    push_long(m, r, 0x000CC814u);
    switch (d0) {
    case 0: if (h_0CC8C6(m, r) < 0) return -1; break;
    case 1: if (h_0CC9FA(m, r) < 0) return -1; break;
    case 2: if (Bb_0CCAA8(m, r) < 0) return -1; break;
    case 3: if (Bb_0CCBBE(m, r) < 0) return -1; break;
    case 4: if (Bb_0CCC52(m, r) < 0) return -1; break;
    default: return -1;
    }

    thresh = rd16(m, a5 + 0x6EF2u);
    r->d[0] = set_word(r->d[0], thresh);
    if ((int16_t)rd16(m, a6 + 0x60u) < (int16_t)thresh &&
        (int16_t)rd16(m, a6 + 6u) >= 0x0060 &&
        (int16_t)rd16(m, a6 + 6u) <= 0x00E0) {
        wr8(m, a6 + 0x70u, (uint8_t)(rd8(m, a6 + 0x70u) + 1u));
        if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x021Cu) == 0u ||
            rd8(m, a5 - 0x326Bu) == 2u) {
            wr16(m, a5 - 0x32B4u, 0x005Au);
            push_word(m, r, 0x005Au);
            push_long(m, r, 0x000CC86Au);
            if (Bb_0F42E6(m, r) < 0) return -1;
            r->a[7] += 2u;
        } else {
            push_word(m, r, 0x005Au);                   /* 0x0CC84C move.w #$5a,-(a7) */
            r->a[7] += 2u;                             /* 0x0CC854 adda.w #2,a7 */
        }
        wr8(m, a6 + 0x62u, 0u);
        wr16(m, a5 + 0x6EE4u, 0x00B4u);
        push_word(m, r, 0u);
        push_long(m, r, rd32(m, a6 + 6u));
        push_long(m, r, rd32(m, a6 + 0x0Au));
        push_long(m, r, a6);
        push_word(m, r, 0x31u);
        push_long(m, r, 0x000CC88Eu);
        if (h_042694(m, r) < 0) return -1;
        r->a[7] += 0x10u;
        wr32(m, a6 + 0x26u, 0x000CC358u);
        wr32(m, a6 + 0x2Au, 0x000CC358u);
        wr16(m, a6 + 0x2Eu, 0u);
        wr16(m, a5 + 0x6EE2u, rd16(m, a6 + 0x60u));
        wr8(m, a6 + 0x73u, 0u);
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0CCCBC: boss phase-2 -> phase-1 transition (+0x70 == 1). */
static int h_0CCCBC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t t;

    wr8(m, a6 + 0x76u, (uint8_t)(rd8(m, a6 + 0x76u) | 2u)); /* 0x0CCCBC */
    t = (uint16_t)(rd16(m, a5 + 0x6EE4u) - 1u);       /* 0x0CCCC2 */
    wr16(m, a5 + 0x6EE4u, t);
    if (t & 0x8000u) {                                 /* 0x0CCCC6 bpl */
        uint32_t a0 = rd32(m, a6 + 0x7Cu);             /* 0x0CCCD8 */
        uint32_t d0 = 0u;                              /* 0x0CCCDC */
        int16_t dx, dy;
        wr8(m, a6 + 0x76u, (uint8_t)(rd8(m, a6 + 0x76u) & ~2u)); /* 0x0CCCC8 */
        wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x20u)); /* 0x0CCCCE */
        wr8(m, a6 + 0x70u, (uint8_t)(rd8(m, a6 + 0x70u) + 1u)); /* 0x0CCCD4 */
        dx = (int16_t)(rd16(m, a6 + 6u) - rd16(m, a0 + 6u)); /* 0x0CCCDE-0x0CCCE2 */
        if (dx < 0) d0 += 1u;                          /* 0x0CCCE6-0x0CCCE8 */
        dy = (int16_t)(rd16(m, a6 + 0x0Au) - rd16(m, a0 + 0x0Au)); /* 0x0CCCEA-0x0CCCEE */
        if (dy < 0) d0 += 2u;                          /* 0x0CCCF2-0x0CCCF4 */
        wr8(m, a6 + 0x62u, rd8(m, 0x000CCD2Cu + d0));  /* 0x0CCCF6 */
        r->a[0] = a0;
        r->d[0] = d0;
        r->d[1] = set_word(r->d[1], (uint16_t)dy);
    } else {
        uint32_t d0 = rd16(m, a5 + 0x6EE4u);           /* 0x0CCCFE-0x0CCD00 */
        r->d[0] = d0;
        if ((d0 & 3u) == 0u) {                         /* 0x0CCD04-0x0CCD0C */
            push_word(m, r, 0u);                       /* 0x0CCD0E */
            push_long(m, r, rd32(m, a6 + 6u));         /* 0x0CCD12 */
            push_long(m, r, rd32(m, a6 + 0x0Au));      /* 0x0CCD16 */
            push_long(m, r, a6);                       /* 0x0CCD1A */
            push_word(m, r, 0x32u);                    /* 0x0CCD1C */
            push_long(m, r, 0x000CCD26u);              /* 0x0CCD20 jsr 0x042694 */
            if (h_042694(m, r) < 0) return -1;
            r->a[7] += 0x10u;                          /* 0x0CCD26 */
        }
    }
    r->a[7] += 4u;                                     /* 0x0CCD2A rts */
    return 0;
}

/* ROM 0x0CCE32: diagonal bounce movement for phase 1. */
static void h_0CCE32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t sv_d5 = r->d[5];
    uint32_t d0;

    push_long(m, r, sv_d5);                            /* 0x0CCE32 movem.l d5,-(a7) */
    push_long(m, r, 0x000CCE3Au);                      /* 0x0CCE36 bsr.w 0x0CCEAC */
    d0 = rd16(m, a6 + 0x60u) >> 1;                     /* 0x0CCEAC-0x0CCEB0 */
    d0 = rd32(m, 0x000CCEFEu + d0 * 4u);               /* 0x0CCEB2 */
    r->d[5] += d0;                                     /* 0x0CCEBA */
    if (rd8(m, a6 + 0x76u) & 0x20u)                    /* 0x0CCEBC */
        r->d[5] += 0x00008000u;                        /* 0x0CCEC4 */
    if (!(rd8(m, a6 + 0x76u) & 0x01u)) {               /* 0x0CCECA */
        if ((rd8(m, a6 + 1u) & 0x02u) || (rd8(m, a6 + 1u) & 0x01u)) { /* 0x0CCED2-0x0CCEE0 */
            wr8(m, a6 + 0x77u, (uint8_t)(rd8(m, a6 + 0x77u) + 1u)); /* 0x0CCEE2 */
            if ((int8_t)rd8(m, a6 + 0x77u) >= 2)       /* 0x0CCEE6-0x0CCEEC blt */
                wr8(m, a6 + 0x76u, (uint8_t)(rd8(m, a6 + 0x76u) | 1u)); /* 0x0CCEEE */
            else
                r->d[5] += 0x00008000u;                /* 0x0CCEF6 */
        } else {
            r->d[5] += 0x00008000u;                    /* 0x0CCEF6 */
        }
    }
    r->a[7] += 4u;                                     /* 0x0CCEFC rts */

    d0 = rd8(m, a6 + 0x62u);                           /* 0x0CCE3A-0x0CCE3C */
    push_long(m, r, 0x000CCE46u);                      /* 0x0CCE40 jsr ([$cce6c,pc,d0.w*4]) */
    switch (d0) {                                      /* 0x0CCE40 */
    case 0:
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[5]);  /* 0x0CCE84 */
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - r->d[5]); /* 0x0CCE88 */
        break;
    case 1:
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) - r->d[5]);  /* 0x0CCE8E */
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - r->d[5]); /* 0x0CCE92 */
        break;
    case 2:
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) - r->d[5]);  /* 0x0CCE98 */
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + r->d[5]); /* 0x0CCE9C */
        break;
    case 3:
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[5]);  /* 0x0CCEA2 */
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + r->d[5]); /* 0x0CCEA6 */
        break;
    default:
        break;
    }
    r->a[7] += 4u;                                     /* 0x0CCE8C.. rts */

    d0 = rd8(m, a6 + 0x62u);                           /* 0x0CCE48-0x0CCE4A */
    r->d[0] = d0;
    if (rd16(m, 0x000CCE7Cu + d0 * 2u) == 0u)          /* 0x0CCE4E */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~1u)); /* 0x0CCE58 */
    else
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 1u));  /* 0x0CCE60 */
    r->d[5] = sv_d5;                                   /* 0x0CCE66 movem.l (a7)+,d5 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                     /* 0x0CCE6A rts */
}

/* ROM 0x0CD3D2: select phase-1 animation script by HP threshold A5+0x6EF0 and direction. */
static void h_0CD3D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t d0 = rd16(m, a5 + 0x6EF0u);
    uint32_t script;

    r->d[0] = set_word(r->d[0], d0);
    if ((int16_t)d0 > (int16_t)rd16(m, a6 + 0x60u)) {  /* 0x0CD3D6-0x0CD3DA bgt */
        script = 0x000CC34Cu;                          /* 0x0CD42C */
    } else {
        d0 = rd8(m, a6 + 0x62u);                       /* 0x0CD3DC-0x0CD3DE */
        r->d[0] = d0;
        r->a[0] = 0x000CD44Cu;                         /* 0x0CD3E2 */
        script = (rd8(m, 0x000CD44Cu + d0) == 0u) ? 0x000CC2D8u : 0x000CC2E4u; /* 0x0CD3E6 */
    }
    if (rd32(m, a6 + 0x26u) != script) {
        wr32(m, a6 + 0x26u, script);
        wr32(m, a6 + 0x2Au, script);
        wr16(m, a6 + 0x2Eu, 0u);
    }
    r->a[7] += 4u;                                     /* 0x0CD44A rts */
}

/* ROM 0x0CD450: return D0=0 if an active state-2 player is within 0x78 px in front, else -1. */
static void h_0CD450(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t a0 = a5 - 0x3280u;
    uint32_t a1 = a5 - 0x36B8u;
    int i;

    for (i = 3; i >= 0; i--) {                         /* 0x0CD45C-0x0CD4A4 */
        if (rd8(m, a0) == 2u) {                        /* 0x0CD45E */
            int16_t dx = !(rd8(m, a6) & 0x02u)
                ? (int16_t)(rd16(m, a1 + 6u) - rd16(m, a6 + 6u))
                : (int16_t)(rd16(m, a6 + 6u) - rd16(m, a1 + 6u));
            if (dx >= 0 && dx < 0x78) {
                int16_t dy = (int16_t)(rd16(m, a6 + 0x0Au) - rd16(m, a1 + 0x0Au));
                if (dy < 0) dy = (int16_t)(-dy);
                if (dy < 0x78) {
                    r->d[0] = 0u;                      /* 0x0CD498 */
                    r->a[7] += 4u;
                    return;
                }
            }
        }
        a0 += 1u; a1 += 0x80u;
    }
    r->d[0] = 0xFFFFFFFFu;                             /* 0x0CD4A8 */
    r->a[7] += 4u;                                     /* 0x0CD4AE rts */
}

/* ROM 0x0CCF1A: phase-1 attack trigger/windup/spread-shot state machine (+0x74). */
static int h_0CCF1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t d0 = rd8(m, a6 + 0x74u);

    r->d[0] = d0;
    push_long(m, r, 0x000CCF26u);                      /* 0x0CCF20 jsr ([$ccf2a,pc,d0.w*4]) */
    switch (d0) {                                      /* 0x0CCF20 */
    case 0:
        push_long(m, r, 0x000CCF3Au);                  /* 0x0CCF36 bsr 0x0CD450 */
        h_0CD450(m, r);
        if ((uint16_t)r->d[0] != 0u) {                 /* 0x0CCF3A */
            uint16_t step = (rd8(m, a6 + 0x76u) & 0x20u) ? 2u : 1u; /* 0x0CCF3E-0x0CCF48 */
            uint16_t cd = (uint16_t)(rd16(m, a6 + 0x64u) - step); /* 0x0CCF4A */
            r->d[0] = step;
            wr16(m, a6 + 0x64u, cd);
            if (cd & 0x8000u) {                        /* 0x0CCF4E bpl */
                wr16(m, a6 + 0x64u, rd16(m, a6 + 0x78u)); /* 0x0CCF50 */
                wr8(m, a5 + 0x6EE1u, 0x1Eu);           /* 0x0CCF56 */
                wr8(m, a6 + 0x74u, (uint8_t)(rd8(m, a6 + 0x74u) + 1u)); /* 0x0CCF5C */
            }
        }
        break;
    case 1: {
        uint8_t t = (uint8_t)(rd8(m, a5 + 0x6EE1u) - 1u); /* 0x0CCF62 */
        wr8(m, a5 + 0x6EE1u, t);
        if (t & 0x80u) {                               /* 0x0CCF66 bpl */
            wr8(m, a5 + 0x6EE1u, 0x1Eu);               /* 0x0CCF68 */
            wr8(m, a6 + 0x74u, (uint8_t)(rd8(m, a6 + 0x74u) + 1u)); /* 0x0CCF6E */
        } else {
            r->d[0] = t;
            if ((t & 0xF0u) == t) {                    /* 0x0CCF7A-0x0CCF82 */
                push_word(m, r, 0u);
                push_long(m, r, rd32(m, a6 + 6u));
                push_long(m, r, rd32(m, a6 + 0x0Au));
                push_long(m, r, a6);
                push_word(m, r, 0x32u);
                push_long(m, r, 0x000CCF9Cu);
                if (h_042694(m, r) < 0) return -1;
                r->a[7] += 0x10u;
            } else {
                r->d[0] = (uint32_t)(uint8_t)(t & 0xF0u);
            }
        }
        break;
    }
    case 2: {
        uint32_t a0 = rd32(m, a6 + 0x7Cu);             /* 0x0CCFA2 */
        int fire = 0;
        r->a[0] = a0;
        if (rd8(m, a6 + 0x76u) & 0x04u) {              /* 0x0CCFA6 */
            if (!(rd8(m, a0 + 1u) & 0x80u))            /* 0x0CCFAE */
                fire = 1;
        } else if (rd8(m, a6 + 0x76u) & 0x08u) {       /* 0x0CCFB8 */
            fire = 1;
        }
        if (fire) {
            push_word(m, r, 0u);
            push_long(m, r, rd32(m, a6 + 6u));
            push_long(m, r, rd32(m, a6 + 0x0Au));
            push_long(m, r, a6);
            push_word(m, r, 0x17u);
            push_long(m, r, 0x000CCFD8u);
            if (h_042694(m, r) < 0) return -1;
            r->a[7] += 0x10u;
        }
        wr8(m, a6 + 0x74u, 0u);                        /* 0x0CCFDC */
        break;
    }
    default:
        return -1;
    }
    r->a[7] += 4u;                                     /* handler rts -> 0x0CCF26 */
    r->a[7] += 4u;                                     /* 0x0CCF28 rts */
    return 0;
}

/* ROM 0x0CCD30: boss phase-1 main step (+0x70 == 2). */
static int h_0CCD30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x74u) == 0u) {                    /* 0x0CCD30 */
        uint32_t d0 = rd8(m, a6 + 0x62u);              /* 0x0CCD36-0x0CCD38 */
        uint8_t f1 = rd8(m, a6 + 1u), f2 = rd8(m, a6 + 2u);
        r->d[0] = d0;
        push_long(m, r, 0x000CCD42u);                  /* 0x0CCD3C jsr ([$ccd52,pc,d0.w*4]) */
        switch (d0) {                                  /* 0x0CCD3C */
        case 0:
            if (f1 & 0x04u) wr8(m, a6 + 0x62u, (f2 & 0x01u) ? 2u : 1u);
            else if (f2 & 0x01u) wr8(m, a6 + 0x62u, 3u);
            else r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(r->d[2] + 1u);
            break;
        case 1:
            if (f1 & 0x08u) wr8(m, a6 + 0x62u, (f2 & 0x01u) ? 3u : 0u);
            else if (f2 & 0x01u) wr8(m, a6 + 0x62u, 2u);
            else r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(r->d[2] + 1u);
            break;
        case 2:
            if (f1 & 0x08u) wr8(m, a6 + 0x62u, (f2 & 0x02u) ? 0u : 3u);
            else if (f2 & 0x02u) wr8(m, a6 + 0x62u, 1u);
            else r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(r->d[2] + 1u);
            break;
        case 3:
            if (f1 & 0x04u) wr8(m, a6 + 0x62u, (f2 & 0x02u) ? 1u : 2u);
            else if (f2 & 0x02u) wr8(m, a6 + 0x62u, 0u);
            else r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(r->d[2] + 1u);
            break;
        default:
            return -1;
        }
        r->a[7] += 4u;                                 /* handler rts -> 0x0CCD42 */
        push_long(m, r, 0x000CCD48u);                  /* 0x0CCD44 bsr.w 0x0CCE32 */
        h_0CCE32(m, r);
        push_long(m, r, 0x000CCD4Cu);                  /* 0x0CCD48 bsr.w 0x0CD3D2 */
        h_0CD3D2(m, r);
    }
    push_long(m, r, 0x000CCD50u);                      /* 0x0CCD4C bsr.w 0x0CCF1A */
    if (h_0CCF1A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                     /* 0x0CCD50 rts */
    return 0;
}

/* ROM 0x0CCFE2: apply sprite tint, blink/damage on bit 4 of +3(A6), and switch to 0x0CC776 at HP <= 0. */
static void h_0CCFE2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t d0 = rd16(m, a5 + 0x6EF0u);

    r->d[0] = set_word(r->d[0], d0);
    if ((int16_t)d0 <= (int16_t)rd16(m, a6 + 0x60u))   /* 0x0CCFE6-0x0CCFEA ble */
        wr8(m, a6 + 0x0Eu, 0xAAu);                     /* 0x0CCFF4 */
    else
        wr8(m, a6 + 0x0Eu, 0xAEu);                     /* 0x0CCFEC */

    if (rd8(m, a6 + 0x72u) != 0u) {                    /* 0x0CCFFA */
        wr8(m, a6 + 0x72u, (uint8_t)(rd8(m, a6 + 0x72u) - 1u)); /* 0x0CD000 */
        wr8(m, a6, (uint8_t)(rd8(m, a6) ^ 0x04u));     /* 0x0CD004 */
    } else {
        wr8(m, a6, (uint8_t)(rd8(m, a6) | 0x04u));     /* 0x0CD00A */
    }

    if (rd8(m, a6 + 3u) & 0x10u) {                     /* 0x0CD00E */
        if (!(rd8(m, a6 + 0x76u) & 0x02u)) {           /* 0x0CD016 */
            wr16(m, a6 + 0x60u, (uint16_t)(rd16(m, a6 + 0x60u) - 1u)); /* 0x0CD01E */
            wr16(m, a5 + 0x6F0Cu, (uint16_t)(rd16(m, a5 + 0x6F0Cu) - 1u)); /* 0x0CD022 */
        }
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~0x10u)); /* 0x0CD026 */
        if (rd8(m, a6 + 0x72u) == 0u)                  /* 0x0CD02C */
            wr8(m, a6 + 0x0Eu, 0x78u);                 /* 0x0CD032 */
        wr8(m, a6 + 0x72u, 4u);                        /* 0x0CD038 */
    }

    if ((int16_t)rd16(m, a6 + 0x60u) <= 0) {           /* 0x0CD03E-0x0CD044 */
        wr32(m, r->a[4], 0x000CC776u);                 /* 0x0CD046 */
        wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x20u)); /* 0x0CD04C */
        wr32(m, a6 + 0x26u, 0x000CC31Cu);              /* 0x0CD052 */
        wr32(m, a6 + 0x2Au, 0x000CC31Cu);              /* 0x0CD05A */
        wr16(m, a6 + 0x2Eu, 0u);                       /* 0x0CD062 */
        wr8(m, a6 + 0x70u, 0u);                        /* 0x0CD066 */
        wr8(m, a6 + 0x0Eu, 0u);                        /* 0x0CD06A */
    }
    r->a[7] += 4u;                                     /* 0x0CD06E rts */
}

/* ROM 0x0D1788: draw/update boss HP bar GFX at 0x610108 and spawn indicator shot 0x2D. */
static int h_0D1788(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5], a6 = r->a[6];
    uint32_t sv_d[6], sv_a[5];
    uint32_t d0, d4;
    uint16_t d5;

    for (int i = 0; i < 6; i++) sv_d[i] = r->d[i];
    for (int i = 0; i < 5; i++) sv_a[i] = r->a[i];
    push_movem(m, r, 0x1F3Fu);                         /* 0x0D1788 movem.l d0-d5/a0-a4,-(a7) */

    push_long(m, r, 0x000D1790u);                      /* 0x0D178C bsr.w 0x0D17B0 */
    d0 = rd8(m, a5 + 0x6F1Au);                         /* 0x0D17B0-0x0D17B2 */
    d4 = d0;                                           /* 0x0D17B6 */
    d5 = rd16(m, 0x000D17C2u + d0 * 2u);               /* 0x0D17B8 */
    r->d[0] = d0; r->d[4] = d4; r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    r->a[7] += 4u;                                     /* 0x0D17C0 rts */

    d0 = rd8(m, a5 + 0x6F0Eu);                         /* 0x0D1790-0x0D1792 */
    r->d[0] = d0;
    push_long(m, r, 0x000D179Cu);                      /* 0x0D1796 jsr ([$d17a4,pc,d0.w*4]) */
    switch (d0) {
    case 0: {                                          /* 0x0D17D4 */
        uint8_t f0f = (uint8_t)(rd8(m, a5 + 0x6F0Fu) - 1u); /* 0x0D17D4 */
        wr8(m, a5 + 0x6F0Fu, f0f);
        if (!(f0f & 0x80u))                            /* 0x0D17D8 bpl */
            break;
        wr8(m, a5 + 0x6F0Fu, 8u);                      /* 0x0D17DC */
        d0 = rd8(m, a5 + 0x6F16u);                     /* 0x0D17E2-0x0D17E4 */
        if ((uint16_t)d4 != 0u) d0 = (uint16_t)(d0 << (d4 & 0x3Fu)); /* 0x0D17EC */
        r->d[0] = d0;
        if ((int16_t)d0 >= (int16_t)rd16(m, a5 + 0x6F0Cu)) { /* 0x0D17EE-0x0D17F2 blt */
            if (rd8(m, a5 + 0x6F14u) == 0u)            /* 0x0D17F4 */
                wr32(m, a5 + 0x6F10u, rd32(m, a5 + 0x6F10u) - 4u); /* 0x0D17FA */
            wr8(m, a5 + 0x6F0Eu, (uint8_t)(rd8(m, a5 + 0x6F0Eu) + 1u)); /* 0x0D1802 */
        } else {
            uint32_t gfx = rd32(m, a5 + 0x6F10u);
            uint8_t f14 = rd8(m, a5 + 0x6F14u);
            uint32_t src = (f14 == 0u) ? 0x00084C22u : 0x00084C1Eu;
            r->a[0] = gfx;
            r->a[1] = src;
            push_long(m, r, src);
            push_word(m, r, 0x0056u);
            push_long(m, r, gfx);
            push_long(m, r, (f14 == 0u) ? 0x000D1826u : 0x000D184Eu);
            Bb_01B434_copy(m, r);
            r->a[7] += 10u;
            wr8(m, a5 + 0x6F14u, (uint8_t)(f14 ^ 1u));
            wr8(m, a5 + 0x6F16u, (uint8_t)(rd8(m, a5 + 0x6F16u) + 1u));
            if (f14 != 0u)
                wr32(m, a5 + 0x6F10u, gfx + 4u);       /* 0x0D185C */
        }
        break;
    }
    case 1:                                            /* 0x0D1866 */
        for (;;) {
            uint16_t cnt = (uint16_t)(rd8(m, a5 + 0x6F16u) - 1u); /* 0x0D1866-0x0D186C */
            if ((uint16_t)d4 != 0u) cnt <<= (d4 & 0x3Fu); /* 0x0D1872 */
            r->d[0] = cnt;
            if ((int16_t)cnt < (int16_t)rd16(m, a5 + 0x6F0Cu)) { /* 0x0D1874-0x0D1878 bge */
                uint8_t v16 = rd8(m, a5 + 0x6F16u);
                if (v16 == 0u || (int8_t)v16 < 0)      /* 0x0D187A-0x0D1880 */
                    wr8(m, a5 + 0x6F0Eu, (uint8_t)(rd8(m, a5 + 0x6F0Eu) + 1u)); /* 0x0D1882 */
                push_long(m, r, 0x000D18D4u);          /* 0x0D18D0 bsr.w 0x0D18EE */
                d0 = rd8(m, a5 + 0x6F18u);
                r->d[0] = d0;
                push_long(m, r, 0x000D18FAu);          /* 0x0D18F4 jsr ([$d18fe,pc,d0.w*4]) */
                if (d0 == 0u) {                        /* 0x0D1906 */
                    wr8(m, a5 + 0x6F19u, 0u);
                    wr8(m, a5 + 0x6F15u, 0u);
                    wr8(m, a5 + 0x6F18u, (uint8_t)(rd8(m, a5 + 0x6F18u) + 1u));
                } else if (d0 == 1u) {                 /* 0x0D1914 */
                    if (rd8(m, a5 + 0x6F17u) != 0u)
                        wr8(m, a5 + 0x6F15u, 0u);
                    if (rd8(m, a5 + 0x6F15u) == 0u) {
                        uint8_t t9 = (uint8_t)(rd8(m, a5 + 0x6F19u) - 1u);
                        wr8(m, a5 + 0x6F19u, t9);
                        if (t9 & 0x80u) {
                            wr8(m, a5 + 0x6F19u, 0x10u);
                            wr8(m, a5 + 0x6F15u, 1u);
                            push_word(m, r, 0u);
                            push_long(m, r, 0u);
                            push_long(m, r, 0u);
                            push_long(m, r, a6);
                            push_word(m, r, 0x2Du);
                            push_long(m, r, 0x000D1952u);
                            if (h_042694(m, r) < 0) return -1;
                            r->a[7] += 0x10u;
                        }
                    }
                } else {
                    return -1;
                }
                r->a[7] += 4u;                         /* handler rts -> 0x0D18FA */
                r->a[7] += 4u;                         /* 0x0D18FC rts -> 0x0D18D4 */
                break;
            }
            if (rd8(m, a5 + 0x6F14u) == 0u) {
                r->a[0] = rd32(m, a5 + 0x6F10u);
                r->a[1] = 0x00084C22u;
                push_long(m, r, 0x00084C22u);
                push_word(m, r, 0x0056u);
                push_long(m, r, r->a[0]);
                push_long(m, r, 0x000D18A6u);
                Bb_01B434_copy(m, r);
                r->a[7] += 10u;
                wr8(m, a5 + 0x6F14u, (uint8_t)(rd8(m, a5 + 0x6F14u) ^ 1u));
                wr8(m, a5 + 0x6F16u, (uint8_t)(rd8(m, a5 + 0x6F16u) - 1u));
            } else {
                r->a[0] = rd32(m, a5 + 0x6F10u);
                wr32(m, r->a[0], 0u);
                wr8(m, a5 + 0x6F14u, (uint8_t)(rd8(m, a5 + 0x6F14u) ^ 1u));
                wr8(m, a5 + 0x6F16u, (uint8_t)(rd8(m, a5 + 0x6F16u) - 1u));
                wr32(m, a5 + 0x6F10u, rd32(m, a5 + 0x6F10u) - 4u);
            }
        }
        break;
    case 2:                                            /* 0x0D18D6 */
        wr8(m, a5 + 0x6F14u, 0u);
        break;
    default:
        return -1;
    }

    for (int i = 0; i < 6; i++) r->d[i] = sv_d[i];     /* 0x0D179E movem.l (a7)+ */
    for (int i = 0; i < 5; i++) r->a[i] = sv_a[i];
    r->a[7] = sp + 4u;                                 /* 0x0D17A2 rts */
    return 0;
}

int Bb_0CC732(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t spd_idx;
    uint32_t d0;

    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x08u)); /* 0x0CC732 */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x10u)); /* 0x0CC738 */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x40u)); /* 0x0CC73E */
    wr16(m, a6 + 0x16u, 6u);                           /* 0x0CC744 */
    wr16(m, a6 + 0x18u, 0x3033u);                      /* 0x0CC74A */
    wr32(m, r->a[4], 0x000CC732u);                     /* 0x0CC750 */

    push_long(m, r, 0x000CC75Au);                      /* 0x0CC756 bsr.w 0x0CD4B0 */
    h_0CD4B0(m, r);
    push_long(m, r, 0x000CC75Eu);                      /* 0x0CC75A bsr.w 0x0CD502 */
    h_0CD502(m, r);

    push_long(m, r, 0x000CC762u);                      /* 0x0CC75E bsr.w 0x0CC7DE */
    spd_idx = rd16(m, a5 + 0x01C8u);                   /* 0x0CC7DE */
    r->d[5] = rd32(m, 0x0001BCE0u + (uint32_t)((int32_t)(int16_t)spd_idx * 4)); /* 0x0CC7E2 */
    r->a[7] += 4u;                                     /* 0x0CC7EA rts */

    push_long(m, r, 0x000CC766u);                      /* 0x0CC762 bsr.w 0x0CC7EC */
    d0 = rd8(m, a6 + 0x70u);                           /* 0x0CC7EC-0x0CC7EE */
    r->d[0] = d0;
    push_long(m, r, 0x000CC7F8u);                      /* 0x0CC7F2 jsr ([$cc7fc,pc,d0.w*4]) */
    switch (d0) {
    case 0: if (h_0CC808(m, r) < 0) return -1; break;
    case 1: if (h_0CCCBC(m, r) < 0) return -1; break;
    case 2: if (h_0CCD30(m, r) < 0) return -1; break;
    default: return -1;
    }
    r->a[7] += 4u;                                     /* 0x0CC7FA rts */

    push_long(m, r, 0x000CC76Au);                      /* 0x0CC766 bsr.w 0x0CCFE2 */
    h_0CCFE2(m, r);
    push_long(m, r, 0x000CC76Eu);                      /* 0x0CC76A bsr.w 0x0CD5FC (rts) */
    r->a[7] += 4u;                                     /* 0x0CD5FC rts */
    push_long(m, r, 0x000CC774u);                      /* 0x0CC76E jsr 0x0D1788 */
    if (h_0D1788(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                     /* 0x0CC774 rts */
    return 0;
}
