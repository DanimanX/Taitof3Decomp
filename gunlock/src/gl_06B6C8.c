/* ROM 0x06B6C8: spawn 3 explosion effects around A3+(8,C) and play sound 0x31
 * once when A3+0x22 is 0, then mark A3+0x22 = 1. */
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
    push_long(m, r, r->a[2]);                       /* 0x0B5644 movem.l d0-d2/a0-a2,-(a7) */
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
    r->a[7] += 28u;                                 /* 0x0B568C rts */
    return 0;
}

/* ROM 0x0B562A: gate a sound request on the current game and sound state. */
static int request_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) != 0u ||
        (rd8(m, a5 - 0x5D50u) != 0u && rd8(m, a5 - 0x5CF7u) != 0u))
        return dispatch_sound(m, r);
    r->a[7] += 4u;                                  /* 0x0B563C rts */
    return 0;
}

/* ROM 0x03A606: allocate a compact 0x80-byte effect slot from 0x41C608..0x41DE08. */
static void alloc_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t toggle = r->a[5] + 0x620Du;
    uint8_t dir;

    push_long(m, r, r->d[7]);                       /* 0x03A606 move.l d7,-(a7) */
    dir = (uint8_t)~rd8(m, toggle);                 /* 0x03A608 not.b $620d(a5) */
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
    r->a[7] += 8u;                                  /* 0x03A67A rts */
}

int Gl_06B6C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a3 = r->a[3];
    int32_t sign;

    /* 0x06B6C8 tst.w $22(a3) ; bne.w $6b804 */
    if (rd16(m, a3 + 0x22u) != 0u) {
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x06B6D0..0x06B6DA movem.l $8(a3),d0-d1 ; moveq #0,d2 ; movem.l d0-d2,-(a7) */
    r->d[0] = rd32(m, a3 + 8u);
    r->d[1] = rd32(m, a3 + 0xCu);
    r->d[2] = 0u;
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    /* 0x06B6DE tst.l d0 ; bpl.w $6b774 */
    sign = ((int32_t)r->d[0] < 0) ? 1 : -1;

    /* First explosion (0x3C) */
    r->d[0] = (uint32_t)((int32_t)r->d[0] + sign * 0x0900);
    r->d[3] = set_word(r->d[3], 0x003Cu);
    r->d[4] = 0u;
    push_long(m, r, sign > 0 ? 0x0006B6FCu : 0x0006B78Cu);
    alloc_effect(m, r);
    if (r->a[1] == 0u)
        goto done;
    wr32(m, r->a[1] + 0x18u, 0u);
    wr32(m, r->a[1] + 0x1Cu, 0u);
    wr32(m, r->a[1] + 0x20u, 0u);

    /* Sound 0x31 */
    push_word(m, r, 0x0031u);
    push_long(m, r, sign > 0 ? 0x0006B716u : 0x0006B7A4u);
    if (request_sound(m, r) < 0)
        return -1;
    r->a[7] += 2u;

    /* Second explosion (0x3B) */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[0] = (uint32_t)((int32_t)r->d[0] + sign * 0x1000);
    r->d[1] = (uint32_t)((int32_t)r->d[1] + 0x0400);
    r->d[3] = set_word(r->d[3], 0x003Bu);
    r->d[4] = 0u;
    push_long(m, r, sign > 0 ? 0x0006B734u : 0x0006B7C2u);
    alloc_effect(m, r);
    if (r->a[1] == 0u)
        goto done;
    wr32(m, r->a[1] + 0x18u, 0u);
    wr32(m, r->a[1] + 0x1Cu, 0u);
    wr32(m, r->a[1] + 0x20u, 0u);

    /* Third explosion (0x3B) */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[0] = (uint32_t)((int32_t)r->d[0] + sign * 0x1A00);
    r->d[1] = (uint32_t)((int32_t)r->d[1] - 0x0500);
    r->d[3] = set_word(r->d[3], 0x003Bu);
    r->d[4] = 0u;
    push_long(m, r, sign > 0 ? 0x0006B760u : 0x0006B7ECu);
    alloc_effect(m, r);
    if (r->a[1] == 0u)
        goto done;
    wr32(m, r->a[1] + 0x18u, 0u);
    wr32(m, r->a[1] + 0x1Cu, 0u);
    wr32(m, r->a[1] + 0x20u, 0u);

done:
    /* 0x06B7FA movem.l (a7)+,d0-d2 ; move.w #1,$22(a3) ; rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    wr16(m, a3 + 0x22u, 1u);
    r->a[7] = sp + 4u;
    return 0;
}
