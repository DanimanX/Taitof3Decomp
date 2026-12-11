/* ROM 0x06B512: destroy a sub-slot A3, award 0x5000 score, spawn 3 explosion
 * effects (and sound 0x31), and launch its detached hull trajectory toward
 * A4+(8,C) before jumping to the slot loop at 0x06B2FC. */
#include "gl_auto.h"

/* ROM 0x0B55EA: copy one length-prefixed packet into the sound ring. */
static uint16_t copy_sound_packet(const f3mem_t *m, f3regs_t *r, uint32_t fifo, uint16_t ring)
{
    unsigned length = rd8(m, fifo);
    for (unsigned i = 0; i < length; ++i) {
        wr8(m, r->a[1] + (uint32_t)(int16_t)ring, rd8(m, fifo + i));
        ring = (ring + 1u) & 0x03FFu;
    }
    r->a[7] += 4u;                                  /* 0x0B5608 rts */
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
    r->a[7] += 8u;                                  /* 0x0B57B8 rts */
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

/* ROM 0x03A606: allocate a compact 0x80-byte effect slot from 0x41C608..0x41DE08. */
static void alloc_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t toggle = r->a[5] + 0x620Du;
    uint8_t dir;

    push_long(m, r, r->d[7]);
    dir = (uint8_t)~rd8(m, toggle);
    wr8(m, toggle, dir);
    r->a[1] = 0u;
    for (unsigned i = 0; i < 48u; ++i) {
        uint32_t slot = 0x41C608u + 0x80u * ((dir & 0x80u) != 0u ? 47u - i : i);
        if (rd16(m, slot) != 0u)
            continue;
        r->a[1] = slot;
        wr16(m, slot, (uint16_t)r->d[3]);
        wr32(m, slot + 4u, rd32(m, 0x0394B4u + 4u * (uint32_t)(int16_t)r->d[3]));
        wr32(m, slot + 8u, r->d[0]);
        wr32(m, slot + 12u, r->d[1]);
        wr32(m, slot + 16u, r->d[2]);
        wr32(m, slot + 0x40u, r->d[4]);
        wr32(m, slot + 0x3Cu, 0u);
        wr16(m, slot + 0x34u, 0u);
        wr16(m, slot + 0x3Au, 0u);
        wr16(m, slot + 0x24u, 0x7FFu);
        wr16(m, slot + 0x26u, 0x7FFu);
        break;
    }
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 8u;
}

int Gl_06B512(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = r->a[3];
    uint32_t a5 = r->a[5];
    int32_t dir_x;
    uint32_t d0, d1;

    /* 0x06B512..0x06B526 */
    wr16(m, a4 + 0xAEu, (uint16_t)r->d[1]);
    r->d[0] = 0x00005000u;
    push_long(m, r, 0x0006B522u);                   /* 0x06B51C jsr $1f24.l */
    Gl_001F24(m, r);
    wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 8u));
    wr8(m, a4 + 0xB0u, (uint8_t)(rd8(m, a4 + 0xB0u) - 8u));

    /* 0x06B52A..0x06B532 */
    r->d[0] = rd32(m, a3 + 8u);
    r->d[1] = rd32(m, a3 + 0xCu);
    r->d[2] = 0u;
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    /* 0x06B536..0x06B652 */
    dir_x = ((int32_t)r->d[0] >= 0) ? 1 : -1;

    r->d[0] = (uint32_t)((int32_t)r->d[0] + dir_x * 0x0C00);
    r->d[1] = (uint32_t)((int32_t)r->d[1] + 0x0A00);
    r->d[3] = set_word(r->d[3], 0x003Eu);
    r->d[4] = 0u;
    push_long(m, r, dir_x > 0 ? 0x0006B554u : 0x0006B5E4u);
    alloc_effect(m, r);
    if (r->a[1] == 0u)
        goto pop_pos;
    wr32(m, r->a[1] + 0x18u, 0u);
    wr32(m, r->a[1] + 0x1Cu, 0u);
    wr32(m, r->a[1] + 0x20u, 0u);

    push_word(m, r, 0x0031u);
    push_long(m, r, dir_x > 0 ? 0x0006B56Eu : 0x0006B5FCu);
    if (request_sound(m, r) < 0)
        return -1;
    r->a[7] += 2u;

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[0] = (uint32_t)((int32_t)r->d[0] + dir_x * 0x1200);
    r->d[1] = (uint32_t)((int32_t)r->d[1] - 0x0B00);
    r->d[3] = set_word(r->d[3], 0x003Cu);
    r->d[4] = 0u;
    push_long(m, r, dir_x > 0 ? 0x0006B58Cu : 0x0006B61Au);
    alloc_effect(m, r);
    if (r->a[1] == 0u)
        goto pop_pos;
    wr32(m, r->a[1] + 0x18u, 0u);
    wr32(m, r->a[1] + 0x1Cu, 0u);
    wr32(m, r->a[1] + 0x20u, 0u);

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[0] = (uint32_t)((int32_t)r->d[0] + dir_x * 0x0400);
    r->d[3] = set_word(r->d[3], 0x003Du);
    r->d[4] = 0u;
    push_long(m, r, dir_x > 0 ? 0x0006B5B8u : 0x0006B644u);
    alloc_effect(m, r);
    if (r->a[1] == 0u)
        goto pop_pos;
    wr32(m, r->a[1] + 0x18u, 0u);
    wr32(m, r->a[1] + 0x1Cu, 0u);
    wr32(m, r->a[1] + 0x20u, 0u);

pop_pos:
    /* 0x06B652..0x06B65C */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    wr16(m, a3, 0u);
    if (rd16(m, a3 + 0x28u) != 0u)
        return 0;                                   /* 0x06B65C bne.w $6b2fc */

    /* 0x06B660..0x06B6C4 */
    wr16(m, a3 + 0x28u, 0xFFFFu);
    wr16(m, a3 + 2u, 0x000Cu);
    uint16_t d7w = rd16(m, r->a[7]);
    r->d[7] = set_word(r->d[7], d7w);
    d0 = rd32(m, a4 + 8u) + rd32(m, 0x0006A6F0u + (uint32_t)(int16_t)d7w * 4u) - rd32(m, a3 + 8u);
    d1 = rd32(m, a4 + 0xCu) + rd32(m, 0x0006A700u + (uint32_t)(int16_t)d7w * 4u) - rd32(m, a3 + 0xCu);
    int32_t q0 = (int32_t)d0 / 5;
    if (q0 >= -32768 && q0 <= 32767)
        d0 = (uint32_t)(int32_t)(int16_t)q0;
    else
        d0 = (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu);
    int32_t q1 = (int32_t)d1 / 5;
    if (q1 >= -32768 && q1 <= 32767)
        d1 = (uint32_t)(int32_t)(int16_t)q1;
    else
        d1 = (uint32_t)(int32_t)(int16_t)(d1 & 0xFFFFu);
    wr32(m, a3 + 0x10u, d0);
    wr32(m, a3 + 0x14u, d1);
    wr32(m, a4 + 0x84u, 0u);
    d0 = rd32(m, a4 + 0x10u);
    if (d0 != 0u) {
        if ((int32_t)d0 > 0x4000)
            d0 = 0x4000u;
        d0 = (uint32_t)((int32_t)d0 / 5);
        wr32(m, a4 + 0x84u, d0);
    }
    r->d[0] = d0;
    r->d[1] = d1;
    return 0;                                       /* 0x06B6C4 bra.w $6b2fc */
}
