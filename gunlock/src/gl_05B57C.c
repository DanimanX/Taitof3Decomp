/* ROM 0x05B57C: steer the spinner into its landing, then turn and animate it. */
#include "gl_auto.h"

/* ROM 0x0B55EA: copy a length-prefixed packet into the sound DPRAM ring. */
static void queue_packet(const f3mem_t *m, f3regs_t *r, uint16_t header,
                         const uint8_t *payload, uint32_t ret)
{
    const uint32_t packet = r->a[5] + 0x7122u;
    const unsigned length = header >> 8;
    wr16(m, packet, header);
    for (unsigned i = 2; i < length; ++i)
        wr8(m, packet + i, payload[i - 2u]);
    push_long(m, r, ret);
    uint16_t cursor = (uint16_t)r->d[1];
    for (unsigned i = 0; i < length; ++i) {                      /* 0x0B55EA..0x0B5604 */
        wr8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)cursor, rd8(m, packet + i));
        cursor = (cursor + 1u) & 0x03FFu;
    }
    r->d[1] = set_word(r->d[1], cursor);
    r->a[7] += 4u;                                             /* 0x0B5608 */
}

/* ROM 0x0B574E: start a sound on the descriptor's channel. */
static void start_channel(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t descriptor = r->a[0];
    const uint8_t channel = rd8(m, descriptor);                 /* 0x0B574E..0x0B5750 */
    const uint8_t slot = rd8(m, descriptor + 2u);                /* 0x0B5758 */
    uint16_t index = (uint16_t)((channel - 1u) * 8u);            /* 0x0B5752..0x0B5756 */
    index = (index & 0xFF00u) | (uint8_t)(index + slot);
    const uint32_t cache = r->a[5] + 0x7075u + (uint32_t)(int32_t)(int16_t)index;
    push_long(m, r, cache);                                     /* 0x0B575C */
    const uint8_t previous = rd8(m, cache);                     /* 0x0B5762 */
    if (previous != 0u) {                                      /* 0x0B5768 */
        const uint8_t stop[] = {channel, slot, previous};
        queue_packet(m, r, 0x058Fu, stop, 0x0B577Eu);            /* 0x0B576A..0x0B577A */
    }
    const uint8_t start[] = {channel, slot, rd8(m, descriptor + 3u), rd8(m, descriptor + 4u)};
    queue_packet(m, r, 0x068Du, start, 0x0B5798u);              /* 0x0B577E..0x0B5794 */
    const uint8_t level = rd8(m, descriptor + 5u);
    const uint8_t volume[] = {channel, slot, level, rd8(m, descriptor + 1u)};
    queue_packet(m, r, 0x068Eu, volume, 0x0B57B2u);             /* 0x0B5798..0x0B57AE */
    wr8(m, rd32(m, r->a[7]), level);                            /* 0x0B57B2..0x0B57B4 */
    r->a[7] += 8u;                                             /* 0x0B57B2, 0x0B57B8 */
}

/* ROM 0x0B5644: dispatch the command through the descriptor table. */
static int dispatch_sound(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    push_movem(m, r, 0x0707u);                                  /* 0x0B5644 */
    const uint16_t index = rd16(m, r->a[7] + 0x1Cu);            /* 0x0B564E */
    const uint16_t limit = rd16(m, 0x0B5EB4u);                  /* 0x0B5654 */
    if (rd8(m, a5 + 0x70A0u) == 0u && (int16_t)index >= 0 &&   /* 0x0B5648..0x0B565C */
        (int16_t)index <= (int16_t)limit) {
        r->a[1] = 0xC00000u;                                   /* 0x0B565E */
        r->d[1] = set_word(r->d[1], rd16(m, 0xC00480u) >> 1);  /* 0x0B5664..0x0B5668 */
        r->d[2] = set_word(r->d[2], limit);
        const uint32_t table = rd32(m, a5 + 0x709Cu);            /* 0x0B566A */
        const uint32_t cmd = rd32(m, table + 4u * index);       /* 0x0B566E */
        const uint16_t vector = rd16(m, 0x0B568Eu + 2u * rd8(m, cmd)); /* 0x0B5672..0x0B5676 */
        r->a[0] = cmd + 1u;
        r->d[0] = vector;
        push_long(m, r, 0x0B5682u);                             /* 0x0B567A, 0x0B567C, 0x0B567E */
        /* DATA 0x0B568E-0x0B5697: five word offsets indexed at 0x0B5676. */
        switch (vector) {
        case 0x000A:
            if (Gl_0B5698(m, r) < 0)
                return -1;
            break;
        case 0x007C: {                                         /* 0x0B570A..0x0B574C */
            const uint8_t ch = rd8(m, r->a[0]);
            wr8(m, a5 + 0x70A2u + (ch & 0x7Fu), ch);
            queue_packet(m, r, 0x0381u, &ch, 0x0B5728u);
            const uint8_t volume[] = {ch, rd8(m, r->a[0] + 1u)};
            queue_packet(m, r, 0x0486u, volume, 0x0B573Au);
            const uint8_t pan[] = {ch, rd8(m, r->a[0] + 2u)};
            queue_packet(m, r, 0x0488u, pan, 0x0B574Cu);
            r->a[7] += 4u;
            break;
        }
        case 0x00C0:
            start_channel(m, r);
            break;
        case 0x012C: {                                         /* 0x0B57BA..0x0B57CE */
            uint16_t cursor = (uint16_t)r->d[1];
            unsigned count = rd8(m, r->a[0]++);
            while (count-- != 0u) {
                wr8(m, r->a[1] + cursor, rd8(m, r->a[0]++));
                cursor = (cursor + 1u) & 0x03FFu;
            }
            r->d[1] = set_word(r->d[1], cursor);
            r->a[7] += 4u;
            break;
        }
        case 0x0142:                                            /* 0x0B57D0 */
            r->a[7] += 4u;
            break;
        }
        wr16(m, 0xC00480u, (uint16_t)(r->d[1] * 2u));           /* 0x0B5682..0x0B5684 */
    }
    for (unsigned i = 0; i < 3; ++i) {                          /* 0x0B5688 */
        r->d[i] = rd32(m, r->a[7] + 4u * i);
        r->a[i] = rd32(m, r->a[7] + 12u + 4u * i);
    }
    r->a[7] += 28u;                                             /* 0x0B5688..0x0B568C */
    return 0;
}

/* ROM 0x0B563E: suppress playback during sound reset. */
static int sound_ready(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[5] - 0x7F5Cu) & 0x80u) {           /* 0x0B563E, 0x0B5642 */
        r->a[7] += 4u;                                  /* 0x0B563C */
        return 0;
    }
    return dispatch_sound(m, r);
}

/* ROM 0x0B562A: gate the sound effect on the game and attract flags. */
static int play_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) ||              /* 0x0B562A, 0x0B562E */
        (rd8(m, a5 - 0x5D50u) && rd8(m, a5 - 0x5CF7u))) /* 0x0B5630..0x0B563A */
        return sound_ready(m, r);
    r->a[7] += 4u;                                      /* 0x0B563C */
    return 0;
}

/* ROM 0x030880: release the two lock-on masks in the object. */
static void release_masks(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4] + 0x3Cu;                             /* 0x030880 */
    r->d[2] = 8u;                                          /* 0x030884 */
    for (unsigned i = 0; i < 2; ++i) {
        uint8_t mask = rd8(m, r->a[0] + 2u * i);           /* 0x030886, 0x030892 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | mask;
        if (!mask) continue;                               /* 0x030888, 0x030896 */
        r->a[1] = r->a[5] + (i ? 0x544Au : 0x464Au);       /* 0x03088A, 0x030898 */
        push_long(m, r, i ? 0x0308A0u : 0x030892u);        /* 0x03088E, 0x03089C */
        for (r->d[1] = 0; r->d[1] < 8u; ++r->d[1]) {      /* 0x0308A4, 0x0308B0..0x0308B4 */
            if (mask & (1u << r->d[1]))                    /* 0x0308A6, 0x0308A8 */
                wr8(m, r->a[1], 0xFFu);                    /* 0x0308AA */
            r->a[1] += 0x1C0u;                             /* 0x0308AC */
        }
        r->a[7] += 4u;                                     /* 0x0308B6 */
    }
    wr32(m, r->a[0], 0u);                                  /* 0x0308A0 */
    r->a[7] += 4u;                                         /* 0x0308A2 */
}

/* ROM 0x03A606: alternate the scan direction over 48 effect slots. */
static void allocate_effect(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[7]);                              /* 0x03A606 */
    uint32_t flag = r->a[5] + 0x620Du;
    uint8_t direction = (uint8_t)~rd8(m, flag);             /* 0x03A608 */
    wr8(m, flag, direction);
    int reverse = direction & 0x80u;                        /* 0x03A60C */
    uint32_t slot = reverse ? 0x41DE08u : 0x41C608u;       /* 0x03A60E, 0x03A62C */
    r->a[1] = 0u;                                          /* 0x03A626, 0x03A644 on exhaustion */
    for (unsigned i = 0; i < 48; ++i) {                    /* 0x03A614, 0x03A620, 0x03A632, 0x03A63E */
        if (reverse) slot -= 0x80u;                        /* 0x03A636 */
        if (!rd16(m, slot)) {                              /* 0x03A618, 0x03A61A, 0x03A63A, 0x03A63C */
            r->a[1] = slot;
            wr16(m, slot, r->d[3]);                        /* 0x03A64A */
            wr32(m, slot + 4u, rd32(m, 0x0394B4u + 4 * (int16_t)r->d[3])); /* 0x03A64C */
            for (unsigned k = 0; k < 3; ++k)               /* 0x03A654 */
                wr32(m, slot + 8u + k * 4u, r->d[k]);
            wr32(m, slot + 0x40u, r->d[4]);                /* 0x03A65A */
            wr32(m, slot + 0x3Cu, 0u);                     /* 0x03A65E */
            wr16(m, slot + 0x34u, 0u);                     /* 0x03A662 */
            wr16(m, slot + 0x3Au, 0u);                     /* 0x03A666 */
            wr16(m, slot + 0x24u, 0x7FFu);                 /* 0x03A66A */
            wr16(m, slot + 0x26u, 0x7FFu);                 /* 0x03A670 */
            break;
        }
        if (!reverse) slot += 0x80u;                       /* 0x03A61C */
    }
    r->d[7] = rd32(m, r->a[7]);                            /* 0x03A624, 0x03A642, 0x03A676 */
    r->a[7] += 8u;                                         /* 0x03A628..0x03A62A, 0x03A646..0x03A648, 0x03A678..0x03A67A */
}

/* 0x05BECE: score a direct hit and start debris or the falling animation. */
static int direct_kill(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], count = r->a[5] - 0x4732u;
    r->d[0] = 0x500u;                                      /* 0x05BECE */
    push_long(m, r, 0x05BEDAu);                            /* 0x05BED4 */
    if (Gl_001F24(m, r) < 0) return -1;
    push_long(m, r, 0x05BEE0u);                            /* 0x05BEDA */
    release_masks(m, r);
    wr16(m, count, rd16(m, count) + 2u);                   /* 0x05BEE0 */
    if (!rd8(m, a4 + 0x41u)) {                             /* 0x05BEE4, 0x05BEE8 */
        r->d[4] = 0u;                                      /* 0x05BEEA */
        return Gl_03B0E2(m, r);                            /* 0x05BEEC */
    }
    push_long(m, r, 0x05BEF8u);                            /* 0x05BEF2 */
    /* ROM 0x03CDCE: clear the eight embedded particle records. */
    r->a[0] = a4 + 0x80u;                                  /* 0x03CDCE */
    r->d[0] = 0u;                                          /* 0x03CDD4 */
    for (r->d[1] = 7u; (uint16_t)r->d[1] != 0xFFFFu;       /* 0x03CDD2, 0x03CDDC */
         r->d[1] = (uint16_t)(r->d[1] - 1u)) {
        wr32(m, r->a[0], 0u);                              /* 0x03CDD6 */
        r->a[0] += 0x20u;                                  /* 0x03CDD8 */
    }
    r->a[7] += 4u;                                         /* 0x03CDE0 */
    wr8(m, a4 + 0x65u, (int32_t)rd32(m, a4 + 0x18u) < 0 ? 0xFFu : 0u); /* 0x05BEF8, 0x05BEFC */
    push_word(m, r, 0x32u);                                /* 0x05BF00 */
    push_long(m, r, 0x05BF0Au);                            /* 0x05BF04 */
    int rc = play_effect(m, r);
    if (rc < 0) return rc;
    r->a[7] += 2u;                                         /* 0x05BF0A */
    push_word(m, r, 0x33u);                                /* 0x05BF0C */
    push_long(m, r, 0x05BF16u);                            /* 0x05BF10 */
    rc = play_effect(m, r);
    if (rc < 0) return rc;
    r->a[7] += 2u;                                         /* 0x05BF16 */
    wr32(m, a4 + 4u, 0x05BF4Eu);                          /* 0x05BF18 */
    wr16(m, a4 + 0x72u, 30u);                              /* 0x05BF20 */
    r->d[0] = rd32(m, a4 + 8u);                            /* 0x05BF26 */
    r->d[1] = rd32(m, a4 + 12u);
    r->d[3] = 0x37u;                                       /* 0x05BF2C */
    r->d[4] = rd32(m, a4 + 0x46u) & 0xFFFF0000u;           /* 0x05BF2E, 0x05BF32 */
    push_long(m, r, 0x05BF3Au);                            /* 0x05BF34 */
    allocate_effect(m, r);
    if (r->a[1]) {                                         /* 0x05BF3A */
        for (unsigned i = 0; i < 3; ++i)                   /* 0x05BF3E */
            r->d[i] = rd32(m, a4 + 0x18u + 4u * i);
        for (unsigned i = 0; i < 3; ++i)                   /* 0x05BF44 */
            wr32(m, r->a[1] + 0x18u + 4u * i, r->d[i]);
    }                                                      /* 0x05BF4A */
    r->d[3] = 0x22u;                                       /* 0x05C00C */
    return Gl_05BD78(m, r);                                /* 0x05C00E */
}

/* 0x05BEB2: release lock-ons and start the unscaled debris sequence. */
static int lock_on_kill(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t count = r->a[5] - 0x4732u;
    r->d[0] = 0x500u;                                      /* 0x05BEB2 */
    push_long(m, r, 0x05BEBEu);                            /* 0x05BEB8 */
    if (Gl_0308B8(m, r) < 0) return -1;
    wr16(m, count, rd16(m, count) + 2u);                   /* 0x05BEBE */
    r->d[4] = 0u;                                          /* 0x05BEC2 */
    wr32(m, r->a[4] + 0x40u, 0u);                          /* 0x05BEC4 */
    /* 0x05BEC8 jmp $3b198 */
    /* ROM 0x03B198: play the breakup sound and spawn a child on timeout. */
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    push_word(m, r, 0x31u);                                /* 0x03B198 */
    push_long(m, r, 0x03B1A2u);                            /* 0x03B19C */
    int rc = play_effect(m, r);
    if (rc < 0) return rc;
    r->a[7] += 2u;                                         /* 0x03B1A2 */
    wr8(m, a4 + 0x41u, rd8(m, a4 + 0x47u));                /* 0x03B1A4 */
    wr16(m, a4 + 0x42u, 0u);                               /* 0x03B1AA */
    uint16_t timer = (uint16_t)(rd16(m, a5 + 0x6218u) - 3u); /* 0x03B1AE */
    wr16(m, a5 + 0x6218u, timer);
    if (timer & 0x8000u) {                                 /* 0x03B1B2 */
        unsigned shift = rd16(m, a4 + 2u) & 31u;           /* 0x03B1B6, 0x03B1BA */
        r->d[6] = set_word(r->d[6], shift);
        uint32_t seed = rd32(m, a5 - 0x7F0Au);             /* 0x03B1BE */
        r->d[7] = (seed >> shift) | (seed << ((32u - shift) & 31u)); /* 0x03B1C2 */
        r->d[0] = set_word(r->d[0], (r->d[7] & 7u) + 4u); /* 0x03B1C4..0x03B1CA */
        wr16(m, a5 + 0x6218u, r->d[0]);                    /* 0x03B1CC */
        r->d[4] <<= 24;                                    /* 0x03B1D0, 0x03B1D2 */
        push_long(m, r, 0x03B1DCu);                        /* 0x03B1D8 */
        if (Gl_03B0A4(m, r) < 0) return -1;
    }                                                      /* 0x03B1DC */
    wr32(m, a4 + 0x60u, 0x03B9D7u);                        /* 0x03B758 */
    wr32(m, a4 + 0x64u, 0x0C4D08u);                        /* 0x03B760 */
    return Gl_03B7C6(m, r);                                /* 0x03B768 */
}

/* ROM 0x04B6DE: choose the step sign from the wrapped angle difference. */
static void turn(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    uint16_t target = (uint16_t)(r->d[2] << 8);             /* 0x04B6DE */
    uint16_t delta = (uint16_t)(target - r->d[0]);          /* 0x04B6E0, 0x04B6E2 */
    uint16_t step = (uint16_t)r->d[1];
    if (delta & 0x8000u) step = (uint16_t)-step;           /* 0x04B6E4..0x04B6E8 */
    int backwards = step & 0x8000u;                         /* 0x04B6F0, 0x04B6F2 */
    if (backwards) {
        step = (uint16_t)-step;                            /* 0x04B6FC */
        delta = (uint16_t)-delta;                          /* 0x04B6FE */
    }
    r->d[1] = set_word(r->d[1], step);
    r->d[2] = set_word(r->d[2], target);
    r->d[3] = set_word(r->d[3], delta);
    if (delta <= step)                                     /* 0x04B6F4, 0x04B6F6, 0x04B700, 0x04B702 */
        r->d[0] = set_word(r->d[0], target);               /* 0x04B708 */
    else if (backwards)
        r->d[0] = set_word(r->d[0], r->d[0] - step);       /* 0x04B704 */
    else
        r->d[0] = set_word(r->d[0], r->d[0] + step);       /* 0x04B6F8 */
    r->a[7] += 4u;                                         /* 0x04B6FA, 0x04B706, 0x04B70A */
}

/* ROM 0x04B638: MOVE.B and MOVE.W preserve the upper bits of D2 and D3.
 * The signed products are shifted left twice, swapped and sign extended. */
static void rotate(const f3mem_t *m, f3regs_t *r)
{
    uint8_t angle = (uint8_t)r->d[0];
    int16_t length = (int16_t)r->d[1];
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | angle;            /* 0x04B638 */
    r->d[3] = set_word(r->d[3], length);                   /* 0x04B63A */
    push_long(m, r, 0x04B642u);                            /* 0x04B63C */
    r->a[0] = 0x009EF6u;                                   /* 0x009E4E */
    int16_t sine = (int16_t)rd16(m, r->a[0] + 2u * angle); /* 0x009E52..0x009E5A */
    r->a[7] += 4u;                                         /* 0x009E5C */
    r->d[1] = (int16_t)((length * sine) >> 14);            /* 0x04B642..0x04B648 */
    push_long(m, r, 0x04B652u);                            /* 0x04B64A, 0x04B64C */
    r->a[0] = 0x009F76u;                                   /* 0x009E5E */
    int16_t cosine = (int16_t)rd16(m, r->a[0] + 2u * angle); /* 0x009E62..0x009E6A */
    r->a[7] += 4u;                                         /* 0x009E6C */
    r->d[0] = (int16_t)((length * cosine) >> 14);          /* 0x04B652..0x04B658 */
    r->a[7] += 4u;                                         /* 0x04B65A */
}

/* ROM 0x05B712: shared tail - rotate the speed vector, integrate the position
 * with the physics velocities, then dispatch on $62(a4). */
static int sGl_5B712(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint16_t w;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x68u); /* 0x05B712 move.b $68(a4),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x70u); /* 0x05B716 move.w $70(a4),d1 */
    push_long(m, r, 0x05B720u);                            /* 0x05B71A jsr $4b638.l */
    rotate(m, r);
    r->d[1] = 0u - r->d[1];               /* 0x05B720 neg.l d1 */
    wr32(m, a4 + 0x88u, r->d[1]);                          /* 0x05B722 move.l d1,$88(a4) */
    r->d[1] = r->d[0];                                     /* 0x05B726 move.l d0,d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x6Au); /* 0x05B728 move.b $6a(a4),d0 */
    push_long(m, r, 0x05B732u);                            /* 0x05B72C jsr $4b638.l */
    rotate(m, r);
    wr32(m, a4 + 0x80u, r->d[0]);                          /* 0x05B732 movem.l d0-d1,$80(a4) */
    wr32(m, a4 + 0x84u, r->d[1]);

    r->d[0] = rd32(m, a4 + 0x8Cu);                         /* 0x05B738 move.l $8c(a4),d0 */
    if (r->d[0] == 0u) goto L_5B75C;                       /* 0x05B73C beq.w $5b75c */
    w = (uint16_t)(rd16(m, a4 + 0x76u) - 1u);              /* 0x05B740 subq.w #$1,$76(a4) */
    wr16(m, a4 + 0x76u, w);
    if ((w & 0x8000u) == 0u) goto L_5B75C;                 /* 0x05B744 bpl.w $5b75c */
    wr16(m, a4 + 0x76u, 2u);                               /* 0x05B748 move.w #$2,$76(a4) */
    r->a[1] = r->d[0];                                     /* 0x05B74E movea.l d0,a1 */
    r->d[0] = rd32(m, a4 + 0x08u);                         /* 0x05B750 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    push_long(m, r, 0x05B75Cu);                            /* 0x05B756 jsr $5c260.l */
    if (Gl_05C260(m, r) < 0) return -1;

  L_5B75C:
    r->d[0] = rd32(m, a4 + 0x80u);                         /* 0x05B75C movem.l $80(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x84u);
    r->d[2] = rd32(m, a4 + 0x88u);
    r->d[0] = r->d[0] - rd32(m, a4 + 0x18u);               /* 0x05B762 sub.l $18(a4),d0 */
    r->d[1] = r->d[1] - rd32(m, a4 + 0x1Cu);               /* 0x05B766 sub.l $1c(a4),d1 */
    r->d[2] = r->d[2] - rd32(m, a4 + 0x20u);               /* 0x05B76A sub.l $20(a4),d2 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);           /* 0x05B76E asr.l #$3,d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 3);           /* 0x05B770 asr.l #$3,d1 */
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 3);           /* 0x05B772 asr.l #$3,d2 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);    /* 0x05B774 add.l d0,$18(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[1]);    /* 0x05B778 add.l d1,$1c(a4) */
    wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + r->d[2]);    /* 0x05B77C add.l d2,$20(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);                         /* 0x05B780 movem.l $18(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    r->d[2] = rd32(m, a4 + 0x20u);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);    /* 0x05B786 add.l d0,$8(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);    /* 0x05B78A add.l d1,$c(a4) */
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[2]);    /* 0x05B78E add.l d2,$10(a4) */
    if ((int32_t)rd32(m, a4 + 0x10u) >= 0) goto L_5BC3C;   /* 0x05B792 ; 0x05B796 bpl.w $5bc3c */
    wr32(m, a4 + 0x10u, 0u);                               /* 0x05B79A clr.l $10(a4) */
    wr32(m, a4 + 0x20u, 0u);                               /* 0x05B79E clr.l $20(a4) */

    /* 0x05B7A2 bra.w $5bc3c (6000 0498), past the other object callbacks. */
  L_5BC3C:
    if (rd8(m, a4 + 0x64u) != 0u) goto L_5BC88;            /* 0x05BC3C ; 0x05BC40 bne.w $5bc88 */
    if (rd32(m, a4 + 0x10u) != 0u) goto L_5BC6C;           /* 0x05BC44 ; 0x05BC48 bne.b $5bc6c */
    push_long(m, r, 0x05BC50u);                            /* 0x05BC4A jsr $25632.l */
    if (Gl_025632(m, r) < 0) return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu); /* 0x05BC50 move.w d1,d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_5BC6C;             /* 0x05BC52 beq.b $5bc6c */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | (uint32_t)((uint16_t)r->d[0] & 0x3FFFu);     /* 0x05BC54 andi.w #$3fff,d0 */
    w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]); /* 0x05BC58 sub.w d0,$36(a4) */
    wr16(m, a4 + 0x36u, w);
    if ((int16_t)w < 0) return direct_kill(m, r);           /* 0x05BC5C */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) goto L_5BC6C;   /* 0x05BC60, 0x05BC64 */
    wr16(m, a4 + 0x3Au, 1u);                               /* 0x05BC66 move.w #$1,$3a(a4) */

  L_5BC6C:
    push_long(m, r, 0x05BC72u);                            /* 0x05BC6C jsr $30798.l */
    if (Gl_030798(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] == 0u) goto L_5BC88;             /* 0x05BC72 beq.b $5bc88 */
    w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]); /* 0x05BC74 sub.w d1,$36(a4) */
    wr16(m, a4 + 0x36u, w);
    if ((int16_t)w < 0) return lock_on_kill(m, r);          /* 0x05BC78 */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) goto L_5BC88;   /* 0x05BC7C, 0x05BC80 */
    wr16(m, a4 + 0x3Au, 1u);                               /* 0x05BC82 move.w #$1,$3a(a4) */

  L_5BC88:
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x05BC88 move.w $46(a4),d3 */
    if ((rd16(m, a4 + 0x3Au) & 0x8000u) != 0u) goto L_5BC9A; /* 0x05BC8C ; 0x05BC90 bmi.b $5bc9a */
    w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);              /* 0x05BC92 subq.w #$1,$3a(a4) */
    wr16(m, a4 + 0x3Au, w);
    if ((w & 0x8000u) != 0u) goto L_5BC9A;                 /* 0x05BC96 bmi.b $5bc9a */
    r->d[3] = 2u;                                          /* 0x05BC98 moveq #$2,d3 */

  L_5BC9A:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x62u); /* 0x05BC9A move.w $62(a4),d0 */
    /* DATA 0x05BCA4-0x05BCB3: four long targets of the indexed JMP at 0x05BC9E. */
    switch ((uint16_t)r->d[0]) {
    case 0: return Gl_05BCB4(m, r);
    case 1: return Gl_05BCFA(m, r);
    case 2: return Gl_05BD78(m, r);
    case 3: return Gl_05BDD4(m, r);
    }
    /* Outside the four states, leave the computed target in PC. */
    r->pc = rd32(m, 0x05BCA4u + 4 * (int16_t)r->d[0]) & 0xFFFFFFu;
    return 0;
}

int Gl_05B57C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint16_t w;
    uint8_t offset;

    /* The object runner calls the address installed at +4 on the next tick. */
    switch (r->pc) {
    case 0x05B5E4u: goto L_5B5E4;
    case 0x05B62Eu: goto L_5B62E;
    case 0x05B68Eu: goto L_5B68E;
    }

    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00A0u;           /* 0x05B57C move.w #$a0,d1 */
    r->d[2] = 0x00000070u;                                 /* 0x05B580 moveq #$70,d2 */
    if (rd8(m, a4 + 0x68u) == 0x70u) goto L_5B5DC;         /* 0x05B582 cmp.b $68(a4),d2 ; 0x05B586 beq */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x68u); /* 0x05B588 move.w $68(a4),d0 */
    push_long(m, r, 0x05B592u);                            /* 0x05B58C jsr $3a982.l */
    if (Gl_03A982(m, r) < 0) return -1;
    wr16(m, a4 + 0x68u, (uint16_t)r->d[0]);                /* 0x05B592 move.w d0,$68(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x66u); /* 0x05B596 move.w $66(a4),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0180u;           /* 0x05B59A move.w #$180,d1 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0080u;           /* 0x05B59E move.w #$80,d2 */
    push_long(m, r, 0x05B5A8u);                            /* 0x05B5A2 jsr $3a982.l */
    if (Gl_03A982(m, r) < 0) return -1;
    wr16(m, a4 + 0x66u, (uint16_t)r->d[0]);                /* 0x05B5A8 move.w d0,$66(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x6Au); /* 0x05B5AC move.w $6a(a4),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x6Cu); /* 0x05B5B0 move.w $6c(a4),d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | 0x40u;             /* 0x05B5B4 move.b #$40,d2 */
    push_long(m, r, 0x05B5BEu);                            /* 0x05B5B8 jsr $4b6de.l */
    turn(m, r);
    wr16(m, a4 + 0x6Au, (uint16_t)r->d[0]);                /* 0x05B5BE move.w d0,$6a(a4) */
    w = (uint16_t)(rd16(m, a4 + 0x70u) - 0x000Cu);         /* 0x05B5C2 subi.w #$c,$70(a4) */
    wr16(m, a4 + 0x70u, w);
    if ((int16_t)w >= 0x0400) return sGl_5B712(m, r);      /* 0x05B5C8 ; 0x05B5CE bge.w $5b712 */
    wr16(m, a4 + 0x70u, 0x0400u);                          /* 0x05B5D2 move.w #$400,$70(a4) */
    return sGl_5B712(m, r);                                /* 0x05B5D8 bra.w $5b712 */

  L_5B5DC:
    wr32(m, a4 + 4u, 0x05B5E4u);                           /* 0x05B5DC move.l #$5b5e4,$4(a4) */
  L_5B5E4:
    if (rd32(m, a4 + 0x10u) != 0u) goto L_5B634;           /* 0x05B5E4 ; 0x05B5E8 bne.b $5b634 */
    wr32(m, a4 + 4u, 0x05B62Eu);                           /* 0x05B5EA move.l #$5b62e,$4(a4) */
    wr16(m, a4 + 0x60u, 6u);                               /* 0x05B5F2 move.w #$6,$60(a4) */
    wr16(m, a4 + 0x46u, 0x001Au);                          /* 0x05B5F8 move.w #$1a,$46(a4) */
    wr16(m, a4 + 0x68u, 0u);                               /* 0x05B5FE move.w #$0,$68(a4) */
    wr16(m, a4 + 0x6Au, (uint16_t)(rd16(m, a4 + 0x6Au) + 0x8000u)); /* 0x05B604 addi.w #$8000 */
    wr16(m, a4 + 0x38u, 0xC000u);                          /* 0x05B60A move.w #$c000,$38(a4) */
    wr16(m, a4 + 0x62u, 2u);                               /* 0x05B610 move.w #$2,$62(a4) */
    wr16(m, a4 + 0x6Eu, 0x0100u);                          /* 0x05B616 move.w #$100,$6e(a4) */
    r->d[0] = rd32(m, a4 + 0x8Cu);                         /* 0x05B61C move.l $8c(a4),d0 */
    if (r->d[0] == 0u) goto L_5B634;                       /* 0x05B620 beq.b $5b634 */
    r->a[1] = r->d[0];                                     /* 0x05B622 movea.l d0,a1 */
    wr8(m, r->a[1] + 0x36u, 0xFFu);                        /* 0x05B624 st.b $36(a1) */
    wr32(m, a4 + 0x8Cu, 0u);                               /* 0x05B628 clr.l $8c(a4) */
    goto L_5B634;                                          /* 0x05B62C */

  L_5B62E:
    w = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);              /* 0x05B62E */
    wr16(m, a4 + 0x60u, w);
    if (w & 0x8000u) goto L_5B64E;                         /* 0x05B632 */
  L_5B634:
    w = (uint16_t)(rd16(m, a4 + 0x70u) - 0x0010u);         /* 0x05B634 subi.w #$10,$70(a4) */
    wr16(m, a4 + 0x70u, w);
    if ((int16_t)w >= 0x0300) return sGl_5B712(m, r);      /* 0x05B63A ; 0x05B640 bge.w $5b712 */
    wr16(m, a4 + 0x70u, 0x0300u);                          /* 0x05B644 move.w #$300,$70(a4) */
    return sGl_5B712(m, r);                                /* 0x05B64A bra.w $5b712 */

  L_5B64E:
    wr32(m, a4 + 4u, 0x05B68Eu);                           /* 0x05B64E */
    r->a[0] = 0x05B6D2u;                                   /* 0x05B656 */
    r->d[1] = set_word(r->d[1], 0u);                       /* 0x05B65A */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | 0xC0u;             /* 0x05B65C */
    offset = (uint8_t)(rd8(m, a4 + 0x42u) - 0x40u);         /* 0x05B660, 0x05B664 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | offset;
    if (offset) {                                          /* 0x05B668 */
        if (offset & 0x80u) {                              /* 0x05B66A */
            r->a[0] = 0x05B6D2u;                           /* 0x05B66C */
            r->d[1] = 32u;                                 /* 0x05B670 */
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | 0xECu;     /* 0x05B672, 0x05B676 */
        } else {
            r->a[0] = 0x05B6F2u;                           /* 0x05B678 */
            r->d[1] = 32u;                                 /* 0x05B67C */
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | 0x94u;     /* 0x05B67E */
        }
    }
    wr32(m, a4 + 0x7Cu, r->a[0]);                          /* 0x05B682 */
    wr16(m, a4 + 0x72u, r->d[1]);                          /* 0x05B686 */
    wr8(m, a4 + 0x6Cu, r->d[2]);                           /* 0x05B68A */

  L_5B68E:
    w = (uint16_t)(rd16(m, a4 + 0x70u) - 0x80u);           /* 0x05B68E */
    wr16(m, a4 + 0x70u, w);
    if ((int16_t)w < 0x300)                                /* 0x05B694, 0x05B69A */
        wr16(m, a4 + 0x70u, 0x300u);                       /* 0x05B69C */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x6Au));      /* 0x05B6A2 */
    r->d[1] = set_word(r->d[1], 0x100u);                   /* 0x05B6A6 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x6Cu); /* 0x05B6AA */
    push_long(m, r, 0x05B6B4u);                            /* 0x05B6AE */
    turn(m, r);
    wr16(m, a4 + 0x6Au, r->d[0]);                          /* 0x05B6B4 */
    w = rd16(m, a4 + 0x72u);                               /* 0x05B6B8 */
    if (w & 0x8000u) return sGl_5B712(m, r);               /* 0x05B6BC */
    wr16(m, a4 + 0x72u, --w);                              /* 0x05B6BE */
    if (w & 0x8000u) return sGl_5B712(m, r);               /* 0x05B6C2 */
    r->d[0] = set_word(r->d[0], w);                        /* 0x05B6C4 */
    wr8(m, a4 + 0x6Fu, rd8(m, rd32(m, a4 + 0x7Cu) + w));  /* 0x05B6C8 */
    return sGl_5B712(m, r);                                /* 0x05B6D0 */
}

/* DATA 0x05B6D2-0x05B711: two 32-byte animation sequences. LEAs at
 * 0x05B66C and 0x05B678 select the base saved at +0x7C. 0x05B6C8 reads
 * one byte per tick using the decremented +0x72 counter (31 down to 0). */
