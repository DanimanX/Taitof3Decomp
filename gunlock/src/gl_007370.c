/* ROM 0x007370: select, start or stop a sound and draw its two-digit hex ID. */
#include "gl_auto.h"

/* ROM 0x001E50: draw two hexadecimal tile glyphs. */
static void draw_sound_id(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[2]);                         /* 0x001E50 */
    push_word(m, r, 1u);                                        /* 0x001E52 */
    r->d[0] = (r->d[0] >> 8) | (r->d[0] << 24);                /* 0x001E56 */
    for (uint16_t remaining = 1u;; --remaining) {               /* 0x001E58, 0x001E88 */
        r->d[0] = (r->d[0] << 4) | (r->d[0] >> 28);            /* 0x001E74 */
        const uint16_t digit = (uint16_t)(r->d[0] & 15u);        /* 0x001E76..0x001E78 */
        r->d[2] = set_word(r->d[2], digit);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, 0x001E90u + digit); /* 0x001E7C */
        wr16(m, r->a[0], (uint16_t)r->d[1]);                   /* 0x001E80 */
        r->a[0] += 0x80u;                                      /* 0x001E82 */
        wr16(m, r->a[7], (uint16_t)(remaining - 1u));           /* 0x001E86 */
        if (remaining == 0u)
            break;
    }
    r->a[7] += 2u;                                             /* 0x001E8A */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));             /* 0x001E8C */
    r->a[7] += 6u;                                             /* 0x001E8C..0x001E8E */
}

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

/* ROM 0x0B563E: validate and dispatch a sound command. */
static int play_command(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {                /* 0x0B563E..0x0B5642 */
        r->a[7] += 4u;                                         /* 0x0B563C */
        return 0;
    }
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
        push_long(m, r, 0x0B5682u);                             /* 0x0B567E */
        switch (vector) {
        case 0x000A:
            if (Gl_0B5698(m, r) < 0)
                return -1;
            break;
        case 0x00C0:
            start_channel(m, r);
            break;
        case 0x0142:                                            /* 0x0B57D0 (no capture reaches it yet, not counted) */
            r->a[7] += 4u;
            break;
        default:
            return -1;                                         /* 0x0B570A, 0x0B57BA (no capture reaches them yet, not counted) */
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

static int stop_previous(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    const uint16_t index = (uint16_t)r->d[5];
    push_word(m, r, index);
    push_long(m, r, ret);                                      /* 0x0073B2 / 0x0073CA */
    const uint32_t table = rd32(m, r->a[5] + 0x709Cu);
    const uint32_t cmd = rd32(m, table + 4u * (uint32_t)(int32_t)(int16_t)index);
    if (rd16(m, 0x0B580Au + 2u * rd8(m, cmd)) == 0x0072u)
        wr32(m, r->a[7] - 28u, 0x0B57FEu);                    /* 0x0B57FA dispatch to the shared RTS */
    if (Gl_0B57D2(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                             /* 0x0073B8 / 0x0073D0 */
    return 0;
}

int Gl_007370(const f3mem_t *m, f3regs_t *r)
{
    uint16_t selection = (uint16_t)r->d[4];
    if ((uint16_t)r->d[3] == (uint16_t)r->d[2]) {               /* 0x007370..0x007372 */
        if ((r->d[7] & 4u) == 0u) {                            /* 0x007374..0x007378 */
            --selection;                                      /* 0x007394 */
            if (selection & 0x8000u)                           /* 0x007396..0x007398 */
                selection = 0u;
        } else if ((r->d[7] & 8u) == 0u) {                     /* 0x00737A..0x00737E */
            ++selection;                                      /* 0x00739C */
            if (selection > 0x6Du)                             /* 0x00739E..0x0073A4 */
                selection = 0x6Du;
        } else if ((rd8(m, r->a[5] - 0x7F64u) & 0x80u) == 0u) { /* 0x007380..0x007386 */
            if (selection <= 2u) {                             /* 0x0073AA..0x0073AE */
                if (stop_previous(m, r, 0x0073D0u) < 0)        /* 0x0073C8..0x0073D2 */
                    return -1;
            } else {
                if (stop_previous(m, r, 0x0073B8u) < 0)        /* 0x0073B0..0x0073B8 */
                    return -1;
                push_word(m, r, selection);                    /* 0x0073BA */
                push_long(m, r, 0x0073C2u);                    /* 0x0073BC */
                if (play_command(m, r) < 0)
                    return -1;
                r->a[7] += 2u;                                 /* 0x0073C2 */
                r->d[5] = set_word(r->d[5], selection);        /* 0x0073C4 */
            }
        }
    }
    r->d[4] = set_word(r->d[4], selection & 0xFFu);             /* 0x007388 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[4]);            /* 0x00738C */
    draw_sound_id(m, r);                                       /* 0x00738E */
    return 0;
}
