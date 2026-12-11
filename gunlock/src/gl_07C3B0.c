/* ROM 0x07C3B0: initialize multi-part enemy (body + turret), update state, and draw/register hitboxes */
#include "gl_auto.h"

/* ROM 0x02A0D4: project world (D0, D1) through camera layer 3 divisor at A5-0x40FC */
static int rom_02A0D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t d2w = (int16_t)rd16(m, a5 - 0x40FCu);
    r->d[2] = set_word(r->d[2], (uint16_t)d2w);

    if (d2w != 0) {
        int32_t v0 = (int32_t)r->d[0];
        int32_t q0 = v0 / d2w;
        int32_t r0 = v0 % d2w;
        if (q0 >= -32768 && q0 <= 32767)
            r->d[0] = ((uint32_t)(uint16_t)(int16_t)r0 << 16) | (uint16_t)(int16_t)q0;
    }

    int32_t v1 = (int32_t)(r->d[1] - rd32(m, a5 - 0x4100u));
    r->d[1] = (uint32_t)v1;
    if (d2w != 0) {
        int32_t q1 = v1 / d2w;
        int32_t r1 = v1 % d2w;
        if (q1 >= -32768 && q1 <= 32767)
            r->d[1] = ((uint32_t)(uint16_t)(int16_t)r1 << 16) | (uint16_t)(int16_t)q1;
    }

    r->a[7] += 4u;
    return 0;
}

/* ROM 0x047DEA: initialize anim descriptor at A3 from tables at 0x047ECC (D1) and 0x047EEC (D0) */
static int rom_047DEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];

    wr16(m, a3, 0xFFFFu);
    wr32(m, a3 + 0x0Cu, rd32(m, 0x00047ECCu + (uint32_t)(int32_t)(int16_t)d1w * 4u));
    uint32_t a0 = rd32(m, 0x00047EECu + (uint32_t)(int32_t)(int16_t)d0w * 4u);
    wr32(m, a3 + 0x08u, rd32(m, a0));
    a0 += 4u;
    wr16(m, a3 + 0x02u, rd16(m, a0));
    a0 += 2u;
    wr32(m, a3 + 0x04u, a0);
    r->a[0] = a0;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0307F4: sum hit damage for active collision layers of A4+0x3C */
static int rom_0307F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0 = a4 + 0x3Cu;
    uint16_t d1w = 0u;
    uint8_t d3b = rd8(m, a0);

    r->a[0] = a0;
    r->d[1] = 0u;
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
    if (d3b != 0u) {
        uint32_t a1 = a5 + 0x4648u;
        for (uint16_t i = 0u; i < 8u; i++) {
            if ((d3b & (1u << i)) != 0u && rd16(m, a1) != 0u && rd8(m, a5 - 0x34EEu) != 0u) {
                uint16_t dmg = (uint16_t)((d1w & 0x3FFFu) + 0x10u);
                if (dmg > 0x3FFFu)
                    dmg = 0x3FFFu;
                d1w = (uint16_t)(((rd16(m, a1) | d1w) & 0xC000u) + dmg);
            }
            a1 += 0x1C0u;
        }
        r->a[1] = a1;
        r->d[0] = 8u;
        r->d[2] = 8u;
        r->d[1] = set_word(r->d[1], d1w);
    }

    d3b = rd8(m, a0 + 2u);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
    if (d3b != 0u) {
        uint32_t a1 = a5 + 0x5448u;
        for (uint16_t i = 0u; i < 8u; i++) {
            if ((d3b & (1u << i)) != 0u && rd16(m, a1) != 0u && rd8(m, a5 - 0x34EEu) != 0u) {
                uint16_t dmg = (uint16_t)((d1w & 0x3FFFu) + 0x10u);
                if (dmg > 0x3FFFu)
                    dmg = 0x3FFFu;
                d1w = (uint16_t)(((rd16(m, a1) | d1w) & 0xC000u) + dmg);
            }
            a1 += 0x1C0u;
        }
        r->a[1] = a1;
        r->d[0] = 8u;
        r->d[2] = 8u;
        r->d[1] = set_word(r->d[1], d1w);
    }

    r->a[7] += 4u;
    return 0;
}

/* 0x030880 (no capture reaches it yet, not counted) */
static int rom_030880(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0 = a4 + 0x3Cu;
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint8_t b = rd8(m, a0);

    r->a[0] = a0;
    r->d[2] = 8u;
    d0 = (d0 & 0xFFFFFF00u) | b;
    if (b != 0u) {
        uint32_t a1 = a5 + 0x464Au;
        for (uint16_t i = 0; i < 8u; i++) {
            if ((b & (1u << i)) != 0u)
                wr8(m, a1, 0xFFu);
            a1 += 0x1C0u;
        }
        d1 = 8u;
        r->a[1] = a1;
    }
    b = rd8(m, a0 + 2u);
    d0 = (d0 & 0xFFFFFF00u) | b;
    if (b != 0u) {
        uint32_t a1 = a5 + 0x544Au;
        for (uint16_t i = 0; i < 8u; i++) {
            if ((b & (1u << i)) != 0u)
                wr8(m, a1, 0xFFu);
            a1 += 0x1C0u;
        }
        d1 = 8u;
        r->a[1] = a1;
    }
    r->d[0] = d0;
    r->d[1] = d1;
    wr32(m, a0, 0u);
    r->a[7] += 4u;
    return 0;
}

int Gl_07C3B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    /* 0x07C3B0..0x07C424 */
    wr16(m, a4 + 0x46u, 0x0024u);
    wr16(m, a4 + 0x36u, 0x029Fu);
    wr16(m, a4 + 0x78u, 0x00DFu);
    wr32(m, a4 + 0x7Cu, 0u);
    wr16(m, a4 + 0x7Au, 0u);
    wr16(m, a4 + 0x64u, 0x0003u);
    wr16(m, a4 + 0x6Cu, 0u);
    {
        uint32_t d0 = rd32(m, a4 + 0x08u);
        uint32_t d1 = rd32(m, a4 + 0x0Cu) + 0x2000u;
        uint32_t d2 = rd32(m, a4 + 0x10u);
        wr32(m, a4 + 0x80u, d0);
        wr32(m, a4 + 0x84u, d1);
        wr32(m, a4 + 0x88u, d2);
        r->d[0] = d0;
        r->d[1] = rd32(m, a4 + 0x14u);
        r->d[2] = d2;
    }
    push_long(m, r, 0x0007C3F4u);                           /* 0x07C3EE jsr $2a0d4.l */
    if (rom_02A0D4(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x48u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x4Au, (uint16_t)r->d[1]);
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x10u));
    wr16(m, a4 + 0x8Cu, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x8Eu, (uint16_t)r->d[1]);

    r->d[0] = 3u;
    r->d[1] = 6u;
    r->a[3] = a4 + 0x90u;
    push_long(m, r, 0x0007C412u);                           /* 0x07C40C jsr $47dea.l */
    if (rom_047DEA(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x04u, 0x0007C424u);
    {
        uint32_t d0 = rd8(m, a4 + 0x41u);
        r->d[0] = d0;
        wr16(m, a4 + 0x60u, (uint16_t)d0);
    }

    /* 0x07C424..0x07C4A2 */
    if (rd8(m, a5 - 0x34EFu) != 0u &&
        (uint16_t)(rd16(m, a4 + 0x26u) + 0x10u) <= 0x00A0u) {
        uint16_t d0w = (uint16_t)(((uint16_t)(rd16(m, a5 - 0x5CF0u) + 2u) >> 2) + 0x10u);
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w >= rd16(m, a5 + 0x620Eu)) {
            wr32(m, a4 + 0x04u, 0x0007C460u);
            int16_t t60 = (int16_t)(rd16(m, a4 + 0x60u) - 1u);
            wr16(m, a4 + 0x60u, (uint16_t)t60);
            if (t60 < 0) {
                wr32(m, a4 + 0x04u, 0x0007C47Cu);
                wr32(m, a4 + 0x68u, 0x0007C6D0u);
                wr16(m, a4 + 0x66u, 0u);
                int16_t t66 = (int16_t)(rd16(m, a4 + 0x66u) - 1u);
                wr16(m, a4 + 0x66u, (uint16_t)t66);
                if (t66 < 0) {
                    uint32_t a0 = rd32(m, a4 + 0x68u);
                    int16_t v = (int16_t)rd16(m, a0);
                    a0 += 2u;
                    wr16(m, a4 + 0x66u, (uint16_t)v);
                    if (v < 0)
                        return -1;                          /* 0x07C4A2 (unreachable with 0x07C6D0) */
                    wr16(m, a4 + 0x64u, rd16(m, a0));
                    a0 += 2u;
                    wr32(m, a4 + 0x68u, a0);
                    r->a[0] = a0;
                }
            }
        }
    }

    /* 0x07C710..0x07C894 */
    r->a[0] = a4 + 0x7Cu;
    push_long(m, r, 0x0007C71Au);                           /* 0x07C714 jsr $3079c.l */
    if (Gl_03079C(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {
        int16_t hp = (int16_t)(rd16(m, a4 + 0x78u) - (uint16_t)r->d[1]);
        wr16(m, a4 + 0x78u, (uint16_t)hp);
        if (hp < 0)
            return -1;                                      /* 0x07C722 (no capture reaches it yet, not counted) */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0 && (int16_t)rd16(m, a4 + 0x7Au) < 0)
            wr16(m, a4 + 0x7Au, 1u);
    }

    push_long(m, r, 0x0007C776u);                           /* 0x07C770 jsr $307f4.l */
    if (rom_0307F4(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {
        uint16_t d0w = (uint16_t)r->d[1] & 0x3FFFu;
        r->d[0] = set_word(r->d[0], d0w);
        int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - d0w);
        wr16(m, a4 + 0x36u, (uint16_t)hp);
        if (hp < 0)
            return -1;                                      /* 0x07C896 (no capture reaches it yet, not counted) */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
            wr16(m, a4 + 0x3Au, 1u);
    }

    {
        uint32_t y = rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u);
        wr32(m, a4 + 0x0Cu, y);
        uint32_t d0 = rd32(m, a4 + 0x08u);
        uint32_t d1 = y + 0x2000u;
        uint32_t d2 = rd32(m, a4 + 0x10u);
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        wr32(m, a4 + 0x80u, d0);
        wr32(m, a4 + 0x84u, d1);
        wr32(m, a4 + 0x88u, d2);
    }
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0)
        wr16(m, a4 + 0x3Au, (uint16_t)(rd16(m, a4 + 0x3Au) - 1u));

    if ((int16_t)rd16(m, a4 + 0x78u) >= 0) {
        uint16_t d3w = rd16(m, a4 + 0x46u);
        int16_t t7a = (int16_t)rd16(m, a4 + 0x7Au);
        int flash = 0;
        if (t7a >= 0) {
            t7a = (int16_t)(t7a - 1);
            wr16(m, a4 + 0x7Au, (uint16_t)t7a);
            if (t7a >= 0)
                flash = 1;
        }
        if (!flash && (int16_t)rd16(m, a4 + 0x3Au) >= 0)
            flash = 1;
        if (flash)
            d3w = (uint16_t)((d3w & 0x00C0u) + 2u);
        r->d[3] = set_word(r->d[3], d3w);
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);
        r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)(rd16(m, a4 + 0x4Au) + 0x10u);
        r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x6Cu));
        r->a[0] = 0x000C3BD4u;
        push_long(m, r, 0x0007C7F8u);                       /* 0x07C7F2 jsr $2a4d4.l */
        if (Gl_02A4D4(m, r) < 0)
            return -1;
        wr16(m, a4 + 0x74u, (uint16_t)r->d[0]);
        wr16(m, a4 + 0x76u, (uint16_t)r->d[1]);
    }

    {
        uint16_t d3w = rd16(m, a4 + 0x46u);
        if ((int16_t)rd16(m, a4 + 0x3Au) >= 0)
            d3w = (uint16_t)((d3w & 0x00C0u) + 2u);
        r->d[3] = set_word(r->d[3], d3w);
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
        r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x64u));
        r->a[0] = 0x000C3BBEu;
        push_long(m, r, 0x0007C826u);                       /* 0x07C820 jsr $2a4d4.l */
        if (Gl_02A4D4(m, r) < 0)
            return -1;
        wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
        wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    }

    if ((int16_t)rd16(m, a4 + 0x26u) < (int16_t)0xFF40) {
        r->a[0] = a4 + 0x7Cu;
        push_long(m, r, 0x0007C83Eu);                       /* 0x07C838 jsr $30884.l */
        if (Gl_030884(m, r) < 0)
            return -1;
        push_long(m, r, 0x0007C844u);                       /* 0x07C83E jsr $30880.l */
        if (rom_030880(m, r) < 0)
            return -1;
        wr16(m, a4, 0u);
        r->a[7] += 4u;                                      /* 0x07C846 rts */
        return 0;
    }

    {
        uint16_t d2w = rd16(m, a4 + 0x78u);
        r->d[2] = set_word(r->d[2], d2w);
        if ((int16_t)d2w >= 0) {
            r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x74u);
            r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x76u);
            r->d[2] = ((uint32_t)d2w << 16) | 0x0001u;
            r->d[3] = 1u;
            r->d[4] = 0u;
            r->d[5] = rd32(m, a4 + 0x80u);
            r->d[6] = rd32(m, a4 + 0x84u);
            r->d[7] = rd32(m, a4 + 0x88u);
            r->a[0] = a4 + 0x7Cu;
            push_long(m, r, 0x0007C86Eu);                   /* 0x07C868 jsr $30446.l */
            if (Gl_030446(m, r) < 0)
                return -1;
        }
    }

    {
        uint16_t d2w = rd16(m, a4 + 0x36u);
        r->d[2] = set_word(r->d[2], d2w);
        if ((int16_t)d2w >= 0) {
            r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u);
            r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
            r->d[2] = ((uint32_t)d2w << 16) | 0x0003u;
            r->d[3] = 6u;
            r->d[4] = 0u;
            r->d[5] = rd32(m, a4 + 0x08u);
            r->d[6] = rd32(m, a4 + 0x0Cu);
            r->d[7] = rd32(m, a4 + 0x10u);
            r->a[0] = a4 + 0x3Cu;
            return Gl_030446(m, r);                         /* 0x07C88E jmp $30446.l */
        }
    }

    r->a[7] += 4u;                                          /* 0x07C894 rts */
    return 0;
}
