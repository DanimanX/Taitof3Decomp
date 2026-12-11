/* ROM 0x030A7C: initialise lock-on laser slot and execute its initial frame update */
#include "gl_auto.h"

static uint32_t divs_w(uint32_t dividend, int16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t q, rem;

    if (divisor == 0 || (num == (-0x7FFFFFFF - 1) && divisor == -1)) {
        return dividend;
    }
    q = num / (int32_t)divisor;
    if (q < -32768 || q > 32767) {
        return dividend;
    }
    rem = num % (int32_t)divisor;
    return ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
}

static uint32_t swap32(uint32_t v)
{
    return (v >> 16) | (v << 16);
}

/* ROM 0x009E4E: sine table lookup (D0.l = (int16)0x9EF6[(uint8)D0], A0 = 0x9EF6) */
static void sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009EF6u;                              /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->d[0] &= 0xFFFF00FFu;                             /* 0x009E52 andi.w #$ff, d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)(int16_t)(uint16_t)r->d[0] * 2u); /* 0x009E56..0x009E5A */
    r->a[7] += 4u;                                      /* 0x009E5C rts */
}

/* ROM 0x009E5E: cosine table lookup (D0.l = (int16)0x9F76[(uint8)D0], A0 = 0x9F76) */
static void sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009F76u;                              /* 0x009E5E lea.l $9f76(pc), a0 */
    r->d[0] &= 0xFFFF00FFu;                             /* 0x009E62 andi.w #$ff, d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)(int16_t)(uint16_t)r->d[0] * 2u); /* 0x009E66..0x009E6A */
    r->a[7] += 4u;                                      /* 0x009E6C rts */
}

/* ROM 0x0B55EA: copy staging packet into the sound ring and advance its index */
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
        wr8(m, 0x00C00000u + *index, rd8(m, staging + i));
        *index = (uint16_t)((*index + 1u) & 0x03FFu);
    }
    r->a[7] += 4u;
}

/* ROM 0x0B574E: queue replacement and setup packets for a sound effect */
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
        const uint8_t payload[] = {bank, channel, current};
        write_sound_packet(m, r, 0x000B577Eu, index, 0x058Fu, payload);
    }

    const uint8_t setup[] = {bank, channel, rd8(m, effect + 3u), rd8(m, effect + 4u)};
    write_sound_packet(m, r, 0x000B5798u, index, 0x068Du, setup);

    const uint8_t start[] = {bank, channel, replacement, rd8(m, effect + 1u)};
    write_sound_packet(m, r, 0x000B57B2u, index, 0x068Eu, start);

    wr8(m, rd32(m, r->a[7]), replacement);
    r->a[7] += 8u;
}

/* ROM 0x0B562A: submit conditional sound command */
static int sGl_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t entry_sp = r->a[7];
    int16_t command;

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0 &&
        (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u)) {
        /* 0x0B563C (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
        /* 0x0B563C (no capture reaches it yet, not counted) */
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
        command <= (int16_t)rd16(m, 0x000B5EB4u)) {
        uint16_t index = rd16(m, 0x00C00480u) >> 1;
        uint32_t table = rd32(m, a5 + 0x709Cu);
        uint32_t descriptor = rd32(m, table + (uint32_t)command * 4u);
        uint8_t kind = rd8(m, descriptor);
        if (kind != 2u) {
            return -1;
        }
        push_long(m, r, 0x000B5682u);
        queue_sound_effect(m, r, &index, descriptor + 1u);
        wr16(m, 0x00C00480u, (uint16_t)(index * 2u));
    }

    r->a[7] = entry_sp + 4u;
    return 0;
}

/* ROM 0x02E274: enqueue lock-on reticle sprite entry at A5-0x199C */
static int sGl_02E274(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 - 0x199Cu);

    r->a[1] = a1;
    if (a1 >= 0x00406B6Au) {
        /* 0x02E278 (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a5 - 0x1998u, (uint16_t)(rd16(m, a5 - 0x1998u) + 1u));
    wr16(m, a1, 0u); a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[4]); a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]); a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]); a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]); a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]); a1 += 2u;
    wr32(m, a1, r->a[0]); a1 += 4u;
    wr32(m, a1, 0x0003257Eu); a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 - 0x199Cu, a1);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0297C4: enqueue Z-sorted lock-on reticle sprite at A5-0x2918 / A5-0x2914 */
static int sGl_0297C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d6w = rd16(m, a5 - 0x291Au);               /* 0x0297C4 move.w -$291a(a5), d6 */
    uint32_t a1;

    r->d[6] = set_word(r->d[6], d6w);
    if ((int16_t)d6w >= 0x007F) {                       /* 0x0297C8 (no capture reaches it yet, not counted) */
        return -1;
    }
    d6w = (uint16_t)(d6w + 1u);                         /* 0x0297CE addq.w #$1, d6 */
    r->d[6] = set_word(r->d[6], d6w);
    wr16(m, a5 - 0x291Au, d6w);                         /* 0x0297D0 move.w d6, -$291a(a5) */
    a1 = rd32(m, a5 - 0x2918u);                         /* 0x0297D4 movea.l -$2918(a5), a1 */
    wr16(m, a1, d6w); a1 += 2u;                         /* 0x0297D8 move.w d6, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[2]); a1 += 2u;           /* 0x0297DA move.w d2, (a1)+ */
    wr32(m, a5 - 0x2918u, a1);                          /* 0x0297DC move.l a1, -$2918(a5) */
    a1 = rd32(m, a5 - 0x2914u);                         /* 0x0297E0 movea.l -$2914(a5), a1 */
    wr16(m, a1, 0u); a1 += 2u;                          /* 0x0297E4 clr.w (a1)+ */
    wr16(m, a1, (uint16_t)r->d[4]); a1 += 2u;           /* 0x0297E6 move.w d4, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[3]); a1 += 2u;           /* 0x0297E8 move.w d3, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[0]); a1 += 2u;           /* 0x0297EA move.w d0, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[1]); a1 += 2u;           /* 0x0297EC move.w d1, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[5]); a1 += 2u;           /* 0x0297EE move.w d5, (a1)+ */
    wr32(m, a1, r->a[0]); a1 += 4u;                     /* 0x0297F0 move.l a0, (a1)+ */
    wr32(m, a1, 0x0003257Eu); a1 += 4u;                 /* 0x0297F2 move.l #$3257e, (a1)+ */
    r->a[1] = a1;
    wr32(m, a5 - 0x2914u, a1);                          /* 0x0297F8 move.l a1, -$2914(a5) */
    r->a[7] += 4u;                                      /* 0x0297FC rts */
    return 0;
}

/* ROM 0x0316C0: draw active lock-on reticle animation frame */
static int sGl_0316C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d5w = (uint16_t)(rd16(m, a4 + 0x5Eu) + 0x0060u);
    uint32_t d4, d2;

    if (d5w > 0x0300u) {
        d5w = 0x0300u;
    }
    wr16(m, a4 + 0x5Eu, d5w);
    d4 = 0u;
    if ((uint8_t)d5w > 0x55u) {
        d4 = 0x20u;
        if ((uint8_t)d5w > 0xAAu) {
            d4 = 0x40u;
        }
    }
    r->d[4] = d4;
    d5w >>= 8;
    if (d5w >= 3u) {
        d5w = (uint16_t)(d5w + 2u);
        if (rd32(m, a4 + 0x54u) != 0x00404B14u) {
            d5w = (uint16_t)(d5w + 3u);
        }
    }
    r->d[5] = set_word(r->d[5], d5w);
    r->a[0] = 0x000C0130u;
    r->d[3] = 6u;
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x38u));
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x3Au));
    d2 = rd32(m, a4 + 0x44u);
    r->d[2] = d2;
    if ((int32_t)d2 >= 0) {
        return sGl_02E274(m, r);
    }
    d2 = (uint32_t)((int32_t)d2 >> 8);                  /* 0x03171A asr.l #$8, d2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 0x00FEu)); /* 0x03171C addi.w #$fe, d2 */
    r->d[2] = d2;
    return sGl_0297C4(m, r);                            /* 0x031720 jmp $297c4.l */
}

static int finish_031068(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0, a1;
    uint16_t d6w, d0w, d1w, d7w;
    int32_t d0_signed;

    wr16(m, a4 + 0x18u, (uint16_t)(rd16(m, a4 + 0x18u) + 1u)); /* 0x031068 addq.w #$1, $18(a4) */
    a0 = rd32(m, a4 + 0x14u);                           /* 0x03106C movea.l $14(a4), a0 */
    d6w = rd16(m, a0 + 4u);                             /* 0x031070 move.w $4(a0), d6 */
    r->d[6] = set_word(r->d[6], d6w);
    a0 += 0x0Cu;                                        /* 0x031074 lea.l $c(a0), a0 */
    a1 = a4 + 0x1A8u;                                   /* 0x031078 lea.l $1a8(a4), a1 */
    if (a0 >= a1) {                                     /* 0x03107C cmpa.l a1, a0 ; bcs.b $31084 */
        a0 = a4 + 0x118u;                               /* 0x031080 lea.l $118(a4), a0 */
    }
    r->a[0] = a0;
    r->a[1] = a1;

    d0w = rd16(m, a0 + 4u);                             /* 0x031084 move.w $4(a0), d0 */
    if ((int16_t)d0w > (int16_t)d6w) {                  /* 0x031088 cmp.w d6, d0 ; ble.b $3108e */
        d0w = d6w;                                      /* 0x03108C move.w d6, d0 */
    }
    r->d[0] = set_word(r->d[0], d0w);

    if (rd8(m, a4 + 0x4Au) == 0u) {                     /* 0x03108E tst.b $4a(a4) ; bne.b $310ac */
        d1w = (uint16_t)(d0w - 0x0100u);                /* 0x031094 move.w d0, d1 ; subi.w #$100, d1 */
        d1w = (uint16_t)(d1w - rd16(m, a4 + 0x45u));    /* 0x03109A sub.w $45(a4), d1 */
        r->d[1] = set_word(r->d[1], d1w);
        if (d1w <= 0x0070u) {                           /* 0x03109E cmpi.w #$70, d1 ; bhi.b $310ac */
            d0w = (uint16_t)(rd16(m, a4 + 0x45u) + 0x00FFu); /* 0x0310A4..0x0310A8 */
            r->d[0] = set_word(r->d[0], d0w);
        }
    }

    if ((rd8(m, a4 + 0x19u) & 1u) != 0u) {              /* 0x0310AC btst.b #$0, $19(a4) ; beq.b $310d6 */
        int32_t d2s;

        d7w = d0w;                                      /* 0x0310B4 move.w d0, d7 */
        r->d[7] = set_word(r->d[7], d7w);
        d2s = (int32_t)(int16_t)(uint16_t)(d0w - 0x0100u); /* 0x0310B6..0x0310BC */
        r->d[2] = (uint32_t)(d2s << 8);                 /* 0x0310BE asl.l #$8, d2 */
        push_long(m, r, 0x000310C6u);                   /* 0x0310C0 jsr $28c36.l */
        if (Gl_028C36(m, r) < 0) {
            return -1;
        }
        wr8(m, a4 + 0x50u, (uint8_t)r->d[3]);           /* 0x0310C6 move.b d3, $50(a4) */
        if ((int16_t)rd16(m, a4 + 0x1Au) >= 0) {        /* 0x0310CA tst.w $1a(a4) ; bmi.b $310d4 */
            wr8(m, a4 + 0x51u, (uint8_t)r->d[3]);       /* 0x0310D0 move.b d3, $51(a4) */
        }
        r->d[0] = set_word(r->d[0], d7w);               /* 0x0310D4 move.w d7, d0 */
    }

    r->a[0] = 0x0003116Au;                              /* 0x0310D6 lea.l $3116a(pc), a0 */
    push_long(m, r, 0x000310E0u);                       /* 0x0310DA jsr $2941e.l */
    if (Gl_02941E(m, r) < 0) {
        return -1;
    }

    if (rd8(m, a4 + 0x4Au) == 0u &&                     /* 0x0310E0 tst.b $4a(a4) ; bne.b $310fc */
        (int16_t)rd16(m, a4 + 0x1Au) < 0 &&             /* 0x0310E6 tst.w $1a(a4) ; bpl.b $310fc */
        rd8(m, a4 + 0x5Cu) == 0u &&                     /* 0x0310EC tst.b $5c(a4) ; bne.b $310fc */
        (int8_t)rd8(m, a4 + 0x22u) >= 0) {              /* 0x0310F2 tst.b $22(a4) ; bmi.b $310fc */
        push_long(m, r, 0x000310FCu);                   /* 0x0310F8 jsr $316c0(pc) */
        if (sGl_0316C0(m, r) < 0) {
            return -1;
        }
    }

    d0_signed = (int32_t)rd32(m, a4 + 0x60u);           /* 0x0310FC move.l $60(a4), d0 */
    r->d[0] = (uint32_t)d0_signed;
    if (d0_signed >= 0) {                               /* 0x031100 bmi.b $31140 */
        uint32_t ptr = (uint32_t)d0_signed;
        uint8_t b = rd8(m, ptr++);
        uint32_t d5 = (uint32_t)b;

        r->a[0] = ptr;
        r->d[5] = d5;
        if ((int8_t)b < 0) {
            /* 0x03110C (no capture reaches it yet, not counted) */
            wr32(m, a4 + 0x60u, 0xFFFFFFFFu);
        } else {
            wr32(m, a4 + 0x60u, ptr);
            if (rd32(m, a4 + 0x54u) != 0x00404B14u) {
                d5 = set_word(d5, (uint16_t)(d5 + 6u));
                r->d[5] = d5;
            }
            r->a[0] = 0x000C00AAu;
            r->d[0] = rd32(m, a4 + 0x64u);
            r->d[1] = rd32(m, a4 + 0x68u);
            r->d[2] = 0xFFFF8000u;
            r->d[3] = 0x10u;
            push_long(m, r, 0x00031140u);               /* 0x03113A jsr $295a8.l */
            if (Gl_0295A8(m, r) < 0) {
                return -1;
            }
            r->a[7] += 4u;                              /* 0x031140 rts */
            return 0;
        }
    }

    r->a[7] += 4u;                                      /* 0x031140 rts */
    return 0;
}

int Gl_030A7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a3 = rd32(m, a4 + 0x54u);                  /* 0x030A7C movea.l $54(a4), a3 */
    uint32_t a0;
    uint16_t d0w, d1w, d2w, d3w, d4w, d5w, d7w;
    uint32_t d0, d1, d2, d3;

    wr16(m, a4 + 0x4Cu, 0u);                            /* 0x030A80 clr.w $4c(a4) */
    wr16(m, a4 + 0x4Eu, rd16(m, a3 + 0x96u));           /* 0x030A84 move.w $96(a3), $4e(a4) */
    a3 = rd32(m, a4 + 0x54u);                           /* 0x030A8A movea.l $54(a4), a3 */
    r->a[3] = a3;
    if (a3 != 0x00404C14u) {                            /* 0x030A8E cmpa.l #$404c14, a3 ; beq.b $30aa4 */
        push_word(m, r, 0x0019u);                       /* 0x030A96 move.w #$19, -(a7) */
        push_long(m, r, 0x00030AA0u);                   /* 0x030A9A jsr $b562a.l */
    } else {
        push_word(m, r, 0x001Au);                       /* 0x030AA4 move.w #$1a, -(a7) */
        push_long(m, r, 0x00030AAEu);                   /* 0x030AA8 jsr $b562a.l */
    }
    if (sGl_0B562A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                      /* 0x030AA0 / 0x030AAE addq.l #$2, a7 */

    wr16(m, a4 + 4u, 0u);                               /* 0x030AB0 clr.w $4(a4) */
    wr8(m, a4 + 0x5Cu, 0u);                             /* 0x030AB4 sf.b $5c(a4) */
    wr8(m, a4 + 0x50u, 0u);                             /* 0x030AB8 clr.b $50(a4) */
    a0 = a4 + 0x0118u;                                  /* 0x030ABC lea.l $118(a4), a0 */
    wr32(m, a4 + 0x14u, a0);                            /* 0x030AC0 move.l a0, $14(a4) */
    wr16(m, a4 + 0x18u, 0u);                            /* 0x030AC4 clr.w $18(a4) */
    d0 = 0xFFFFFFFFu;                                   /* 0x030AC8 moveq #$ff, d0 */
    wr16(m, a4 + 0x1Au, 0xFFFFu);                       /* 0x030ACA move.w d0, $1a(a4) */
    wr16(m, a4 + 0x58u, 0xFFFFu);                       /* 0x030ACE move.w d0, $58(a4) */
    wr16(m, a4 + 0x5Au, 0xFFFFu);                       /* 0x030AD2 move.w d0, $5a(a4) */
    wr16(m, a4 + 0x20u, 0u);                            /* 0x030AD6 clr.w $20(a4) */

    d5w = rd16(m, a4 + 0x32u);                          /* 0x030ADA move.w $32(a4), d5 */
    if (d5w > 8u) {                                     /* 0x030ADE cmpi.w #$8, d5 ; bls.b $30ae6 */
        d5w = 8u;                                       /* 0x030AE4 moveq #$8, d5 */
    }
    d1w = (uint16_t)(rd16(m, a4 + 0x4Cu) << 5);         /* 0x030AE6..0x030AEA */
    d0w = (uint16_t)((rd16(m, a4 + 0x4Eu) & 0x18u) + d5w + d1w); /* 0x030AEC..0x030AF6 */
    d5w = (uint16_t)(rd8(m, 0x00031B8Au + (int16_t)d0w) & 7u); /* 0x030AF8..0x030B00 */

    d1w = (uint16_t)((rd16(m, a4 + 0x4Cu) * 2u) + (rd16(m, a4 + 0x4Eu) & 1u)); /* 0x030B04..0x030B12 */
    a0 = (uint32_t)(0x00031B66 + (int32_t)(int16_t)d1w * 2); /* 0x030B14 lea.l $1050(a16, d1.w * 2), a0 */
    d0w = (uint16_t)(int16_t)(int8_t)rd8(m, a0++);      /* 0x030B1A, 0x030B1E */
    d1w = (uint16_t)(int16_t)(int8_t)rd8(m, a0++);      /* 0x030B1C, 0x030B20 */
    d1 = (uint32_t)((int32_t)(int16_t)d5w * (int32_t)(int16_t)d1w); /* 0x030B22 muls.w d5, d1 */
    d0w = (uint16_t)(d0w + (uint16_t)d1);               /* 0x030B24 add.w d1, d0 */
    wr8(m, a4 + 0x1Eu, (uint8_t)d0w);                   /* 0x030B26 move.b d0, $1e(a4) */

    wr32(m, a4 + 8u, rd32(m, a3 + 8u));                 /* 0x030B2A move.l $8(a3), $8(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a3 + 0x0Cu));           /* 0x030B30 move.l $c(a3), $c(a4) */
    wr32(m, a4 + 0x10u, 0u);                            /* 0x030B36 clr.l $10(a4) */

    if (rd8(m, a4 + 0x22u) != 0u) {                     /* 0x030B3A tst.b $22(a4) ; beq.b $30b56 */
        uint8_t adj = (uint8_t)((rd8(m, a4 + 0x4Eu) & 7u) - 3u); /* 0x030B40..0x030B48 */
        wr8(m, a4 + 0x1Eu, (uint8_t)(rd8(m, a4 + 0x1Eu) + adj)); /* 0x030B4A */
        wr8(m, a4 + 0x1Fu, 0x7Cu);                      /* 0x030B4E move.b #$7c, $1f(a4) */
    } else {
        d0 = rd32(m, a4 + 0x0Cu);                       /* 0x030B56 move.l $c(a4), d0 */
        if ((int32_t)d0 >= 0) {                         /* 0x030B5A bmi.b $30b6c */
            d0 = (uint32_t)((int32_t)d0 << 5);          /* 0x030B5C asl.l #$5, d0 */
            d0 = swap32(d0);                            /* 0x030B5E swap d0 */
            d0w = (uint16_t)(-(int16_t)d0 + 0x00A0);    /* 0x030B60..0x030B62 */
            d0 = set_word(d0, d0w);
            wr8(m, a4 + 0x1Fu, (uint8_t)d0w);           /* 0x030B66 move.b d0, $1f(a4) */
        } else {
            wr8(m, a4 + 0x1Fu, 0xA0u);                  /* 0x030B6C move.b #$a0, $1f(a4) */
            d0 = (uint32_t)(-(int32_t)d0 >> 8);         /* 0x030B72..0x030B74 */
            d0w = (uint16_t)(d0 + 0x0100u);             /* 0x030B76 addi.w #$100, d0 */
            d0 = set_word(d0, d0w);
            d1w = (uint16_t)(int16_t)(int8_t)(rd8(m, a4 + 0x1Eu) - 0x40u); /* 0x030B7A..0x030B82 */
            d1 = (uint32_t)((int32_t)(int16_t)d0w * (int32_t)(int16_t)d1w); /* 0x030B84 muls.w d0, d1 */
            d1 = (uint32_t)((int32_t)d1 >> 8);          /* 0x030B86 asr.l #$8, d1 */
            d1 = (d1 & 0xFFFFFF00u) | (uint8_t)(d1 + 0x40u); /* 0x030B88 addi.b #$40, d1 */
            wr8(m, a4 + 0x1Eu, (uint8_t)d1);            /* 0x030B8C move.b d1, $1e(a4) */
        }
    }

    d0 = (uint32_t)(rd8(m, a4 + 0x1Eu) >> 3);           /* 0x030B90..0x030B96 */
    d1 = (uint32_t)rd8(m, (uint32_t)(0x00031DC2 + (int16_t)(uint16_t)d0)); /* 0x030B9A..0x030B9E */
    wr16(m, a4 + 0x62u, (uint16_t)(d1 >> 1));           /* 0x030BA2..0x030BA6 */

    d0w = rd16(m, rd32(m, a4 + 0x54u) + 0x88u);         /* 0x030BAA move.w ([$54, a4], $88), d0 */
    if ((int16_t)d0w < -3) {                            /* 0x030BB2 cmpi.w #$fffd, d0 ; bge.b $30bba */
        d0 = 0xFFFFFFFDu;                               /* 0x030BB8 moveq #$fd, d0 */
        d0w = 0xFFFDu;
    }
    if ((int16_t)d0w > 3) {                             /* 0x030BBA cmpi.w #$3, d0 ; ble.b $30bc2 */
        d0 = 3u;                                        /* 0x030BC0 moveq #$3, d0 */
        d0w = 3u;
    }
    a0 = rd32(m, (uint32_t)(0x00031CD2 + (int32_t)(int16_t)d0w * 4)); /* 0x030BC2 */
    a0 += (uint32_t)((int32_t)(int16_t)d1 * 4);         /* 0x030BC8 lea.l (a0, d1.w * 4), a0 */
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + rd32(m, a0)); a0 += 4u; /* 0x030BCC..0x030BCE */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + rd32(m, a0)); a0 += 4u; /* 0x030BD2..0x030BD4 */

    r->d[0] = (0x000000FFu & rd8(m, a4 + 0x1Fu));
    push_long(m, r, 0x00030BE2u);                       /* 0x030BDC jsr $9e4e.l */
    sGl_009E4E(m, r);
    wr32(m, a4 + 0x2Cu, (uint32_t)((int32_t)r->d[0] >> 2)); /* 0x030BE2..0x030BE4 */

    r->d[0] = rd8(m, a4 + 0x1Fu);
    push_long(m, r, 0x00030BF2u);                       /* 0x030BEC jsr $9e5e.l */
    sGl_009E5E(m, r);
    d2 = (uint32_t)((int32_t)r->d[0] >> 6);             /* 0x030BF2..0x030BF4 */

    r->d[0] = rd8(m, a4 + 0x1Eu);
    push_long(m, r, 0x00030C00u);                       /* 0x030BFA jsr $9e5e.l */
    sGl_009E5E(m, r);
    d0 = (uint32_t)((int32_t)r->d[0] >> 2);             /* 0x030C00 asr.l #$2, d0 */
    d1 = (uint32_t)((int32_t)d0 >> 3);                  /* 0x030C02..0x030C04 */
    d0 += d1;                                           /* 0x030C06 add.l d1, d0 */
    d0 = (uint32_t)((int32_t)(int16_t)d2 * (int32_t)(int16_t)d0); /* 0x030C08 muls.w d2, d0 */
    wr32(m, a4 + 0x24u, (uint32_t)((int32_t)d0 >> 8));   /* 0x030C0A..0x030C0C */

    r->d[0] = rd8(m, a4 + 0x1Eu);
    push_long(m, r, 0x00030C1Au);                       /* 0x030C14 jsr $9e4e.l */
    sGl_009E4E(m, r);
    d0 = (uint32_t)((int32_t)r->d[0] >> 2);             /* 0x030C1A asr.l #$2, d0 */
    d1 = (uint32_t)((int32_t)d0 >> 3);                  /* 0x030C1C..0x030C1E */
    d0 += d1;                                           /* 0x030C20 add.l d1, d0 */
    d0 = (uint32_t)((int32_t)(int16_t)d2 * (int32_t)(int16_t)d0); /* 0x030C22 muls.w d2, d0 */
    wr32(m, a4 + 0x28u, (uint32_t)((int32_t)d0 >> 8));   /* 0x030C24..0x030C26 */

    d0 = rd32(m, a4 + 8u);                              /* 0x030C2E move.l $8(a4), d0 */
    d1w = (uint16_t)(rd16(m, a4 + 0x11u) + 0x0100u);    /* 0x030C32..0x030C36 */
    d2 = divs_w(rd32(m, a4 + 0x0Cu), (int16_t)d1w);     /* 0x030C3A..0x030C3E */
    if ((int16_t)d2 >= 0x0900) {                        /* 0x030C40 cmpi.w #$900, d2 ; blt.b $30c4c */
        d3w = 0x00D0u;                                  /* 0x030C46 move.w #$d0, d3 */
    } else {
        int16_t v = (int16_t)(uint16_t)rd8(m, (uint32_t)(0x0002EE74 + (int16_t)d1w)); /* 0x030C4C..0x030C4E */
        v = (int16_t)(v - 0x14);                        /* 0x030C54 subi.w #$14, d3 */
        if (v < 0) {                                    /* 0x030C58 bpl.b $30c5c */
            v = 0;                                      /* 0x030C5A moveq #$0, d3 */
        }
        d3w = (uint16_t)v & 0x00F0u;                    /* 0x030C5C andi.w #$f0, d3 */
    }
    d4w = d3w >> 4;                                     /* 0x030C60..0x030C62 */
    d3w = (uint16_t)(d3w + 1u);                         /* 0x030C64 addq.w #$1, d3 */
    d3w = (uint16_t)((d3w << 8) | (d3w & 0xFFu));       /* 0x030C66..0x030C6A */

    a3 = a4 + 0x0118u;                                  /* 0x030C6E lea.l $118(a4), a3 */
    for (d7w = 0x000Bu; d7w != 0xFFFFu; --d7w) {        /* 0x030C6C..0x030C7C */
        wr32(m, a3, d0); a3 += 4u;
        wr16(m, a3, d1w); a3 += 2u;
        wr16(m, a3, (uint16_t)d2); a3 += 2u;
        wr16(m, a3, d4w); a3 += 2u;
        wr16(m, a3, d3w); a3 += 2u;
    }

    d0w = rd16(m, a4 + 0x62u);                          /* 0x030C80 move.w $62(a4), d0 */
    wr32(m, a4 + 0x60u, rd32(m, (uint32_t)(0x00031CAA + (int32_t)(int16_t)d0w * 4))); /* 0x030C84 */
    wr32(m, a4 + 0x64u, rd32(m, a4 + 8u));              /* 0x030C8C move.l $8(a4), $64(a4) */
    wr32(m, a4 + 0x68u, rd32(m, a4 + 0x0Cu));           /* 0x030C92 move.l $c(a4), $68(a4) */
    wr32(m, a4, 0x00030C9Eu);                           /* 0x030C98 move.l #$30c9e, (a4) */

    /* Falls through to 0x030C9E -> 0x030D02 -> 0x030E08 (since $1a(a4) == 0xFFFF < 0, $5c(a4) == 0) */
    a3 = rd32(m, a4 + 0x54u);                           /* 0x030E0E movea.l $54(a4), a3 */
    r->a[3] = a3;
    if (rd8(m, a3 + 0x29u) != 0u || rd8(m, a4 + 0x4Au) != 0u) {
        /* 0x030E1E (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x030E66..0x030EA8 */
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x3Cu);
    r->d[3] = rd32(m, a4 + 0x40u);
    push_long(m, r, 0x00030E7Cu);                       /* 0x030E76 jsr $a6c2.l */
    if (Gl_00A6C2(m, r) < 0) {
        return -1;
    }
    wr8(m, a4 + 0x1Eu, (uint8_t)r->d[0]);               /* 0x030E7C move.b d0, $1e(a4) */

    d2 = (uint32_t)(uint16_t)r->d[1] << 8;              /* 0x030E80..0x030E84 */
    d3 = rd32(m, a4 + 0x44u);                           /* 0x030E8C move.l $44(a4), d3 */
    if ((int32_t)d3 < -0x8000) {                        /* 0x030E90 cmpi.l #$ffff8000, d3 ; bge.b $30e9e */
        d3 = 0xFFFF8000u;                               /* 0x030E98 move.l #$ffff8000, d3 */
    }
    r->d[0] = 0u;                                       /* 0x030E86 moveq #$0, d0 */
    r->d[1] = rd32(m, a4 + 0x10u);                      /* 0x030E88 move.l $10(a4), d1 */
    r->d[2] = d2;
    r->d[3] = d3;
    push_long(m, r, 0x00030EA4u);                       /* 0x030E9E jsr $a6c2.l */
    if (Gl_00A6C2(m, r) < 0) {
        return -1;
    }
    wr8(m, a4 + 0x1Fu, (uint8_t)r->d[0]);               /* 0x030EA4 move.b d0, $1f(a4) */
    d1w = (uint16_t)r->d[1];
    wr16(m, a4 + 0x5Au, d1w);                           /* 0x030EA8 move.w d1, $5a(a4) */
    if (d1w < 0x001Cu && (int16_t)rd16(m, a4 + 0x1Au) < 0) { /* 0x030EAC..0x030EB6 */
        /* 0x030EB8 (no capture reaches it yet, not counted) */
        wr16(m, a4 + 0x1Au, 0x000Eu);
        if ((int8_t)rd8(m, a4 + 0x22u) >= 0) {
            wr8(m, a4 + 0xE0u, rd8(m, a4 + 0x1Eu));
            wr16(m, a4 + 0xE2u, 5u);
            wr8(m, a4 + 0xE1u, ((rd8(m, a5 - 0x7F07u) & 1u) != 0u) ? 4u : 0xFCu);
            wr16(m, a4 + 0x48u, (a4 < 0x0040D400u) ? 0x4000u : 0x8000u);
        }
    }

    /* 0x030EFC..0x030F0C ($18(a4) == 0 <= 0xC) */
    uint16_t d6s = 5u;                                  /* 0x030F08 moveq #$5, d6 */
    uint16_t d5s = 6u;                                  /* 0x030F0A moveq #$6, d5 */

    /* 0x030F38..0x031064 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x1Fu); /* 0x030F38 move.b $1f(a4), d0 */
    push_long(m, r, 0x00030F42u);                       /* 0x030F3C jsr $9e4e.l */
    sGl_009E4E(m, r);
    d0 = (uint32_t)((int32_t)r->d[0] >> 1);             /* 0x030F42 asr.l #$1, d0 */
    d1 = (uint32_t)((int32_t)d0 >> 1);                  /* 0x030F44..0x030F46 */
    d0 += d1;                                           /* 0x030F48 add.l d1, d0 */
    d2 = rd32(m, a4 + 0x10u);                           /* 0x030F4A move.l $10(a4), d2 */
    d1 = rd32(m, a4 + 0x2Cu);                           /* 0x030F4E move.l $2c(a4), d1 */
    d0 = (uint32_t)((int32_t)(d0 - d1) >> d5s);         /* 0x030F52..0x030F54 */
    d1 += d0;                                           /* 0x030F56 add.l d0, d1 */
    wr32(m, a4 + 0x2Cu, d1);                            /* 0x030F58 move.l d1, $2c(a4) */
    d2 += d1;                                           /* 0x030F5C add.l d1, d2 */
    if ((int32_t)d2 < -0xFF00) {                        /* 0x030F5E cmpi.l #$ffff0100, d2 ; bge.b $30f6c */
        /* 0x030F66 (no capture reaches it yet, not counted) */
        d2 = 0xFFFF0100u;
    }
    wr32(m, a4 + 0x10u, d2);                            /* 0x030F6C move.l d2, $10(a4) */
    if ((int32_t)d2 < -0x8000) {                        /* 0x030F70 cmpi.l #$ffff8000, d2 ; bge.b $30f84 */
        /* 0x030F78 (no capture reaches it yet, not counted) */
        int32_t vz = (int32_t)rd32(m, a4 + 0x2Cu);
        if (vz >= 0) {
            wr32(m, a4 + 0x2Cu, (uint32_t)((int32_t)rd32(m, a4 + 0x2Cu) - (vz >> 2)));
        }
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x1Fu); /* 0x030F84 move.b $1f(a4), d0 */
    push_long(m, r, 0x00030F8Eu);                       /* 0x030F88 jsr $9e5e.l */
    sGl_009E5E(m, r);
    d2 = (uint32_t)((int32_t)r->d[0] >> 6);             /* 0x030F8E..0x030F90 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x1Eu); /* 0x030F92 move.b $1e(a4), d0 */
    push_long(m, r, 0x00030F9Cu);                       /* 0x030F96 jsr $9e5e.l */
    sGl_009E5E(m, r);
    d0 = (uint32_t)((int32_t)r->d[0] >> 1);             /* 0x030F9C asr.l #$1, d0 */
    d1 = (uint32_t)((int32_t)d0 >> 1);                  /* 0x030F9E..0x030FA0 */
    d0 += d1;                                           /* 0x030FA2 add.l d1, d0 */
    d0 = (uint32_t)((int32_t)(int16_t)d2 * (int32_t)(int16_t)d0); /* 0x030FA4 muls.w d2, d0 */
    d0 = (uint32_t)((int32_t)d0 >> 8);                  /* 0x030FA6 asr.l #$8, d0 */
    d1 = rd32(m, a4 + 0x24u);                           /* 0x030FA8 move.l $24(a4), d1 */
    d0 = (uint32_t)((int32_t)(d0 - d1) >> d6s);         /* 0x030FAC..0x030FAE */
    d1 += d0;                                           /* 0x030FB0 add.l d0, d1 */
    wr32(m, a4 + 0x24u, d1);                            /* 0x030FB2 move.l d1, $24(a4) */
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + d1);            /* 0x030FB6 add.l d1, $8(a4) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x1Eu); /* 0x030FBA move.b $1e(a4), d0 */
    push_long(m, r, 0x00030FC4u);                       /* 0x030FBE jsr $9e4e.l */
    sGl_009E4E(m, r);
    d0 = (uint32_t)((int32_t)r->d[0] >> 1);             /* 0x030FC4 asr.l #$1, d0 */
    d1 = (uint32_t)((int32_t)d0 >> 1);                  /* 0x030FC6..0x030FC8 */
    d0 += d1;                                           /* 0x030FCA add.l d1, d0 */
    d0 = (uint32_t)((int32_t)(int16_t)d2 * (int32_t)(int16_t)d0); /* 0x030FCC muls.w d2, d0 */
    d0 = (uint32_t)((int32_t)d0 >> 8);                  /* 0x030FCE asr.l #$8, d0 */
    d1 = rd32(m, a4 + 0x28u);                           /* 0x030FD0 move.l $28(a4), d1 */
    d0 = (uint32_t)((int32_t)(d0 - d1) >> d6s);         /* 0x030FD4..0x030FD6 */
    d1 += d0;                                           /* 0x030FD8 add.l d0, d1 */
    wr32(m, a4 + 0x28u, d1);                            /* 0x030FDA move.l d1, $28(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);      /* 0x030FDE add.l d1, $c(a4) */

    a3 = rd32(m, a4 + 0x14u);                           /* 0x030FE2 movea.l $14(a4), a3 */
    a3 += 0x0Cu;                                        /* 0x030FEA lea.l $c(a3), a3 */
    if (a3 >= a4 + 0x1A8u) {                            /* 0x030FEE cmpa.l a2, a3 ; bcs.b $30ff6 */
        /* 0x030FF2 (no capture reaches it yet, not counted) */
        a3 = a4 + 0x118u;
    }
    wr32(m, a4 + 0x14u, a3);                            /* 0x030FF6 move.l a3, $14(a4) */
    wr32(m, a3, rd32(m, a4 + 8u));                      /* 0x030FFA move.l $8(a4), (a3) */

    d2w = (uint16_t)(rd16(m, a4 + 0x11u) + 0x0100u);    /* 0x030FFE..0x031002 */
    if (d2w == 0u) {                                    /* 0x031006 beq.b $3101e */
        /* 0x03101E (no capture reaches it yet, not counted) */
        d2w = 1u;
        wr32(m, a4 + 0x10u, 0xFFFF0100u);
    } else if (d2w >= 0x1EC0u) {                        /* 0x031008 cmpi.w #$1ec0, d2 ; bcs.b $31028 */
        if ((int16_t)d2w < 0) {                         /* 0x03100E blt.b $3101e */
            /* 0x03101E (no capture reaches it yet, not counted) */
            d2w = 1u;
            wr32(m, a4 + 0x10u, 0xFFFF0100u);
        } else {
            /* 0x031010 (no capture reaches it yet, not counted) */
            d2w = 0x1EBFu;
            wr32(m, a4 + 0x10u, 0x001DBF00u);
        }
    }
    wr16(m, a3 + 4u, d2w);                              /* 0x031028 move.w d2, $4(a3) */
    d0 = divs_w(rd32(m, a4 + 0x0Cu), (int16_t)d2w);     /* 0x03102C..0x031030 */
    wr16(m, a3 + 6u, (uint16_t)d0);                     /* 0x031032 move.w d0, $6(a3) */

    if ((int16_t)d2w >= 0x0900) {                       /* 0x031036 cmpi.w #$900, d2 ; blt.b $31042 */
        d0w = 0x00D0u;                                  /* 0x03103C move.w #$d0, d0 */
    } else {
        int16_t v = (int16_t)(uint16_t)rd8(m, (uint32_t)(0x0002EE74 + (int16_t)d2w)); /* 0x031044 */
        v = (int16_t)(v - 0x14);                        /* 0x03104A subi.w #$14, d0 */
        if (v < 0) {                                    /* 0x03104E bpl.b $31052 */
            v = 0;                                      /* 0x031050 moveq #$0, d0 */
        }
        d0w = (uint16_t)v & 0x00F0u;                    /* 0x031052 andi.w #$f0, d0 */
    }
    d1w = d0w;                                          /* 0x031056 move.w d0, d1 */
    d0w = (uint16_t)(d0w + 1u);                         /* 0x031058 addq.w #$1, d0 */
    wr8(m, a3 + 0x0Au, (uint8_t)d0w);                   /* 0x03105A move.b d0, $a(a3) */
    wr8(m, a3 + 0x0Bu, (uint8_t)d0w);                   /* 0x03105E move.b d0, $b(a3) */
    d1w >>= 4;                                          /* 0x031062 lsr.w #$4, d1 */
    wr16(m, a3 + 8u, d1w);                              /* 0x031064 move.w d1, $8(a3) */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = set_word(r->d[4], d4w);
    r->d[5] = d5s;
    r->d[6] = d6s;
    r->d[7] = 0x0000FFFFu;
    r->a[2] = a4 + 0x1A8u;
    r->a[3] = a3;

    return finish_031068(m, r);
}
