/* ROM 0x07DF2C: Boss sub-phase movement along Z/Y, trail spawning, and shared render dispatch. */
#include "gl_auto.h"

/* ROM 0x03A606: Allocate a visual effect slot from alternating scan directions. */
static int sub_03A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t direction_addr = r->a[5] + 0x620Du;
    uint8_t direction;
    uint32_t slot, stride;

    push_long(m, r, r->d[7]);
    direction = (uint8_t)~rd8(m, direction_addr);
    wr8(m, direction_addr, direction);

    slot = (direction & 0x80u) ? 0x41DD88u : 0x41C608u;
    stride = (direction & 0x80u) ? 0xFFFFFF80u : 0x80u;
    for (unsigned i = 0; i < 48u; ++i, slot += stride) {
        if (rd16(m, slot) != 0u) continue;
        wr16(m, slot, (uint16_t)r->d[3]);
        wr32(m, slot + 4u, rd32(m, 0x000394B4u + (uint32_t)((int32_t)(int16_t)r->d[3] * 4)));
        wr32(m, slot + 8u, r->d[0]);
        wr32(m, slot + 12u, r->d[1]);
        wr32(m, slot + 16u, r->d[2]);
        wr32(m, slot + 0x40u, r->d[4]);
        wr32(m, slot + 0x3Cu, 0u);
        wr16(m, slot + 0x34u, 0u);
        wr16(m, slot + 0x3Au, 0u);
        wr16(m, slot + 0x24u, 0x07FFu);
        wr16(m, slot + 0x26u, 0x07FFu);
        r->d[7] = rd32(m, r->a[7]);
        r->a[1] = slot;
        r->a[7] += 8u;
        return 0;
    }

    r->d[7] = rd32(m, r->a[7]);
    r->a[1] = 0u;
    r->a[7] += 8u;
    return 0;
}

/* ROM 0x0B55EA: Copy staging packet into sound DPRAM ring buffer. */
static void write_sound_packet(const f3mem_t *m, f3regs_t *r, uint32_t return_pc,
                               uint16_t *index, uint16_t header, const uint8_t *payload)
{
    uint32_t staging = r->a[5] + 0x7122u;
    unsigned count = header >> 8;

    wr16(m, staging, header);
    for (unsigned i = 0; i < count - 2u; ++i) {
        wr8(m, staging + 2u + i, payload[i]);
    }
    push_long(m, r, return_pc);
    for (unsigned i = 0; i < count; ++i) {
        wr8(m, 0xC00000u + *index, rd8(m, staging + i));
        *index = (uint16_t)((*index + 1u) & 0x3FFu);
    }
    r->a[7] += 4u;
}

/* ROM 0x0B574E: Queue replacement and setup packets for sound effect. */
static void queue_sound_effect(const f3mem_t *m, f3regs_t *r,
                               uint16_t *index, uint32_t effect)
{
    uint8_t bank = rd8(m, effect);
    uint8_t channel = rd8(m, effect + 2u);
    uint16_t slot_offset = (uint16_t)((bank - 1u) * 8u);
    uint32_t slot;
    uint8_t current, replacement;

    slot_offset = (slot_offset & 0xFF00u) | (uint8_t)(slot_offset + channel);
    slot = r->a[5] + 0x7075u + (uint32_t)(int16_t)slot_offset;
    push_long(m, r, slot);
    current = rd8(m, slot);
    replacement = rd8(m, effect + 5u);
    if (current != 0u) {
        const uint8_t payload[3] = { bank, channel, current };
        write_sound_packet(m, r, 0x0B577Eu, index, 0x058Fu, payload);
    }
    {
        const uint8_t setup[4] = { bank, channel, rd8(m, effect + 3u), rd8(m, effect + 4u) };
        write_sound_packet(m, r, 0x0B5798u, index, 0x068Du, setup);
    }
    {
        const uint8_t start[4] = { bank, channel, replacement, rd8(m, effect + 1u) };
        write_sound_packet(m, r, 0x0B57B2u, index, 0x068Eu, start);
    }
    wr8(m, rd32(m, r->a[7]), replacement);
    r->a[7] += 8u;
}

/* ROM 0x0B562A: Submit a conditional sound command. */
static int sub_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t entry_sp = r->a[7];
    int16_t command;

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0 &&
        (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u)) {
        r->a[7] += 4u;
        return 0;
    }
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
        r->a[7] += 4u;
        return 0;
    }

    for (int i = 2; i >= 0; --i) {
        push_long(m, r, r->a[i]);
    }
    for (int i = 2; i >= 0; --i) {
        push_long(m, r, r->d[i]);
    }

    command = (int16_t)rd16(m, entry_sp + 4u);
    if (rd8(m, a5 + 0x70A0u) == 0u && command >= 0 &&
        command <= (int16_t)rd16(m, 0x0B5EB4u)) {
        uint16_t index = rd16(m, 0xC00480u) >> 1;
        uint32_t table = rd32(m, a5 + 0x709Cu);
        uint32_t descriptor = rd32(m, table + (uint32_t)command * 4u);
        uint8_t kind = rd8(m, descriptor);
        if (kind != 2u) {
            return -1;
        }
        push_long(m, r, 0x0B5682u);
        queue_sound_effect(m, r, &index, descriptor + 1u);
        wr16(m, 0xC00480u, (uint16_t)(index * 2u));
    }

    r->a[7] = entry_sp + 4u;
    return 0;
}

/* ROM 0x07E0C6: Periodically spawn trailing smoke/explosion effects. */
static int sub_07E0C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t timer = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);

    wr16(m, a4 + 0x60u, timer);
    if ((int16_t)timer < 0) {
        int32_t d1s;
        uint16_t d4w;
        wr16(m, a4 + 0x62u, (uint16_t)(rd16(m, a4 + 0x62u) + 1u));
        wr16(m, a4 + 0x60u, 3u);
        r->d[0] = (uint32_t)((int32_t)(int8_t)rd8(m, a5 - 0x7F0Au) << 7) + rd32(m, a4 + 8u);
        d1s = (int32_t)(int8_t)rd8(m, a5 - 0x7F09u) << 6;
        r->d[2] = (uint32_t)d1s;
        r->d[1] = (uint32_t)(d1s * 3) + rd32(m, a4 + 0xCu);
        r->d[2] = rd32(m, a4 + 0x10u) - 0x300u;
        r->d[3] = 0x4Eu;
        d4w = (uint16_t)((rd16(m, a5 - 0x7F0Au) + rd16(m, a4 + 0x62u)) & 3u);
        if (d4w == 0u) {
            r->d[3] = 0x4Du;
        }
        r->d[4] = 0x100u;
        push_long(m, r, 0x0007E11Cu);
        sub_03A606(m, r);
        if (r->a[1] != 0u) {
            uint32_t d2v = rd32(m, a4 + 0x20u);
            r->d[0] = rd32(m, a4 + 0x18u);
            r->d[1] = rd32(m, a4 + 0x1Cu);
            if (rd8(m, a4 + 0x68u) != 0u) {
                d2v -= 0x180u;
            }
            r->d[2] = d2v;
            wr32(m, r->a[1] + 0x18u, r->d[0]);
            wr32(m, r->a[1] + 0x1Cu, r->d[1]);
            wr32(m, r->a[1] + 0x20u, r->d[2]);
            if ((rd8(m, a4 + 0x63u) & 1u) == 0u) {
                push_word(m, r, 0x31u);
                push_long(m, r, 0x0007E148u);
                if (sub_0B562A(m, r) < 0) return -1;
                r->a[7] += 2u;
            }
        }
    }

    r->a[7] += 4u;
    return 0;
}

static int dispatch_part_ptr(const f3mem_t *m, f3regs_t *r, uint32_t target)
{
    if (target == 0x0007D9A2u) return Gl_07D9A2(m, r);
    if (target == 0x0007D958u) return Gl_07D958(m, r);
    if (target == 0x0007D986u) return Gl_07D986(m, r);
    return -1;
}

/* ROM 0x07D69A: Render boss body and sub-parts, then return via part pointers. */
static int tail_07D69A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d3w;

    if (rd8(m, a4 + 0x97u) != 0u) {               /* 0x07D69A tst.b $97(a4); beq.b $7d708 */
        /* 0x07D6A0 (no capture reaches it yet, not counted) */
        d3w = rd16(m, a4 + 0x46u);
        if ((int16_t)rd16(m, a4 + 0x8Au) >= 0) {
            uint16_t w = (uint16_t)(rd16(m, a4 + 0x8Au) - 1u);
            wr16(m, a4 + 0x8Au, w);
            if ((int16_t)w >= 0) {
                d3w = (uint16_t)((d3w & 0xC0u) + 2u);
            }
        }
        r->d[3] = set_word(r->d[3], d3w);
        r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x8Cu));
        r->a[0] = 0x000C3CD8u;
        {
            uint16_t idx = rd16(m, a4 + 0x66u);
            r->d[0] = set_word(r->d[0], idx);
            if (idx == 0u) {
                r->d[0] = rd32(m, a4 + 0x08u);
                r->d[1] = rd32(m, a4 + 0x0Cu);
                r->d[2] = rd32(m, a4 + 0x10u) - 0x200u;
                r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u);
                push_long(m, r, 0x0007D6ECu);
                if (Gl_02A04E(m, r) < 0) return -1;
            } else if (idx == 1u) {
                r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);
                r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
                push_long(m, r, 0x0007D6FAu);
                if (Gl_02A514(m, r) < 0) return -1;
            } else if (idx == 2u) {
                r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);
                r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
                push_long(m, r, 0x0007D708u);
                if (Gl_02A214(m, r) < 0) return -1;
            } else {
                return -1;
            }
        }
    }

    d3w = rd16(m, a4 + 0x46u);                     /* 0x07D708 move.w $46(a4), d3 */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {       /* 0x07D70C tst.w $3a(a4); bmi.b $7d71e */
        /* 0x07D712 (no capture reaches it yet, not counted) */
        uint16_t w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);
        wr16(m, a4 + 0x3Au, w);
        if ((int16_t)w >= 0) {
            d3w = (uint16_t)((d3w & 0xC0u) + 2u);
        }
    }
    r->d[3] = set_word(r->d[3], d3w);
    r->a[0] = 0x000C3CC4u;                         /* 0x07D71E lea.l $c3cc4.l, a0 */
    {
        uint16_t idx = rd16(m, a4 + 0x66u);        /* 0x07D724 move.w $66(a4), d0 */
        r->d[0] = set_word(r->d[0], idx);
        if (idx == 0u) {                           /* 0x07D728 jmp ([$7d72e, pc, d0.w * 4]) */
            r->d[0] = rd32(m, a4 + 0x08u);         /* 0x07D73A */
            r->d[1] = rd32(m, a4 + 0x0Cu);
            r->d[2] = rd32(m, a4 + 0x10u) - 0x100u;
            r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u);
            push_long(m, r, 0x0007D750u);
            if (Gl_029F96(m, r) < 0) return -1;
        } else if (idx == 1u) {
            /* 0x07D752 (no capture reaches it yet, not counted) */
            r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);
            r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
            push_long(m, r, 0x0007D75Eu);
            if (Gl_02A494(m, r) < 0) return -1;
        } else if (idx == 2u) {
            r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x07D760 */
            r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
            push_long(m, r, 0x0007D76Cu);
            if (Gl_02A194(m, r) < 0) return -1;
        } else {
            return -1;
        }
    }

    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);        /* 0x07D76C movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

    if ((int16_t)rd16(m, a4 + 0x36u) >= 0) {       /* 0x07D772 tst.w $36(a4); bmi.b $7d78e */
        /* 0x07D778 (no capture reaches it yet, not counted) */
        if (rd32(m, a5 - 0x2960u) >= 0x00040000u) {
            r->d[4] = 0u;
            r->d[2] = set_word(r->d[2], 5u);
            push_long(m, r, 0x0007D78Eu);
            if (Gl_03058A(m, r) < 0) return -1;
        }
    }

    push_long(m, r, 0x0007D794u);                  /* 0x07D78E jsr ([$a4, a4]) */
    if (dispatch_part_ptr(m, r, rd32(m, a4 + 0xA4u)) < 0) return -1;
    return dispatch_part_ptr(m, r, rd32(m, a4 + 0xE4u)); /* 0x07D794 jmp ([$e4, a4]) */
}

/* ROM 0x07D458: Update screen Y, screen coords, shading byte, and jump via $84(a4). */
static int tail_07D458(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, target;
    int32_t d0s, d1s;
    uint16_t d0w, d2w;
    uint8_t shade;

    d0 = rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u); /* 0x07D458..07D45C */
    r->d[0] = d0;
    wr32(m, a4 + 0x0Cu, d0);                       /* 0x07D460 */

    r->d[2] = 9u;                                  /* 0x07D464 moveq #$9, d2 */
    d0s = (int32_t)rd32(m, a4 + 0x08u) >> 9;       /* 0x07D466..07D46C */
    d1s = (int32_t)rd32(m, a4 + 0x0Cu) >> 9;       /* 0x07D46E */
    d2w = rd16(m, a4 + 0x66u);                     /* 0x07D470 */
    r->d[2] = set_word(r->d[2], d2w);
    if (d2w != 0u) {                               /* 0x07D474 beq.b $7d492 */
        if (d2w == 1u) {                           /* 0x07D476 cmpi.w #$1, d2; bne.b $7d488 */
            d1s = (int16_t)((uint16_t)d1s - rd16(m, a5 - 0x4102u)); /* 0x07D47C */
        } else {
            d1s = (int16_t)((uint16_t)d1s - rd16(m, a5 - 0x4702u)); /* 0x07D488 */
        }
        wr16(m, a4 + 0x48u, (uint16_t)d0s);        /* 0x07D480 / 0x07D48C movem.w d0-d1, $48(a4) */
        wr16(m, a4 + 0x4Au, (uint16_t)d1s);
    }
    r->d[0] = (uint32_t)d0s;
    r->d[1] = (uint32_t)d1s;

    d0 = rd32(m, a4 + 0x10u);                      /* 0x07D492 */
    d0 = (uint32_t)((int32_t)d0 >> 8);             /* 0x07D496 */
    d0w = (uint16_t)((uint16_t)d0 + 0x0100u);      /* 0x07D498 */
    r->a[0] = 0x0002EE74u;                         /* 0x07D49C */
    shade = rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)d0w); /* 0x07D4A2 */
    if ((int8_t)(shade - 0x80u) < 0) {             /* 0x07D4A6..07D4AA */
        shade = 0u;                                /* 0x07D4AC */
    }
    r->d[0] = (d0 & 0xFFFF0000u) | (uint32_t)d0w;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | shade;
    wr8(m, a4 + 0x44u, shade);                     /* 0x07D4AE */

    target = rd32(m, a4 + 0x84u);                  /* 0x07D4B2 jmp ([$84, a4]) */
    if (target == 0x0007D5F2u) {
        /* 0x07D5F2..07D69A (capture tests $36(a4) < 0 -> tail_07D69A) */
        if ((int16_t)rd16(m, a4 + 0x36u) < 0) {
            return tail_07D69A(m, r);
        }
        return -1;
    }
    (void)d1;
    return -1;
}

int Gl_07DF2C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0;

    if (rd32(m, a4 + 0x14u) < 0x0017B000u) {       /* 0x07DF2C cmpi.l #$17b000, $14(a4); bcc.b $7df44 */
        int32_t diff;
        push_long(m, r, 0x0007DF3Au);              /* 0x07DF36 jsr $7e0c6(pc) */
        if (sub_07E0C6(m, r) < 0) return -1;
        d0 = 0x180u;                               /* 0x07DF3A move.l #$180, d0 */
        /* 0x07DF40 bra.w $7d446 */
        diff = (int32_t)(d0 - rd32(m, a4 + 0x1Cu)) >> 4; /* 0x07D446..07D44A */
        d0 = rd32(m, a4 + 0x1Cu) + (uint32_t)diff; /* 0x07D44C add.l d0, $1c(a4) */
        wr32(m, a4 + 0x1Cu, d0);
        d0 = rd32(m, a4 + 0x1Cu);                  /* 0x07D450 move.l $1c(a4), d0 */
        wr32(m, a4 + 0x14u, rd32(m, a4 + 0x14u) + d0); /* 0x07D454 add.l d0, $14(a4) */
        r->d[0] = d0;
        return tail_07D458(m, r);
    }

    wr32(m, a4 + 0x04u, 0x0007DF50u);              /* 0x07DF44 move.l #$7df50, $4(a4) */
    wr8(m, a4 + 0x68u, 0xFFu);                     /* 0x07DF4C st.b $68(a4) */

    d0 = rd32(m, a4 + 0x1Cu);                      /* 0x07DF50 move.l $1c(a4), d0 */
    d0 = rd32(m, a4 + 0x1Cu) - (uint32_t)((int32_t)d0 >> 5); /* 0x07DF54..07DF56 */
    wr32(m, a4 + 0x1Cu, d0);
    r->d[0] = d0;                                  /* 0x07DF5A move.l $1c(a4), d0 */
    if (d0 > 0x40u) {                              /* 0x07DF5E cmpi.l #$40, d0; bls.b $7df72 */
        wr32(m, a4 + 0x14u, rd32(m, a4 + 0x14u) + d0); /* 0x07DF66 add.l d0, $14(a4) */
        push_long(m, r, 0x0007DF6Eu);              /* 0x07DF6A jsr $7e0c6(pc) */
        if (sub_07E0C6(m, r) < 0) return -1;
        return tail_07D458(m, r);                  /* 0x07DF6E bra.w $7d458 */
    }

    wr32(m, a4 + 0x04u, 0x0007DF82u);              /* 0x07DF72 move.l #$7df82, $4(a4) */
    wr16(m, a4 + 0x62u, 0u);                       /* 0x07DF7A clr.w $62(a4) */

    /* 0x07DF7E bra.w $7e02c */
    d0 = rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u); /* 0x07E02C..07E030 */
    r->d[0] = d0;
    wr32(m, a4 + 0x0Cu, d0);                       /* 0x07E034 move.l d0, $c(a4) */
    if (rd16(m, a4 + 0x66u) != 0u && rd8(m, a4 + 0x68u) == 0u) { /* 0x07E038..07E042 */
        /* 0x07E044 (no capture reaches it yet, not counted) */
        if (rd16(m, a4 + 0x62u) <= 8u) {
            push_long(m, r, 0x0007E0BEu);
            if (sub_07E0C6(m, r) < 0) return -1;
            return tail_07D69A(m, r);
        }
        r->a[0] = 0x000C3D62u;
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
        r->d[3] = 0x18u;
        if (rd16(m, a4 + 0x66u) == 1u) {
            push_long(m, r, 0x0007E068u);
            if (Gl_02A454(m, r) < 0) return -1;
        } else {
            push_long(m, r, 0x0007E070u);
            if (Gl_02A154(m, r) < 0) return -1;
        }
    } else {
        uint32_t d4 = (uint32_t)((int32_t)rd32(m, a4 + 0x10u) >> 8); /* 0x07E072..07E076 */
        uint16_t d4w = (uint16_t)((uint16_t)d4 + 0x0100u); /* 0x07E078 addi.w #$100, d4 */
        uint8_t b;
        r->a[0] = 0x0002EE74u;                     /* 0x07E07C */
        b = rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)d4w); /* 0x07E082 */
        if ((int8_t)(b - 0x80u) < 0) {             /* 0x07E086..07E08A */
            b = 0u;                                /* 0x07E08C */
        }
        r->d[4] = (d4 & 0xFFFF0000u) | (uint32_t)d4w;
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | b;
        wr8(m, a4 + 0x44u, b);                     /* 0x07E08E move.b d4, $44(a4) */
        if (rd16(m, a4 + 0x62u) <= 8u) {           /* 0x07E092 cmpi.w #$8, $62(a4); bls.b $7e0ba */
            push_long(m, r, 0x0007E0BEu);          /* 0x07E0BA jsr $7e0c6(pc) */
            if (sub_07E0C6(m, r) < 0) return -1;
            return tail_07D69A(m, r);              /* 0x07E0BE bra.w $7d69a */
        }
        /* 0x07E09A (no capture reaches it yet, not counted) */
        r->a[0] = 0x000C3D62u;
        r->d[0] = rd32(m, a4 + 0x08u);
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = rd32(m, a4 + 0x10u);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 - 0x2965u);
        r->d[3] = 0x18u;
        push_long(m, r, 0x0007E0B2u);
        if (Gl_029F3A(m, r) < 0) return -1;
    }

    if ((int16_t)r->d[1] <= (int16_t)0xFF18u) {    /* 0x07E0B2 cmpi.w #$ff18, d1; ble.b $7e0c2 */
        wr16(m, a4, 0u);                           /* 0x07E0C2 clr.w (a4) */
    }
    r->a[7] += 4u;                                 /* 0x07E0B8 / 0x07E0C4 rts */
    return 0;
}
