/* ROM 0x0269F4: advance player 2 weapon/lock-on level or cap at 0x0500 and play sound */
#include "gl_auto.h"

/* ROM 0x0B574E: send a sound command and update its channel cache. */
static void sGl_0B574E(const f3mem_t *m, f3regs_t *r)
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
        for (unsigned i = 0; i < len; ++i) {
            wr8(m, r->a[1] + (uint32_t)(int16_t)ring, rd8(m, fifo + i));
            ring = (ring + 1u) & 0x03FFu;
        }
        r->a[7] += 4u;
    }
    r->d[1] = set_word(r->d[1], ring);
    wr8(m, rd32(m, r->a[7]), rd8(m, a0 + 5u));
    r->a[7] += 8u;
}

/* ROM 0x0B563E: dispatch an enabled sound request through the sound table. */
static int sGl_0B563E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->a[i]);
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->d[i]);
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
        sGl_0B574E(m, r);
        wr16(m, 0xC00480u, (uint16_t)(r->d[1] * 2u));
    }
    for (unsigned i = 0; i < 3u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    for (unsigned i = 0; i < 3u; ++i)
        r->a[i] = rd32(m, r->a[7] + 12u + 4u * i);
    r->a[7] += 28u;
    return 0;
}

/* ROM 0x0B562A: gate a sound request on the current game and sound state. */
static int sGl_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) != 0u ||
        (rd8(m, a5 - 0x5D50u) != 0u && rd8(m, a5 - 0x5CF7u) != 0u))
        return sGl_0B563E(m, r);
    r->a[7] += 4u;
    return 0;
}

int Gl_0269F4(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0269F4 move.l a4, -(a7); 0x0269F6 lea -$33ec(a5), a4 */
    push_long(m, r, r->a[4]);
    uint32_t player = r->a[5] - 0x33ECu;
    r->a[4] = player;

    /* 0x0269FA cmpi.w #$500, $82(a4); 0x026A00 bcc.b $269ce */
    if (rd16(m, player + 0x82u) >= 0x0500u) {
        /* 0x0269CE (no capture reaches it yet, not counted) */
        wr16(m, player + 0x82u, 0x0500u);
        r->a[4] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        push_word(m, r, 8u);
        push_long(m, r, 0x0269E0u);
        if (sGl_0B562A(m, r) != 0)
            return -1;
        r->a[7] += 2u;
        r->a[7] += 4u;
        return 0;
    }

    /* 0x026A02 bra.b $269ae */
    /* 0x0269AE addq.b #$1, $82(a4); 0x0269B2 clr.b $83(a4) */
    wr8(m, player + 0x82u, (uint8_t)(rd8(m, player + 0x82u) + 1u));
    wr8(m, player + 0x83u, 0u);
    /* 0x0269B6 move.l #$266e8, $c0(a4) */
    wr32(m, player + 0xC0u, 0x000266E8u);
    /* 0x0269BE movea.l (a7)+, a4 */
    r->a[4] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x0269C0 move.w #$9, -(a7); 0x0269C4 jsr $b562a.l */
    push_word(m, r, 9u);
    push_long(m, r, 0x0269CAu);
    if (sGl_0B562A(m, r) != 0)
        return -1;
    /* 0x0269CA addq.l #$2, a7; 0x0269CC rts */
    r->a[7] += 2u;
    r->a[7] += 4u;
    return 0;
}
