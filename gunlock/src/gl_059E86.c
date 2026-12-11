/* ROM 0x059E86: swooping enemy descent tick, lateral tracking switch, and shared render/hit tail (0x05A55A) */
#include "gl_auto.h"

/* 0x030880 (no capture reaches it yet, not counted) */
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

/* 0x03A8EA (no capture reaches it yet, not counted): pick closer active player slot into A1 and distance in D1.w */
static int rom_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x08u);
    uint32_t d1 = rd32(m, a4 + 0x0Cu);
    uint8_t d4b = rd8(m, a5 - 0x34EEu);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
    if (d4b == 0u || (d4b & 2u) == 0u) {
        r->a[1] = a5 - 0x34ECu;
        r->a[7] += 4u;
        return 0;
    }
    if ((d4b & 1u) == 0u) {
        r->a[1] = a5 - 0x33ECu;
        r->a[7] += 4u;
        return 0;
    }
    push_long(m, r, d1);
    push_long(m, r, d0);
    r->d[2] = rd32(m, a5 - 0x34E4u);
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x0003A912u);
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    uint16_t d4w = (uint16_t)r->d[1];
    r->d[4] = set_word(r->d[4], d4w);
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[2] = rd32(m, a5 - 0x33E4u);
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x0003A924u);
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] > d4w) {
        r->d[1] = set_word(r->d[1], d4w);
        r->a[1] = a5 - 0x34ECu;
    } else {
        r->a[1] = a5 - 0x33ECu;
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x05A55A: shared collision, sprite enqueue, and firing tail */
static int rom_05A55A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 - 0x5CE4u) != 0u) {
        push_long(m, r, 0x0005A566u);                       /* 0x05A560 jsr $30880.l */
        if (rom_030880(m, r) < 0)
            return -1;
        r->d[4] = 1u;                                       /* 0x05A6A6 moveq #1, d4 */
        return Gl_03AEBC(m, r);                             /* 0x05A6A8 jmp $3aebc.l */
    }

    push_long(m, r, 0x0005A570u);                           /* 0x05A56A jsr $30798.l */
    if (Gl_030798(m, r) < 0)
        return -1;
    {
        uint16_t d0w = (uint16_t)r->d[1];
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w != 0u) {
            int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - d0w);
            wr16(m, a4 + 0x36u, (uint16_t)hp);
            if (hp < 0)
                return -1;                                  /* 0x05A6E6 (no capture reaches it yet, not counted) */
            if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
                wr16(m, a4 + 0x3Au, 1u);
        }
    }

    push_long(m, r, 0x0005A58Eu);                           /* 0x05A588 jsr $25632.l */
    if (Gl_025632(m, r) < 0)
        return -1;
    {
        uint16_t d0w = (uint16_t)r->d[1];
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w != 0u) {
            d0w &= 0x3FFFu;
            r->d[0] = set_word(r->d[0], d0w);
            int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - d0w);
            wr16(m, a4 + 0x36u, (uint16_t)hp);
            if (hp < 0) {
                wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 1u));
                r->d[0] = 0x00000100u;
                push_long(m, r, 0x0005A69Au);
                if (Gl_001F24(m, r) < 0)
                    return -1;
                push_long(m, r, 0x0005A6A0u);
                if (rom_030880(m, r) < 0)
                    return -1;
                push_long(m, r, 0x0005A6A6u);
                if (Gl_027CAE(m, r) < 0)
                    return -1;
                r->d[4] = 1u;
                return Gl_03AEBC(m, r);
            }
            if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
                wr16(m, a4 + 0x3Au, 1u);
        }
    }

    {
        uint16_t d3w = rd16(m, a4 + 0x46u);
        int16_t d0w = (int16_t)rd16(m, a4 + 0x3Au);
        if (d0w >= 0) {
            d0w = (int16_t)(d0w - 1);
            wr16(m, a4 + 0x3Au, (uint16_t)d0w);
            if (d0w >= 0)
                d3w = 2u;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)d0w);
        r->d[3] = set_word(r->d[3], d3w);
        r->d[7] = set_word(r->d[7], d3w);

        r->d[0] = rd32(m, a4 + 0x08u);
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[5] = 0u;
        if (rd8(m, a4 + 0x8Au) != 0u) {
            r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x62u));
            r->a[0] = 0x000C0E5Cu;
        } else if (rd16(m, a4 + 0x76u) != 0u) {
            r->d[5] = set_word(r->d[5], (uint16_t)(rd16(m, a4 + 0x76u) & 3u));
            r->a[0] = 0x000C0E86u;
        } else {
            uint8_t d5b = (uint8_t)((uint8_t)(rd8(m, a4 + 0x38u) + 8u) >> 4);
            r->d[5] = d5b;
            r->a[0] = 0x000C0EDAu;
        }

        push_long(m, r, r->d[7]);                           /* 0x05A5E8 move.l d7, -(a7) */
        push_long(m, r, 0x0005A5F0u);                       /* 0x05A5EA jsr $2db44.l */
        if (Gl_02DB44(m, r) < 0)
            return -1;
        wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
        wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
        r->d[7] = rd32(m, r->a[7]);                         /* 0x05A5F8 move.l (a7)+, d7 */
        r->a[7] += 4u;

        r->d[2] = r->d[0];
        r->d[6] = r->d[1];
        uint16_t d6w = (uint16_t)((uint16_t)r->d[6] + 0x0100u);
        r->d[6] = set_word(r->d[6], d6w);
        if (d6w > 0x0200u) {
            push_long(m, r, 0x0005A6B4u);
            if (rom_030880(m, r) < 0)
                return -1;
            wr16(m, a4, 0u);
            r->a[7] += 4u;
            return 0;
        }
        uint16_t d2w = (uint16_t)((uint16_t)r->d[2] + 0x00D8u);
        r->d[2] = set_word(r->d[2], d2w);
        if (d2w > 0x01B0u) {
            push_long(m, r, 0x0005A6B4u);
            if (rom_030880(m, r) < 0)
                return -1;
            wr16(m, a4, 0u);
            r->a[7] += 4u;
            return 0;
        }

        /* 0x05A616 movem.l d3-d7/a0, -(a7) */
        push_long(m, r, r->a[0]);
        for (int i = 7; i >= 3; --i)
            push_long(m, r, r->d[i]);
        push_long(m, r, 0x0005A620u);                       /* 0x05A61A jsr $30738.l */
        if (Gl_030738(m, r) < 0)
            return -1;
        /* 0x05A620 movem.l (a7)+, d3-d7/a0 */
        for (int i = 3; i <= 7; ++i) {
            r->d[i] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
        r->a[0] = rd32(m, r->a[7]);
        r->a[7] += 4u;

        r->d[0] = rd32(m, a4 + 0x08u);
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = 0u;
        push_long(m, r, 0x0005A634u);                       /* 0x05A62E jsr $2b310.l */
        if (Gl_02B310(m, r) < 0)
            return -1;

        if (rd8(m, a4 + 0x6Cu) == 0u) {
            int16_t t102 = (int16_t)(rd16(m, a4 + 0x102u) - 1u);
            wr16(m, a4 + 0x102u, (uint16_t)t102);
            if (t102 < 0) {
                wr8(m, a4 + 0x6Cu, 0xFFu);
            } else {
                uint16_t d0w = (uint16_t)t102 & 0x000Fu;
                r->d[0] = set_word(r->d[0], d0w);
                if (d0w == 0u) {
                    push_long(m, r, 0x0005A65Au);           /* 0x05A654 jsr $3a8ea.l */
                    if (rom_03A8EA(m, r) < 0)
                        return -1;
                    int16_t dy = (int16_t)(rd16(m, a4 + 0x26u) - rd16(m, r->a[1] + 0x26u));
                    dy = (int16_t)(dy - 0x0030);
                    r->d[0] = set_word(r->d[0], (uint16_t)dy);
                    if (dy >= 0) {
                        r->d[0] = rd32(m, a4 + 0x08u);
                        r->d[1] = rd32(m, a4 + 0x0Cu) - 0x1000u;
                        r->d[4] = 0u;
                        if (rd8(m, a5 - 0x34EFu) != 0u) {
                            r->a[0] = a4 + 0x08u;
                            push_long(m, r, 0x0005A688u);   /* 0x05A682 jsr $3c6b8.l */
                            if (Gl_03C6B8(m, r) < 0)
                                return -1;
                        }
                    }
                }
            }
        }
    }

    r->a[7] += 4u;                                          /* 0x05A688 rts */
    return 0;
}

int Gl_059E86(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a1 = rd32(m, a4 + 0x78u);                      /* 0x059E86 movea.l $78(a4), a1 */
    r->a[1] = a1;

    uint16_t d1w = (uint16_t)(rd16(m, a1 + 0x26u) + 0x00B0u); /* 0x059E8E..0x059E92 */
    uint16_t d0w = (uint16_t)(rd16(m, a4 + 0x26u) - d1w);     /* 0x059E8A, 0x059E96 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[0] = set_word(r->d[0], d0w);

    if ((int16_t)d0w >= 0) {                                /* 0x059E98 bmi.b $59ea6 */
        uint32_t d1 = rd32(m, a4 + 0x1Cu);                  /* 0x059E9A move.l $1c(a4), d1 */
        r->d[1] = d1;
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);      /* 0x059E9E add.l d1, $c(a4) */
        return rom_05A55A(m, r);                            /* 0x059EA2 jmp $5a55a(pc) */
    }

    /* 0x059EA6..0x059EC0 */
    wr32(m, a4 + 0x04u, 0x00059EC4u);
    wr8(m, a4 + 0x6Cu, 0u);
    wr16(m, a4 + 0x102u, 0x0003u);
    {
        int16_t diff = (int16_t)(rd16(m, a4 + 0x24u) - rd16(m, a1 + 0x24u));
        r->d[0] = set_word(r->d[0], (uint16_t)diff);
        wr8(m, a4 + 0x70u, (diff < 0) ? 0xFFu : 0x00u);     /* 0x059EC0 smi.b $70(a4) */
    }

    /* 0x059EC4..0x059F40 */
    r->a[1] = rd32(m, a4 + 0x78u);
    if (rd8(m, a4 + 0x70u) == 0u) {
        if ((int32_t)rd32(m, a4 + 0x18u) >= -0x600)         /* 0x059ECE cmpi.l #$fffffa00, $18(a4) */
            wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) - 0x10u);
        wr16(m, a4 + 0x62u, 2u);
        if ((int32_t)rd32(m, a4 + 0x18u) < -0x180)
            wr16(m, a4 + 0x62u, 1u);
    } else {
        if ((int32_t)rd32(m, a4 + 0x18u) < 0x600)
            wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + 0x10u);
        wr16(m, a4 + 0x62u, 4u);
        if ((int32_t)rd32(m, a4 + 0x18u) >= 0x180)
            wr16(m, a4 + 0x62u, 5u);
    }

    {
        uint32_t d0 = rd32(m, a4 + 0x18u);
        r->d[0] = d0;
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);
        if ((int32_t)rd32(m, a4 + 0x1Cu) < -0x300)
            wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + 1u);
        uint32_t d1 = rd32(m, a4 + 0x1Cu);
        r->d[1] = d1;
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);
    }
    return rom_05A55A(m, r);                                /* 0x059F14 jmp $5a55a(pc) */
}
