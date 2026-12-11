/* ROM 0x073994: initialize and step sub-object slot A3 (left wing/pod): play sound 0x31, spawn trail record via 0x03A606, update velocity, and tail-jump to 0x029BD8. */
#include "gl_auto.h"

/* 0x0B55EA: copy the staging packet into the sound ring and advance its index. */
static void write_sound_packet(const f3mem_t *m, f3regs_t *r, uint32_t return_pc,
                               uint16_t *index, uint16_t header, const uint8_t *payload)
{
    uint32_t staging = r->a[5] + 0x7122u;
    unsigned count = header >> 8;

    wr16(m, staging, header);
    for (unsigned i = 0; i < count - 2u; ++i)
        wr8(m, staging + 2u + i, payload[i]);
    push_long(m, r, return_pc);
    for (unsigned i = 0; i < count; ++i) {
        wr8(m, 0x00C00000u + *index, rd8(m, staging + i));
        *index = (uint16_t)((*index + 1u) & 0x03FFu);
    }
    r->a[7] += 4u;
}

/* 0x0B574E: queue a replacement and two setup packets for an effect. */
static void queue_sound_effect(const f3mem_t *m, f3regs_t *r,
                               uint16_t *index, uint32_t effect)
{
    uint8_t bank = rd8(m, effect);
    uint8_t channel = rd8(m, effect + 2u);
    uint16_t slot_offset = (uint16_t)((bank - 1u) * 8u);
    slot_offset = (slot_offset & 0xFF00u) | (uint8_t)(slot_offset + channel);
    uint32_t slot = r->a[5] + 0x7075u + (uint32_t)(int16_t)slot_offset;
    push_long(m, r, slot);
    uint8_t current = rd8(m, slot);
    uint8_t replacement = rd8(m, effect + 5u);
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

/* 0x0B562A: conditional sound command dispatch. */
static int s0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t entry_sp = r->a[7];

    /* 0x0B562A..0x0B5642 */
    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0 &&
        (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u)) {
        r->a[7] += 4u;
        return 0;
    }
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x0B5644 movem.l d0-d2/a0-a2,-(a7) */
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->a[i]);
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->d[i]);

    /* 0x0B5648..0x0B565C */
    int16_t command = (int16_t)rd16(m, entry_sp + 4u);
    if (rd8(m, a5 + 0x70A0u) == 0u && command >= 0 &&
        command <= (int16_t)rd16(m, 0x000B5EB4u)) {
        uint16_t index = rd16(m, 0x00C00480u) >> 1;
        uint32_t table = rd32(m, a5 + 0x709Cu);
        uint32_t descriptor = rd32(m, table + (uint32_t)command * 4u);
        uint8_t kind = rd8(m, descriptor);
        if (kind != 2u)
            return -1;
        push_long(m, r, 0x000B5682u);
        queue_sound_effect(m, r, &index, descriptor + 1u);
        wr16(m, 0x00C00480u, (uint16_t)(index * 2u));
    }

    r->a[7] = entry_sp + 4u;
    return 0;
}

/* 0x03A606: allocate one of 0x30 0x80-byte records from 0x41C608 / 0x41DE08. */
static int s03A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7;
    uint8_t nb;

    push_long(m, r, r->d[7]);                     /* 0x03A606 move.l d7,-(a7) */
    nb = (uint8_t)~rd8(m, a5 + 0x620Du);          /* 0x03A608 not.b $620d(a5) */
    wr8(m, a5 + 0x620Du, nb);
    if ((nb & 0x80u) != 0u) {                     /* 0x03A60C bmi.b $3a62c */
        r->a[1] = 0x0041DE08u;
        d7 = 0x002Fu;
        for (;;) {
            r->a[1] -= 0x80u;
            if (rd16(m, r->a[1]) == 0u)
                goto found;
            d7 = (uint16_t)(d7 - 1u);
            if (d7 == 0xFFFFu)
                break;
        }
    } else {
        r->a[1] = 0x0041C608u;
        d7 = 0x002Fu;
        for (;;) {
            if (rd16(m, r->a[1]) == 0u)
                goto found;
            r->a[1] += 0x80u;
            d7 = (uint16_t)(d7 - 1u);
            if (d7 == 0xFFFFu)
                break;
        }
    }

    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = 0u;
    r->a[7] += 4u;
    return 0;

found:
    wr16(m, r->a[1], (uint16_t)r->d[3]);          /* 0x03A64A */
    wr32(m, r->a[1] + 4u,
         rd32(m, 0x0394B4u + (uint32_t)(uint16_t)r->d[3] * 4u)); /* 0x03A64C */
    wr32(m, r->a[1] + 0x08u, r->d[0]);            /* 0x03A654 */
    wr32(m, r->a[1] + 0x0Cu, r->d[1]);
    wr32(m, r->a[1] + 0x10u, r->d[2]);
    wr32(m, r->a[1] + 0x40u, r->d[4]);            /* 0x03A65A */
    wr32(m, r->a[1] + 0x3Cu, 0u);                 /* 0x03A65E */
    wr16(m, r->a[1] + 0x34u, 0u);                 /* 0x03A662 */
    wr16(m, r->a[1] + 0x3Au, 0u);                 /* 0x03A666 */
    wr16(m, r->a[1] + 0x24u, 0x07FFu);            /* 0x03A66A */
    wr16(m, r->a[1] + 0x26u, 0x07FFu);            /* 0x03A670 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 1;
}

int Gl_073994(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2;
    uint16_t w;

    /* 0x073994 move.l #$739ea,$4(a3) */
    wr32(m, a3 + 0x0004u, 0x000739EAu);

    /* 0x07399C move.w #$31,-(a7) ; 0x0739A0 jsr $b562a.l ; 0x0739A6 addq.l #$2,a7 */
    push_word(m, r, 0x0031u);
    push_long(m, r, 0x000739A6u);
    if (s0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;

    /* 0x0739A8 clr.l $14(a3) ; 0x0739AC move.l #$80,$18(a3) ; 0x0739B4 clr.l $1c(a3) */
    wr32(m, a3 + 0x0014u, 0u);
    wr32(m, a3 + 0x0018u, 0x00000080u);
    wr32(m, a3 + 0x001Cu, 0u);

    /* 0x0739B8 move.w $11c(a4),d0 ; 0x0739BC lsl.w #$8,d0 ; 0x0739BE move.w d0,$2(a3) */
    w = (uint16_t)(rd16(m, a4 + 0x011Cu) << 8);
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a3 + 0x0002u, w);

    /* 0x0739C2 movem.l $100(a4),d0-d2 ; 0x0739C8 movem.l d0-d2,$8(a3) */
    d0 = rd32(m, a4 + 0x0100u);
    d1 = rd32(m, a4 + 0x0104u);
    d2 = rd32(m, a4 + 0x0108u);
    wr32(m, a3 + 0x0008u, d0);
    wr32(m, a3 + 0x000Cu, d1);
    wr32(m, a3 + 0x0010u, d2);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;

    /* 0x0739CE moveq #$a,d3 ; 0x0739D0 move.l #$d0000000,d4 ; 0x0739D6 jsr $3a606.l */
    r->d[3] = 0x0000000Au;
    r->d[4] = 0xD0000000u;
    push_long(m, r, 0x000739DCu);
    if (s03A606(m, r) != 0) {
        /* 0x0739DE movem.l $18(a4),d0-d2 ; 0x0739E4 movem.l d0-d2,$18(a1) */
        d0 = rd32(m, a4 + 0x0018u);
        d1 = rd32(m, a4 + 0x001Cu);
        d2 = rd32(m, a4 + 0x0020u);
        wr32(m, r->a[1] + 0x0018u, d0);
        wr32(m, r->a[1] + 0x001Cu, d1);
        wr32(m, r->a[1] + 0x0020u, d2);
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
    }

    /* 0x0739EA addi.l #$e,$18(a3) ; 0x0739F2 cmpi.l #$1a0,$18(a3) ; 0x0739FA ble.b $73a0c */
    d0 = rd32(m, a3 + 0x0018u) + 0x0Eu;
    wr32(m, a3 + 0x0018u, d0);
    if ((int32_t)d0 > 0x01A0) {
        /* 0x0739FC (no capture reaches it yet, not counted) */
        wr32(m, a3 + 0x0018u, 0x000001A0u);
        wr32(m, a3 + 0x0004u, 0x00073A2Cu);
    }

    /* 0x073A0C subi.l #$a,$14(a3) ; 0x073A14 cmpi.l #$ffffff40,$14(a3) ; 0x073A1C bge.w $73b00 */
    d0 = rd32(m, a3 + 0x0014u) - 0x0Au;
    wr32(m, a3 + 0x0014u, d0);
    if ((int32_t)d0 < -0x00C0) {
        /* 0x073A20 (no capture reaches it yet, not counted) */
        wr32(m, a3 + 0x0014u, 0xFFFFFF40u);
    }

    /* 0x073B00 addi.l #$a,$1c(a3) ; 0x073B08 cmpi.l #$200,$1c(a3) ; 0x073B10 ble.b $73b1a */
    d0 = rd32(m, a3 + 0x001Cu) + 0x0Au;
    wr32(m, a3 + 0x001Cu, d0);
    if ((int32_t)d0 > 0x0200) {
        /* 0x073B12 (no capture reaches it yet, not counted) */
        wr32(m, a3 + 0x001Cu, 0x00000200u);
    }

    /* 0x073B1A movem.l $14(a3),d0-d2 ; 0x073B20..0x073B28 add.l dn,$n(a3) */
    d0 = rd32(m, a3 + 0x0014u);
    d1 = rd32(m, a3 + 0x0018u);
    d2 = rd32(m, a3 + 0x001Cu);
    wr32(m, a3 + 0x0008u, rd32(m, a3 + 0x0008u) + d0);
    wr32(m, a3 + 0x000Cu, rd32(m, a3 + 0x000Cu) + d1);
    wr32(m, a3 + 0x0010u, rd32(m, a3 + 0x0010u) + d2);

    /* 0x073B2C lea.l $c3804.l,a0 ; 0x073B32 movem.l $8(a3),d0-d2 */
    r->a[0] = 0x000C3804u;
    r->d[0] = rd32(m, a3 + 0x0008u);
    r->d[1] = rd32(m, a3 + 0x000Cu);
    r->d[2] = rd32(m, a3 + 0x0010u);
    /* 0x073B38 move.w $46(a4),d3 ; 0x073B3C moveq #$0,d5 ; 0x073B3E move.b $2(a3),d5 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));
    r->d[5] = rd8(m, a3 + 0x0002u);
    /* 0x073B42 jmp $29bd8.l */
    return Gl_029BD8(m, r);
}
