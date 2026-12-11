/* ROM 0x0551FC: initialize spinning/homing enemy state, steer angle, and fire/draw tick */
#include "gl_auto.h"

/* ROM 0x04B58A: aim at nearest active player slot into (D0.b, D1.w, A1) */
static int rom_04B58A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x08u);
    uint32_t d1 = rd32(m, a4 + 0x0Cu);
    uint8_t d2b = rd8(m, a5 - 0x34EFu);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;

    if ((d2b & 2u) == 0u) {
        uint32_t a1 = a5 - 0x34ECu;
        r->a[1] = a1;
        r->d[2] = (uint32_t)((int32_t)rd32(m, a1 + 0x18u) << 3) + rd32(m, a1 + 0x08u);
        r->d[3] = (uint32_t)((int32_t)rd32(m, a1 + 0x1Cu) << 3) + rd32(m, a1 + 0x0Cu);
        return Gl_00A6C2(m, r);
    }
    if ((d2b & 1u) == 0u) {
        uint32_t a1 = a5 - 0x33ECu;
        r->a[1] = a1;
        r->d[2] = (uint32_t)((int32_t)rd32(m, a1 + 0x18u) << 3) + rd32(m, a1 + 0x08u);
        r->d[3] = (uint32_t)((int32_t)rd32(m, a1 + 0x1Cu) << 3) + rd32(m, a1 + 0x0Cu);
        return Gl_00A6C2(m, r);
    }

    r->d[4] = d0;
    r->d[5] = d1;
    r->d[2] = (uint32_t)((int32_t)rd32(m, a5 - 0x34D4u) << 3) + rd32(m, a5 - 0x34E4u);
    r->d[3] = (uint32_t)((int32_t)rd32(m, a5 - 0x34D0u) << 3) + rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x0004B5BCu);
    if (Gl_00A6C2(m, r) < 0)
        return -1;
    {
        uint32_t tmp = r->d[0]; r->d[0] = r->d[4]; r->d[4] = tmp;
        tmp = r->d[1]; r->d[1] = r->d[5]; r->d[5] = tmp;
    }
    r->d[2] = (uint32_t)((int32_t)rd32(m, a5 - 0x33D4u) << 3) + rd32(m, a5 - 0x33E4u);
    r->d[3] = (uint32_t)((int32_t)rd32(m, a5 - 0x33D0u) << 3) + rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x0004B5D8u);
    if (Gl_00A6C2(m, r) < 0)
        return -1;
    if (r->d[1] > r->d[5]) {
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[5]);
        r->a[1] = a5 - 0x34ECu;
    } else {
        r->a[1] = a5 - 0x33ECu;
    }
    r->a[7] += 4u;
    return 0;
}

int Gl_0551FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    /* 0x0551FC..0x055252 */
    wr16(m, a4 + 0x46u, 0x0030u);
    {
        uint8_t b = rd8(m, a4 + 0x40u) & 0x0Fu;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if (b != 0u)
            wr16(m, a4 + 0x46u, 0x0038u);
    }
    wr16(m, a4 + 0x36u, 0x000Bu);
    wr8(m, a4 + 0x65u, 0u);
    r->d[0] = 0x00000F00u;
    wr32(m, a4 + 0x28u, 0x00000F00u);
    wr32(m, a4 + 0x2Cu, 0x00000F00u);
    {
        uint16_t ang = (uint16_t)((uint16_t)rd8(m, a4 + 0x41u) << 8);
        wr16(m, a4 + 0x38u, ang);
        uint16_t cnt = rd8(m, a4 + 0x43u);
        r->d[0] = cnt;
        wr16(m, a4 + 0x70u, cnt);
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);
    r->d[1] = set_word(r->d[1], 0x0380u);
    push_long(m, r, 0x0005524Cu);                           /* 0x055246 jsr $4b638.l */
    if (Gl_04B638(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x18u, r->d[0]);                           /* 0x05524C movem.l d0-d1, $18(a4) */
    wr32(m, a4 + 0x1Cu, r->d[1]);
    wr32(m, a4 + 0x04u, 0x0005525Au);

    /* 0x05525A..0x05539C */
    {
        int16_t t70 = (int16_t)(rd16(m, a4 + 0x70u) - 1u);
        wr16(m, a4 + 0x70u, (uint16_t)t70);
        if (t70 >= 0) {
            uint8_t d2b = rd8(m, a4 + 0x42u);
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
            if (d2b != 0xFFu) {
                r->d[1] = set_word(r->d[1], 0x0040u);
                push_long(m, r, 0x00055292u);               /* 0x05528C jsr $3a9ae.l */
                if (Gl_03A9AE(m, r) < 0)
                    return -1;
            } else {
                uint16_t phase = (uint16_t)((t70 + (int16_t)rd16(m, a4 + 2u)) & 3u);
                r->d[0] = set_word(r->d[0], phase);
                if (phase == 0u) {
                    push_long(m, r, 0x00055286u);           /* 0x055280 jsr $4b58a.l */
                    if (rom_04B58A(m, r) < 0)
                        return -1;
                    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);
                    r->d[1] = set_word(r->d[1], 0x0040u);
                    push_long(m, r, 0x00055292u);           /* 0x05528C jsr $3a9ae.l */
                    if (Gl_03A9AE(m, r) < 0)
                        return -1;
                }
            }

            r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);
            r->d[1] = set_word(r->d[1], 0x0380u);
            push_long(m, r, 0x000552A0u);                   /* 0x05529A jsr $4b638.l */
            if (Gl_04B638(m, r) < 0)
                return -1;
            int32_t dx = ((int32_t)r->d[0] - (int32_t)rd32(m, a4 + 0x18u)) >> 4;
            int32_t dy = ((int32_t)r->d[1] - (int32_t)rd32(m, a4 + 0x1Cu)) >> 4;
            r->d[0] = (uint32_t)dx;
            r->d[1] = (uint32_t)dy;
            wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + (uint32_t)dx);
            wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + (uint32_t)dy);

            if ((rd8(m, a4 + 0x40u) & 0x80u) != 0u &&
                rd8(m, a4 + 0x65u) == 0u &&
                rd16(m, a4 + 0x70u) <= 0x000Cu) {
                r->d[0] = rd32(m, a4 + 0x08u);
                r->d[1] = rd32(m, a4 + 0x0Cu);
                r->d[4] = 0u;
                r->a[0] = a4 + 0x08u;
                push_long(m, r, 0x000552E2u);               /* 0x0552DC jsr $3c6b8.l */
                if (Gl_03C6B8(m, r) < 0)
                    return -1;
                if (r->a[1] != 0u)
                    wr8(m, a4 + 0x65u, 0xFFu);              /* 0x0552E6 st.b $65(a4) */
            }
        } else {
            /* 0x0552EE..0x05539C */
            wr32(m, a4 + 0x04u, 0x000552FCu);
            wr16(m, a4 + 0x60u, 0x0018u);
            uint8_t d2b = rd8(m, a4 + 0x42u);
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
            int do_steer = 1;
            if (d2b != 0xFFu) {
                if (rd8(m, a4 + 0x38u) == d2b)
                    do_steer = 0;
                else
                    r->d[1] = set_word(r->d[1], 0x0280u);
            } else {
                int16_t t60 = (int16_t)(rd16(m, a4 + 0x60u) - 1u);
                wr16(m, a4 + 0x60u, (uint16_t)t60);
                if (t60 < 0) {
                    do_steer = 0;
                } else {
                    uint16_t phase = (uint16_t)((t60 + (int16_t)rd16(m, a4 + 2u)) & 3u);
                    r->d[0] = set_word(r->d[0], phase);
                    if (phase == 0u) {
                        push_long(m, r, 0x0005532Cu);
                        if (rom_04B58A(m, r) < 0)
                            return -1;
                        r->d[2] = (r->d[2] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);
                        r->d[1] = set_word(r->d[1], 0x0280u);
                        push_long(m, r, 0x00055338u);
                        if (Gl_03A9AE(m, r) < 0)
                            return -1;
                    }
                }
            }

            if (do_steer) {
                if (d2b != 0xFFu) {
                    push_long(m, r, 0x00055338u);
                    if (Gl_03A9AE(m, r) < 0)
                        return -1;
                }
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);
                r->d[1] = set_word(r->d[1], 0x0280u);
                push_long(m, r, 0x00055346u);               /* 0x055340 jsr $4b638.l */
                if (Gl_04B638(m, r) < 0)
                    return -1;
                int32_t dx = ((int32_t)r->d[0] - (int32_t)rd32(m, a4 + 0x18u)) >> 4;
                int32_t dy = ((int32_t)r->d[1] - (int32_t)rd32(m, a4 + 0x1Cu)) >> 4;
                r->d[0] = (uint32_t)dx;
                r->d[1] = (uint32_t)dy;
                wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + (uint32_t)dx);
                wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + (uint32_t)dy);
            } else {
                wr32(m, a4 + 0x04u, 0x00055382u);
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);
                r->d[1] = (uint32_t)((uint16_t)((rd16(m, a5 - 0x5CF0u) << 2) + 0x0380u));
                push_long(m, r, 0x0005537Cu);               /* 0x055376 jsr $4b638.l */
                if (Gl_04B638(m, r) < 0)
                    return -1;
                wr32(m, a4 + 0x68u, r->d[0]);
                wr32(m, a4 + 0x6Cu, r->d[1]);
                int32_t dx = ((int32_t)r->d[0] - (int32_t)rd32(m, a4 + 0x18u)) >> 5;
                int32_t dy = ((int32_t)r->d[1] - (int32_t)rd32(m, a4 + 0x1Cu)) >> 5;
                r->d[0] = (uint32_t)dx;
                r->d[1] = (uint32_t)dy;
                wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + (uint32_t)dx);
                wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + (uint32_t)dy);
            }
        }
    }

    /* 0x05539C..0x055424 */
    {
        uint32_t d0 = rd32(m, a4 + 0x18u);
        uint32_t d1 = rd32(m, a4 + 0x1Cu);
        r->d[0] = d0;
        r->d[1] = d1;
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);
    }

    push_long(m, r, 0x000553B0u);                           /* 0x0553AA jsr $25632.l */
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
                r->d[0] = 0x00000200u;
                push_long(m, r, 0x00055432u);
                if (Gl_001F24(m, r) < 0)
                    return -1;
                wr8(m, a4 + 0x40u, rd8(m, a4 + 0x40u) & 0x0Fu);
                push_long(m, r, 0x0005543Eu);
                if (Gl_027CAE(m, r) < 0)
                    return -1;
                wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 1u));
                r->d[4] = 0u;
                return Gl_03AD4A(m, r);                     /* 0x055444 jmp $3ad4a.l */
            }
            if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
                wr16(m, a4 + 0x3Au, 1u);
        }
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
    {
        uint8_t d5b = (uint8_t)((uint8_t)(rd8(m, a4 + 0x38u) + 8u) >> 4);
        r->d[5] = d5b;
        r->a[0] = 0x000C0F82u;
        r->d[0] = rd32(m, a4 + 0x08u);
        r->d[1] = rd32(m, a4 + 0x0Cu);
    }
    push_long(m, r, 0x000553FCu);                           /* 0x0553F6 jsr $2da84.l */
    if (Gl_02DA84(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

    if ((int16_t)rd16(m, a4 + 0x70u) < 0) {
        int16_t x = (int16_t)rd16(m, a4 + 0x24u);
        int16_t y = (int16_t)rd16(m, a4 + 0x26u);
        r->d[0] = (uint32_t)(int32_t)x;
        r->d[1] = (uint32_t)(int32_t)y;
        uint16_t d0w = (uint16_t)(x + 0x00A0);
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w > 0x0140u) {
            wr16(m, a4, 0u);
        } else {
            uint16_t d1w = (uint16_t)(y + 0x00B8);
            r->d[1] = set_word(r->d[1], d1w);
            if (d1w > 0x0170u)
                wr16(m, a4, 0u);
        }
    }

    r->a[7] += 4u;                                          /* 0x055424 rts */
    return 0;
}
