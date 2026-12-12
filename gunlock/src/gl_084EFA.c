/* ROM 0x084EFA: Steer the multipart object, test collisions and submit its sprite. */
#include "gl_auto.h"

/* 0x04B58A (no capture reaches it yet, not counted): aim at nearest active player slot into (D0.b, D1.w, A1) */
static int rom_04B58A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x08u);
    uint32_t d1 = rd32(m, a4 + 0x0Cu);
    uint8_t d2b = rd8(m, a5 - 0x34EFu);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;

    if ((d2b & 2u) == 0u) {
        uint32_t a1 = a5 - 0x34ECu;
        r->a[1] = a1;
        r->d[2] = (uint32_t)((int32_t)rd32(m, a1 + 0x18u) << 3) + rd32(m, a1 + 0x08u);
        r->d[3] = (uint32_t)((int32_t)rd32(m, a1 + 0x1Cu) << 3) + rd32(m, a1 + 0x0Cu);
        return Gl_00A6C2(m, r);
    }
    if ((d2b & 1u) == 0u) {
        uint32_t a1 = a5 - 0x33ECu;
        r->a[1] = a1;
        r->d[2] = (uint32_t)((int32_t)rd32(m, a1 + 0x18u) << 3) + rd32(m, a1 + 0x08u);
        r->d[3] = (uint32_t)((int32_t)rd32(m, a1 + 0x1Cu) << 3) + rd32(m, a1 + 0x0Cu);
        return Gl_00A6C2(m, r);
    }

    r->d[4] = d0;
    r->d[5] = d1;
    r->d[2] = (uint32_t)((int32_t)rd32(m, a5 - 0x34D4u) << 3) + rd32(m, a5 - 0x34E4u);
    r->d[3] = (uint32_t)((int32_t)rd32(m, a5 - 0x34D0u) << 3) + rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x0004B5BCu);
    if (Gl_00A6C2(m, r) < 0)
        return -1;
    {
        uint32_t tmp = r->d[0]; r->d[0] = r->d[4]; r->d[4] = tmp;
        tmp = r->d[1]; r->d[1] = r->d[5]; r->d[5] = tmp;
    }
    r->d[2] = (uint32_t)((int32_t)rd32(m, a5 - 0x33D4u) << 3) + rd32(m, a5 - 0x33E4u);
    r->d[3] = (uint32_t)((int32_t)rd32(m, a5 - 0x33D0u) << 3) + rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x0004B5D8u);
    if (Gl_00A6C2(m, r) < 0)
        return -1;
    if (r->d[1] > r->d[5]) {
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[5]);
        r->a[1] = a5 - 0x34ECu;
    } else {
        r->a[1] = a5 - 0x33ECu;
    }
    r->a[7] += 4u;
    return 0;
}
/* 0x03A51A (no capture reaches it yet, not counted): take a free 0x80-byte slot from 0x418A08 forward or 0x419A08
 * backward (bit 7 of the byte NOTed at A5+0x620A), store type D3.w, the
 * handler 0x039434[D3], D0-D2 at +8, D4 at +0x40 and clear the counters.
 * A1 = the slot or 0. D7 is saved/restored on the stack like the ROM. */
static int s03A51A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint8_t nb;
    uint16_t d7;

    r->a[7] -= 4u;                                 /* 0x03A51A move.l d7,-(a7) */
    wr32(m, r->a[7], r->d[7]);
    nb = (uint8_t)~rd8(m, a5 + 0x620Au);           /* 0x03A51C not.b $620a(a5) */
    wr8(m, a5 + 0x620Au, nb);

    if ((nb & 0x80u) != 0u) {                      /* 0x03A520 bmi.b $3a540 */
        a1 = 0x00419A08u;                          /* 0x03A540 lea.l $419a08.l,a1 */
        d7 = 0x001Fu;                              /* 0x03A546 move.w #$1f,d7 */
        for (;;) {
            a1 -= 0x80u;                           /* 0x03A54A lea.l -$80(a1),a1 */
            if (rd16(m, a1) == 0u)                 /* 0x03A54E tst.w (a1) */
                goto found;
            d7 = (uint16_t)(d7 - 1u);              /* 0x03A552 dbra d7,$3a54a */
            if (d7 == 0xFFFFu) {
                r->d[7] = rd32(m, r->a[7]);        /* 0x03A556 move.l (a7)+,d7 */
                r->a[7] += 4u;
                r->a[1] = 0u;                      /* 0x03A558 suba.l a1,a1 */
                r->a[7] += 4u;                     /* 0x03A55C rts */
                return 0;
            }
        }
    }

    a1 = 0x00418A08u;                              /* 0x03A522 lea.l $418a08.l,a1 */
    d7 = 0x001Fu;                                  /* 0x03A528 move.w #$1f,d7 */
    for (;;) {
        if (rd16(m, a1) == 0u)                     /* 0x03A52C tst.w (a1) */
            goto found;
        a1 += 0x80u;                               /* 0x03A530 lea.l $80(a1),a1 */
        d7 = (uint16_t)(d7 - 1u);                  /* 0x03A534 dbra d7,$3a52c */
        if (d7 == 0xFFFFu) {
            r->d[7] = rd32(m, r->a[7]);            /* 0x03A538 move.l (a7)+,d7 */
            r->a[7] += 4u;
            r->a[1] = 0u;                          /* 0x03A53A suba.l a1,a1 */
            r->a[7] += 4u;                         /* 0x03A53E rts */
            return 0;
        }
    }

found:
    wr16(m, a1, (uint16_t)r->d[3]);                /* 0x03A55E move.w d3,(a1) */
    wr32(m, a1 + 0x04u, rd32(m, 0x00039434u +   /* 0x03A560 move.l $eed2(...),$4(a1) */
        (uint32_t)(int16_t)(uint16_t)r->d[3] * 4u));
    wr32(m, a1 + 0x08u, r->d[0]);                  /* 0x03A568 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                  /* 0x03A56E move.l d4,$40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                       /* 0x03A572 clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                       /* 0x03A576 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                       /* 0x03A57A clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);                  /* 0x03A57E move.w #$7ff,$24(a1) */
    wr16(m, a1 + 0x26u, 0x07FFu);                  /* 0x03A584 move.w #$7ff,$26(a1) */
    r->d[7] = rd32(m, r->a[7]);                    /* 0x03A58A move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x03A58E rts */
    return 0;
}
/* 0x0B55EA (no capture reaches it yet, not counted): copy the staging packet into the sound ring and advance its index. */
static void write_sound_packet(const f3mem_t *m, f3regs_t *r, uint32_t return_pc,
                               uint16_t *index, uint16_t header, const uint8_t *payload)
{
    uint32_t staging = r->a[5] + 0x7122u;
    unsigned count = header >> 8;

    /* Each caller fills the work RAM packet before its BSR. */
    wr16(m, staging, header);
    for (unsigned i = 0; i < count - 2u; ++i)
        wr8(m, staging + 2u + i, payload[i]);
    push_long(m, r, return_pc);

    /* 0x0B55EA..0x0B5608 */
    for (unsigned i = 0; i < count; ++i) {
        wr8(m, 0xc00000u + *index, rd8(m, staging + i));
        *index = (uint16_t)((*index + 1u) & 0x3ffu);
    }
    r->a[7] += 4u;
}

/* 0x0B574E (no capture reaches it yet, not counted): queue a replacement and two setup packets for an effect. */
static void queue_sound_effect(const f3mem_t *m, f3regs_t *r,
                               uint16_t *index, uint32_t effect)
{
    /* 0x0B574E..0x0B5768 */
    uint8_t bank = rd8(m, effect);
    uint8_t channel = rd8(m, effect + 2u);
    uint16_t slot_offset = (uint16_t)((bank - 1u) * 8u);
    slot_offset = (slot_offset & 0xff00u) | (uint8_t)(slot_offset + channel);
    uint32_t slot = r->a[5] + 0x7075u + (uint32_t)(int16_t)slot_offset;
    push_long(m, r, slot);
    uint8_t current = rd8(m, slot);
    uint8_t replacement = rd8(m, effect + 5u);
    if (current != 0u) {
        /* 0x0B576A..0x0B577A */
        const uint8_t payload[] = {bank, channel, current};
        write_sound_packet(m, r, 0x0b577eu, index, 0x058fu, payload);
    }

    /* 0x0B577E..0x0B5794 */
    const uint8_t setup[] = {bank, channel, rd8(m, effect + 3u), rd8(m, effect + 4u)};
    write_sound_packet(m, r, 0x0b5798u, index, 0x068du, setup);

    /* 0x0B5798..0x0B57AE */
    const uint8_t start[] = {bank, channel, replacement, rd8(m, effect + 1u)};
    write_sound_packet(m, r, 0x0b57b2u, index, 0x068eu, start);

    /* 0x0B57B2..0x0B57B8 */
    wr8(m, rd32(m, r->a[7]), replacement);
    r->a[7] += 8u;
}

/* 0x0B562A (no capture reaches it yet, not counted): Submit a conditional sound command. */
static int rom_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t entry_sp = r->a[7];

    /* 0x0B562A..0x0B5642 gate writes on sound state. */
    if ((int8_t)rd8(m, a5 - 0x5d1cu) >= 0 &&
        (rd8(m, a5 - 0x5d50u) == 0u || rd8(m, a5 - 0x5cf7u) == 0u)) {
        r->a[7] += 4u;
        return 0;
    }
    if ((int8_t)rd8(m, a5 - 0x7f5cu) < 0) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x0B5644 preserve D0-D2/A0-A2, including their stack image. */
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->a[i]);
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->d[i]);

    /* 0x0B5648..0x0B565C validate the command. */
    int16_t command = (int16_t)rd16(m, entry_sp + 4u);
    if (rd8(m, a5 + 0x70a0u) == 0u && command >= 0 &&
        command <= (int16_t)rd16(m, 0x0b5eb4u)) {
        /* 0x0B565E..0x0B567E load the effect descriptor and dispatch its kind. */
        uint16_t index = rd16(m, 0xc00480u) >> 1;
        uint32_t table = rd32(m, a5 + 0x709cu);
        uint32_t descriptor = rd32(m, table + (uint32_t)command * 4u);
        uint8_t kind = rd8(m, descriptor);
        if (kind != 2u)
            return -1;
        push_long(m, r, 0x0b5682u);
        queue_sound_effect(m, r, &index, descriptor + 1u);

        /* 0x0B5682..0x0B5684 publish the sound write pointer. */
        wr16(m, 0xc00480u, (uint16_t)(index * 2u));
    }

    /* 0x0B5688..0x0B568C The model leaves the saved registers untouched. */
    r->a[7] = entry_sp + 4u;
    return 0;
}

#define CALL(fn, pc) do { push_long(m, r, pc); if (fn(m, r) < 0) return -1; } while (0)

static int select_parts(const f3mem_t *m, f3regs_t *r, unsigned state, uint32_t pc)
{
    r->d[0] = state; CALL(Gl_08550E, pc);
    r->d[0] = state; CALL(Gl_085846, pc + 6);
    r->d[0] = state; CALL(Gl_086196, pc + 12);
    r->d[0] = state; CALL(Gl_086474, pc + 18);
    return 0;
}

static int tick(const f3mem_t *m, uint32_t addr)
{
    int16_t v = rd16(m, addr) - 1;
    wr16(m, addr, v);
    return v;
}

int Gl_084EFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t *d = r->d, *a = r->a, o = a[4], timer = o + 0x60;
    uint32_t active = a[5] - 0x34ef;
    /* The span also contains independent update entries after the two branches. */
    switch (r->pc) {
    case 0x084F20: goto init;
    case 0x084F56: goto approach;
    case 0x085012: goto track;
    case 0x08508C: goto delay;
    }
    /* 0x084EFA ori.b #0,d0 */
    CALL(Gl_00A6C2, 0x084F04); /* 0x084EFE */
    if ((uint16_t)d[1] <= 16) goto stop; /* 0x084F04..0x084F0E */
    d[1] = set_word(d[1], 256); /* 0x084F12 */
    CALL(Gl_04B638, 0x084F1C); /* 0x084F16 */
    goto move; /* 0x084F1C */

init: /* 0x084F20..0x084F2E */
    wr32(m, o + 4, 0x084F56);
    wr16(m, timer, 72);
    wr16(m, o + 0x64, 1);
    CALL(rom_04B58A, 0x084F3A); /* 0x084F34 */
    wr32(m, o + 0x70, a[1]); /* 0x084F3A */
    if (select_parts(m, r, 2, 0x084F44)) return -1; /* 0x084F3E..0x084F52 */
approach:
    if (tick(m, timer) >= 0) { /* 0x084F56..0x084F5A */
        a[0] = 0x084FB6 + 8*(int16_t)rd16(m, o + 0x64); /* 0x084F5C..0x084F64 */
        d[0] = rd32(m, o + 8); d[1] = rd32(m, o + 12); /* 0x084F66 */
        /* 0x084F6C..0x084F7A */
        d[2] = ((int32_t)rd32(m, rd32(m, o + 0x70) + 8) >> 2) + rd32(m, a[0]);
        a[0] += 4;
        d[3] = rd32(m, a[0]) + 0x4800;
        CALL(Gl_00A6C2, 0x084F86); /* 0x084F80 */
        if ((uint16_t)d[1] > 16) { /* 0x084F86..0x084F8A */
            d[1] = set_word(d[1], 0x280); /* 0x084F9C */
            CALL(Gl_04B638, 0x084FA6); /* 0x084FA0 */
            goto move; /* 0x084FA6 */
        }
        if ((int16_t)rd16(m, timer) > 52) goto stop; /* 0x084F8C..0x084F98 */
    }
    if (rd16(m, o + 0x76) >= 3) return -1; /* 0x084FAA..0x084FB2 exit to 0x0851D0 */
    /* DATA 0x084FB6-0x084FC5: two pairs of long coordinate offsets indexed at 0x084F60 */
    if (rd8(m, active)) { /* 0x084FC6..0x084FCA */
        wr32(m, o + 4, 0x085012); /* 0x084FCC */
        d[0] = set_word(d[0], 63 - (rd16(m, a[5] - 0x5cf0) >> 1)); /* 0x084FD4..0x084FDC */
        wr16(m, timer, d[0]); /* 0x084FE0 */
        a[3] = o + 0x160; /* 0x084FE4 */
        push_long(m, r, 0x084FEE); /* 0x084FE8, 0x049E5C..0x049E66 */
        wr8(m, a[3], 0); wr8(m, a[3]+1, d[0]); wr16(m, a[3]+2, 0);
        a[7] += 4;
        if (select_parts(m, r, 4, 0x084FF4)) return -1; /* 0x084FEE..0x085002 */
        push_word(m, r, 79); CALL(rom_0B562A, 0x085010); a[7] += 2; /* 0x085006..0x085010 */
    }
track:
    if (rd8(m, active) && tick(m, timer) >= 0) { /* 0x085012..0x08501C */
        d[0] = rd32(m, o + 8); d[1] = rd32(m, o + 12) - 0xe00; /* 0x08501E..0x085024 */
        a[3] = o + 0x160; /* 0x08502A */
        CALL(Gl_049E7C, 0x085034); /* 0x08502E */
        goto stop; /* 0x085034 */
    }
    wr32(m, o + 4, 0x08508C); wr16(m, timer, 16); /* 0x085038..0x085040 */
    push_word(m, r, 79); CALL(Gl_0B57D2, 0x085050); a[7] += 2; /* 0x085046..0x085050 */
    if (rd8(m, active)) { /* 0x085052..0x085056 */
        d[0] = rd32(m, o + 8); d[1] = rd32(m, o + 12) - 0xe00; /* 0x085058..0x08505E */
        d[3] = 12; d[4] = 16; /* 0x085064..0x085066 */
        CALL(s03A51A, 0x08506E); /* 0x085068 */
        if (a[1]) { /* 0x08506E */
            wr32(m, a[1] + 0x60, a[0] = o + 8); /* 0x085070..0x085074 */
            wr32(m, a[1] + 0x3c, a[0] = o + 0x36); /* 0x085078..0x08507C */
            push_word(m, r, 34); CALL(rom_0B562A, 0x08508A); a[7] += 2; /* 0x085080..0x08508A */
        }
    }
delay:
    if (tick(m, timer) < 0) return -1; /* 0x08508C..0x085090 continues at 0x085092 */
stop:
    d[0] = d[1] = 0; /* 0x0850C4..0x0850C8 */
move:
    /* 0x085206..0x085256 */
    for (unsigned i = 0; i < 2; ++i) {
        uint32_t v = o + 0x18 + i*4, pos = o + 8 + i*4;
        d[2] = d[i];
        int32_t delta = d[i] - rd32(m, v);
        if (delta < -16 || delta > 16) d[i] = rd32(m, v) + (delta >> 4);
        wr32(m, v, d[i]);
        wr32(m, pos, rd32(m, pos) + d[i]);
    }
    int16_t age = rd16(m, o + 0x74) + 1; /* 0x08525A..0x085266 */
    wr16(m, o + 0x74, age > 1500 ? 1500 : age);
    CALL(Gl_025632, 0x085272); /* 0x08526C */
    d[0] = set_word(d[0], d[1]); /* 0x085272 */
    if ((uint16_t)d[0]) { /* 0x085274..0x085288 */
        d[0] = set_word(d[0], d[0] & 0x3fff);
        int16_t hp = rd16(m, o + 0x36) - (uint16_t)d[0];
        wr16(m, o + 0x36, hp);
        if (hp < 0) return -1;
        if ((int16_t)rd16(m, o + 0x3a) < 0) wr16(m, o + 0x3a, 1);
    }
    d[3] = set_word(d[3], rd16(m, o + 0x46)); /* 0x08528E */
    if ((int16_t)rd16(m, o + 0x3a) >= 0 && tick(m, o + 0x3a) >= 0) d[3] = 2; /* 0x085292..0x08529E */
    d[0] = rd32(m, o + 8); d[1] = rd32(m, o + 12); /* 0x0852A0 */
    a[0] = 0xc4084; /* 0x0852A6 */
    CALL(Gl_02DC04, 0x0852B2); /* 0x0852AC */
    wr16(m, o + 0x24, d[0]); wr16(m, o + 0x26, d[1]); /* 0x0852B2 */
    /* 0x0852B8..0x0852CA Only empty (RTS) part callbacks are modeled. */
    const unsigned offsets[] = {0xc4, 0xe4, 0x84, 0xa4};
    for (unsigned i = 0; i < 4; ++i) {
        if (rd16(m, rd32(m, o + offsets[i])) != 0x4e75) return -1;
        if (i < 3) push_long(m, r, 0x0852BE + 6*i);
        a[7] += 4;
    }
    return 0;
}
