/* ROM 0x06CFBA: initialize a multi-segment homing chain object at A4 (setting
 * velocity toward A4+(0x60,0x64), populating A4+0xA0.. segments, playing sound
 * 0x20), switch state to 0x06D082, and run the first frame update. */
#include "gl_auto.h"

/* ROM 0x009E4E: signed 16-bit sine/cos table lookup (base 0x009EF6). */
static void sub_009E4E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009EF6u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009EF6u + 2u * (r->d[0] & 0xFFu));
    r->a[7] += 4u;
}

/* ROM 0x009E5E: signed 16-bit sine/cos table lookup (base 0x009F76). */
static void sub_009E5E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009F76u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009F76u + 2u * (r->d[0] & 0xFFu));
    r->a[7] += 4u;
}

/* ROM 0x03A8F0: pick nearest active player slot (P1 at A5-0x34EC or P2 at A5-0x33EC) in A1. */
static void sub_03A8F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d4b = rd8(m, a5 - 0x34EEu);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
    if (d4b == 0u || (d4b & 2u) == 0u) {
        r->a[1] = a5 - 0x34ECu;
        r->a[7] += 4u;
        return;
    }
    if ((d4b & 1u) == 0u) {
        r->a[1] = a5 - 0x33ECu;
        r->a[7] += 4u;
        return;
    }
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->d[2] = rd32(m, a5 - 0x34E4u);
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x0003A912u);
    Gl_00B7B6(m, r);
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[1]);
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[2] = rd32(m, a5 - 0x33E4u);
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x0003A924u);
    Gl_00B7B6(m, r);
    if ((uint16_t)r->d[1] <= (uint16_t)r->d[4]) {
        r->a[1] = a5 - 0x33ECu;
    } else {
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);
        r->a[1] = a5 - 0x34ECu;
    }
    r->a[7] += 4u;
}

/* ROM 0x0B55EA: copy one length-prefixed packet into the sound ring. */
static uint16_t copy_sound_packet(const f3mem_t *m, f3regs_t *r, uint32_t fifo, uint16_t ring)
{
    unsigned length = rd8(m, fifo);
    for (unsigned i = 0; i < length; ++i) {
        wr8(m, r->a[1] + (uint32_t)(int16_t)ring, rd8(m, fifo + i));
        ring = (ring + 1u) & 0x03FFu;
    }
    r->a[7] += 4u;
    return ring;
}

/* ROM 0x0B574E: send a sound command and update its channel cache. */
static void send_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t index = (uint16_t)((rd8(m, a0) - 1u) * 8u);
    index = (index & 0xFF00u) | (uint8_t)(index + rd8(m, a0 + 2u));
    uint32_t cache = r->a[5] + 0x7075u + (uint32_t)(int16_t)index;
    push_long(m, r, cache);
    uint8_t old = rd8(m, cache);
    uint32_t fifo = r->a[5] + 0x7122u;
    uint16_t ring = (uint16_t)r->d[1];
    const uint16_t headers[] = {0x058Fu, 0x068Du, 0x068Eu};
    const uint32_t returns[] = {0x0B577Eu, 0x0B5798u, 0x0B57B2u};
    const uint8_t fields[][4] = {
        {rd8(m, a0), rd8(m, a0 + 2u), old, 0u},
        {rd8(m, a0), rd8(m, a0 + 2u), rd8(m, a0 + 3u), rd8(m, a0 + 4u)},
        {rd8(m, a0), rd8(m, a0 + 2u), rd8(m, a0 + 5u), rd8(m, a0 + 1u)},
    };
    for (unsigned packet = old == 0u ? 1u : 0u; packet < 3u; ++packet) {
        unsigned len = headers[packet] >> 8;
        wr16(m, fifo, headers[packet]);
        for (unsigned i = 0; i < len - 2u; ++i)
            wr8(m, fifo + 2u + i, fields[packet][i]);
        push_long(m, r, returns[packet]);
        ring = copy_sound_packet(m, r, fifo, ring);
    }
    r->d[1] = set_word(r->d[1], ring);
    wr8(m, rd32(m, r->a[7]), rd8(m, a0 + 5u));
    r->a[7] += 8u;
}

/* ROM 0x0B563E: dispatch an enabled sound request through the sound table. */
static int dispatch_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    int16_t sound = (int16_t)rd16(m, r->a[7] + 0x1Cu);
    if (rd8(m, a5 + 0x70A0u) == 0u && sound >= 0 &&
        sound <= (int16_t)rd16(m, 0x0B5EB4u)) {
        r->a[1] = 0xC00000u;
        r->d[1] = set_word(r->d[1], rd16(m, 0xC00480u) >> 1);
        uint32_t a0 = rd32(m, rd32(m, a5 + 0x709Cu) + 4u * (uint16_t)sound);
        uint32_t target = 0x0B568Eu + (uint32_t)(int16_t)rd16(m, 0x0B568Eu + 2u * rd8(m, a0));
        r->a[0] = a0 + 1u;
        push_long(m, r, 0x0B5682u);
        if (target != 0x0B574Eu)
            return -1;
        send_sound(m, r);
        wr16(m, 0xC00480u, (uint16_t)(r->d[1] * 2u));
    }
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 28u;
    return 0;
}

/* ROM 0x0B562A: gate a sound request on the current game and sound state. */
static int request_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) != 0u ||
        (rd8(m, a5 - 0x5D50u) != 0u && rd8(m, a5 - 0x5CF7u) != 0u))
        return dispatch_sound(m, r);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x06D41E: seed A4+0xA0.. chain segments with current position and angle. */
static void sub_06D41E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = a4 + 0xA0u;
    uint16_t d0w = rd16(m, a4 + 0x80u);
    uint32_t d1 = rd32(m, a4 + 8u);
    uint32_t d2 = rd32(m, a4 + 0xCu);
    uint16_t d3w = rd16(m, a4 + 0x38u);

    for (;;) {
        wr32(m, a3 + 0u, d1);
        wr32(m, a3 + 4u, d2);
        wr16(m, a3 + 8u, d3w);
        wr16(m, a3 + 0xAu, 0u);
        a3 += 12u;
        d0w = (uint16_t)(d0w - 1u);
        if (d0w == 0xFFFFu)
            break;
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = set_word(r->d[3], d3w);
    r->a[3] = a3;
    r->a[7] += 4u;
}

/* ROM 0x06D1DA: aim at nearest player and compute post-turn velocity. */
static int sub_06D1DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d2w;
    uint8_t ang;

    r->d[0] = rd32(m, a4 + 0x60u);
    r->d[1] = rd32(m, a4 + 0x64u);
    push_long(m, r, 0x0006D1E8u);
    sub_03A8F0(m, r);

    r->d[0] = rd32(m, a4 + 0x60u);
    r->d[1] = rd32(m, a4 + 0x64u);
    r->d[2] = rd32(m, r->a[1] + 8u);
    r->d[3] = rd32(m, r->a[1] + 0xCu);
    push_long(m, r, 0x0006D1FEu);
    Gl_00AFA4(m, r);

    ang = (uint8_t)r->d[0];
    wr8(m, a4 + 0x7Cu, ang);
    wr8(m, a4 + 0x7Du, 0u);
    d2w = rd16(m, a5 - 0x5CF0u);
    d2w = rd16(m, 0x0006CF9Au + (uint32_t)(int16_t)d2w * 2u);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | ang;

    push_long(m, r, 0x0006D218u);
    sub_009E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int16_t)d2w);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 10);
    wr32(m, a4 + 0x68u, r->d[0]);

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[1] & 0xFFu);
    push_long(m, r, 0x0006D22Au);
    sub_009E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int16_t)d2w);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 10);
    wr32(m, a4 + 0x6Cu, r->d[0]);

    wr8(m, a4 + 0x88u, (uint8_t)(rd8(m, a4 + 0x88u) | 2u));
    wr16(m, a4 + 0x86u, 0u);
    push_word(m, r, 0x0021u);
    push_long(m, r, 0x0006D248u);
    if (request_sound(m, r) < 0)
        return -1;
    r->a[7] += 2u;

    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x06D142: extend trailing chain segments. */
static void sub_06D142(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint16_t d0w = rd16(m, a4 + 0x78u);
    uint16_t d1w;
    uint32_t a3;

    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == rd16(m, a4 + 0x80u)) {
        r->a[7] = sp + 4u;
        return;
    }

    d1w = d0w;
    d0w = (uint16_t)(d0w + d0w + d1w);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    a3 = a4 + 0xA0u + (uint32_t)(int16_t)d0w * 4u;
    r->a[3] = a3;

    for (;;) {
        r->d[0] = rd32(m, a3 + 0u);
        r->d[1] = rd32(m, a3 + 4u);
        r->d[2] = rd32(m, a3 + 0xCu);
        r->d[3] = rd32(m, a3 + 0x10u);
        push_long(m, r, 0x0006D16Cu);
        Gl_00B7B6(m, r);
        if ((int16_t)(r->d[1] & 0xFFFFu) < 0x000A)
            break;

        uint8_t ang = (uint8_t)(rd8(m, a4 + 0x38u) + 0x80u);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | ang;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ang;
        push_long(m, r, 0x0006D182u);
        sub_009E5E(m, r);
        r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * 10);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6) + rd32(m, a3 + 0u);
        wr32(m, a3 + 0xCu, r->d[0]);

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[1] & 0xFFu);
        push_long(m, r, 0x0006D196u);
        sub_009E4E(m, r);
        r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * 10);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6) + rd32(m, a3 + 4u);
        wr32(m, a3 + 0x10u, r->d[0]);

        d0w = (uint16_t)(rd16(m, a4 + 0x78u) + 1u);
        wr16(m, a4 + 0x78u, d0w);
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == rd16(m, a4 + 0x80u)) {
            wr8(m, a4 + 0x88u, (uint8_t)(rd8(m, a4 + 0x88u) & ~1u));
            break;
        }
        a3 += 0xCu;
        r->a[3] = a3;
    }

    r->a[7] = sp + 4u;
}

/* ROM 0x06D0B6: advance chain segments and extend trailing segments. */
static int sub_06D0B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a3 = a4 + 0xA0u;
    uint16_t d7w = rd16(m, a4 + 0x78u);

    for (;;) {
        if (rd16(m, a3 + 0xAu) != 0u) {
            r->d[0] = rd32(m, a4 + 0x68u);
            r->d[1] = rd32(m, a4 + 0x6Cu);
            wr32(m, a3 + 0u, rd32(m, a3 + 0u) + r->d[0]);
            wr32(m, a3 + 4u, rd32(m, a3 + 4u) + r->d[1]);
        } else {
            r->d[0] = rd32(m, a3 + 0u);
            r->d[1] = rd32(m, a3 + 4u);
            r->d[2] = rd32(m, a4 + 0x60u);
            r->d[3] = rd32(m, a4 + 0x64u);
            push_long(m, r, 0x0006D0D8u);
            Gl_00B7B6(m, r);
            if ((int16_t)(r->d[1] & 0xFFFFu) > 6) {
                r->d[0] = rd32(m, a4 + 0x18u);
                r->d[1] = rd32(m, a4 + 0x1Cu);
                wr32(m, a3 + 0u, rd32(m, a3 + 0u) + r->d[0]);
                wr32(m, a3 + 4u, rd32(m, a3 + 4u) + r->d[1]);
            } else {
                if (rd16(m, a4 + 0x7Au) == 0u) {
                    r->d[7] = set_word(r->d[7], d7w);
                    r->a[3] = a3;
                    push_long(m, r, 0x0006D0E8u);
                    if (sub_06D1DA(m, r) < 0)
                        return -1;
                    d7w = (uint16_t)r->d[7];
                    a3 = r->a[3];
                }
                wr16(m, a3 + 0xAu, 1u);
                wr16(m, a3 + 8u, rd16(m, a4 + 0x7Cu));
                wr32(m, a3 + 0u, rd32(m, a4 + 0x60u));
                wr32(m, a3 + 4u, rd32(m, a4 + 0x64u));
                uint16_t f7a = (uint16_t)(rd16(m, a4 + 0x7Au) + 1u);
                wr16(m, a4 + 0x7Au, f7a);
                uint16_t d0w = (uint16_t)(rd16(m, a4 + 0x80u) + 1u);
                r->d[0] = set_word(r->d[0], d0w);
                if (f7a == d0w)
                    wr8(m, a4 + 0x88u, (uint8_t)(rd8(m, a4 + 0x88u) & ~2u));
            }
        }
        a3 += 0xCu;
        d7w = (uint16_t)(d7w - 1u);
        if (d7w == 0xFFFFu)
            break;
    }

    r->d[7] = set_word(r->d[7], d7w);
    r->a[3] = a3;
    push_long(m, r, 0x0006D140u);
    sub_06D142(m, r);
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x06D1C2: run player-collision check on active chain segments. */
static void sub_06D1C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a3 = a4 + 0xA0u;
    uint16_t d7w = rd16(m, a4 + 0x78u);

    for (;;) {
        r->d[0] = rd32(m, a3 + 0u);
        r->d[1] = rd32(m, a3 + 4u);
        a3 += 8u;
        r->a[3] = a3;
        r->d[7] = set_word(r->d[7], d7w);
        push_long(m, r, 0x0006D1D4u);
        Gl_0258D8(m, r);
        d7w = (uint16_t)(d7w - 1u);
        if (d7w == 0xFFFFu)
            break;
    }
    r->d[7] = set_word(r->d[7], d7w);
    r->a[7] = sp + 4u;
}

/* ROM 0x06D24C: spawn/advance start flash sprite at A4+(0x70,0x74). */
static void sub_06D24C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    int16_t d5w = (int16_t)rd16(m, a4 + 0x84u);

    r->d[5] = set_word(r->d[5], (uint16_t)d5w);
    if (d5w >= 0) {
        r->d[0] = rd32(m, a4 + 0x70u);
        r->d[1] = rd32(m, a4 + 0x74u);
        r->d[3] = set_word(r->d[3], 0x000Cu);
        r->d[5] = set_word(r->d[5], rd16(m, 0x0006D2A0u + (uint32_t)d5w * 2u));
        r->a[0] = 0x000C0BB4u;
        push_long(m, r, 0x0006D270u);
        Gl_02D184(m, r);
        if ((rd8(m, a4 + 0x88u) & 1u) != 0u && rd16(m, a4 + 0x84u) > 2u) {
            wr16(m, a4 + 0x84u, (uint16_t)((~rd16(m, a4 + 0x84u)) & 7u));
        } else {
            uint16_t v = (uint16_t)(rd16(m, a4 + 0x84u) + 1u);
            wr16(m, a4 + 0x84u, v);
            if (v > 8u)
                wr16(m, a4 + 0x84u, 0xFFFFu);
        }
    }
    r->a[7] = sp + 4u;
}

/* ROM 0x06D2B2: spawn/advance pivot flash sprite at A4+(0x60,0x64). */
static void sub_06D2B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    int16_t d5w = (int16_t)rd16(m, a4 + 0x86u);

    r->d[5] = set_word(r->d[5], (uint16_t)d5w);
    if (d5w >= 0) {
        r->d[0] = rd32(m, a4 + 0x60u);
        r->d[1] = rd32(m, a4 + 0x64u);
        r->d[3] = set_word(r->d[3], 0x000Cu);
        r->d[5] = set_word(r->d[5], rd16(m, 0x0006D2FAu + (uint32_t)d5w * 2u));
        r->a[0] = 0x000C0BB4u;
        push_long(m, r, 0x0006D2D6u);
        Gl_02D184(m, r);
        uint16_t v = (uint16_t)(rd16(m, a4 + 0x86u) + 1u);
        wr16(m, a4 + 0x86u, v);
        if ((rd8(m, a4 + 0x88u) & 2u) != 0u) {
            wr16(m, a4 + 0x86u, v & 1u);
        } else if (v > 5u) {
            wr16(m, a4 + 0x86u, 0xFFFFu);
        }
    }
    r->a[7] = sp + 4u;
}

int Gl_06CFBA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint8_t d0b, ang;
    uint16_t d0w, d2w;
    uint32_t d3;

    /* 0x06CFBA..0x06CFC6 */
    d0b = (uint8_t)(rd8(m, a5 - 0x34EFu) & 3u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b == 0u) {
        wr16(m, a4, 0u);
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x06CFC8..0x06D000 */
    wr32(m, a4 + 0x70u, rd32(m, a4 + 8u));
    wr32(m, a4 + 0x74u, rd32(m, a4 + 0xCu));
    wr32(m, a4 + 0x10u, 0u);
    wr16(m, a4 + 0x78u, 0u);
    wr16(m, a4 + 0x84u, 0u);
    wr16(m, a4 + 0x86u, 0xFFFFu);
    d0w = rd8(m, a4 + 0x41u) & 0xFu;
    if (d0w == 0u)
        d0w = 1u;
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a4 + 0x80u, d0w);
    wr16(m, a4 + 0x7Eu, rd16(m, a4 + 0x78u));
    wr16(m, a4 + 0x7Au, 0u);
    wr8(m, a4 + 0x88u, 1u);

    /* 0x06D006..0x06D020 */
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0xCu);
    r->d[2] = rd32(m, a4 + 0x60u);
    r->d[3] = rd32(m, a4 + 0x64u);
    push_long(m, r, 0x0006D01Cu);
    Gl_00AFA4(m, r);
    ang = (uint8_t)r->d[0];
    wr8(m, a4 + 0x38u, ang);
    wr8(m, a4 + 0x39u, 0u);

    /* 0x06D024..0x06D066 */
    d2w = rd16(m, a5 - 0x5CF0u);
    d2w = rd16(m, 0x0006CF9Au + (uint32_t)(int16_t)d2w * 2u);
    r->d[2] = set_word(r->d[2], d2w);
    wr16(m, a4 + 0x82u, d2w);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | ang;

    push_long(m, r, 0x0006D03Au);
    sub_009E5E(m, r);
    d3 = r->d[0];
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int16_t)d2w);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 10);
    wr32(m, a4 + 0x18u, r->d[0]);
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + (uint32_t)((int32_t)d3 >> 3));

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[1] & 0xFFu);
    push_long(m, r, 0x0006D054u);
    sub_009E4E(m, r);
    d3 = r->d[0];
    r->d[3] = d3;
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int16_t)d2w);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 10);
    wr32(m, a4 + 0x1Cu, r->d[0]);
    wr32(m, a4 + 0xCu, rd32(m, a4 + 0xCu) + (uint32_t)((int32_t)d3 >> 3));
    wr32(m, a4 + 0x20u, 0u);

    /* 0x06D06A..0x06D082 */
    push_long(m, r, 0x0006D06Eu);
    sub_06D41E(m, r);
    push_word(m, r, 0x0020u);
    push_long(m, r, 0x0006D078u);
    if (request_sound(m, r) < 0)
        return -1;
    r->a[7] += 2u;
    wr32(m, a4 + 4u, 0x0006D082u);

    /* 0x06D082..0x06D0B4 */
    if (rd16(m, a5 - 0x5CE4u) != 0u || (int16_t)rd16(m, a4 + 0x7Eu) < 0) {
        wr16(m, a4, 0u);
        r->a[7] = sp + 4u;
        return 0;
    }

    push_long(m, r, 0x0006D094u);
    if (sub_06D0B6(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x7Eu, rd16(m, a4 + 0x78u));
    push_long(m, r, 0x0006D09Eu);
    sub_06D1C2(m, r);
    push_long(m, r, 0x0006D0A2u);
    sub_06D24C(m, r);
    push_long(m, r, 0x0006D0A6u);
    sub_06D2B2(m, r);
    r->a[0] = 0x0006D306u;
    push_long(m, r, 0x0006D0B0u);
    Gl_02947A(m, r);

    r->a[7] = sp + 4u;                              /* 0x06D0B0 rts */
    return 0;
}
