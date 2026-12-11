/* ROM 0x06C654: initialize a boss laser-beam object at A4 (seeding defaults,
 * calling 0x06CEA8 palette/sprite setup and playing sound 0x4F), switch its
 * state to 0x06C6E4, and execute its first active or teardown frame. */
#include "gl_auto.h"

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

/* ROM 0x06CEA8: queue palette fade 0x4684 (14 steps) from table 0x06CF50. */
static void sub_06CEA8(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0006CF50u;
    r->d[0] = set_word(r->d[0], 0x4684u);
    r->d[1] = set_word(r->d[1], 0x000Eu);
    push_long(m, r, 0x0006CEBCu);
    Gl_002C50(m, r);
    r->a[7] += 4u;                                  /* 0x06CEBC rts */
}

int Gl_06C654(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint8_t d0b;

    /* 0x06C654..0x06C660 */
    d0b = (uint8_t)(rd8(m, a5 - 0x34EFu) & 3u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b == 0u) {
        wr16(m, a4, 0u);
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x06C662..0x06C682 */
    wr32(m, a4 + 0x10u, 0u);
    wr16(m, a4 + 0x46u, 0x001Au);
    r->d[0] = 0x00000800u;
    wr32(m, a4 + 0x28u, r->d[0]);
    wr32(m, a4 + 0x2Cu, r->d[0]);
    wr16(m, a4 + 0x82u, 0u);
    wr16(m, a4 + 0x84u, 0u);
    wr16(m, a4 + 0x86u, 0u);

    /* 0x06C686..0x06C6A4 */
    if (rd8(m, a4 + 0x40u) == 0u) {
        r->d[0] = rd32(m, a4 + 8u);
        r->d[1] = rd32(m, a4 + 0xCu);
        wr32(m, a4 + 0x64u, 0u);
        wr32(m, a4 + 0x68u, 0u);
        wr32(m, a4 + 0x60u, 0u);
    }

    /* 0x06C6AC..0x06C6DC */
    wr16(m, a4 + 0x38u, 0xC000u);
    wr32(m, a4 + 0x18u, 0u);
    wr32(m, a4 + 0x1Cu, 0x00002000u);
    wr32(m, a4 + 0x20u, 0u);
    push_long(m, r, 0x0006C6C6u);
    sub_06CEA8(m, r);
    push_word(m, r, 0x004Fu);
    push_long(m, r, 0x0006C6D0u);
    if (request_sound(m, r) < 0)
        return -1;
    r->a[7] += 2u;
    wr16(m, a4 + 0x6Cu, 0u);
    wr16(m, a4 + 0x6Eu, 0x0033u);
    wr32(m, a4 + 4u, 0x0006C6E4u);

    /* 0x06C6E4..0x06C706 */
    if (rd8(m, a4 + 0x41u) != 0u || rd8(m, a4 + 0x42u) != 0u ||
        rd16(m, rd32(m, a4 + 0x60u)) == 0u) {
        goto teardown;
    }
    d0b = (uint8_t)(rd8(m, a5 - 0x34EFu) & 3u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b == 0u) {
    teardown:
        /* 0x06CC26..0x06CC40 */
        push_word(m, r, 0x004Fu);
        push_long(m, r, 0x0006CC30u);
        Gl_0B57D2(m, r);
        r->a[7] += 2u;
        wr32(m, a4 + 4u, 0x0006CC3Au);
        push_long(m, r, 0x0006CC3Eu);
        sub_06CEA8(m, r);
        wr16(m, a4, 0u);
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x06C70A: $6C(a4) was just cleared to 0, so never equals 0x87 here. */
    push_long(m, r, 0x0006C716u);
    Gl_06CE06(m, r);

    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0xCu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    r->d[5] = set_word(r->d[5], (uint16_t)(rd8(m, a4 + 0x6Cu) & 3u));
    r->a[0] = 0x000C36B0u;
    push_long(m, r, 0x0006C734u);
    Gl_02DD84(m, r);

    if ((int16_t)rd16(m, a4 + 0x6Eu) < 0x0100)
        wr16(m, a4 + 0x6Eu, (uint16_t)(rd16(m, a4 + 0x6Eu) + 2u));
    uint16_t step = rd16(m, a4 + 0x6Eu);
    r->d[0] = set_word(r->d[0], step);
    wr16(m, a4 + 0x6Cu, (uint16_t)(rd16(m, a4 + 0x6Cu) + step));

    r->a[7] = sp + 4u;                              /* 0x06C748 rts */
    return 0;
}
