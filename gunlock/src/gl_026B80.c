/* ROM 0x026B80: increase the lock-on level and request the corresponding sound. */
#include "gl_auto.h"

/* ROM 0x0B574E: send a sound command and update its channel cache. */
static void send_sound(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0B5750 through 0x0B5768: decode the channel and save its cache address. */
    uint32_t a0 = r->a[0];
    uint16_t index = (uint16_t)((rd8(m, a0) - 1u) * 8u);
    index = (index & 0xFF00u) | (uint8_t)(index + rd8(m, a0 + 2u));
    uint32_t cache = r->a[5] + 0x7075u + (uint32_t)(int16_t)index;
    push_long(m, r, cache);
    uint8_t old = rd8(m, cache);
    uint32_t fifo = r->a[5] + 0x7122u;
    uint16_t ring = (uint16_t)r->d[1];
    /* 0x0B576A / 0x0B577E / 0x0B5798: build each length-prefixed packet. */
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
        /* 0x0B577A / 0x0B5794 / 0x0B57AE bsr; 0x0B55EA–0x0B5608 ring copy and rts */
        push_long(m, r, returns[packet]);
        for (unsigned i = 0; i < len; ++i) {
            wr8(m, r->a[1] + (uint32_t)(int16_t)ring, rd8(m, fifo + i));
            ring = (ring + 1u) & 0x03FFu;
        }
        r->a[7] += 4u;
    }
    r->d[1] = set_word(r->d[1], ring);
    /* 0x0B57B2 movea.l; 0x0B57B4 move.b; 0x0B57B8 rts */
    wr8(m, rd32(m, r->a[7]), rd8(m, a0 + 5u));
    r->a[7] += 8u;
}

/* ROM 0x0B563E: dispatch an enabled sound request through the sound table. */
static int dispatch_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    /* 0x0B563E tst.b; 0x0B5642 bmi */
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }
    /* 0x0B5644 movem.l d0-d2/a0-a2,-(a7) */
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->a[i]);
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->d[i]);
    /* 0x0B5648 through 0x0B565C: reject disabled or out-of-range requests. */
    int16_t sound = (int16_t)rd16(m, r->a[7] + 0x1Cu);
    if (rd8(m, a5 + 0x70A0u) == 0u && sound >= 0 &&
        sound <= (int16_t)rd16(m, 0x0B5EB4u)) {
        /* 0x0B565E through 0x0B567E: load the ring offset and dispatch the packet type. */
        r->a[1] = 0xC00000u;
        r->d[1] = set_word(r->d[1], rd16(m, 0xC00480u) >> 1);
        uint32_t a0 = rd32(m, rd32(m, a5 + 0x709Cu) + 4u * (uint16_t)sound);
        uint32_t target = 0x0B568Eu + (uint32_t)(int16_t)rd16(m, 0x0B568Eu + 2u * rd8(m, a0));
        r->a[0] = a0 + 1u;
        push_long(m, r, 0x0B5682u);
        if (target != 0x0B574Eu)
            return -1;
        send_sound(m, r);
        /* 0x0B5682 add.w; 0x0B5684 move.w */
        wr16(m, 0xC00480u, (uint16_t)(r->d[1] * 2u));
    }
    /* 0x0B5688 movem.l; 0x0B568C rts */
    for (unsigned i = 0; i < 3u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    for (unsigned i = 0; i < 3u; ++i)
        r->a[i] = rd32(m, r->a[7] + 12u + 4u * i);
    r->a[7] += 28u;
    return 0;
}

/* ROM 0x0B562A: gate a sound request on the current game and sound state. */
static int request_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    /* 0x0B562A tst.b; 0x0B562E bmi; 0x0B5630 tst.b; 0x0B5634 beq
       0x0B5636 tst.b; 0x0B563A bne */
    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) != 0u ||
        (rd8(m, a5 - 0x5D50u) != 0u && rd8(m, a5 - 0x5CF7u) != 0u))
        return dispatch_sound(m, r);
    /* 0x0B563C rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_026B80(const f3mem_t *m, f3regs_t *r)
{
    /* 0x026B80 move.l a4,-(a7); 0x026B82 lea -$33ec(a5),a4 */
    push_long(m, r, r->a[4]);
    const uint32_t player = r->a[4] = r->a[5] - 0x33ECu;
    /* 0x026B86 move.w $8e(a4),-(a7) */
    push_word(m, r, rd16(m, player + 0x8Eu));
    /* 0x026B8A move.w; 0x026B8E addq.w; 0x026B90 cmpi.w; 0x026B94 bls */
    uint16_t level = (uint16_t)(rd16(m, player + 0x9Au) + 1u);
    if (level > 3u) {
        /* 0x026B96 moveq #3,d0 */
        level = 3u;
        r->d[0] = 3u;
    } else {
        r->d[0] = set_word(r->d[0], level);
    }
    /* 0x026B98 move.w; 0x026B9C move.w; 0x026BA2 jsr */
    wr16(m, player + 0x9Au, level);
    wr16(m, player + 0x9Cu, 0x59u);
    push_long(m, r, 0x026BA6u);
    if (Gl_026A70(m, r) != 0)
        return -1;
    /* 0x026BA6 move.w; 0x026BAA cmp.w (a7)+,d0; 0x026BAC bls */
    uint16_t limit = rd16(m, player + 0x8Eu);
    r->d[0] = set_word(r->d[0], limit);
    uint16_t old_limit = rd16(m, r->a[7]);
    r->a[7] += 2u;
    if (limit > old_limit) {
        /* 0x026BAE move.l; 0x026BB6 move.w; 0x026BBA jsr */
        wr32(m, player + 0xC0u, 0x0263FEu);
        push_word(m, r, 10u);
        push_long(m, r, 0x026BC0u);
    } else {
        /* 0x026BC6 move.w; 0x026BCA jsr */
        push_word(m, r, 8u);
        push_long(m, r, 0x026BD0u);
    }
    if (request_sound(m, r) != 0)
        return -1;
    /* 0x026BC0 / 0x026BD0 addq.l; 0x026BC2 / 0x026BD2 movea.l */
    r->a[7] += 2u;
    r->a[4] = rd32(m, r->a[7]);
    /* 0x026BC4 / 0x026BD4 rts */
    r->a[7] += 8u;
    return 0;
}
