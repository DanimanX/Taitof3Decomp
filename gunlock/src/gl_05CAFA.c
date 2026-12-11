/* ROM 0x05CAFA: boss/enemy turret rotation, thruster/trail effect emission, firing, and draw tick */
#include "gl_auto.h"

/* ROM 0x030880: clear collision flags in A5+0x464A/A5+0x544A tables for A4+0x3C */
static int rom_030880(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0 = a4 + 0x3Cu;
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint8_t b;

    r->a[0] = a0;
    r->d[2] = 8u;
    b = rd8(m, a0);
    d0 = (d0 & 0xFFFFFF00u) | b;
    if (b != 0u) {
        uint32_t a1 = a5 + 0x464Au;
        d1 = 0u;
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
        d1 = 0u;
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

/* ROM 0x048FA0: octant-symmetrical 32-step (cos, sin) vector lookup table at 0x049078 */
static int rom_048FA0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = d1w;
    d1w = (uint16_t)(d1w << 2);
    d1w = (uint16_t)(d1w + d2w);
    d1w = (uint16_t)(d1w << 3);

    uint8_t d0b = (uint8_t)((uint8_t)r->d[0] + 4u);
    uint16_t d0w = (uint16_t)(d0b & 0xF8u);
    d2w = (uint16_t)(d0w >> 5);
    d0b = (uint8_t)d0w;

    uint32_t a0;
    uint32_t out0, out1;
    switch (d2w) {
    case 0u:
        d0w = (uint16_t)(d0w + d1w);
        a0 = 0x00049078u + (uint32_t)(int32_t)(int16_t)d0w;
        out0 = rd32(m, a0);
        out1 = rd32(m, a0 + 4u);
        break;
    case 1u:
        d0b = (uint8_t)((uint8_t)(0u - d0b) + 0x40u);
        d0w = (uint16_t)((d0w & 0xFF00u) | d0b) + d1w;
        a0 = 0x00049078u + (uint32_t)(int32_t)(int16_t)d0w;
        out1 = rd32(m, a0);
        out0 = rd32(m, a0 + 4u);
        break;
    case 2u:
        d0b = (uint8_t)(d0b - 0x40u);
        d0w = (uint16_t)((d0w & 0xFF00u) | d0b) + d1w;
        a0 = 0x00049078u + (uint32_t)(int32_t)(int16_t)d0w;
        out1 = rd32(m, a0);
        out0 = (uint32_t)(-(int32_t)rd32(m, a0 + 4u));
        break;
    case 3u:
        d0b = (uint8_t)((uint8_t)(0u - d0b) + 0x80u);
        d0w = (uint16_t)((d0w & 0xFF00u) | d0b) + d1w;
        a0 = 0x00049078u + (uint32_t)(int32_t)(int16_t)d0w;
        out0 = (uint32_t)(-(int32_t)rd32(m, a0));
        out1 = rd32(m, a0 + 4u);
        break;
    case 4u:
        d0b = (uint8_t)(d0b - 0x80u);
        d0w = (uint16_t)((d0w & 0xFF00u) | d0b) + d1w;
        a0 = 0x00049078u + (uint32_t)(int32_t)(int16_t)d0w;
        out0 = (uint32_t)(-(int32_t)rd32(m, a0));
        out1 = (uint32_t)(-(int32_t)rd32(m, a0 + 4u));
        break;
    case 5u:
        d0b = (uint8_t)((uint8_t)(0u - d0b) + 0xC0u);
        d0w = (uint16_t)((d0w & 0xFF00u) | d0b) + d1w;
        a0 = 0x00049078u + (uint32_t)(int32_t)(int16_t)d0w;
        out1 = (uint32_t)(-(int32_t)rd32(m, a0));
        out0 = (uint32_t)(-(int32_t)rd32(m, a0 + 4u));
        break;
    case 6u:
        d0b = (uint8_t)(d0b - 0xC0u);
        d0w = (uint16_t)((d0w & 0xFF00u) | d0b) + d1w;
        a0 = 0x00049078u + (uint32_t)(int32_t)(int16_t)d0w;
        out1 = (uint32_t)(-(int32_t)rd32(m, a0));
        out0 = rd32(m, a0 + 4u);
        break;
    default: /* case 7u */
        d0b = (uint8_t)(0u - d0b);
        d0w = (uint16_t)((d0w & 0xFF00u) | d0b) + d1w;
        a0 = 0x00049078u + (uint32_t)(int32_t)(int16_t)d0w;
        out0 = rd32(m, a0);
        out1 = (uint32_t)(-(int32_t)rd32(m, a0 + 4u));
        break;
    }

    r->a[0] = a0 + 4u;
    r->d[0] = out0;
    r->d[1] = out1;
    r->d[2] = set_word(r->d[2], d2w);
    r->a[7] += 4u;
    return 0;
}

int Gl_05CAFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    /* 0x05CAFA..0x05CAFE */
    if (rd16(m, a4 + 0x140u) == 0u)
        return -1;                                          /* 0x05CAE4 (no capture reaches it yet, not counted) */

    /* 0x05CB00 */
    push_long(m, r, 0x0005CB06u);
    if (Gl_04B8B2(m, r) < 0)
        return -1;

    /* 0x05CB06..0x05CB20 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x38u));
    r->d[1] = set_word(r->d[1], ((int16_t)rd16(m, a4 + 0x154u) < 0) ? 0xFC40u : 0x03C0u);
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x152u);
    push_long(m, r, 0x0005CB20u);                           /* 0x05CB1A jsr $4b6ea.l */
    if (Gl_04B6EA(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x38u, (uint16_t)r->d[0]);

    /* 0x05CB24..0x05CBC4 */
    {
        uint8_t c64 = (uint8_t)(rd8(m, a4 + 0x64u) + 1u);
        wr8(m, a4 + 0x64u, c64);
        if (c64 >= 3u) {
            wr8(m, a4 + 0x64u, 0u);
            if ((int16_t)rd16(m, a4 + 0x146u) >= 0x00C0) {
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);
                r->d[1] = 0x00000014u;
                push_long(m, r, 0x0005CB4Cu);               /* 0x05CB46 jsr $48fa0.l */
                if (rom_048FA0(m, r) < 0)
                    return -1;
                r->d[0] += rd32(m, a4 + 0x08u);
                r->d[1] += rd32(m, a4 + 0x0Cu);
                r->d[3] = (r->d[3] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);
                r->d[4] = set_word(r->d[4], (uint16_t)(0x0600u - rd16(m, a4 + 0x146u)));
                push_long(m, r, 0x0005CB66u);               /* 0x05CB60 jsr $5cd5c(pc) */
                if (Gl_05CD5C(m, r) < 0)
                    return -1;

                r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, a4 + 0x38u) - 0x74u);
                r->d[1] = 0x00000030u;
                push_long(m, r, 0x0005CB76u);               /* 0x05CB70 jsr $48fa0.l */
                if (rom_048FA0(m, r) < 0)
                    return -1;
                r->d[0] += rd32(m, a4 + 0x08u);
                r->d[1] += rd32(m, a4 + 0x0Cu);
                r->d[2] = rd32(m, a4 + 0x10u);
                r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)(rd8(m, a4 + 0x38u) + 0x84u);
                r->d[4] = set_word(r->d[4], 0x03E0u);
                r->a[1] = rd32(m, a4 + 0x6Cu);
                push_long(m, r, 0x0005CB98u);               /* 0x05CB92 jsr $5d06e.l */
                if (Gl_05D06E(m, r) < 0)
                    return -1;

                r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, a4 + 0x38u) + 0x74u);
                r->d[1] = 0x00000030u;
                push_long(m, r, 0x0005CBA8u);               /* 0x05CBA2 jsr $48fa0.l */
                if (rom_048FA0(m, r) < 0)
                    return -1;
                r->d[0] += rd32(m, a4 + 0x08u);
                r->d[1] += rd32(m, a4 + 0x0Cu);
                r->d[2] = rd32(m, a4 + 0x10u);
                r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)(rd8(m, a4 + 0x38u) + 0x7Cu);
                r->d[4] = set_word(r->d[4], 0x03E0u);
                r->a[1] = rd32(m, a4 + 0x70u);
                push_long(m, r, 0x0005CBCAu);               /* 0x05CBC4 jsr $5d06e.l */
                if (Gl_05D06E(m, r) < 0)
                    return -1;
            }
        }
    }

    /* 0x05CBCA..0x05CC74 */
    if (rd8(m, a4 + 0x3Cu) == 0u && rd8(m, a4 + 0x3Eu) == 0u) {
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u);
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
        push_long(m, r, 0x0005CBE6u);                       /* 0x05CBE0 jsr $4b4f6.l */
        if (Gl_04B4F6(m, r) < 0)
            return -1;
        wr8(m, a4 + 0x6Au, (uint8_t)r->d[0]);
        if ((uint16_t)r->d[1] > 0x0060u) {
            uint16_t ychk = (uint16_t)(rd16(m, a4 + 0x26u) + 0x0028u);
            r->d[1] = set_word(r->d[1], ychk);
            if (ychk <= 0x00C0u) {
                uint16_t xchk = (uint16_t)(rd16(m, a4 + 0x24u) + 0x0072u);
                r->d[1] = set_word(r->d[1], xchk);
                if (xchk <= 0x00E4u) {
                    int16_t t60 = (int16_t)(rd16(m, a4 + 0x60u) - 1u);
                    wr16(m, a4 + 0x60u, (uint16_t)t60);
                    if (t60 < 0) {
                        int16_t t62 = (int16_t)(rd16(m, a4 + 0x62u) - 1u);
                        wr16(m, a4 + 0x62u, (uint16_t)t62);
                        if (t62 >= 0) {
                            uint16_t d0w = (uint16_t)((uint16_t)(rd16(m, a5 - 0x5CF0u) + 2u) >> 2);
                            d0w = (uint16_t)(8 - (int16_t)d0w);
                            wr16(m, a4 + 0x60u, d0w);

                            uint8_t d5b = (uint8_t)(((int8_t)rd8(m, a5 - 0x7F0Au) >> 4) + (int8_t)rd8(m, a4 + 0x6Au));
                            r->d[5] = (r->d[5] & 0xFFFFFF00u) | d5b;
                            r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u);
                            r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
                            r->d[2] = rd32(m, a4 + 0x10u);
                            r->d[4] = 0x00010002u;
                            r->a[0] = a4 + 0x24u;
                            push_long(m, r, 0x0005CC74u);   /* 0x05CC6E jsr $48bf0.l */
                            if (Gl_048BF0(m, r) < 0)
                                return -1;
                        } else {
                            uint16_t d0w = (uint16_t)((rd16(m, a5 - 0x5CF0u) >> 3) + 1u);
                            wr16(m, a4 + 0x62u, d0w);
                            d0w = (uint16_t)(0x0050 - (int16_t)(rd16(m, a5 - 0x5CF0u) >> 1));
                            r->d[0] = set_word(r->d[0], d0w);
                            wr16(m, a4 + 0x60u, d0w);
                        }
                    }
                }
            }
        }
    }

    /* 0x05CC74..0x05CD06 */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x14u);
    push_long(m, r, 0x0005CC82u);                           /* 0x05CC7C jsr $2a0d4.l */
    if (rom_02A0D4(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x48u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x4Au, (uint16_t)r->d[1]);

    push_long(m, r, 0x0005CC8Eu);                           /* 0x05CC88 jsr $30798.l */
    if (Gl_030798(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {
        int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]);
        wr16(m, a4 + 0x36u, (uint16_t)hp);
        if (hp < 0)
            return -1;                                      /* 0x05CD0C (no capture reaches it yet, not counted) */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
            wr16(m, a4 + 0x3Au, 1u);
    }

    {
        uint32_t d0 = rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u);
        r->d[0] = d0;
        wr32(m, a4 + 0x0Cu, d0);
    }

    {
        uint16_t d3w = rd16(m, a4 + 0x46u);
        int16_t t3a = (int16_t)rd16(m, a4 + 0x3Au);
        if (t3a >= 0) {
            t3a = (int16_t)(t3a - 1);
            wr16(m, a4 + 0x3Au, (uint16_t)t3a);
            if (t3a >= 0)
                d3w = 2u;
        }
        r->d[3] = set_word(r->d[3], d3w);
    }

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->d[4] = 0x00000055u;
    r->d[5] = (uint8_t)((uint8_t)(rd8(m, a4 + 0x38u) + 8u) >> 4);
    r->a[0] = 0x000C2956u;
    push_long(m, r, 0x0005CCE2u);                           /* 0x05CCDC jsr $2aa14.l */
    if (Gl_02AA14(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

    push_long(m, r, 0x0005CCEEu);                           /* 0x05CCE8 jsr $5cd92(pc) */
    if (Gl_05CD92(m, r) < 0)
        return -1;

    if ((int16_t)rd16(m, a4 + 0x26u) < (int16_t)0xFF48) {
        push_long(m, r, 0x0005CCFCu);                       /* 0x05CCF6 jsr $30880.l */
        if (rom_030880(m, r) < 0)
            return -1;
        wr16(m, a4, 0u);                                    /* 0x05CCFC clr.w (a4) */
        r->a[7] += 4u;                                      /* 0x05CCFE rts */
        return 0;
    }

    r->d[4] = 0x00000055u;
    r->d[2] = set_word(r->d[2], 4u);
    return Gl_03058A(m, r);                                 /* 0x05CD06 jmp $3058a.l */
}
