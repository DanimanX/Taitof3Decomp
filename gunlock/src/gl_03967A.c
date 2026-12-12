/* ROM 0x03967A: initialize six object pools or run one frame of their update task. */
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
        push_long(m, r, 0x0B5682u);                             /* 0x0B567E */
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
        case 0x0142:                                            /* 0x0B57D0 (no capture reaches it yet, not counted) */
            r->a[7] += 4u;
            break;
        default:
            return -1;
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

/* ROM 0x009E4E: Look up the sine of an 8-bit angle. */
/* ROM 0x009E5E: Look up the cosine of an 8-bit angle. */
static int32_t trig(const f3mem_t *m, f3regs_t *r, uint32_t table, uint32_t angle, uint32_t ret)
{
    push_long(m, r, ret);
    r->a[0] = table; /* 0x009E4E / 0x009E5E */
    int16_t value = (int16_t)rd16(m, table + (angle & 0xFFu) * 2u); /* 0x009E52–0x009E5A / 0x009E62–0x009E6A */
    r->a[7] += 4u; /* 0x009E5C / 0x009E6C */
    return value;
}

/* Launch one fragment and advance the burst. */
static void launch_fragment(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    uint32_t fragment = object + 0x68u + (uint32_t)(int32_t)(int16_t)(28u * rd16(m, object + 0x60u)); /* 0x03C3EC–0x03C400 */
    uint32_t stream = rd32(m, object + 0x28u); /* 0x03C3F4 */
    wr32(m, fragment, 0x03C56Cu); /* 0x03C404 */
    uint8_t angle = (uint8_t)(rd8(m, stream) + rd8(m, object + 0x62u)); /* 0x03C40A / 0x03C40C */
    int32_t speed = rd8(m, stream + 1u); /* 0x03C410 / 0x03C412 */
    uint8_t facing = rd8(m, object + 0x43u); /* 0x03C42E */
    uint32_t random_angle = (rd8(m, r->a[5] - 0x7F08u) & 0x7Fu) - 0x3Fu; /* 0x03C414–0x03C41C */
    int32_t z = (trig(m, r, 0x009EF6u, random_angle, 0x03C426u) >> 7) * speed; /* 0x03C420–0x03C428 */
    wr32(m, fragment + 0x14u, (uint32_t)z); /* 0x03C42A */
    int32_t horizontal = trig(m, r, 0x009F76u, facing, 0x03C438u) >> 6; /* 0x03C432–0x03C43A */
    int32_t x = (trig(m, r, 0x009F76u, angle, 0x03C444u) >> 7) * speed; /* 0x03C43C–0x03C446 */
    x = ((int16_t)x * horizontal) >> 8; /* 0x03C448 / 0x03C44A */
    int32_t y = (trig(m, r, 0x009EF6u, angle, 0x03C458u) >> 7) * speed; /* 0x03C450–0x03C45A */
    y = ((int16_t)y * horizontal) >> 8; /* 0x03C45C / 0x03C45E */

    if (facing != 0u && facing != 2u) /* 0x03C476–0x03C48E */
        x = -x;
    if (facing == 2u || facing == 3u) /* 0x03C480 / 0x03C486 / 0x03C492 */
        y = -y;
    uint32_t velocity[] = {(uint32_t)x, (uint32_t)y, (uint32_t)z};
    for (unsigned axis = 0; axis < 3u; ++axis) {
        uint32_t value = velocity[axis]; /* 0x03C44C / 0x03C460 / 0x03C42A */
        wr32(m, fragment + 4u + axis * 8u, value);
        uint32_t scaled = value << 3; /* 0x03C496–0x03C4C2 */
        uint32_t position = rd32(m, object + 8u + axis * 4u); /* 0x03C464–0x03C470 */
        r->d[1] = (uint32_t)((int32_t)scaled >> 2);
        wr32(m, fragment + 8u + axis * 8u, position + scaled - r->d[1]);
    }
    r->a[2] = stream + 2u; /* 0x03C3F4, 0x03C40A, 0x03C412 */
    wr32(m, object + 0x28u, r->a[2]); /* 0x03C4C6 */
    wr16(m, object + 0x60u, rd16(m, object + 0x60u) - 1u); /* 0x03C4CA */
}

static int draw_fragments(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    int32_t drift = (int32_t)rd32(m, r->a[5] - 0x2954u); /* 0x03C4CE */
    if (drift > 0x300) /* 0x03C4D2–0x03C4DA */
        drift = 0x300;
    wr32(m, object + 0x64u, (uint32_t)drift); /* 0x03C4E0 */
    wr32(m, object + 0xCu, rd32(m, object + 0xCu) - (uint32_t)drift); /* 0x03C4E4 */
    r->a[0] = 0x0C004Eu; /* 0x03C4E8 */
    r->d[3] = 10u; /* 0x03C4EE */
    r->d[7] = 9u; /* 0x03C4F0 */
    r->a[3] = object + 0x68u; /* 0x03C4F2 */
    do {
        r->d[0] = rd32(m, r->a[3]); /* 0x03C4F6 */
        if ((int32_t)r->d[0] < 0) { /* 0x03C4F8 */
            r->a[3] += 0x1Cu; /* 0x03C4FA */
        } else {
            r->a[1] = r->d[0]; /* 0x03C508 */
            r->d[5] = rd8(m, r->a[1]++); /* 0x03C50A / 0x03C50C */
            if ((int8_t)r->d[5] < 0) { /* 0x03C50E */
                wr32(m, r->a[3], UINT32_MAX); /* 0x03C510 */
                r->a[3] += 0x1Cu; /* 0x03C516 / 0x03C4FA */
            } else {
                wr32(m, r->a[3], r->a[1]); /* 0x03C518 */
                r->a[3] += 4u;
                r->d[7] |= 0x80000000u; /* 0x03C51A */
                /* 0x03C51E–0x03C54A: Apply drag and update position. */
                for (unsigned axis = 0; axis < 3u; ++axis) {
                    uint32_t velocity = rd32(m, r->a[3]);
                    r->d[6] = (uint32_t)((int32_t)velocity >> 4);
                    velocity -= r->d[6];
                    wr32(m, r->a[3], velocity);
                    r->a[3] += 4u;
                    uint32_t position = rd32(m, r->a[3]) + velocity;
                    if (axis == 1u)
                        position -= (uint32_t)drift; /* 0x03C538 */
                    r->d[axis] = position;
                    wr32(m, r->a[3], position);
                    r->a[3] += 4u;
                }
                if ((int32_t)r->d[2] < 0) { /* 0x03C54C */
                    r->d[5] = set_word(r->d[5], r->d[5] + 7u); /* 0x03C55A */
                    push_long(m, r, 0x03C562u); /* 0x03C55C */
                    if (Gl_029CFE(m, r) < 0)
                        return -1;
                } else {
                    push_long(m, r, 0x03C554u); /* 0x03C54E */
                    if (Gl_029B76(m, r) < 0)
                        return -1;
                }
            }
        }
        r->d[7] = set_word(r->d[7], r->d[7] - 1u); /* 0x03C4FE / 0x03C554 / 0x03C562 */
    } while ((uint16_t)r->d[7] != 0xFFFFu);

    if ((int32_t)r->d[7] >= 0) /* 0x03C502 / 0x03C504 */
        wr16(m, object, 0u); /* 0x03C568 */
    r->a[7] += 4u; /* 0x03C506 / 0x03C558 / 0x03C566 / 0x03C56A */
    return 0;
}

/* ROM 0x03C3EC: update a fragment burst after the initial frame at 0x03C3A8. */
static int update_burst(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)rd16(m, r->a[4] + 0x60u) >= 0)        /* 0x03C3EC, 0x03C3F0 */
        launch_fragment(m, r);
    return draw_fragments(m, r);                        /* 0x03C4CE */
}

/* JSR ([4,A4]) reads the current handler, which can change on every tick. */
static int update_object(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t target = rd32(m, r->a[4] + 4u) & 0xFFFFFFu;
    push_long(m, r, ret);
    switch (target) {
#define OBJECT(addr) case 0x##addr##u: return Gl_##addr(m, r);
    /* Initial handlers from the six allocation tables at 0x03904C..0x039633. */
    OBJECT(028686) OBJECT(03B1E0) OBJECT(03B1F4) OBJECT(03B208) OBJECT(03B21C)
    OBJECT(03B230) OBJECT(03B26C) OBJECT(03B280) OBJECT(03B2A8) OBJECT(03B2BC)
    OBJECT(03B2D0) OBJECT(03B2E4) OBJECT(03B2F8) OBJECT(03B30C) OBJECT(03B320)
    OBJECT(03B348) OBJECT(03B35C) OBJECT(03B370) OBJECT(03B384) OBJECT(03B398)
    OBJECT(03B3D4) OBJECT(03B4A8) OBJECT(03B4FA) OBJECT(03B50C) OBJECT(03B58C)
    OBJECT(03B5A0) OBJECT(03B5B4) OBJECT(03B5C8) OBJECT(03B5DC) OBJECT(03B604)
    OBJECT(03B618) OBJECT(03B62C) OBJECT(03B654) OBJECT(03B668) OBJECT(03B67C)
    OBJECT(03B690) OBJECT(03B6A4) OBJECT(03B6B8) OBJECT(03B6CC) OBJECT(03B6E0)
    OBJECT(03B6F4) OBJECT(03B71C) OBJECT(03B730) OBJECT(03B744) OBJECT(03B76C)
    OBJECT(03B780) OBJECT(03B794) OBJECT(03B8C8) OBJECT(03B8DA) OBJECT(03B91E)
    OBJECT(03B930) OBJECT(03BAB6) OBJECT(03BBE2) OBJECT(03BBE8) OBJECT(03C01A)
    OBJECT(03C022) OBJECT(03C3A8) OBJECT(03D3C4) OBJECT(03D7AE) OBJECT(03DAC8)
    OBJECT(03E09A) OBJECT(03E392) OBJECT(03F7D6) OBJECT(03F91C) OBJECT(03FAA2)
    OBJECT(03FE68) OBJECT(040E24) OBJECT(041402) OBJECT(041C60) OBJECT(0422AE)
    OBJECT(0424EA) OBJECT(0429A8) OBJECT(042E6A) OBJECT(0431D0) OBJECT(047F5E)
    OBJECT(048C6E) OBJECT(049B1E) OBJECT(049C7A) OBJECT(04AC66) OBJECT(04B154)
    OBJECT(04BA0C) OBJECT(04D1B8) OBJECT(04E968) OBJECT(04EF4C) OBJECT(04F23C)
    OBJECT(04F384) OBJECT(053440) OBJECT(053958) OBJECT(053D00) OBJECT(0542E4)
    OBJECT(05494E) OBJECT(0551FC) OBJECT(05544A) OBJECT(055904) OBJECT(059806)
    OBJECT(059ADE) OBJECT(05A768) OBJECT(05A938) OBJECT(05B32C) OBJECT(05B3B4)
    OBJECT(05C068) OBJECT(05C296) OBJECT(05CA20) OBJECT(05CEE6) OBJECT(05D144)
    OBJECT(06345A) OBJECT(063CBA) OBJECT(064292) OBJECT(064BD6) OBJECT(065190)
    OBJECT(065620) OBJECT(065A50) OBJECT(06656E) OBJECT(067170) OBJECT(068182)
    OBJECT(0688DC) OBJECT(068DCC) OBJECT(06C654) OBJECT(06CFBA) OBJECT(06D440)
    OBJECT(06E1E4) OBJECT(06EDAC) OBJECT(074334) OBJECT(0746C8) OBJECT(074CCA)
    OBJECT(0752F4) OBJECT(077178) OBJECT(0796C8) OBJECT(07A706) OBJECT(07A760)
    OBJECT(07AB36) OBJECT(07BD7E) OBJECT(07C3B0) OBJECT(07C9A4) OBJECT(07CD90)
    OBJECT(07E80E) OBJECT(083666) OBJECT(083B0C) OBJECT(084864) OBJECT(0869D2)
    OBJECT(086B90) OBJECT(0872D6) OBJECT(0877B8) OBJECT(0881AC) OBJECT(08945E)
    OBJECT(08A3BA) OBJECT(08A938) OBJECT(08B23A) OBJECT(08B82E) OBJECT(091A06)
    OBJECT(091B84) OBJECT(091E94) OBJECT(092064) OBJECT(09245C) OBJECT(092E30)
    OBJECT(0932B4) OBJECT(0935CE) OBJECT(093A50) OBJECT(094202) OBJECT(0946F4)
    OBJECT(094EB4) OBJECT(09A6EE) OBJECT(09ACFC) OBJECT(09B03C) OBJECT(09B8BE)
    OBJECT(09BEAE) OBJECT(09C848) OBJECT(09CAB0) OBJECT(09D982) OBJECT(09DEE6)
    OBJECT(09E2FA) OBJECT(09E518) OBJECT(09EFB2) OBJECT(09EFF6) OBJECT(09F15E)
    OBJECT(0A09AA) OBJECT(0A0C7A) OBJECT(0A0F9A) OBJECT(0AC464) OBJECT(0AC5D4)
    /* State transitions installed with MOVE.L #handler,4(An). */
    OBJECT(03B418) OBJECT(03B7F8) OBJECT(03BB10) OBJECT(03BCA2) OBJECT(03BDE0)
    OBJECT(03C082) OBJECT(03C200) OBJECT(03D412) OBJECT(03D820) OBJECT(03D850)
    OBJECT(03E4D4) OBJECT(03E4F2) OBJECT(03E51E) OBJECT(03E536) OBJECT(03E548)
    OBJECT(03E590) OBJECT(03E60A) OBJECT(03E68A) OBJECT(03E762) OBJECT(03E834)
    OBJECT(03E84E) OBJECT(03E890) OBJECT(03E8D2) OBJECT(03E910) OBJECT(03E960)
    OBJECT(03EA42) OBJECT(03EA6A) OBJECT(03EB0C) OBJECT(03EB2A) OBJECT(03EB7E)
    OBJECT(03ECC2) OBJECT(03ECDE) OBJECT(03ED48) OBJECT(03ED6A) OBJECT(03EDB8)
    OBJECT(03EDFC) OBJECT(03EE50) OBJECT(03EE8E) OBJECT(03EFB0) OBJECT(03F056)
    OBJECT(03F074) OBJECT(03F0C8) OBJECT(03F19A) OBJECT(03F832) OBJECT(03F9B2)
    OBJECT(03FA30) OBJECT(03FB78) OBJECT(040050) OBJECT(0400D2) OBJECT(040176)
    OBJECT(0401F8) OBJECT(040272) OBJECT(040352) OBJECT(040388) OBJECT(040404)
    OBJECT(040470) OBJECT(0404EA) OBJECT(040EA2) OBJECT(040EBC) OBJECT(040ED2)
    OBJECT(040FD0) OBJECT(0411E0) OBJECT(041752) OBJECT(0417B4) OBJECT(04181A)
    OBJECT(041AB6) OBJECT(042362) OBJECT(0432A6) OBJECT(0432DE) OBJECT(04331A)
    OBJECT(04334C) OBJECT(043368) OBJECT(04341E) OBJECT(04346A) OBJECT(0434AA)
    OBJECT(0434C4) OBJECT(0434FC) OBJECT(043516) OBJECT(043544) OBJECT(0435AA)
    OBJECT(0435F4) OBJECT(043604) OBJECT(0436A4) OBJECT(0436BE) OBJECT(0436DC)
    OBJECT(043770) OBJECT(0437D4) OBJECT(0437FE) OBJECT(043838) OBJECT(04384E)
    OBJECT(043872) OBJECT(043936) OBJECT(043B1C) OBJECT(043B46) OBJECT(043B7A)
    OBJECT(043BDC) OBJECT(043BF2) OBJECT(043C14) OBJECT(043C6C) OBJECT(043C8C)
    OBJECT(043CAC) OBJECT(043D20) OBJECT(043DBE) OBJECT(043E0C) OBJECT(043E6A)
    OBJECT(044228) OBJECT(04436E) OBJECT(044958) OBJECT(047F9C) OBJECT(048CAA)
    OBJECT(049B32) OBJECT(04A038) OBJECT(04A126) OBJECT(04A1BE) OBJECT(04A1F4)
    OBJECT(04A224) OBJECT(04A23E) OBJECT(04A27E) OBJECT(04A5B8) OBJECT(04A5D4)
    OBJECT(04A66C) OBJECT(04A6C6) OBJECT(04A7E4) OBJECT(04A85A) OBJECT(04A870)
    OBJECT(04A8AE) OBJECT(04AAF4) OBJECT(04AB70) OBJECT(04ADA2) OBJECT(04ADC6)
    OBJECT(04ADFE) OBJECT(04B19E) OBJECT(04B1DE) OBJECT(04BB04) OBJECT(04BC7A)
    OBJECT(04BCEE) OBJECT(04D218) OBJECT(04D262) OBJECT(04D2A4) OBJECT(04D2E6)
    OBJECT(04D314) OBJECT(04EA80) OBJECT(055D08) OBJECT(056E6A) OBJECT(057C08)
    OBJECT(057C1C) OBJECT(057C74) OBJECT(059C18) OBJECT(059E86) OBJECT(05A9C6)
    OBJECT(05AA3A) OBJECT(05AAE4) OBJECT(05ABA0) OBJECT(05AC92) OBJECT(05B48A)
    OBJECT(05B4A0) OBJECT(05B4D4) OBJECT(05B528) OBJECT(05BB42) OBJECT(05C078)
    OBJECT(05C0BC) OBJECT(05C3FA) OBJECT(05C418) OBJECT(05C43E) OBJECT(05C512)
    OBJECT(05C6FC) OBJECT(05CAFA) OBJECT(05CEEE) OBJECT(06397C) OBJECT(06A096)
    OBJECT(06A25E) OBJECT(072F4E) OBJECT(079140) OBJECT(07DF2C) OBJECT(07EB22)
    OBJECT(07F31E) OBJECT(07F752) OBJECT(07FC1E) OBJECT(080F5A) OBJECT(08405A)
    OBJECT(087D30) OBJECT(08D4F8) OBJECT(0981A6) OBJECT(09A78A) OBJECT(09A820)
    OBJECT(09A870) OBJECT(09A95A) OBJECT(09ABC0) OBJECT(09AD60) OBJECT(09AE1E)
    OBJECT(09AEC4) OBJECT(09CBBA) OBJECT(09D9A2) OBJECT(09E18C) OBJECT(09E1B0)
    OBJECT(09E1C8) OBJECT(09E204) OBJECT(09E220) OBJECT(09E230) OBJECT(09E38A)
    OBJECT(09E3C6) OBJECT(09E470) OBJECT(09E4AE) OBJECT(0AAE0E) OBJECT(0AAEAA)
    OBJECT(0AAEC4) OBJECT(0AAEDE) OBJECT(0AAEF8) OBJECT(0AAF02) OBJECT(0AC67E)
    OBJECT(0AC804) OBJECT(0ACDE2) OBJECT(0ACE24) OBJECT(0ACF84) OBJECT(0ADA84)
    OBJECT(0ADE68) OBJECT(0ADFCA) OBJECT(0AE14C) OBJECT(0AE306) OBJECT(0AE60C)
    OBJECT(0AE838) OBJECT(0AEBA2) OBJECT(0AEC7C) OBJECT(0AFFB4) OBJECT(0B06A4)
#undef OBJECT
    case 0x03C3ECu: return update_burst(m, r);
    default: return -1;  /* Object handler outside the translated set. */
    }
}

/* The ROM numbers each pool separately. MOVE.L writes the inactive word
 * and the slot number together. D7.W ends each DBRA at -1. */
static void init_pool(const f3mem_t *m, f3regs_t *r, uint32_t base,
                      unsigned count, unsigned stride)
{
    r->d[0] = 0u;
    r->d[7] = set_word(r->d[7], count - 1u);
    r->a[4] = base;
    do {
        wr32(m, r->a[4], r->d[0]);
        ++r->d[0];
        r->a[4] += stride;
        r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    } while ((uint16_t)r->d[7] != 0xFFFFu);
}

static int init_objects(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    wr16(m, a5 + 0x6218u, rd16(m, a5 - 0x7F08u) & 15u); /* 0x03967A..0x039682 */
    wr16(m, a5 + 0x620Eu, 0u);                          /* 0x039686, 0x039688 */
    wr16(m, a5 + 0x6210u, 0u);                          /* 0x03968C */
    wr16(m, a5 + 0x6212u, 0xFFFFu);                     /* 0x039690 */
    wr8(m, a5 + 0x6214u, 0u);                           /* 0x039696 */
    wr8(m, a5 + 0x6215u, 0xFFu);                        /* 0x03969A */

    init_pool(m, r, 0x413008u,  4, 0x300u);             /* 0x0396A0..0x0396B4 */
    init_pool(m, r, 0x413C08u, 52, 0x180u);             /* 0x0396B8..0x0396CC */
    init_pool(m, r, 0x418A08u, 32, 0x080u);             /* 0x0396D0..0x0396E4 */
    init_pool(m, r, 0x419A08u, 16, 0x200u);             /* 0x0396E8..0x0396FC */
    init_pool(m, r, 0x41BA08u, 24, 0x080u);             /* 0x039700..0x039714 */
    init_pool(m, r, 0x41C608u, 48, 0x080u);             /* 0x039718..0x03972C */
    for (unsigned i = 0; i < 6; ++i)
        wr8(m, a5 + 0x6208u + i, 0u);                   /* 0x039730..0x039744 */
    push_long(m, r, 0x03974Eu);                         /* 0x039748 */
    return Gl_03C584(m, r);
}

/* The simple unrolled groups have 14 bytes per slot (TST, BEQ, JSR, LEA).
 * Advance the live A4 just as the LEA after each callback does. */
static int run_pool(const f3mem_t *m, f3regs_t *r, uint32_t base,
                    unsigned count, unsigned stride, uint32_t ret)
{
    r->a[4] = base;
    for (unsigned i = 0; i < count; ++i, ret += 14u) {
        if (rd16(m, r->a[4]) && update_object(m, r, ret) < 0)
            return -1;
        r->a[4] += stride;
    }
    return 0;
}

static int run_frame(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                                       /* 0x039758 */
    wr8(m, r->a[5] + 0x6214u, 0u);                      /* 0x03975A */
    uint8_t cooldown = rd8(m, r->a[5] + 0x6215u);       /* 0x03975E */
    if (!(cooldown & 0x80u))                             /* 0x039762 */
        wr8(m, r->a[5] + 0x6215u, cooldown - 1u);       /* 0x039764 */
    uint16_t timer = rd16(m, r->a[5] + 0x6212u);        /* 0x039768 */
    if (!(timer & 0x8000u)) {                            /* 0x03976C */
        wr16(m, r->a[5] + 0x6212u, --timer);            /* 0x03976E */
        if (!timer) {                                    /* 0x039772 */
            push_word(m, r, 0x4Fu);                      /* 0x039774 */
            push_long(m, r, 0x03977Eu);                  /* 0x039778 */
            if (Gl_0B57D2(m, r) < 0)
                return -1;
            r->a[7] += 2u;                               /* 0x03977E */
        }
    }
    push_long(m, r, 0x039786u);                          /* 0x039780 */
    if (Gl_02561E(m, r) < 0)
        return -1;

    r->a[4] = 0x419A08u;                                 /* 0x039786 */
    /* 0x03978C..0x039928, 16 copies spaced by 0x1A bytes. */
    for (unsigned i = 0; i < 16; ++i) {
        if (rd16(m, r->a[4])) {                          /* 0x03978C, 0x03978E */
            uint32_t delay = r->a[4] + 0x34u;
            uint16_t ticks = rd16(m, delay);             /* 0x039790, 0x039794 */
            if (ticks)
                wr16(m, delay, ticks - 1u);              /* 0x039796, 0x03979A */
            else if (update_object(m, r, 0x0397A2u + 0x1Au * i) < 0) /* 0x03979C */
                return -1;
        }
        r->a[4] += 0x200u;                               /* 0x0397A2 */
    }
    if (run_pool(m, r, 0x413008u, 4, 0x300u, 0x03993Cu) < 0) /* 0x03992C..0x039966 */
        return -1;

    wr16(m, r->a[5] + 0x6210u, 0u);                     /* 0x03996A */
    r->a[4] = 0x413C08u;                                 /* 0x03996E */
    /* 0x039974..0x039D18, 52 copies spaced by 0x12 bytes.
     * Count every dispatched slot even if it deactivated itself. */
    for (unsigned i = 0; i < 52; ++i) {
        if (rd16(m, r->a[4])) {                          /* 0x039974, 0x039976 */
            if (update_object(m, r, 0x03997Eu + 0x12u * i) < 0) /* 0x039978 */
                return -1;
            uint32_t count = r->a[5] + 0x6210u;
            wr16(m, count, rd16(m, count) + 1u);        /* 0x03997E */
        }
        r->a[4] += 0x180u;                               /* 0x039982 */
    }
    wr16(m, r->a[5] + 0x620Eu, rd16(m, r->a[5] + 0x6210u)); /* 0x039D1C */
    push_long(m, r, 0x039D28u);                          /* 0x039D22 */
    if (Gl_03C9BA(m, r) < 0)
        return -1;
    if (run_pool(m, r, 0x418A08u, 32, 0x80u, 0x039D38u) < 0 || /* 0x039D28..0x039EEA */
        run_pool(m, r, 0x41BA08u, 24, 0x80u, 0x039EFEu) < 0 || /* 0x039EEE..0x03A040 */
        run_pool(m, r, 0x41C608u, 48, 0x80u, 0x03A054u) < 0)   /* 0x03A044..0x03A2E6 */
        return -1;

    push_long(m, r, 0x03A2F0u);                          /* 0x03A2EA */
    if (Gl_02560E(m, r) < 0)
        return -1;
    if ((rd8(m, r->a[5] + 0x6214u) & 0x80u) &&          /* 0x03A2F0, 0x03A2F4 */
        (rd8(m, r->a[5] + 0x6215u) & 0x80u)) {          /* 0x03A2F6, 0x03A2FA */
        wr8(m, r->a[5] + 0x6215u, 2u);                  /* 0x03A2FC */
        push_word(m, r, 0x1Fu);                          /* 0x03A302 */
        push_long(m, r, 0x03A30Cu);                      /* 0x03A306 */
        if (play_effect(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                   /* 0x03A30C */
    }
    return 0;                                            /* 0x03A30E bra.w 0x03974E */
}

int Gl_03967A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03967Au:
        if (init_objects(m, r) < 0)
            return -1;
        break;
    case 0x039758u:
        if (run_frame(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    push_word(m, r, 1u);                                 /* 0x03974E */
    push_long(m, r, 0x039758u);                          /* 0x039752 */
    r->pc = 0x0014F2u;                                   /* stop at scheduler entry */
    return 0;
}
