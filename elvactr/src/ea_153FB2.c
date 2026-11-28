/* ROM 0x153FB2: Read object control input, start motion, and select its floor sound. */
#include "ea_auto.h"

/* The drafts pass the condition codes between translated ROM helpers. */
enum {
    CARRY = 1u, OVERFLOW = 2u, ZERO = 4u, NEGATIVE = 8u, EXTEND = 16u
};

static uint32_t width_mask(unsigned bits)
{
    return UINT32_MAX >> (32u - bits);
}

static int signed_less(unsigned cc)
{
    return ((cc & NEGATIVE) != 0u) != ((cc & OVERFLOW) != 0u);
}

static unsigned logic_cc(unsigned cc, uint32_t result, unsigned bits)
{
    const uint32_t sign = 1u << (bits - 1u);
    result &= width_mask(bits);
    return (cc & EXTEND) | (result == 0u ? ZERO : 0u)
           | (result & sign ? NEGATIVE : 0u);
}

static uint32_t alu(unsigned *cc, uint32_t lhs, uint32_t rhs,
                    unsigned bits, int subtract, int set_extend)
{
    const uint32_t mask = width_mask(bits);
    const uint32_t sign = 1u << (bits - 1u);
    lhs &= mask;
    rhs &= mask;
    const uint32_t result = (subtract ? lhs - rhs : lhs + rhs) & mask;
    const int carry = subtract ? lhs < rhs : rhs > mask - lhs;
    const uint32_t overflow = (lhs ^ result) & (subtract ? lhs ^ rhs : ~(lhs ^ rhs));
    *cc = logic_cc(*cc, result, bits) | (carry ? CARRY : 0u)
          | (overflow & sign ? OVERFLOW : 0u);
    if (set_extend)
        *cc = (*cc & ~EXTEND) | (carry ? EXTEND : 0u);
    return result;
}

enum shift_op { SHIFT_ASR, SHIFT_ASL, SHIFT_LSR, SHIFT_LSL, SHIFT_ROL, SHIFT_ROR };

static uint32_t shift(unsigned *cc, uint32_t value, unsigned count,
                      unsigned bits, enum shift_op op)
{
    const uint32_t mask = width_mask(bits);
    const uint32_t sign = 1u << (bits - 1u);
    const int rotate = op == SHIFT_ROL || op == SHIFT_ROR;
    unsigned carry = 0u;
    unsigned overflow = 0u;

    count &= 63u;
    value &= mask;
    for (unsigned i = 0; i < count; ++i) {
        if (op == SHIFT_ASR || op == SHIFT_LSR || op == SHIFT_ROR) {
            carry = value & 1u;
            const uint32_t top = op == SHIFT_ASR ? value & sign
                                 : op == SHIFT_ROR && carry ? sign : 0u;
            value = (value >> 1) | top;
        } else {
            carry = (value & sign) != 0u;
            value = ((value << 1) | (op == SHIFT_ROL ? carry : 0u)) & mask;
            if (op == SHIFT_ASL && carry != ((value & sign) != 0u))
                overflow = OVERFLOW;
        }
    }
    *cc = logic_cc(*cc, value, bits) | (carry ? CARRY : 0u) | overflow;
    if (count && !rotate)
        *cc = (*cc & ~EXTEND) | (carry ? EXTEND : 0u);
    return value;
}

static uint32_t memory_field(const f3mem_t *m, uint32_t address,
                             int32_t offset, unsigned width)
{
    unsigned bit = (uint32_t)offset & 7u;
    address += (uint32_t)((offset - (int32_t)bit) / 8);
    uint64_t bytes = 0u;
    const unsigned count = (bit + width + 7u) / 8u;
    for (unsigned i = 0; i < count; ++i)
        bytes = (bytes << 8) | rd8(m, address + i);
    return (uint32_t)(bytes >> (count * 8u - bit - width)) & width_mask(width);
}

static unsigned range_cc(const f3mem_t *m, unsigned cc, uint32_t address,
                         int32_t value, unsigned bits)
{
    int32_t low, high;
    if (bits == 16u) {
        low = (int16_t)rd16(m, address);
        high = (int16_t)rd16(m, address + 2u);
    } else if (bits == 8u) {
        low = (int8_t)rd8(m, address);
        high = (int8_t)rd8(m, address + 1u);
    } else {
        low = (int32_t)rd32(m, address);
        high = (int32_t)rd32(m, address + 4u);
    }
    const int outside = low <= high ? value < low || value > high
                                    : value > high && value < low;
    return (cc & ~(ZERO | CARRY)) | (outside ? CARRY : 0u)
           | (value == low || value == high ? ZERO : 0u);
}

static int rom_002F3A(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_002F8E(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_003024(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_00307A(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_003134(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_003706(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_00393C(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0039C0(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0039F0(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0A68FE(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0A6954(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BDE8C(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_14F316(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_14F392(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_14F41E(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_14FA3C(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_15033C(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_15039A(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_15073C(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_150B26(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_150B5A(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_15DA7C(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_15DA8A(const f3mem_t *m, f3regs_t *r, unsigned *cc);

static int rom_002F3A(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 002F3A movem.l d0-d2/a0-a2, -(a7) */
    push_movem(m, r, 0x0707u);
    /* 002F3E tst.b -$7eb0(a5) */
    *cc = logic_cc(*cc, rd8(m, r->a[5] - 0x7EB0u), 8u);
    /* 002F42 bne.b $2f7e */
    if (!(*cc & ZERO))
        goto L_002F7E;
    /* 002F44 move.w $1c(a7), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 0x1Cu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 002F48 bmi.b $2f7e */
    if ((*cc & NEGATIVE))
        goto L_002F7E;
    /* 002F4A move.w $8334.l, d2 */
    r->d[2] = set_word(r->d[2], rd16(m, 0x8334u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 002F50 cmp.w d2, d0 */
    (void)alu(cc, r->d[0], r->d[2], 16u, 1, 0);
    /* 002F52 bgt.b $2f7e */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_002F7E;
    /* 002F54 lea.l $c00000.l, a1 */
    r->a[1] = 0xC00000u;
    /* 002F5A move.w $480(a1), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[1] + 0x480u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 002F5E lsr.w #$1, d1 */
    r->d[1] = set_word(r->d[1], shift(cc, r->d[1], 0x1u, 16u, SHIFT_LSR));
    /* 002F60 movea.l -$7eb4(a5), a0 */
    r->a[0] = rd32(m, r->a[5] - 0x7EB4u);
    /* 002F64 movea.l (a0, d0.w * 4), a0 */
    r->a[0] = rd32(m, r->a[0] + ((int16_t)r->d[0] * 4));
    /* 002F68 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 002F6A move.b (a0)+, d0 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 002F6C move.w $2f84(pc, d0.w), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x2F6Eu + ((int16_t)r->d[0] * 2) + 0x16u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 002F74 jsr $2f84(pc, d0.w) */
    address = 0x2F76u + (int16_t)r->d[0] + 0xEu;
    push_long(m, r, 0x2F78u);
    switch (address) {
    case 0x002F8Eu:
        if (rom_002F8E(m, r, cc) < 0)
            return -1;
        break;
    case 0x003024u:
        if (rom_003024(m, r, cc) < 0)
            return -1;
        break;
    case 0x00307Au:
        if (rom_00307A(m, r, cc) < 0)
            return -1;
        break;
    case 0x00311Eu:
        if (Ea_00311E(m, r) < 0)
            return -1;
        break;
    case 0x003134u:
        if (rom_003134(m, r, cc) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    /* 002F78 add.w d1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[1], 16u, 0, 1));
    /* 002F7A move.w d1, $480(a1) */
    value = r->d[1];
    wr16(m, r->a[1] + 0x480u, value);
    *cc = logic_cc(*cc, value, 16u);
L_002F7E:
    /* 002F7E movem.l (a7)+, d0-d2/a0-a2 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    /* 002F82 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_002F8E(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 002F8E moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 002F90 move.b (a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0]));
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 002F92 bmi.b $2fd0 */
    if ((*cc & NEGATIVE))
        goto L_002FD0;
    /* 002F94 lea.l -$7eac(a5), a2 */
    r->a[2] = r->a[5] - 0x7EACu;
    /* 002F98 move.b (a0), (a2, d0.w) */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2] + (int16_t)r->d[0], value);
    *cc = logic_cc(*cc, value, 8u);
    /* 002F9C lea.l -$7e2c(a5), a2 */
    r->a[2] = r->a[5] - 0x7E2Cu;
    /* 002FA0 move.w #$381, (a2)+ */
    value = 0x381u;
    wr16(m, r->a[2], value);
    r->a[2] += 2u;
    *cc = logic_cc(*cc, value, 16u);
    /* 002FA4 move.b (a0), (a2)+ */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 002FA6 bsr.w $2e8c */
    push_long(m, r, 0x2FAAu);
    if (Ea_002E8C(m, r) < 0)
        return -1;
    /* 002FAA clr.w -$7e1c(a5) */
    value = 0u;
    wr16(m, r->a[5] - 0x7E1Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 002FAE clr.w -$7e1a(a5) */
    value = 0u;
    wr16(m, r->a[5] - 0x7E1Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 002FB2 move.b $1(a0), -$7e19(a5) */
    value = rd8(m, r->a[0] + 0x1u);
    wr8(m, r->a[5] - 0x7E19u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 002FB8 bsr.w $3706 */
    push_long(m, r, 0x2FBCu);
    if (rom_003706(m, r, cc) < 0)
        return -1;
    /* 002FBC lea.l -$7e2c(a5), a2 */
    r->a[2] = r->a[5] - 0x7E2Cu;
    /* 002FC0 move.w #$486, (a2)+ */
    value = 0x486u;
    wr16(m, r->a[2], value);
    r->a[2] += 2u;
    *cc = logic_cc(*cc, value, 16u);
    /* 002FC4 move.b (a0), (a2)+ */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 002FC6 move.b -$7e18(a5), (a2)+ */
    value = rd8(m, r->a[5] - 0x7E18u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 002FCA bsr.w $2e8c */
    push_long(m, r, 0x2FCEu);
    if (Ea_002E8C(m, r) < 0)
        return -1;
    /* 002FCE rts */
    r->a[7] += 4u;
    return 0;
L_002FD0:
    /* 002FD0 andi.b #$7f, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 0x7Fu);
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 002FD4 lea.l -$7eac(a5), a2 */
    r->a[2] = r->a[5] - 0x7EACu;
    /* 002FD8 move.b (a0), (a2, d0.w) */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2] + (int16_t)r->d[0], value);
    *cc = logic_cc(*cc, value, 8u);
    /* 002FDC move.b d0, d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(r->d[0]);
    *cc = logic_cc(*cc, r->d[2], 8u);
    /* 002FDE lea.l -$7e2c(a5), a2 */
    r->a[2] = r->a[5] - 0x7E2Cu;
    /* 002FE2 move.w #$381, (a2)+ */
    value = 0x381u;
    wr16(m, r->a[2], value);
    r->a[2] += 2u;
    *cc = logic_cc(*cc, value, 16u);
    /* 002FE6 move.b (a0), (a2)+ */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 002FE8 bsr.w $2e8c */
    push_long(m, r, 0x2FECu);
    if (Ea_002E8C(m, r) < 0)
        return -1;
    /* 002FEC clr.w -$7e1c(a5) */
    value = 0u;
    wr16(m, r->a[5] - 0x7E1Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 002FF0 clr.w -$7e1a(a5) */
    value = 0u;
    wr16(m, r->a[5] - 0x7E1Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 002FF4 move.b $1(a0), -$7e19(a5) */
    value = rd8(m, r->a[0] + 0x1u);
    wr8(m, r->a[5] - 0x7E19u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 002FFA bsr.w $3706 */
    push_long(m, r, 0x2FFEu);
    if (rom_003706(m, r, cc) < 0)
        return -1;
    /* 002FFE lea.l -$7e2c(a5), a2 */
    r->a[2] = r->a[5] - 0x7E2Cu;
    /* 003002 move.w #$486, (a2)+ */
    value = 0x486u;
    wr16(m, r->a[2], value);
    r->a[2] += 2u;
    *cc = logic_cc(*cc, value, 16u);
    /* 003006 move.b (a0), (a2)+ */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 003008 move.b -$7e18(a5), (a2)+ */
    value = rd8(m, r->a[5] - 0x7E18u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 00300C bsr.w $2e8c */
    push_long(m, r, 0x3010u);
    if (Ea_002E8C(m, r) < 0)
        return -1;
    /* 003010 lea.l -$7e2c(a5), a2 */
    r->a[2] = r->a[5] - 0x7E2Cu;
    /* 003014 move.w #$486, (a2)+ */
    value = 0x486u;
    wr16(m, r->a[2], value);
    r->a[2] += 2u;
    *cc = logic_cc(*cc, value, 16u);
    /* 003018 move.b d2, (a2)+ */
    value = r->d[2];
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 00301A move.b -$7e18(a5), (a2)+ */
    value = rd8(m, r->a[5] - 0x7E18u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 00301E bsr.w $2e8c */
    push_long(m, r, 0x3022u);
    if (Ea_002E8C(m, r) < 0)
        return -1;
    /* 003022 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_003024(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 003024 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 003026 move.b (a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0]));
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 003028 andi.w #$7f, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x7Fu);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 00302C lea.l -$7eac(a5), a2 */
    r->a[2] = r->a[5] - 0x7EACu;
    /* 003030 move.b (a0), (a2, d0.w) */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2] + (int16_t)r->d[0], value);
    *cc = logic_cc(*cc, value, 8u);
    /* 003034 lea.l -$7e2c(a5), a2 */
    r->a[2] = r->a[5] - 0x7E2Cu;
    /* 003038 move.w #$381, (a2)+ */
    value = 0x381u;
    wr16(m, r->a[2], value);
    r->a[2] += 2u;
    *cc = logic_cc(*cc, value, 16u);
    /* 00303C move.b (a0), (a2)+ */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 00303E bsr.w $2e8c */
    push_long(m, r, 0x3042u);
    if (Ea_002E8C(m, r) < 0)
        return -1;
    /* 003042 clr.w -$7e1c(a5) */
    value = 0u;
    wr16(m, r->a[5] - 0x7E1Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 003046 clr.w -$7e1a(a5) */
    value = 0u;
    wr16(m, r->a[5] - 0x7E1Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 00304A move.b $1(a0), -$7e19(a5) */
    value = rd8(m, r->a[0] + 0x1u);
    wr8(m, r->a[5] - 0x7E19u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 003050 bsr.w $3706 */
    push_long(m, r, 0x3054u);
    if (rom_003706(m, r, cc) < 0)
        return -1;
    /* 003054 lea.l -$7e2c(a5), a2 */
    r->a[2] = r->a[5] - 0x7E2Cu;
    /* 003058 move.w #$486, (a2)+ */
    value = 0x486u;
    wr16(m, r->a[2], value);
    r->a[2] += 2u;
    *cc = logic_cc(*cc, value, 16u);
    /* 00305C move.b (a0), (a2)+ */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 00305E move.b -$7e18(a5), (a2)+ */
    value = rd8(m, r->a[5] - 0x7E18u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 003062 bsr.w $2e8c */
    push_long(m, r, 0x3066u);
    if (Ea_002E8C(m, r) < 0)
        return -1;
    /* 003066 lea.l -$7e2c(a5), a2 */
    r->a[2] = r->a[5] - 0x7E2Cu;
    /* 00306A move.w #$488, (a2)+ */
    value = 0x488u;
    wr16(m, r->a[2], value);
    r->a[2] += 2u;
    *cc = logic_cc(*cc, value, 16u);
    /* 00306E move.b (a0), (a2)+ */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 003070 move.b $2(a0), (a2)+ */
    value = rd8(m, r->a[0] + 0x2u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 003074 bsr.w $2e8c */
    push_long(m, r, 0x3078u);
    if (Ea_002E8C(m, r) < 0)
        return -1;
    /* 003078 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_00307A(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 00307A moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 00307C move.b (a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0]));
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 00307E subi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 1, 1));
    /* 003082 asl.w #$3, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x3u, 16u, SHIFT_ASL));
    /* 003084 add.b $2(a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(alu(cc, r->d[0], rd8(m, r->a[0] + 0x2u), 8u, 0, 1));
    /* 003088 pea.l $9eae(a5, d0.w * 2) */
    push_long(m, r, r->a[5] - 0x6152u + ((int16_t)r->d[0] * 2));
    /* 00308E pea.l $9e8f(a5, d0.w) */
    push_long(m, r, r->a[5] - 0x6171u + (int16_t)r->d[0]);
    /* 003094 tst.w $9eae(a5, d0.w * 2) */
    *cc = logic_cc(*cc, rd16(m, r->a[5] - 0x6152u + ((int16_t)r->d[0] * 2)), 16u);
    /* 00309A beq.b $30b8 */
    if ((*cc & ZERO))
        goto L_0030B8;
    /* 00309C move.b $9e8f(a5, d0.w), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] - 0x6171u + (int16_t)r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 0030A2 beq.b $30b8 */
    if ((*cc & ZERO))
        goto L_0030B8;
    /* 0030A4 lea.l -$7e2c(a5), a2 */
    r->a[2] = r->a[5] - 0x7E2Cu;
    /* 0030A8 move.w #$58f, (a2)+ */
    value = 0x58Fu;
    wr16(m, r->a[2], value);
    r->a[2] += 2u;
    *cc = logic_cc(*cc, value, 16u);
    /* 0030AC move.b (a0), (a2)+ */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0030AE move.b $2(a0), (a2)+ */
    value = rd8(m, r->a[0] + 0x2u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0030B2 move.b d0, (a2)+ */
    value = r->d[0];
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0030B4 bsr.w $2e8c */
    push_long(m, r, 0x30B8u);
    if (Ea_002E8C(m, r) < 0)
        return -1;
L_0030B8:
    /* 0030B8 lea.l -$7e2c(a5), a2 */
    r->a[2] = r->a[5] - 0x7E2Cu;
    /* 0030BC move.w #$68d, (a2)+ */
    value = 0x68Du;
    wr16(m, r->a[2], value);
    r->a[2] += 2u;
    *cc = logic_cc(*cc, value, 16u);
    /* 0030C0 move.b (a0), (a2)+ */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0030C2 move.b $2(a0), (a2)+ */
    value = rd8(m, r->a[0] + 0x2u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0030C6 move.b $3(a0), (a2)+ */
    value = rd8(m, r->a[0] + 0x3u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0030CA move.b $4(a0), (a2)+ */
    value = rd8(m, r->a[0] + 0x4u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0030CE bsr.w $2e8c */
    push_long(m, r, 0x30D2u);
    if (Ea_002E8C(m, r) < 0)
        return -1;
    /* 0030D2 move.w #$ffff, -$7e1c(a5) */
    value = 0xFFFFu;
    wr16(m, r->a[5] - 0x7E1Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0030D8 clr.w -$7e1a(a5) */
    value = 0u;
    wr16(m, r->a[5] - 0x7E1Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0030DC move.b $1(a0), -$7e19(a5) */
    value = rd8(m, r->a[0] + 0x1u);
    wr8(m, r->a[5] - 0x7E19u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 0030E2 bsr.w $3706 */
    push_long(m, r, 0x30E6u);
    if (rom_003706(m, r, cc) < 0)
        return -1;
    /* 0030E6 lea.l -$7e2c(a5), a2 */
    r->a[2] = r->a[5] - 0x7E2Cu;
    /* 0030EA move.w #$68e, (a2)+ */
    value = 0x68Eu;
    wr16(m, r->a[2], value);
    r->a[2] += 2u;
    *cc = logic_cc(*cc, value, 16u);
    /* 0030EE move.b (a0), (a2)+ */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0030F0 move.b $2(a0), (a2)+ */
    value = rd8(m, r->a[0] + 0x2u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0030F4 move.b $5(a0), (a2)+ */
    value = rd8(m, r->a[0] + 0x5u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0030F8 move.b -$7e18(a5), (a2)+ */
    value = rd8(m, r->a[5] - 0x7E18u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0030FC bsr.w $2e8c */
    push_long(m, r, 0x3100u);
    if (Ea_002E8C(m, r) < 0)
        return -1;
    /* 003100 movea.l (a7)+, a2 */
    value = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[2] = value;
    /* 003102 move.b $5(a0), (a2) */
    value = rd8(m, r->a[0] + 0x5u);
    wr8(m, r->a[2], value);
    *cc = logic_cc(*cc, value, 8u);
    /* 003106 movea.l (a7)+, a2 */
    value = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[2] = value;
    /* 003108 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 00310A move.b $6(a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0] + 0x6u));
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 00310E ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 003110 bmi.b $311a */
    if ((*cc & NEGATIVE))
        goto L_00311A;
    /* 003112 bne.b $3116 */
    if (!(*cc & ZERO))
        goto L_003116;
    /* 003114 moveq #$1, d0 */
    r->d[0] = 0x1u;
    *cc = logic_cc(*cc, r->d[0], 32u);
L_003116:
    /* 003116 muls.w #$3c, d0 */
    r->d[0] = (int16_t)r->d[0] * (int32_t)(int16_t)(0x3Cu);
    *cc = logic_cc(*cc, r->d[0], 32u);
L_00311A:
    /* 00311A move.w d0, (a2) */
    value = r->d[0];
    wr16(m, r->a[2], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 00311C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_003134(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    (void)m;
    (void)cc;

    /* 003134 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_003706(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 003706 movem.l d0, -(a7) */
    push_movem(m, r, 0x0001u);
    /* 00370A moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 00370C move.w -$7f2a(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x7F2Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 003710 tst.w -$7e1c(a5) */
    *cc = logic_cc(*cc, rd16(m, r->a[5] - 0x7E1Cu), 16u);
    /* 003714 beq.b $3728 */
    if ((*cc & ZERO))
        goto L_003728;
    /* 003716 subi.w #$20, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x20u, 16u, 1, 1));
    /* 00371A bge.b $373c */
    if (!signed_less(*cc))
        goto L_00373C;
    /* 00371C muls.w -$7e1a(a5), d0 */
    r->d[0] = (int16_t)r->d[0] * (int32_t)(int16_t)(rd16(m, r->a[5] - 0x7E1Au));
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 003720 asr.w #$8, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x8u, 16u, SHIFT_ASR));
    /* 003722 add.w -$7e1a(a5), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[5] - 0x7E1Au), 16u, 0, 1));
    /* 003726 bra.b $3740 */
    goto L_003740;
L_003728:
    /* 003728 subi.w #$20, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x20u, 16u, 1, 1));
    /* 00372C ble.b $373c */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_00373C;
    /* 00372E muls.w -$7e1a(a5), d0 */
    r->d[0] = (int16_t)r->d[0] * (int32_t)(int16_t)(rd16(m, r->a[5] - 0x7E1Au));
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 003732 asr.w #$8, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x8u, 16u, SHIFT_ASR));
    /* 003734 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 003736 add.w -$7e1a(a5), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[5] - 0x7E1Au), 16u, 0, 1));
    /* 00373A bra.b $3740 */
    goto L_003740;
L_00373C:
    /* 00373C move.w -$7e1a(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x7E1Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
L_003740:
    /* 003740 andi.b #$7f, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 0x7Fu);
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 003744 move.b d0, -$7e18(a5) */
    value = r->d[0];
    wr8(m, r->a[5] - 0x7E18u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 003748 movem.l (a7)+, d0 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[7] += 4u;
    /* 00374C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_00393C(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 00393C movem.l d1-d2/a0-a2/a4, -(a7) */
    push_movem(m, r, 0x1706u);
    /* 003940 bsr.w $39c0 */
    push_long(m, r, 0x3944u);
    if (rom_0039C0(m, r, cc) < 0)
        return -1;
    /* 003944 movem.l d0, -(a7) */
    push_movem(m, r, 0x0001u);
    /* 003948 tst.l d0 */
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 00394A beq.b $39b6 */
    if ((*cc & ZERO))
        goto L_0039B6;
    /* 00394C jsr $a68fe.l */
    push_long(m, r, 0x3952u);
    if (rom_0A68FE(m, r, cc) < 0)
        return -1;
    /* 003952 tst.l d0 */
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 003954 beq.b $39b6 */
    if ((*cc & ZERO))
        goto L_0039B6;
    /* 003956 addq.w #$1, -$60f0(a5) */
    wr16(m, r->a[5] - 0x60F0u, alu(cc, rd16(m, r->a[5] - 0x60F0u), 0x1u, 16u, 0, 1));
    /* 00395A move.l #$0, $38(a4) */
    value = 0x0u;
    wr32(m, r->a[4] + 0x38u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 003962 move.l -$60e2(a5), d1 */
    r->d[1] = rd32(m, r->a[5] - 0x60E2u);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 003966 bne.b $396c */
    if (!(*cc & ZERO))
        goto L_00396C;
    /* 003968 move.l a4, -$60e6(a5) */
    value = r->a[4];
    wr32(m, r->a[5] - 0x60E6u, value);
    *cc = logic_cc(*cc, value, 32u);
L_00396C:
    /* 00396C move.l a4, -$60e2(a5) */
    value = r->a[4];
    wr32(m, r->a[5] - 0x60E2u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 003970 move.l d1, $34(a4) */
    value = r->d[1];
    wr32(m, r->a[4] + 0x34u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 003974 beq.b $397c */
    if ((*cc & ZERO))
        goto L_00397C;
    /* 003976 movea.l d1, a0 */
    r->a[0] = r->d[1];
    /* 003978 move.l a4, $38(a0) */
    value = r->a[4];
    wr32(m, r->a[0] + 0x38u, value);
    *cc = logic_cc(*cc, value, 32u);
L_00397C:
    /* 00397C move.w -$60c0(a5), $5c(a4) */
    value = rd16(m, r->a[5] - 0x60C0u);
    wr16(m, r->a[4] + 0x5Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 003982 move.w $1bac(a5), $d2(a4) */
    value = rd16(m, r->a[5] + 0x1BACu);
    wr16(m, r->a[4] + 0xD2u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 003988 move.w -$60c6(a5), $46(a4) */
    value = rd16(m, r->a[5] - 0x60C6u);
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 00398E move.w -$60c4(a5), $4a(a4) */
    value = rd16(m, r->a[5] - 0x60C4u);
    wr16(m, r->a[4] + 0x4Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 003994 move.w -$60c2(a5), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] - 0x60C2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 003998 move.w d1, $5a(a4) */
    value = r->d[1];
    wr16(m, r->a[4] + 0x5Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 00399C subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
    /* 00399E andi.w #$ff, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] & 0xFFu);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0039A2 lea.l $a6352.l, a0 */
    r->a[0] = 0xA6352u;
    /* 0039A8 movea.l (a0, d1.w * 4), a1 */
    r->a[1] = rd32(m, r->a[0] + ((int16_t)r->d[1] * 4));
    /* 0039AC movem.l d0, -(a7) */
    push_movem(m, r, 0x0001u);
    /* 0039B0 jsr (a1) */
    address = r->a[1];
    push_long(m, r, 0x39B2u);
    switch (address) {
    case 0x15DA7Cu:
        if (rom_15DA7C(m, r, cc) < 0)
            return -1;
        break;
    case 0x15DA8Au:
        if (rom_15DA8A(m, r, cc) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    /* 0039B2 movem.l (a7)+, d0 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[7] += 4u;
L_0039B6:
    /* 0039B6 movem.l (a7)+, d0 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[7] += 4u;
    /* 0039BA movem.l (a7)+, d1-d2/a0-a2/a4 */
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[4] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    /* 0039BE rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0039C0(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0039C0 movea.l -$60ee(a5), a0 */
    r->a[0] = rd32(m, r->a[5] - 0x60EEu);
    /* 0039C4 cmpa.l #$403090, a0 */
    (void)alu(cc, r->a[0], 0x403090u, 32u, 1, 0);
    /* 0039CA bcc.b $39dc */
    if (!(*cc & CARRY))
        goto L_0039DC;
    /* 0039CC movea.l (a0), a4 */
    r->a[4] = rd32(m, r->a[0]);
    /* 0039CE move.l a4, d0 */
    r->d[0] = r->a[4];
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0039D0 clr.l (a0)+ */
    value = 0u;
    wr32(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 32u);
    r->a[0] += 4u;
    /* 0039D2 move.l a0, -$60ee(a5) */
    value = r->a[0];
    wr32(m, r->a[5] - 0x60EEu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0039D6 bsr.w $39e0 */
    push_long(m, r, 0x39DAu);
    if (Ea_0039E0(m, r) < 0)
        return -1;
    /* 0039DA bra.b $39de */
    goto L_0039DE;
L_0039DC:
    /* 0039DC moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
L_0039DE:
    /* 0039DE rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0039F0(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0039F0 movem.l d1, -(a7) */
    push_movem(m, r, 0x0002u);
    /* 0039F4 move.l $34(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x34u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0039F8 bne.b $3a0a */
    if (!(*cc & ZERO))
        goto L_003A0A;
    /* 0039FA move.l $38(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x38u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0039FE move.l d0, -$60e6(a5) */
    value = r->d[0];
    wr32(m, r->a[5] - 0x60E6u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 003A02 bne.b $3a12 */
    if (!(*cc & ZERO))
        goto L_003A12;
    /* 003A04 clr.l -$60e2(a5) */
    value = 0u;
    wr32(m, r->a[5] - 0x60E2u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 003A08 bra.b $3a12 */
    goto L_003A12;
L_003A0A:
    /* 003A0A movea.l d0, a0 */
    r->a[0] = r->d[0];
    /* 003A0C move.l $38(a4), $38(a0) */
    value = rd32(m, r->a[4] + 0x38u);
    wr32(m, r->a[0] + 0x38u, value);
    *cc = logic_cc(*cc, value, 32u);
L_003A12:
    /* 003A12 move.l $38(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x38u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 003A16 beq.b $3a22 */
    if ((*cc & ZERO))
        goto L_003A22;
    /* 003A18 movea.l d0, a0 */
    r->a[0] = r->d[0];
    /* 003A1A move.l $34(a4), $34(a0) */
    value = rd32(m, r->a[4] + 0x34u);
    wr32(m, r->a[0] + 0x34u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 003A20 bra.b $3a28 */
    goto L_003A28;
L_003A22:
    /* 003A22 move.l $34(a4), -$60e2(a5) */
    value = rd32(m, r->a[4] + 0x34u);
    wr32(m, r->a[5] - 0x60E2u, value);
    *cc = logic_cc(*cc, value, 32u);
L_003A28:
    /* 003A28 movea.l -$60ee(a5), a0 */
    r->a[0] = rd32(m, r->a[5] - 0x60EEu);
    /* 003A2C move.l a4, -(a0) */
    value = r->a[4];
    r->a[0] -= 4u;
    wr32(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 003A2E move.l a0, -$60ee(a5) */
    value = r->a[0];
    wr32(m, r->a[5] - 0x60EEu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 003A32 tst.l $4(a4) */
    *cc = logic_cc(*cc, rd32(m, r->a[4] + 0x4u), 32u);
    /* 003A36 beq.w $3a40 */
    if ((*cc & ZERO))
        goto L_003A40;
    /* 003A3A jsr $a6954.l */
    push_long(m, r, 0x3A40u);
    if (rom_0A6954(m, r, cc) < 0)
        return -1;
L_003A40:
    /* 003A40 subq.w #$1, -$60f0(a5) */
    wr16(m, r->a[5] - 0x60F0u, alu(cc, rd16(m, r->a[5] - 0x60F0u), 0x1u, 16u, 1, 1));
    /* 003A44 movem.l (a7)+, d1 */
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->a[7] += 4u;
    /* 003A48 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0A68FE(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0A68FE movea.l -$ae8(a5), a0 */
    r->a[0] = rd32(m, r->a[5] - 0xAE8u);
    /* 0A6902 cmpa.l #$407518, a0 */
    (void)alu(cc, r->a[0], 0x407518u, 32u, 1, 0);
    /* 0A6908 bcc.b $a6936 */
    if (!(*cc & CARRY))
        goto L_0A6936;
    /* 0A690A movea.l (a0), a1 */
    r->a[1] = rd32(m, r->a[0]);
    /* 0A690C move.l a1, d0 */
    r->d[0] = r->a[1];
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0A690E clr.l (a0)+ */
    value = 0u;
    wr32(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 32u);
    r->a[0] += 4u;
    /* 0A6910 move.l a0, -$ae8(a5) */
    value = r->a[0];
    wr32(m, r->a[5] - 0xAE8u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0A6914 move.l a1, $4(a4) */
    value = r->a[1];
    wr32(m, r->a[4] + 0x4u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0A6918 clr.w (a1) */
    value = 0u;
    wr16(m, r->a[1], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0A691A clr.w $8(a1) */
    value = 0u;
    wr16(m, r->a[1] + 0x8u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0A691E clr.w $4(a1) */
    value = 0u;
    wr16(m, r->a[1] + 0x4u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0A6922 clr.w $c(a1) */
    value = 0u;
    wr16(m, r->a[1] + 0xCu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0A6926 clr.w $10(a1) */
    value = 0u;
    wr16(m, r->a[1] + 0x10u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0A692A move.b #$ff, $12(a1) */
    value = 0xFFu;
    wr8(m, r->a[1] + 0x12u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 0A6930 clr.b $13(a1) */
    value = 0u;
    wr8(m, r->a[1] + 0x13u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 0A6934 bra.b $a6938 */
    goto L_0A6938;
L_0A6936:
    /* 0A6936 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
L_0A6938:
    /* 0A6938 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0A6954(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0A6954 move.l $4(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x4u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0A6958 beq.b $a6974 */
    if ((*cc & ZERO))
        goto L_0A6974;
    /* 0A695A movea.l d0, a1 */
    r->a[1] = r->d[0];
    /* 0A695C movea.l -$ae8(a5), a0 */
    r->a[0] = rd32(m, r->a[5] - 0xAE8u);
    /* 0A6960 move.l a1, -(a0) */
    value = r->a[1];
    r->a[0] -= 4u;
    wr32(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0A6962 move.l a0, -$ae8(a5) */
    value = r->a[0];
    wr32(m, r->a[5] - 0xAE8u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0A6966 move.b #$0, $13(a1) */
    value = 0x0u;
    wr8(m, r->a[1] + 0x13u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 0A696C move.l #$0, $4(a4) */
    value = 0x0u;
    wr32(m, r->a[4] + 0x4u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0A6974:
    /* 0A6974 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BDE8C(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 0BDE8C sub.w $9a6(a5), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[5] + 0x9A6u), 16u, 1, 1));
    /* 0BDE90 asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], shift(cc, r->d[1], 0x3u, 16u, SHIFT_ASR));
    /* 0BDE92 cmp.w $9aa(a5), d1 */
    (void)alu(cc, r->d[1], rd16(m, r->a[5] + 0x9AAu), 16u, 1, 0);
    /* 0BDE96 bcc.b $bdeb4 */
    if (!(*cc & CARRY))
        goto L_0BDEB4;
    /* 0BDE98 sub.w $9a4(a5), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[5] + 0x9A4u), 16u, 1, 1));
    /* 0BDE9C asr.w #$3, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x3u, 16u, SHIFT_ASR));
    /* 0BDE9E cmp.w $9a8(a5), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[5] + 0x9A8u), 16u, 1, 0);
    /* 0BDEA2 bcc.b $bdeb4 */
    if (!(*cc & CARRY))
        goto L_0BDEB4;
    /* 0BDEA4 ext.l d0 */
    r->d[0] = (int32_t)(int16_t)(r->d[0]);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BDEA6 lsl.l #$2, d0 */
    r->d[0] = shift(cc, r->d[0], 0x2u, 32u, SHIFT_LSL);
    /* 0BDEA8 movea.l ([$9a0, a5], d1.w * 4), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[5] + 0x9A0u) + ((int16_t)r->d[1] * 4));
    /* 0BDEAE bfextu (a0){0:4}, d0 */
    address = r->a[0];
    value = memory_field(m, address, (int32_t)r->d[0], 4u);
    *cc = logic_cc(*cc, value << (32u - (4u)), 32u);
    r->d[0] = value;
    /* 0BDEB2 rts */
    r->a[7] += 4u;
    return 0;
L_0BDEB4:
    /* 0BDEB4 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BDEB6 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_14F316(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 14F316 bsr.w $14f392 */
    push_long(m, r, 0x14F31Au);
    if (rom_14F392(m, r, cc) < 0)
        return -1;
    /* 14F31A bftst $5e(a4){1:1} */
    address = r->a[4] + 0x5Eu;
    value = memory_field(m, address, (int32_t)1u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 14F320 beq.b $14f346 */
    if ((*cc & ZERO))
        goto L_14F346;
    /* 14F322 bftst $5e(a4){2:1} */
    address = r->a[4] + 0x5Eu;
    value = memory_field(m, address, (int32_t)2u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 14F328 beq.w $14f346 */
    if ((*cc & ZERO))
        goto L_14F346;
    /* 14F32C bsr.w $14fa3c */
    push_long(m, r, 0x14F330u);
    if (rom_14FA3C(m, r, cc) < 0)
        return -1;
    /* 14F330 move.l #$3b96, $c(a4) */
    value = 0x3B96u;
    wr32(m, r->a[4] + 0xCu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 14F338 lea.l $34(a4), a0 */
    r->a[0] = r->a[4] + 0x34u;
    /* 14F33C move.l a0, $20(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x20u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 14F340 move.w #$1, $44(a4) */
    value = 0x1u;
    wr16(m, r->a[4] + 0x44u, value);
    *cc = logic_cc(*cc, value, 16u);
L_14F346:
    /* 14F346 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_14F392(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 14F392 move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 14F396 ble.w $14f3f6 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_14F3F6;
    /* 14F39A movea.l d0, a0 */
    r->a[0] = r->d[0];
    /* 14F39C move.w $4a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x4Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 14F3A0 sub.w $1bc6(a5), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[5] + 0x1BC6u), 16u, 1, 1));
    /* 14F3A4 move.w (a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0]));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 14F3A6 addq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 0, 1));
    /* 14F3A8 asl.w #$4, d1 */
    r->d[1] = set_word(r->d[1], shift(cc, r->d[1], 0x4u, 16u, SHIFT_ASL));
    /* 14F3AA cmpi.w #$ff18, d0 */
    (void)alu(cc, r->d[0], 0xFF18u, 16u, 1, 0);
    /* 14F3AE blt.w $14f3f0 */
    if (signed_less(*cc))
        goto L_14F3F0;
    /* 14F3B2 add.w d1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[1], 16u, 0, 1));
    /* 14F3B4 cmpi.w #$1d0, d0 */
    (void)alu(cc, r->d[0], 0x1D0u, 16u, 1, 0);
    /* 14F3B8 bgt.w $14f3f0 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_14F3F0;
    /* 14F3BC move.w $46(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x46u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 14F3C0 sub.w $1bc4(a5), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[5] + 0x1BC4u), 16u, 1, 1));
    /* 14F3C4 move.w $2(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 14F3C8 addq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 0, 1));
    /* 14F3CA asl.w #$3, d1 */
    r->d[1] = set_word(r->d[1], shift(cc, r->d[1], 0x3u, 16u, SHIFT_ASL));
    /* 14F3CC sub.w d1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[1], 16u, 1, 1));
    /* 14F3CE cmpi.w #$ff18, d0 */
    (void)alu(cc, r->d[0], 0xFF18u, 16u, 1, 0);
    /* 14F3D2 blt.w $14f3f0 */
    if (signed_less(*cc))
        goto L_14F3F0;
    /* 14F3D6 add.w d1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[1], 16u, 0, 1));
    /* 14F3D8 add.w d1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[1], 16u, 0, 1));
    /* 14F3DA cmpi.w #$228, d0 */
    (void)alu(cc, r->d[0], 0x228u, 16u, 1, 0);
    /* 14F3DE bgt.w $14f3f0 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_14F3F0;
    /* 14F3E2 bfclr $5e(a4){1:1} */
    address = r->a[4] + 0x5Eu;
    value = memory_field(m, address, (int32_t)1u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    wr8(m, address, rd8(m, address) & ~ 0x40u);
    /* 14F3E8 bfset $5e(a4){2:1} */
    address = r->a[4] + 0x5Eu;
    value = memory_field(m, address, (int32_t)2u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    wr8(m, address, rd8(m, address) | 0x20u);
    /* 14F3EE bra.b $14f3f6 */
    goto L_14F3F6;
L_14F3F0:
    /* 14F3F0 bfset $5e(a4){1:1} */
    address = r->a[4] + 0x5Eu;
    value = memory_field(m, address, (int32_t)1u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    wr8(m, address, rd8(m, address) | 0x40u);
L_14F3F6:
    /* 14F3F6 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_14F41E(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 14F41E link.w a6, #$0 */
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];
    /* 14F422 move.l a4, -(a7) */
    value = r->a[4];
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 14F424 movea.l $8(a6), a4 */
    r->a[4] = rd32(m, r->a[6] + 0x8u);
    /* 14F428 jsr $14fa3c(pc) */
    push_long(m, r, 0x14F42Cu);
    if (rom_14FA3C(m, r, cc) < 0)
        return -1;
    /* 14F42E jsr $3b96.l */
    push_long(m, r, 0x14F434u);
    if (Ea_003B96(m, r) < 0)
        return -1;
    /* 14F434 jsr $39f0.l */
    push_long(m, r, 0x14F43Au);
    if (rom_0039F0(m, r, cc) < 0)
        return -1;
    /* 14F43A movea.l (a7)+, a4 */
    value = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[4] = value;
    /* 14F43C unlk a6 */
    r->a[7] = r->a[6];
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 14F43E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_14FA3C(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 14FA3C tst.l $40(a4) */
    *cc = logic_cc(*cc, rd32(m, r->a[4] + 0x40u), 32u);
    /* 14FA40 beq.w $14fa4a */
    if ((*cc & ZERO))
        goto L_14FA4A;
    /* 14FA44 jsr $15073c(pc) */
    push_long(m, r, 0x14FA48u);
    if (rom_15073C(m, r, cc) < 0)
        return -1;
L_14FA4A:
    /* 14FA4A movea.l $38(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x38u);
L_14FA4E:
    /* 14FA4E tst.l a0 */
    *cc = logic_cc(*cc, r->a[0], 32u);
    /* 14FA50 beq.w $14fa84 */
    if ((*cc & ZERO))
        goto L_14FA84;
    /* 14FA54 cmpa.l $3c(a0), a4 */
    (void)alu(cc, r->a[4], rd32(m, r->a[0] + 0x3Cu), 32u, 1, 0);
    /* 14FA58 bne.w $14fa84 */
    if (!(*cc & ZERO))
        goto L_14FA84;
    /* 14FA5C tst.l (a0) */
    *cc = logic_cc(*cc, rd32(m, r->a[0]), 32u);
    /* 14FA5E beq.w $14fa84 */
    if ((*cc & ZERO))
        goto L_14FA84;
    /* 14FA62 bftst $5e(a0){14:1} */
    address = r->a[0] + 0x5Eu;
    value = memory_field(m, address, (int32_t)14u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 14FA68 beq.w $14fa84 */
    if ((*cc & ZERO))
        goto L_14FA84;
    /* 14FA6C movem.l d0/a0-a1, -(a7) */
    push_movem(m, r, 0x0301u);
    /* 14FA70 move.l a0, -(a7) */
    value = r->a[0];
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 14FA72 jsr $14f41e(pc) */
    push_long(m, r, 0x14FA76u);
    if (rom_14F41E(m, r, cc) < 0)
        return -1;
    /* 14FA76 lea.l $4(a7), a7 */
    r->a[7] = r->a[7] + 0x4u;
    /* 14FA7A movem.l (a7)+, d0/a0-a1 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 14FA7E movea.l $38(a0), a0 */
    r->a[0] = rd32(m, r->a[0] + 0x38u);
    /* 14FA82 bra.b $14fa4e */
    goto L_14FA4E;
L_14FA84:
    /* 14FA84 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_15033C(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 15033C movem.l d0/a1, -(a7) */
    push_movem(m, r, 0x0201u);
    /* 150340 movea.l $4(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x4u);
    /* 150344 lea.l -$842(a5), a1 */
    r->a[1] = r->a[5] - 0x842u;
    /* 150348 btst.b #$5, $10(a0) */
    value = rd8(m, r->a[0] + 0x10u);
    *cc = (*cc & ~ZERO) | ((value & (1u << ((0x5u) & 7u))) == 0u ? ZERO : 0u);
    /* 15034E bne.b $150394 */
    if (!(*cc & ZERO))
        goto L_150394;
    /* 150350 btst.b #$3, $10(a0) */
    value = rd8(m, r->a[0] + 0x10u);
    *cc = (*cc & ~ZERO) | ((value & (1u << ((0x3u) & 7u))) == 0u ? ZERO : 0u);
    /* 150356 beq.b $15035c */
    if ((*cc & ZERO))
        goto L_15035C;
    /* 150358 lea.l $9a(a5), a1 */
    r->a[1] = r->a[5] + 0x9Au;
L_15035C:
    /* 15035C lea.l $783c.l, a0 */
    r->a[0] = 0x783Cu;
    /* 150362 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 150364 move.w $5a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x5Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 150368 subi.w #$101, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x101u, 16u, 1, 1));
    /* 15036C move.l (a0, d0.w * 4), d1 */
    r->d[1] = rd32(m, r->a[0] + ((int16_t)r->d[0] * 4));
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 150370 move.w $4a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x4Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 150374 movem.l a0, -(a7) */
    push_movem(m, r, 0x0100u);
    /* 150378 bsr.w $15039a */
    push_long(m, r, 0x15037Cu);
    if (rom_15039A(m, r, cc) < 0)
        return -1;
    /* 15037C movem.l (a7)+, a0 */
    r->a[0] = rd32(m, r->a[7] + 0u);
    r->a[7] += 4u;
    /* 150380 beq.w $150386 */
    if ((*cc & ZERO))
        goto L_150386;
    /* 150384 asl.l #$1, d1 */
    r->d[1] = shift(cc, r->d[1], 0x1u, 32u, SHIFT_ASL);
L_150386:
    /* 150386 btst.b #$7, $10(a0) */
    value = rd8(m, r->a[0] + 0x10u);
    *cc = (*cc & ~ZERO) | ((value & (1u << ((0x7u) & 7u))) == 0u ? ZERO : 0u);
    /* 15038C beq.b $150390 */
    if ((*cc & ZERO))
        goto L_150390;
    /* 15038E asl.l #$1, d1 */
    r->d[1] = shift(cc, r->d[1], 0x1u, 32u, SHIFT_ASL);
L_150390:
    /* 150390 add.l d1, $62(a1) */
    wr32(m, r->a[1] + 0x62u, alu(cc, rd32(m, r->a[1] + 0x62u), r->d[1], 32u, 0, 1));
L_150394:
    /* 150394 movem.l (a7)+, d0/a1 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    /* 150398 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_15039A(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 15039A tst.w $3790(a5) */
    *cc = logic_cc(*cc, rd16(m, r->a[5] + 0x3790u), 16u);
    /* 15039E bne.w $1503be */
    if (!(*cc & ZERO))
        goto L_1503BE;
    /* 1503A2 lea.l $4a68(a5), a0 */
    r->a[0] = r->a[5] + 0x4A68u;
    /* 1503A6 sub.w $1bc6(a5), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[5] + 0x1BC6u), 16u, 1, 1));
    /* 1503AA cmpi.w #$bbbb, (a0, d0.w * 2) */
    (void)alu(cc, rd16(m, r->a[0] + ((int16_t)r->d[0] * 2)), 0xBBBBu, 16u, 1, 0);
    /* 1503B0 beq.w $1503c2 */
    if ((*cc & ZERO))
        goto L_1503C2;
    /* 1503B4 cmpi.w #$b0b, (a0, d0.w * 2) */
    (void)alu(cc, rd16(m, r->a[0] + ((int16_t)r->d[0] * 2)), 0xB0Bu, 16u, 1, 0);
    /* 1503BA beq.w $1503c2 */
    if ((*cc & ZERO))
        goto L_1503C2;
L_1503BE:
    /* 1503BE moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 1503C0 rts */
    r->a[7] += 4u;
    return 0;
L_1503C2:
    /* 1503C2 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 1503C4 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_15073C(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 15073C movem.l d0-d2/a0-a1, -(a7) */
    push_movem(m, r, 0x0307u);
    /* 150740 tst.l $d6(a4) */
    *cc = logic_cc(*cc, rd32(m, r->a[4] + 0xD6u), 32u);
    /* 150744 beq.w $15074e */
    if ((*cc & ZERO))
        goto L_15074E;
    /* 150748 movea.l $d6(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0xD6u);
    /* 15074C clr.l (a0) */
    value = 0u;
    wr32(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 32u);
L_15074E:
    /* 15074E movem.l (a7)+, d0-d2/a0-a1 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    /* 150752 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_150B26(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 150B26 move.w $46(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x46u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 150B2A sub.w $1bc4(a5), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[5] + 0x1BC4u), 16u, 1, 1));
    /* 150B2E cmp2.w $150b50(pc), d0 */
    *cc = range_cc(m, *cc, 0x150B52u, (int32_t)(int16_t)(r->d[0]), 16u);
    /* 150B34 bcs.w $150b4e */
    if ((*cc & CARRY))
        goto L_150B4E;
    /* 150B38 move.w $4a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x4Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 150B3C sub.w $1bc6(a5), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[5] + 0x1BC6u), 16u, 1, 1));
    /* 150B40 cmp2.w $150b54(pc), d0 */
    *cc = range_cc(m, *cc, 0x150B56u, (int32_t)(int16_t)(r->d[0]), 16u);
    /* 150B46 bcs.w $150b4e */
    if ((*cc & CARRY))
        goto L_150B4E;
    /* 150B4A moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 150B4C rts */
    r->a[7] += 4u;
    return 0;
L_150B4E:
    /* 150B4E moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 150B50 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_150B5A(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 150B5A movea.l $4(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x4u);
    /* 150B5E tst.w $10(a0) */
    *cc = logic_cc(*cc, rd16(m, r->a[0] + 0x10u), 16u);
    /* 150B62 beq.w $150c7a */
    if ((*cc & ZERO))
        goto L_150C7A;
    /* 150B66 btst.b #$0, $11(a0) */
    value = rd8(m, r->a[0] + 0x11u);
    *cc = (*cc & ~ZERO) | ((value & (1u << ((0x0u) & 7u))) == 0u ? ZERO : 0u);
    /* 150B6C bne.w $150c08 */
    if (!(*cc & ZERO))
        goto L_150C08;
    /* 150B70 btst.b #$7, $10(a0) */
    value = rd8(m, r->a[0] + 0x10u);
    *cc = (*cc & ~ZERO) | ((value & (1u << ((0x7u) & 7u))) == 0u ? ZERO : 0u);
    /* 150B76 beq.w $150c08 */
    if ((*cc & ZERO))
        goto L_150C08;
    /* 150B7A btst.b #$1, $10(a0) */
    value = rd8(m, r->a[0] + 0x10u);
    *cc = (*cc & ~ZERO) | ((value & (1u << ((0x1u) & 7u))) == 0u ? ZERO : 0u);
    /* 150B80 beq.w $150b9e */
    if ((*cc & ZERO))
        goto L_150B9E;
    /* 150B84 move.w $14(a0), -$60c6(a5) */
    value = rd16(m, r->a[0] + 0x14u);
    wr16(m, r->a[5] - 0x60C6u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 150B8A move.w $16(a0), -$60c4(a5) */
    value = rd16(m, r->a[0] + 0x16u);
    wr16(m, r->a[5] - 0x60C4u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 150B90 move.w #$159, -$60c2(a5) */
    value = 0x159u;
    wr16(m, r->a[5] - 0x60C2u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 150B96 jsr $393c.l */
    push_long(m, r, 0x150B9Cu);
    if (rom_00393C(m, r, cc) < 0)
        return -1;
    /* 150B9C bra.b $150bb6 */
    goto L_150BB6;
L_150B9E:
    /* 150B9E move.w $14(a0), -$60c6(a5) */
    value = rd16(m, r->a[0] + 0x14u);
    wr16(m, r->a[5] - 0x60C6u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 150BA4 move.w $16(a0), -$60c4(a5) */
    value = rd16(m, r->a[0] + 0x16u);
    wr16(m, r->a[5] - 0x60C4u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 150BAA move.w #$15a, -$60c2(a5) */
    value = 0x15Au;
    wr16(m, r->a[5] - 0x60C2u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 150BB0 jsr $393c.l */
    push_long(m, r, 0x150BB6u);
    if (rom_00393C(m, r, cc) < 0)
        return -1;
L_150BB6:
    /* 150BB6 movem.l d0-d1/a0, -(a7) */
    push_movem(m, r, 0x0103u);
    /* 150BBA jsr $150b26(pc) */
    push_long(m, r, 0x150BBEu);
    if (rom_150B26(m, r, cc) < 0)
        return -1;
    /* 150BBE bne.w $150bfe */
    if (!(*cc & ZERO))
        goto L_150BFE;
    /* 150BC2 move.w $4a(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x4Au));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 150BC6 move.w $46(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x46u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 150BCA jsr $bde8c.l */
    push_long(m, r, 0x150BD0u);
    if (rom_0BDE8C(m, r, cc) < 0)
        return -1;
    /* 150BD0 move.w #$3, d1 */
    r->d[1] = set_word(r->d[1], 0x3u);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 150BD4 lea.l $150bee(pc), a0 */
    r->a[0] = 0x150BEEu;
    /* 150BDA move.w (a0, d0.w * 2), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + ((int16_t)r->d[0] * 2)));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 150BDE add.w d0, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[0], 16u, 0, 1));
    /* 150BE0 move.w d1, -(a7) */
    value = r->d[1];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 150BE2 jsr $2f3a.l */
    push_long(m, r, 0x150BE8u);
    if (rom_002F3A(m, r, cc) < 0)
        return -1;
    /* 150BE8 lea.l $2(a7), a7 */
    r->a[7] = r->a[7] + 0x2u;
    /* 150BEC bra.b $150c02 */
    goto L_150C02;
L_150BFE:
    /* 150BFE tst.w #$3 */
    *cc = logic_cc(*cc, 0x3u, 16u);
L_150C02:
    /* 150C02 movem.l (a7)+, d0-d1/a0 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 150C06 bra.b $150c66 */
    goto L_150C66;
L_150C08:
    /* 150C08 tst.w $3786(a5) */
    *cc = logic_cc(*cc, rd16(m, r->a[5] + 0x3786u), 16u);
    /* 150C0C bra.w $150c66 */
    goto L_150C66;
L_150C66:
    /* 150C66 move.w #$0, $96(a4) */
    value = 0x0u;
    wr16(m, r->a[4] + 0x96u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 150C6C tst.w $56(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x56u), 16u);
    /* 150C70 beq.w $150c7a */
    if ((*cc & ZERO))
        goto L_150C7A;
    /* 150C74 move.w #$0, $10(a0) */
    value = 0x0u;
    wr16(m, r->a[0] + 0x10u, value);
    *cc = logic_cc(*cc, value, 16u);
L_150C7A:
    /* 150C7A rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_153FB2(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;
    goto L_153FB2;

L_003AAC:
    return Ea_003AAC(m, r);
L_153FB2:
    /* 153FB2 movea.l $4(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x4u);
    /* 153FB6 tst.w $10(a0) */
    *cc = logic_cc(*cc, rd16(m, r->a[0] + 0x10u), 16u);
    /* 153FBA beq.w $15408c */
    if ((*cc & ZERO))
        goto L_15408C;
    /* 153FBE subq.w #$1, $56(a4) */
    wr16(m, r->a[4] + 0x56u, alu(cc, rd16(m, r->a[4] + 0x56u), 0x1u, 16u, 1, 1));
    /* 153FC2 move.w #$ffff, $ba(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0xBAu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 153FC8 move.w #$0, $ac(a4) */
    value = 0x0u;
    wr16(m, r->a[4] + 0xACu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 153FCE movea.l $4(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x4u);
    /* 153FD2 move.w $10(a0), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[0] + 0x10u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 153FD6 andi.w #$200, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] & 0x200u);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 153FDA beq.b $153fe8 */
    if ((*cc & ZERO))
        goto L_153FE8;
    /* 153FDC move.w #$0, $ba(a4) */
    value = 0x0u;
    wr16(m, r->a[4] + 0xBAu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 153FE2 move.w #$1, $ac(a4) */
    value = 0x1u;
    wr16(m, r->a[4] + 0xACu, value);
    *cc = logic_cc(*cc, value, 16u);
L_153FE8:
    /* 153FE8 move.w $10(a0), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[0] + 0x10u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 153FEC andi.w #$800, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] & 0x800u);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 153FF0 beq.b $153ff8 */
    if ((*cc & ZERO))
        goto L_153FF8;
    /* 153FF2 move.w #$1, $cc(a4) */
    value = 0x1u;
    wr16(m, r->a[4] + 0xCCu, value);
    *cc = logic_cc(*cc, value, 16u);
L_153FF8:
    /* 153FF8 tst.w $56(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x56u), 16u);
    /* 153FFC bgt.w $15408c */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_15408C;
    /* 154000 tst.w $ba(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0xBAu), 16u);
    /* 154004 beq.w $154012 */
    if ((*cc & ZERO))
        goto L_154012;
    /* 154008 move.l #$10000, $64(a4) */
    value = 0x10000u;
    wr32(m, r->a[4] + 0x64u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 154010 bra.b $15401a */
    goto L_15401A;
L_154012:
    /* 154012 move.l #$ffff0000, $64(a4) */
    value = 0xFFFF0000u;
    wr32(m, r->a[4] + 0x64u, value);
    *cc = logic_cc(*cc, value, 32u);
L_15401A:
    /* 15401A move.w #$3, $56(a4) */
    value = 0x3u;
    wr16(m, r->a[4] + 0x56u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 154020 move.l #$15398e, $1c(a4) */
    value = 0x15398Eu;
    wr32(m, r->a[4] + 0x1Cu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 154028 lea.l $34(a4), a0 */
    r->a[0] = r->a[4] + 0x34u;
    /* 15402C move.l a0, $20(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x20u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 154030 clr.w $44(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x44u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 154034 jsr $15033c.l */
    push_long(m, r, 0x15403Au);
    if (rom_15033C(m, r, cc) < 0)
        return -1;
    /* 15403A movem.l d0-d1/a0, -(a7) */
    push_movem(m, r, 0x0103u);
    /* 15403E jsr $150b26.l */
    push_long(m, r, 0x154044u);
    if (rom_150B26(m, r, cc) < 0)
        return -1;
    /* 154044 bne.w $154084 */
    if (!(*cc & ZERO))
        goto L_154084;
    /* 154048 move.w $4a(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x4Au));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 15404C move.w $46(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x46u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 154050 jsr $bde8c.l */
    push_long(m, r, 0x154056u);
    if (rom_0BDE8C(m, r, cc) < 0)
        return -1;
    /* 154056 move.w #$1c, d1 */
    r->d[1] = set_word(r->d[1], 0x1Cu);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 15405A lea.l $154074(pc), a0 */
    r->a[0] = 0x154074u;
    /* 154060 move.w (a0, d0.w * 2), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + ((int16_t)r->d[0] * 2)));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 154064 add.w d0, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[0], 16u, 0, 1));
    /* 154066 move.w d1, -(a7) */
    value = r->d[1];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 154068 jsr $2f3a.l */
    push_long(m, r, 0x15406Eu);
    if (rom_002F3A(m, r, cc) < 0)
        return -1;
    /* 15406E lea.l $2(a7), a7 */
    r->a[7] = r->a[7] + 0x2u;
    /* 154072 bra.b $154088 */
    goto L_154088;
L_154084:
    /* 154084 tst.w #$1c */
    *cc = logic_cc(*cc, 0x1Cu, 16u);
L_154088:
    /* 154088 movem.l (a7)+, d0-d1/a0 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
L_15408C:
    /* 15408C jsr $150b5a.l */
    push_long(m, r, 0x154092u);
    if (rom_150B5A(m, r, cc) < 0)
        return -1;
    /* 154092 jsr $14f316.l */
    push_long(m, r, 0x154098u);
    if (rom_14F316(m, r, cc) < 0)
        return -1;
    /* 154098 jmp $3aac.l */
    goto L_003AAC;
}

static int rom_15DA7C(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;
    goto L_15DA7C;

L_003A4A:
    /* 003A4A move.l #$3a9a, $c(a4) */
    value = 0x3A9Au;
    wr32(m, r->a[4] + 0xCu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 003A52 move.l #$3aa0, $10(a4) */
    value = 0x3AA0u;
    wr32(m, r->a[4] + 0x10u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 003A5A move.l #$3aa6, $14(a4) */
    value = 0x3AA6u;
    wr32(m, r->a[4] + 0x14u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 003A62 move.l #$3aac, $18(a4) */
    value = 0x3AACu;
    wr32(m, r->a[4] + 0x18u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 003A6A lea.l $34(a4), a0 */
    r->a[0] = r->a[4] + 0x34u;
    /* 003A6E move.l a0, $20(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x20u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 003A72 lea.l $3a7a(pc), a6 */
    r->a[6] = 0x3A7Au;
    /* 003A76 move.l a6, (a4) */
    value = r->a[6];
    wr32(m, r->a[4], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 003A78 rts */
    r->a[7] += 4u;
    return 0;
L_15DA7C:
    /* 15DA7C bchg.b #$0, $ad(a4) */
    address = r->a[4] + 0xADu;
    value = rd8(m, address);
    *cc = (*cc & ~ZERO) | ((value & (1u << ((0x0u) & 7u))) == 0u ? ZERO : 0u);
    wr8(m, address, value ^ (1u << ((0x0u) & 7u)));
    /* 15DA82 move.w #$fff8, $52(a4) */
    value = 0xFFF8u;
    wr16(m, r->a[4] + 0x52u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 15DA88 bra.b $15da90 */
    goto L_15DA90;
L_15DA90:
    /* 15DA90 move.w #$8, $54(a4) */
    value = 0x8u;
    wr16(m, r->a[4] + 0x54u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 15DA96 move.l #$15dace, $1c(a4) */
    value = 0x15DACEu;
    wr32(m, r->a[4] + 0x1Cu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 15DA9E lea.l $34(a4), a0 */
    r->a[0] = r->a[4] + 0x34u;
    /* 15DAA2 move.l a0, $20(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x20u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 15DAA6 clr.w $44(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x44u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 15DAAA jsr $a6954.l */
    push_long(m, r, 0x15DAB0u);
    if (rom_0A6954(m, r, cc) < 0)
        return -1;
    /* 15DAB0 move.l #$0, $4(a4) */
    value = 0x0u;
    wr32(m, r->a[4] + 0x4u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 15DAB8 move.w #$1, $4e(a4) */
    value = 0x1u;
    wr16(m, r->a[4] + 0x4Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 15DABE clr.w $5e(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x5Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 15DAC2 move.w #$0, $56(a4) */
    value = 0x0u;
    wr16(m, r->a[4] + 0x56u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 15DAC8 jmp $3a4a.l */
    goto L_003A4A;
}

static int rom_15DA8A(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;
    goto L_15DA8A;

L_003A4A:
    /* 003A4A move.l #$3a9a, $c(a4) */
    value = 0x3A9Au;
    wr32(m, r->a[4] + 0xCu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 003A52 move.l #$3aa0, $10(a4) */
    value = 0x3AA0u;
    wr32(m, r->a[4] + 0x10u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 003A5A move.l #$3aa6, $14(a4) */
    value = 0x3AA6u;
    wr32(m, r->a[4] + 0x14u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 003A62 move.l #$3aac, $18(a4) */
    value = 0x3AACu;
    wr32(m, r->a[4] + 0x18u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 003A6A lea.l $34(a4), a0 */
    r->a[0] = r->a[4] + 0x34u;
    /* 003A6E move.l a0, $20(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x20u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 003A72 lea.l $3a7a(pc), a6 */
    r->a[6] = 0x3A7Au;
    /* 003A76 move.l a6, (a4) */
    value = r->a[6];
    wr32(m, r->a[4], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 003A78 rts */
    r->a[7] += 4u;
    return 0;
L_15DA8A:
    /* 15DA8A move.w #$8, $52(a4) */
    value = 0x8u;
    wr16(m, r->a[4] + 0x52u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 15DA90 move.w #$8, $54(a4) */
    value = 0x8u;
    wr16(m, r->a[4] + 0x54u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 15DA96 move.l #$15dace, $1c(a4) */
    value = 0x15DACEu;
    wr32(m, r->a[4] + 0x1Cu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 15DA9E lea.l $34(a4), a0 */
    r->a[0] = r->a[4] + 0x34u;
    /* 15DAA2 move.l a0, $20(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x20u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 15DAA6 clr.w $44(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x44u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 15DAAA jsr $a6954.l */
    push_long(m, r, 0x15DAB0u);
    if (rom_0A6954(m, r, cc) < 0)
        return -1;
    /* 15DAB0 move.l #$0, $4(a4) */
    value = 0x0u;
    wr32(m, r->a[4] + 0x4u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 15DAB8 move.w #$1, $4e(a4) */
    value = 0x1u;
    wr16(m, r->a[4] + 0x4Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 15DABE clr.w $5e(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x5Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 15DAC2 move.w #$0, $56(a4) */
    value = 0x0u;
    wr16(m, r->a[4] + 0x56u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 15DAC8 jmp $3a4a.l */
    goto L_003A4A;
}

int Ea_153FB2(const f3mem_t *m, f3regs_t *r)
{
    unsigned cc = r->sr & 0x1Fu;
    return rom_153FB2(m, r, &cc);
}
