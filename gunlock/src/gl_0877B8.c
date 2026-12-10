/* ROM 0x0877B8: initialize the two entry patterns of the large enemy and render its first tick. */
#include "gl_auto.h"

/* ROM 0x047DEA: initialize an animation descriptor from the ROM tables. */
static void init_animation(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t animation = r->a[3];
    /* 0x047DEA 0x047DEE 0x047DF6 0x047DFC 0x047E00 0x047E04 0x047E08 */
    wr16(m, animation, 0xFFFFu);
    wr32(m, animation + 12u, rd32(m, 0x047ECCu + (int16_t)r->d[1] * 4));
    r->a[0] = rd32(m, 0x047EECu + (int16_t)r->d[0] * 4);
    wr32(m, animation + 8u, rd32(m, r->a[0]));
    wr16(m, animation + 2u, rd16(m, r->a[0] + 4u));
    r->a[0] += 6u;
    wr32(m, animation + 4u, r->a[0]);
    r->a[7] += 4u;
}

/* ROM 0x087E18: reset the subordinate firing state. */
static void init_firing(const f3mem_t *m, f3regs_t *r)
{
    /* 0x087E18 0x087E20 0x087E24 0x087E28 0x087E2A */
    wr32(m, r->a[4] + 0xA0u, 0x087E24u);
    wr8(m, r->a[4] + 0x64u, 0);
    r->a[7] += 4u;
}

/* ROM 0x0307F4: sum damage from both collision layers and preserve hit flags. */
static void collision_damage(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0307F4 0x0307F8 */
    r->a[0] = r->a[4] + 0x3Cu;
    r->d[1] = 0;
    for (unsigned layer = 0; layer < 2; ++layer) {
        /* 0x0307FA 0x0307FC 0x03083A 0x03083E */
        const uint8_t mask = rd8(m, r->a[0] + layer * 2u);
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | mask;
        if (!mask)
            continue;
        /* 0x0307FE 0x030802 0x030804 0x030840 0x030844 0x030846 */
        r->a[1] = r->a[5] + 0x4648u + layer * 0xE00u;
        r->d[2] = 8u;
        for (r->d[0] = 0; r->d[0] < 8u; ++r->d[0], r->a[1] += 0x1C0u) {
            /* 0x030806 through 0x030838, 0x030848 through 0x03087A */
            uint16_t hit = rd16(m, r->a[1]);
            if ((mask & (1u << r->d[0])) && hit && rd8(m, r->a[5] - 0x34EEu)) {
                unsigned damage = (r->d[1] & 0x3FFFu) + 0x10u;
                if (damage > 0x3FFFu)
                    damage = 0x3FFFu;
                wr16(m, r->a[7] - 2u, damage);
                r->d[1] = ((r->d[1] | hit) & 0xC000u) + damage;
            }
        }
    }
    /* 0x03087C 0x03087E */
    r->a[7] += 4u;
}

static uint16_t hitbox_accum_flags(const f3mem_t *m, uint32_t a5, uint32_t a0_val_addr, uint16_t d1w, uint16_t *d0w_out)
{
    uint16_t d3w = 0x3FFFu;                                     /* 0x025712 / 0x025762 / 0x0257AA */
    uint16_t d2w = rd16(m, a0_val_addr) & d3w;                  /* 0x025716..0x02571A */
    uint16_t d0w = (uint16_t)((d1w & d3w) + d2w);               /* 0x025718..0x02571E */

    if (d0w >= d3w) {                                           /* 0x025720..0x025722 cmp.w d3, d0 ; bcs */
        d0w = d3w;                                              /* 0x025724 */
    }
    d1w |= rd16(m, a0_val_addr);                                /* 0x025726 / 0x025776 / 0x0257BE */
    d1w = (uint16_t)((d1w & 0xC000u) + d0w);                    /* 0x025728..0x02572C */
    if (rd8(m, a5 - 0x34EEu) == 0u) {                           /* 0x02572E / 0x02578A / 0x0257D2 */
        d1w = 0u;
    }
    *d0w_out = d0w;
    return d1w;
}

/* ROM 0x0256AA: check AABB (D2..D5) against active collision entries at A5-0x3CF0 (count *(A5-0x3CF8)+1), updating target status bytes and accumulating hit flags in D1.w. */
static int sGl_0256AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t saved_d7 = r->d[7];
    int32_t d2 = (int32_t)r->d[2], d3 = (int32_t)r->d[3];
    int32_t d4 = (int32_t)r->d[4], d5 = (int32_t)r->d[5];
    uint16_t d1w = 0u;                                          /* 0x0256AC clr.w d1 */
    int16_t cnt = (int16_t)rd16(m, a5 - 0x3CF8u);               /* 0x0256AE move.w -$3cf8(a5), d7 */

    push_long(m, r, saved_d7);                                  /* 0x0256AA move.l d7, -(a7) */
    if (cnt >= 0) {                                             /* 0x0256B2 bpl.b $256b8 */
        uint32_t a0 = a5 - 0x3CF0u;                             /* 0x0256B8 lea.l -$3cf0(a5), a0 */
        uint16_t d7w = (uint16_t)cnt;
        uint16_t d0w = (uint16_t)r->d[0];
        uint32_t a1 = r->a[1];

        do {
            uint32_t entry = a0;
            a0 += 4u;
            if (d5 <= (int32_t)rd32(m, entry + 0u)) {           /* 0x0256BC..0x0256BE */
                a0 += 0x1Cu;                                    /* 0x0256D8 */
                continue;
            }
            a0 += 4u;
            if (d4 > (int32_t)rd32(m, entry + 4u)) {            /* 0x0256C0..0x0256C2 */
                a0 += 0x18u;                                    /* 0x0256E4 */
                continue;
            }
            a0 += 4u;
            if (d3 <= (int32_t)rd32(m, entry + 8u)) {           /* 0x0256C4..0x0256C6 */
                a0 += 0x14u;                                    /* 0x0256F0 */
                continue;
            }
            a0 += 4u;
            if (d2 > (int32_t)rd32(m, entry + 12u)) {           /* 0x0256C8..0x0256CA */
                a0 += 0x10u;                                    /* 0x0256CC */
                continue;
            }
            {
                uint16_t w = rd16(m, a0);                       /* 0x0256FC tst.w (a0)+ */
                a0 += 2u;
                if (w == 0u) {                                  /* 0x0256FE bne.b $2574e */
                    uint8_t b = rd8(m, rd32(m, a0 + 0x0Au));    /* 0x025700 */
                    d0w = (uint16_t)(b & 3u);                   /* 0x025706 */
                    if (d0w != 0u) {                            /* 0x02570A */
                        push_long(m, r, r->d[3]);               /* 0x02570E movem.l d2-d3, -(a7) */
                        push_long(m, r, r->d[2]);
                        d1w = hitbox_accum_flags(m, a5, a0, d1w, &d0w);
                        a0 += 2u;                               /* 0x025726 or.w (a0)+, d1 */
                        r->a[7] += 8u;                          /* 0x025736 movem.l (a7)+, d2-d3 */
                        a0 += 8u;                               /* 0x02573A addq.l #$8, a0 */
                        a1 = rd32(m, a0);                       /* 0x02573C movea.l (a0)+, a1 */
                        a0 += 4u;
                        wr8(m, a1, (uint8_t)((rd8(m, a1) & 0xFCu) | 0x0Cu)); /* 0x02573E..0x025742 */
                        continue;
                    }
                } else {                                        /* 0x02574E */
                    if (d2 <= (int32_t)rd32(m, a0 + 2u) && (rd8(m, rd32(m, a0 + 0x0Au)) & 1u) != 0u) { /* 0x02574E..0x02575C */
                        push_long(m, r, r->d[3]);               /* 0x02575E movem.l d2-d3, -(a7) */
                        push_long(m, r, r->d[2]);
                        d1w = hitbox_accum_flags(m, a5, a0, d1w, &d0w);
                        a1 = rd32(m, a0 + 0x0Au);               /* 0x02577E */
                        wr8(m, a1, (uint8_t)((rd8(m, a1) & 0xFEu) | 0x04u)); /* 0x025782..0x025786 */
                        r->a[7] += 8u;                          /* 0x025792 */
                    }
                    if (d3 > (int32_t)rd32(m, a0 + 6u) && (rd8(m, rd32(m, a0 + 0x0Au)) & 2u) != 0u) { /* 0x025796..0x0257A4 */
                        push_long(m, r, r->d[3]);               /* 0x0257A6 movem.l d2-d3, -(a7) */
                        push_long(m, r, r->d[2]);
                        d1w = hitbox_accum_flags(m, a5, a0, d1w, &d0w);
                        a1 = rd32(m, a0 + 0x0Au);               /* 0x0257C6 */
                        wr8(m, a1, (uint8_t)((rd8(m, a1) & 0xFDu) | 0x08u)); /* 0x0257CA..0x0257CE */
                        r->a[7] += 8u;                          /* 0x0257DA */
                    }
                }
                a0 += 0x0Eu;                                    /* 0x0257DE lea.l $e(a0), a0 */
            }
        } while (d7w-- != 0u);                                  /* dbra d7, $256bc */

        r->d[0] = set_word(r->d[0], d0w);
        r->a[0] = a0;
        r->a[1] = a1;
    }

    r->d[1] = set_word(r->d[1], d1w);
    r->d[7] = rd32(m, r->a[7]);                                 /* 0x0256B4 / 0x0256D4 / 0x02574A / 0x0257E6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                              /* rts */
    return 0;
}

/* ROM 0x025676: check explicit collision bounds against targets and players. */
static int check_bounds(const f3mem_t *m, f3regs_t *r)
{
    /* 0x025676 0x02567A */
    push_long(m, r, 0x02567Au);
    sGl_0256AA(m, r);
    return Gl_025930(m, r);
}

int Gl_0877B8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[4];
    const uint32_t globals = r->a[5];
    const int alternate_entry = rd8(m, object + 0x41u) != 0;
    uint16_t damage;
    uint16_t health;
    uint16_t flash;

    /* 0x0877B8 0x0877BA 0x0877BC 0x0877C0 0x0877C4 0x0877C6 0x0877C8
     * 0x0877CA 0x0877CC 0x0877CE 0x0877D0 */
    wr32(m, object + 0x70u, (uint32_t)((int8_t)rd8(m, object + 0x42u) * 4096));
    wr32(m, object + 0x74u, (uint32_t)((int8_t)rd8(m, object + 0x43u) * 4096));
    /* 0x0877D6 0x0877DE 0x0877E0 0x0877E2 0x0877E6 0x0877EC 0x0877F0 0x0877F4 */
    wr32(m, object + 0xA0u, 0x087E18u);
    r->d[0] = 4u;
    r->d[1] = 7u;
    r->a[3] = object + 0x80u;
    push_long(m, r, 0x0877ECu);
    init_animation(m, r);
    wr8(m, object + 0x65u, 0u);
    if (alternate_entry) {
        /* 0x0878C6 0x0878CE 0x0878D4 0x0878DA 0x0878E2 */
        wr32(m, object + 4u, 0x087910u);
        wr16(m, object + 0x36u, 0x507u);
        wr16(m, object + 0x46u, 0x2Au);
        wr32(m, object + 12u, 0xFFFF1C00u);
        wr32(m, object + 16u, 0x200u);
    } else {
        /* 0x0877F8 0x087800 0x087806 */
        wr32(m, object + 4u, 0x087854u);
        wr16(m, object + 0x36u, 0x347u);
        wr16(m, object + 0x46u, 0x28u);
    }
    /* 0x08780C 0x087812 0x087818 / 0x0878EA 0x0878F0 0x0878F6 */
    r->d[0] = rd32(m, object + 8u);
    r->d[1] = rd32(m, object + 12u);
    r->d[2] = rd32(m, object + 0x70u);
    r->d[3] = rd32(m, object + 0x74u);
    push_long(m, r, alternate_entry ? 0x0878FCu : 0x08781Eu);
    if (Gl_00AFA4(m, r))
        return -1;
    if (alternate_entry) {
        /* 0x0878FC 0x087900 */
        r->d[1] = set_word(r->d[1], 0x380u);
        push_long(m, r, 0x087906u);
    } else {
        /* 0x08781E 0x087822 0x087824 0x087828 0x08782C 0x08782E 0x087830
         * 0x087832 0x087836 0x08783A 0x08783E */
        int adjustment = ((int8_t)rd8(m, globals - 0x7F0Au) >> 5) + 4;
        if (!(rd32(m, object + 8u) & 0x80000000u))
            adjustment = -adjustment;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + adjustment);
        wr16(m, object + 0x38u, (uint16_t)((uint8_t)r->d[0] << 8));
        r->d[1] = set_word(r->d[1], 0x200u);
        push_long(m, r, 0x087844u);
    }
    if (Gl_04B638(m, r))
        return -1;
    /* 0x087844 0x08784A 0x08784E 0x087854 0x087858 / 0x087906 0x08790C 0x087910 0x087918 */
    wr32(m, object + 0x18u, r->d[0]);
    wr32(m, object + 0x1Cu, r->d[1]);
    wr32(m, object + 0x20u, 0);
    if (!alternate_entry)
        wr16(m, object + 0x60u, 19u);
    /* 0x087AF2 0x087AF8 0x087AFC 0x087B00 0x087B04 0x087B06 0x087B0A */
    for (unsigned i = 0; i < 3; ++i) {
        r->d[i] = rd32(m, object + 0x18u + i * 4u);
        wr32(m, object + 8u + i * 4u, rd32(m, object + 8u + i * 4u) + r->d[i]);
    }
    if (rd32(m, object + 16u) & 0x80000000u) {
        wr32(m, object + 0x20u, 0);
        wr32(m, object + 16u, 0);
    }
    /* 0x087B0E */
    push_long(m, r, 0x087B14u);
    init_firing(m, r);
    /* 0x087B14 0x087B18 */
    if (!rd32(m, object + 16u)) {
        static const int x_min[] = {-0x2000, 0x600, -0x600};
        static const int x_max[] = {-0x600, 0x2000, 0x600};
        static const uint32_t return_pc[] = {0x087B3Eu, 0x087B82u, 0x087BCCu};

        for (unsigned i = 0; i < 3; ++i) {
            /* 0x087B1C through 0x087B5A, 0x087B60 through 0x087B9E, 0x087BA4 through 0x087BE8 */
            uint32_t x = rd32(m, object + 8u);
            uint32_t y = rd32(m, object + 12u);
            r->d[2] = x + x_min[i];
            r->d[3] = x + x_max[i];
            r->d[4] = y - (i == 2u ? 0x1000u : 0x1800u);
            r->d[5] = y + (i == 2u ? 0x2000u : 0);
            push_long(m, r, return_pc[i]);
            if (check_bounds(m, r))
                return -1;
            r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
            if (!(uint16_t)r->d[0])
                continue;
            damage = r->d[0] & 0x3FFFu;
            r->d[2] = set_word(r->d[2], damage >> 1);
            r->d[0] = set_word(r->d[0], damage + (damage >> 1));
            health = rd16(m, object + 0x36u) - (uint16_t)r->d[0];
            wr16(m, object + 0x36u, health);
            if (health & 0x8000u)
                return -1; /* 0x087CDE (no capture reaches it yet, not counted) */
            if (rd16(m, object + 0x3Au) & 0x8000u)
                wr16(m, object + 0x3Au, 1u);
        }
    }
    /* 0x087BEE 0x087BF4 0x087BF6 0x087BF8 0x087BFC 0x087C00 0x087C04 0x087C08 0x087C0A */
    push_long(m, r, 0x087BF4u);
    collision_damage(m, r);
    if ((uint16_t)r->d[1]) {
        damage = r->d[1] & 0x3FFFu;
        r->d[0] = set_word(r->d[0], damage);
        health = rd16(m, object + 0x36u) - damage;
        wr16(m, object + 0x36u, health);
        if (health & 0x8000u)
            return -1; /* 0x087CDE (no capture reaches it yet, not counted) */
        if (rd16(m, object + 0x3Au) & 0x8000u)
            wr16(m, object + 0x3Au, 1u);
    }
    /* 0x087C10 0x087C14 0x087C18 0x087C1A 0x087C1E 0x087C20 */
    r->d[3] = set_word(r->d[3], rd16(m, object + 0x46u));
    flash = rd16(m, object + 0x3Au);
    if (!(flash & 0x8000u)) {
        wr16(m, object + 0x3Au, --flash);
        if (!(flash & 0x8000u))
            r->d[3] = 2u;
    }
    /* 0x087C22 0x087C28 0x087C2E 0x087C34 0x087C38 0x087C3A 0x087C40 0x087C42 */
    r->a[0] = 0x0C235Eu;
    r->d[0] = rd32(m, object + 8u);
    r->d[1] = rd32(m, object + 12u) - 0xD00u;
    r->d[2] = rd32(m, object + 16u);
    if (r->d[2]) {
        push_long(m, r, 0x087C48u);
        if (Gl_029AB2(m, r))
            return -1;
    } else {
        push_long(m, r, 0x087C40u);
        if (Gl_02D904(m, r))
            return -1;
    }
    /* 0x087C48 0x087C4E 0x087C54 0x087C56 0x087C5C */
    r->a[0] = 0x0C30BAu;
    r->d[0] = rd32(m, object + 8u);
    r->d[1] = rd32(m, object + 12u);
    r->d[2] = rd32(m, object + 16u);
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[3]);
    push_long(m, r, 0x087C5Cu);
    if (Gl_02AD64(m, r))
        return -1;
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[6]);
    /* 0x087C5E 0x087C64 0x087C68 0x087C6A 0x087C70 0x087C72 0x087C74 0x087C7A */
    r->d[0] = rd32(m, object + 8u);
    r->d[1] = rd32(m, object + 12u);
    r->d[2] = rd32(m, object + 16u);
    if (r->d[2]) {
        r->d[2] += 0x100u;
        push_long(m, r, 0x087C80u);
        if (Gl_029AB2(m, r))
            return -1;
    } else {
        push_long(m, r, 0x087C70u);
        if (Gl_02D904(m, r))
            return -1;
        r->d[4] = 0u;
    }
    /* 0x087C80 0x087C86 0x087C8A 0x087C8E */
    wr16(m, object + 0x24u, (uint16_t)r->d[0]);
    wr16(m, object + 0x26u, (uint16_t)r->d[1]);
    wr8(m, object + 0x44u, (uint8_t)r->d[4]);

    /* 0x087CC0 0x087CC4 0x087CC6 0x087CCA 0x087CD0 0x087CD2 0x087CD6 0x087CDC */
    if (!(rd16(m, object + 0x36u) & 0x8000u)) {
        if (!rd32(m, object + 16u))
            return Gl_030738(m, r);
        r->d[2] = 4u;
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, object + 0x44u);
        return Gl_03058A(m, r);
    }
    r->a[7] += 4u;
    return 0;
}
