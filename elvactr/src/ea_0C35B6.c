/* ROM 0x0C35B6: Update player movement, animation and elevator contact. */
#include "ea_auto.h"

/* The drafts pass the condition codes between translated ROM helpers. */
enum {
    CARRY = 1u, OVERFLOW = 2u, ZERO = 4u, NEGATIVE = 8u, EXTEND = 16u
};

static uint32_t width_mask(unsigned bits)
{
    return UINT32_MAX >> (32u - bits);
}

static uint32_t sign_extend(uint32_t value, unsigned bits)
{
    const uint32_t sign = 1u << (bits - 1u);
    return (value ^ sign) - sign;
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

static uint32_t rotate_left(uint32_t value, unsigned count, unsigned bits)
{
    const uint32_t mask = width_mask(bits);
    count %= bits;
    value &= mask;
    return count ? ((value << count) | (value >> (bits - count))) & mask : value;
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
static int rom_0034A0(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_003706(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BD516(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BD546(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BDE8C(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFA38(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFA46(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFA96(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFB20(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFED0(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFEE0(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFEF8(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFF10(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFF1A(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFF30(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFF4E(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFF6C(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFF74(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFF7E(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFF86(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFFEE(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C0012(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C0036(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C005A(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C0068(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C0074(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C0080(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C008E(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C00A2(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C0196(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C019E(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C03CC(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C03F0(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C03F6(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C0426(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C0488(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C04A2(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C04AC(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C05A2(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C071A(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C0792(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C079A(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C0E92(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C1A1E(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C1A56(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C1A8C(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C1B7C(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C1BDC(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C1D48(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C1E20(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C205A(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2062(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C20D6(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C216E(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2204(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2216(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C231E(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2390(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2416(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2706(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2734(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C273C(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2776(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2904(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C290E(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2922(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C292C(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2948(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C29AE(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C29D2(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C29D8(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2A0C(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2A16(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2A2A(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C382A(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C3880(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C38D4(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C38F0(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C3A08(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C3ADC(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C76EA(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_14FD52(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_150172(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_150266(const f3mem_t *m, f3regs_t *r, unsigned *cc);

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

static int rom_0034A0(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0034A0 movem.l d0-d1/a0-a2, -(a7) */
    push_movem(m, r, 0x0703u);
    /* 0034A4 move.w $18(a7), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 0x18u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0034A8 movea.l -$7eb4(a5), a0 */
    r->a[0] = rd32(m, r->a[5] - 0x7EB4u);
    /* 0034AC movea.l (a0, d0.w * 4), a0 */
    r->a[0] = rd32(m, r->a[0] + ((int16_t)r->d[0] * 4));
    /* 0034B0 adda.w #$1, a0 */
    r->a[0] += 0x1u;
    /* 0034B4 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0034B6 move.b (a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0]));
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 0034B8 subi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 1, 1));
    /* 0034BC asl.w #$3, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x3u, 16u, SHIFT_ASL));
    /* 0034BE add.b $2(a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(alu(cc, r->d[0], rd8(m, r->a[0] + 0x2u), 8u, 0, 1));
    /* 0034C2 move.b $9e8f(a5, d0.w), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] - 0x6171u + (int16_t)r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 0034C8 beq.b $34f8 */
    if ((*cc & ZERO))
        goto L_0034F8;
    /* 0034CA cmp.b $5(a0), d0 */
    (void)alu(cc, r->d[0], rd8(m, r->a[0] + 0x5u), 8u, 1, 0);
    /* 0034CE bne.b $34f8 */
    if (!(*cc & ZERO))
        goto L_0034F8;
    /* 0034D0 lea.l $c00000.l, a1 */
    r->a[1] = 0xC00000u;
    /* 0034D6 move.w $480(a1), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[1] + 0x480u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0034DA lsr.w #$1, d1 */
    r->d[1] = set_word(r->d[1], shift(cc, r->d[1], 0x1u, 16u, SHIFT_LSR));
    /* 0034DC lea.l -$7e2c(a5), a2 */
    r->a[2] = r->a[5] - 0x7E2Cu;
    /* 0034E0 move.w #$58b, (a2)+ */
    value = 0x58Bu;
    wr16(m, r->a[2], value);
    r->a[2] += 2u;
    *cc = logic_cc(*cc, value, 16u);
    /* 0034E4 move.b (a0), (a2)+ */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0034E6 move.b $2(a0), (a2)+ */
    value = rd8(m, r->a[0] + 0x2u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0034EA move.b $1b(a7), (a2)+ */
    value = rd8(m, r->a[7] + 0x1Bu);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0034EE bsr.w $2e8c */
    push_long(m, r, 0x34F2u);
    if (Ea_002E8C(m, r) < 0)
        return -1;
    /* 0034F2 add.w d1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[1], 16u, 0, 1));
    /* 0034F4 move.w d1, $480(a1) */
    value = r->d[1];
    wr16(m, r->a[1] + 0x480u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0034F8:
    /* 0034F8 movem.l (a7)+, d0-d1/a0-a2 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    /* 0034FC rts */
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

static int rom_0BD516(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 0BD516 sub.w $998(a5), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[5] + 0x998u), 16u, 1, 1));
    /* 0BD51A asr.w #$2, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x2u, 16u, SHIFT_ASR));
    /* 0BD51C cmp.w $99c(a5), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[5] + 0x99Cu), 16u, 1, 0);
    /* 0BD520 bcc.b $bd542 */
    if (!(*cc & CARRY))
        goto L_0BD542;
    /* 0BD522 sub.w $99a(a5), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[5] + 0x99Au), 16u, 1, 1));
    /* 0BD526 asr.w #$1, d1 */
    r->d[1] = set_word(r->d[1], shift(cc, r->d[1], 0x1u, 16u, SHIFT_ASR));
    /* 0BD528 cmp.w $99e(a5), d1 */
    (void)alu(cc, r->d[1], rd16(m, r->a[5] + 0x99Eu), 16u, 1, 0);
    /* 0BD52C bcc.b $bd542 */
    if (!(*cc & CARRY))
        goto L_0BD542;
    /* 0BD52E ext.l d0 */
    r->d[0] = (int32_t)(int16_t)(r->d[0]);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BD530 movea.l $994(a5), a0 */
    r->a[0] = rd32(m, r->a[5] + 0x994u);
    /* 0BD534 adda.w (a0, d1.w * 2), a0 */
    r->a[0] += rd16(m, r->a[0] + ((int16_t)r->d[1] * 2));
    /* 0BD538 bftst (a0){0:1} */
    address = r->a[0];
    value = memory_field(m, address, (int32_t)r->d[0], 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0BD53C sne.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & ZERO)) ? 0xFFu : 0u));
    /* 0BD53E ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BD540 rts */
    r->a[7] += 4u;
    return 0;
L_0BD542:
    /* 0BD542 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BD544 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BD546(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0BD546 movem.w d0-d1, -(a7) */
    r->a[7] -= 2u;
    wr16(m, r->a[7], r->d[1]);
    r->a[7] -= 2u;
    wr16(m, r->a[7], r->d[0]);
    /* 0BD54A bsr.b $bd516 */
    push_long(m, r, 0xBD54Cu);
    if (rom_0BD516(m, r, cc) < 0)
        return -1;
    /* 0BD54C movem.w (a7)+, d0-d1 */
    r->d[0] = (int32_t)(int16_t)(rd16(m, r->a[7]));
    r->d[1] = (int32_t)(int16_t)(rd16(m, r->a[7] + 0x2u));
    r->a[7] += 4u;
    /* 0BD550 bne.b $bd59c */
    if (!(*cc & ZERO))
        goto L_0BD59C;
    /* 0BD552 tst.w $41b818.l */
    *cc = logic_cc(*cc, rd16(m, 0x41B818u), 16u);
    /* 0BD558 bmi.b $bd59a */
    if ((*cc & NEGATIVE))
        goto L_0BD59A;
    /* 0BD55A movem.l d2/a1, -(a7) */
    push_movem(m, r, 0x0204u);
    /* 0BD55E move.w $41b818.l, d2 */
    r->d[2] = set_word(r->d[2], rd16(m, 0x41B818u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0BD564 lea.l $41b81c.l, a1 */
    r->a[1] = 0x41B81Cu;
L_0BD56A:
    /* 0BD56A movea.l (a1)+, a0 */
    value = rd32(m, r->a[1]);
    r->a[1] += 4u;
    r->a[0] = value;
    /* 0BD56C cmp2.w $34(a0), d0 */
    *cc = range_cc(m, *cc, r->a[0] + 0x34u, (int32_t)(int16_t)(r->d[0]), 16u);
    /* 0BD572 bcs.b $bd57c */
    if ((*cc & CARRY))
        goto L_0BD57C;
    /* 0BD574 cmp2.w $3c(a0), d1 */
    *cc = range_cc(m, *cc, r->a[0] + 0x3Cu, (int32_t)(int16_t)(r->d[1]), 16u);
    /* 0BD57A bcc.b $bd5a6 */
    if (!(*cc & CARRY))
        goto L_0BD5A6;
L_0BD57C:
    /* 0BD57C tst.l $24(a0) */
    *cc = logic_cc(*cc, rd32(m, r->a[0] + 0x24u), 32u);
    /* 0BD580 beq.b $bd592 */
    if ((*cc & ZERO))
        goto L_0BD592;
    /* 0BD582 cmp2.w $24(a0), d0 */
    *cc = range_cc(m, *cc, r->a[0] + 0x24u, (int32_t)(int16_t)(r->d[0]), 16u);
    /* 0BD588 bcs.b $bd592 */
    if ((*cc & CARRY))
        goto L_0BD592;
    /* 0BD58A cmp2.w $2c(a0), d1 */
    *cc = range_cc(m, *cc, r->a[0] + 0x2Cu, (int32_t)(int16_t)(r->d[1]), 16u);
    /* 0BD590 bcc.b $bd59e */
    if (!(*cc & CARRY))
        goto L_0BD59E;
L_0BD592:
    /* 0BD592 dbra d2, $bd56a */
    if (!(0)) {
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));
        if ((uint16_t)r->d[2] != 0xFFFFu)
            goto L_0BD56A;
    }
    /* 0BD596 movem.l (a7)+, d2/a1 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
L_0BD59A:
    /* 0BD59A moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
L_0BD59C:
    /* 0BD59C rts */
    r->a[7] += 4u;
    return 0;
L_0BD59E:
    /* 0BD59E movem.l (a7)+, d2/a1 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    /* 0BD5A2 moveq #$2, d0 */
    r->d[0] = 0x2u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BD5A4 rts */
    r->a[7] += 4u;
    return 0;
L_0BD5A6:
    /* 0BD5A6 movem.l (a7)+, d2/a1 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    /* 0BD5AA moveq #$1, d0 */
    r->d[0] = 0x1u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BD5AC rts */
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

static int rom_0BFA38(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0BFA38 move.w $a0(a4), $ca(a4) */
    value = rd16(m, r->a[4] + 0xA0u);
    wr16(m, r->a[4] + 0xCAu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFA3E move.w $a4(a4), $cc(a4) */
    value = rd16(m, r->a[4] + 0xA4u);
    wr16(m, r->a[4] + 0xCCu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFA44 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFA46(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0BFA46 movem.l d0-d2/a0, -(a7) */
    push_movem(m, r, 0x0107u);
    /* 0BFA4A movea.l $14(a7), a0 */
    r->a[0] = rd32(m, r->a[7] + 0x14u);
    /* 0BFA4E moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFA50 moveq #$0, d1 */
    r->d[1] = 0x0u;
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0BFA52 move.w $18(a7), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7] + 0x18u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0BFA56 bmi.b $bfa72 */
    if ((*cc & NEGATIVE))
        goto L_0BFA72;
    /* 0BFA58 cmpi.w #$3, d2 */
    (void)alu(cc, r->d[2], 0x3u, 16u, 1, 0);
    /* 0BFA5C bhi.b $bfa68 */
    if (!(*cc & (CARRY | ZERO)))
        goto L_0BFA68;
    /* 0BFA5E tst.w $1a(a7) */
    *cc = logic_cc(*cc, rd16(m, r->a[7] + 0x1Au), 16u);
    /* 0BFA62 beq.b $bfa68 */
    if ((*cc & ZERO))
        goto L_0BFA68;
    /* 0BFA64 eori.w #$1, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] ^ 0x1u);
    *cc = logic_cc(*cc, r->d[2], 16u);
L_0BFA68:
    /* 0BFA68 move.w $a(a0, d2.w), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + ((int16_t)r->d[2] * 2) + 0xAu));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0BFA6C bfexts d1{16:8}, d0 */
    value = rotate_left(r->d[1], 16u, 32u) >> (32u - (8u));
    *cc = logic_cc(*cc, value << (32u - (8u)), 32u);
    r->d[0] = sign_extend(value, 8u);
    /* 0BFA70 ext.w d1 */
    r->d[1] = set_word(r->d[1], (int32_t)(int8_t)(r->d[1]));
    *cc = logic_cc(*cc, r->d[1], 16u);
L_0BFA72:
    /* 0BFA72 tst.w $1a(a7) */
    *cc = logic_cc(*cc, rd16(m, r->a[7] + 0x1Au), 16u);
    /* 0BFA76 beq.b $bfa88 */
    if ((*cc & ZERO))
        goto L_0BFA88;
    /* 0BFA78 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0BFA7A move.w ([a0], $2), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, rd32(m, r->a[0]) + 0x2u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0BFA80 addq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], 0x1u, 16u, 0, 1));
    /* 0BFA82 lsl.w #$4, d2 */
    r->d[2] = set_word(r->d[2], shift(cc, r->d[2], 0x4u, 16u, SHIFT_LSL));
    /* 0BFA84 subq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], 0x1u, 16u, 1, 1));
    /* 0BFA86 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
L_0BFA88:
    /* 0BFA88 move.w d0, $14(a7) */
    value = r->d[0];
    wr16(m, r->a[7] + 0x14u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFA8C move.w d1, $16(a7) */
    value = r->d[1];
    wr16(m, r->a[7] + 0x16u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFA90 movem.l (a7)+, d0-d2/a0 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    /* 0BFA94 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFA96(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0BFA96 tst.w $80(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x80u), 16u);
    /* 0BFA9A beq.w $bfb1e */
    if ((*cc & ZERO))
        goto L_0BFB1E;
    /* 0BFA9E move.l $9c(a4), d3 */
    r->d[3] = rd32(m, r->a[4] + 0x9Cu);
    *cc = logic_cc(*cc, r->d[3], 32u);
    /* 0BFAA2 move.w $6a(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x6Au));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0BFAA6 move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFAA8 move.w #$0, -(a7) */
    value = 0x0u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFAAC move.l d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFAAE jsr $bfa46.l */
    push_long(m, r, 0xBFAB4u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0BFAB4 move.w (a7)+, $d2(a4) */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    wr16(m, r->a[4] + 0xD2u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFAB8 move.w (a7)+, $d4(a4) */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    wr16(m, r->a[4] + 0xD4u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFABC addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0BFABE move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFAC0 move.w #$1, -(a7) */
    value = 0x1u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFAC4 move.l d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFAC6 jsr $bfa46.l */
    push_long(m, r, 0xBFACCu);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0BFACC move.w (a7)+, $d6(a4) */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    wr16(m, r->a[4] + 0xD6u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFAD0 move.w (a7)+, $d8(a4) */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    wr16(m, r->a[4] + 0xD8u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFAD4 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0BFAD6 move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFAD8 move.w #$2, -(a7) */
    value = 0x2u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFADC move.l d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFADE jsr $bfa46.l */
    push_long(m, r, 0xBFAE4u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0BFAE4 move.w (a7)+, $da(a4) */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    wr16(m, r->a[4] + 0xDAu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFAE8 move.w (a7)+, $dc(a4) */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    wr16(m, r->a[4] + 0xDCu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFAEC addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0BFAEE move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFAF0 move.w #$3, -(a7) */
    value = 0x3u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFAF4 move.l d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFAF6 jsr $bfa46.l */
    push_long(m, r, 0xBFAFCu);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0BFAFC move.w (a7)+, $de(a4) */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    wr16(m, r->a[4] + 0xDEu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFB00 move.w (a7)+, $e0(a4) */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    wr16(m, r->a[4] + 0xE0u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFB04 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0BFB06 move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFB08 move.w #$4, -(a7) */
    value = 0x4u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFB0C move.l d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFB0E jsr $bfa46.l */
    push_long(m, r, 0xBFB14u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0BFB14 move.w (a7)+, $e2(a4) */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    wr16(m, r->a[4] + 0xE2u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFB18 move.w (a7)+, $e4(a4) */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    wr16(m, r->a[4] + 0xE4u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFB1C addq.w #$4, a7 */
    r->a[7] += 0x4u;
L_0BFB1E:
    /* 0BFB1E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFB20(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 0BFB20 movem.l d0/a0/a3, -(a7) */
    push_movem(m, r, 0x0901u);
    /* 0BFB24 tst.l $9c(a4) */
    *cc = logic_cc(*cc, rd32(m, r->a[4] + 0x9Cu), 32u);
    /* 0BFB28 ble.w $bfc4e */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0BFC4E;
    /* 0BFB2C lea.l ([$72, a4], $4), a3 */
    r->a[3] = rd32(m, r->a[4] + 0x72u) + 0x4u;
    /* 0BFB34 tst.w $7a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x7Au), 16u);
    /* 0BFB38 beq.b $bfb46 */
    if ((*cc & ZERO))
        goto L_0BFB46;
    /* 0BFB3A bftst ([$9c, a4], $20){11:1} */
    address = rd32(m, r->a[4] + 0x9Cu) + 0x20u;
    value = memory_field(m, address, (int32_t)11u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0BFB44 bne.b $bfb7a */
    if (!(*cc & ZERO))
        goto L_0BFB7A;
L_0BFB46:
    /* 0BFB46 lea.l $a(a3), a3 */
    r->a[3] = r->a[3] + 0xAu;
    /* 0BFB4A tst.w (a3) */
    *cc = logic_cc(*cc, rd16(m, r->a[3]), 16u);
    /* 0BFB4C bmi.w $bfc4e */
    if ((*cc & NEGATIVE))
        goto L_0BFC4E;
    /* 0BFB50 jsr ([a3]) */
    address = rd32(m, r->a[3]);
    push_long(m, r, 0xBFB54u);
    switch (address) {
    case 0x0BFED0u:
        if (rom_0BFED0(m, r, cc) < 0)
            return -1;
        break;
    case 0x0BFEE0u:
        if (rom_0BFEE0(m, r, cc) < 0)
            return -1;
        break;
    case 0x0BFEF8u:
        if (rom_0BFEF8(m, r, cc) < 0)
            return -1;
        break;
    case 0x0BFF10u:
        if (rom_0BFF10(m, r, cc) < 0)
            return -1;
        break;
    case 0x0BFF1Au:
        if (rom_0BFF1A(m, r, cc) < 0)
            return -1;
        break;
    case 0x0BFF30u:
        if (rom_0BFF30(m, r, cc) < 0)
            return -1;
        break;
    case 0x0BFF4Eu:
        if (rom_0BFF4E(m, r, cc) < 0)
            return -1;
        break;
    case 0x0BFF6Cu:
        if (rom_0BFF6C(m, r, cc) < 0)
            return -1;
        break;
    case 0x0BFF74u:
        if (rom_0BFF74(m, r, cc) < 0)
            return -1;
        break;
    case 0x0BFF7Eu:
        if (rom_0BFF7E(m, r, cc) < 0)
            return -1;
        break;
    case 0x0BFF86u:
        if (rom_0BFF86(m, r, cc) < 0)
            return -1;
        break;
    case 0x0BFFEEu:
        if (rom_0BFFEE(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C0012u:
        if (rom_0C0012(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C0036u:
        if (rom_0C0036(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C005Au:
        if (rom_0C005A(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C0068u:
        if (rom_0C0068(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C0074u:
        if (rom_0C0074(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C0080u:
        if (rom_0C0080(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C008Eu:
        if (rom_0C008E(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C1BDCu:
        if (rom_0C1BDC(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C2734u:
        if (rom_0C2734(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C273Cu:
        if (rom_0C273C(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C2922u:
        if (rom_0C2922(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C292Cu:
        if (rom_0C292C(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C2948u:
        if (rom_0C2948(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C29D2u:
        if (rom_0C29D2(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C29D8u:
        if (rom_0C29D8(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C2A0Cu:
        if (rom_0C2A0C(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C2A2Au:
        if (rom_0C2A2A(m, r, cc) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    /* 0BFB54 beq.b $bfb46 */
    if ((*cc & ZERO))
        goto L_0BFB46;
    /* 0BFB56 move.l $4(a3), $76(a4) */
    value = rd32(m, r->a[3] + 0x4u);
    wr32(m, r->a[4] + 0x76u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFB5C move.w #$ffff, $7a(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x7Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFB62 move.w $8(a3), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x8u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BFB66 andi.w #$2, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x2u);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BFB6A bne.b $bfb7a */
    if (!(*cc & ZERO))
        goto L_0BFB7A;
    /* 0BFB6C bftst ([$9c, a4], $20){11:1} */
    address = rd32(m, r->a[4] + 0x9Cu) + 0x20u;
    value = memory_field(m, address, (int32_t)11u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0BFB76 beq.w $bfc4e */
    if ((*cc & ZERO))
        goto L_0BFC4E;
L_0BFB7A:
    /* 0BFB7A move.w $6a(a4), $a8(a4) */
    value = rd16(m, r->a[4] + 0x6Au);
    wr16(m, r->a[4] + 0xA8u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFB80 move.l $9c(a4), $aa(a4) */
    value = rd32(m, r->a[4] + 0x9Cu);
    wr32(m, r->a[4] + 0xAAu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFB86 tst.w $7c(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x7Cu), 16u);
    /* 0BFB8A beq.b $bfb92 */
    if ((*cc & ZERO))
        goto L_0BFB92;
    /* 0BFB8C eori.w #$1, $6a(a4) */
    value = rd16(m, r->a[4] + 0x6Au) ^ 0x1u;
    wr16(m, r->a[4] + 0x6Au, value);
    *cc = logic_cc(*cc, value, 16u);
L_0BFB92:
    /* 0BFB92 clr.w $7c(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x7Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFB96 move.w #$ffff, $80(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x80u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFB9C movea.l $76(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x76u);
    /* 0BFBA0 move.l a0, $72(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x72u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFBA4 move.l $8(a0), $76(a4) */
    value = rd32(m, r->a[0] + 0x8u);
    wr32(m, r->a[4] + 0x76u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFBAA clr.w $82(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x82u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFBAE movea.l ([$72, a4]), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x72u));
    /* 0BFBB4 move.w #$ffff, $7e(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x7Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFBBA clr.w $834(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x834u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFBBE clr.w $7a(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x7Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFBC2 move.l a0, $ae(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0xAEu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFBC6 move.w $b2(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xB2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0BFBCA lsl.w #$2, d1 */
    r->d[1] = set_word(r->d[1], shift(cc, r->d[1], 0x2u, 16u, SHIFT_LSL));
    /* 0BFBCC movea.l (a0, d1.w), a0 */
    r->a[0] = rd32(m, r->a[0] + (int16_t)r->d[1]);
    /* 0BFBD0 move.l a0, $9c(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x9Cu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFBD4 bftst $20(a0){10:1} */
    address = r->a[0] + 0x20u;
    value = memory_field(m, address, (int32_t)10u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0BFBDA sne.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & ZERO)) ? 0xFFu : 0u));
    /* 0BFBDC andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1u);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BFBE0 or.w d0, $7c(a4) */
    value = rd16(m, r->a[4] + 0x7Cu) | r->d[0];
    wr16(m, r->a[4] + 0x7Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFBE4 move.w $4(a0), $84(a4) */
    value = rd16(m, r->a[0] + 0x4u);
    wr16(m, r->a[4] + 0x84u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFBEA move.w ([$9c, a4], $8), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, rd32(m, r->a[4] + 0x9Cu) + 0x8u));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0BFBF2 cmpi.w #$3, d4 */
    (void)alu(cc, r->d[4], 0x3u, 16u, 1, 0);
    /* 0BFBF6 bhi.b $bfc02 */
    if (!(*cc & (CARRY | ZERO)))
        goto L_0BFC02;
    /* 0BFBF8 tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0BFBFC beq.b $bfc02 */
    if ((*cc & ZERO))
        goto L_0BFC02;
    /* 0BFBFE eori.w #$1, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] ^ 0x1u);
    *cc = logic_cc(*cc, r->d[4], 16u);
L_0BFC02:
    /* 0BFC02 move.w $a8(a4), -(a7) */
    value = rd16(m, r->a[4] + 0xA8u);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFC06 move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFC08 move.l $aa(a4), -(a7) */
    value = rd32(m, r->a[4] + 0xAAu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFC0C jsr $bfa46.l */
    push_long(m, r, 0xBFC12u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0BFC12 move.w (a7)+, d0 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[0] = set_word(r->d[0], value);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BFC14 move.w (a7)+, d1 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[1] = set_word(r->d[1], value);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0BFC16 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0BFC18 move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFC1C move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFC1E move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFC22 jsr $bfa46.l */
    push_long(m, r, 0xBFC28u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0BFC28 move.w (a7)+, d2 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0BFC2A move.w (a7)+, d3 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], value);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0BFC2C addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0BFC2E sub.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 1, 1));
    /* 0BFC30 sub.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 1, 1));
    /* 0BFC32 add.w d0, $a0(a4) */
    wr16(m, r->a[4] + 0xA0u, alu(cc, rd16(m, r->a[4] + 0xA0u), r->d[0], 16u, 0, 1));
    /* 0BFC36 add.w d1, $a4(a4) */
    wr16(m, r->a[4] + 0xA4u, alu(cc, rd16(m, r->a[4] + 0xA4u), r->d[1], 16u, 0, 1));
    /* 0BFC3A bsr.w $bfa96 */
    push_long(m, r, 0xBFC3Eu);
    if (rom_0BFA96(m, r, cc) < 0)
        return -1;
    /* 0BFC3E bsr.w $c019e */
    push_long(m, r, 0xBFC42u);
    if (rom_0C019E(m, r, cc) < 0)
        return -1;
    /* 0BFC42 bsr.w $c04a2 */
    push_long(m, r, 0xBFC46u);
    if (rom_0C04A2(m, r, cc) < 0)
        return -1;
    /* 0BFC46 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFC48 movem.l (a7)+, d0/a0/a3 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 0BFC4C rts */
    r->a[7] += 4u;
    return 0;
L_0BFC4E:
    /* 0BFC4E moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFC50 movem.l (a7)+, d0/a0/a3 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 0BFC54 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFED0(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0BFED0 tst.w $846(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x846u), 16u);
    /* 0BFED4 beq.b $bfedc */
    if ((*cc & ZERO))
        goto L_0BFEDC;
    /* 0BFED6 jmp $c2a0c.l */
    goto L_0C2A0C;
L_0BFEDC:
    /* 0BFEDC moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFEDE rts */
    r->a[7] += 4u;
    return 0;
L_0C2A0C:
    /* 0C2A0C tst.w $38(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x38u), 16u);
    /* 0C2A10 seq.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C2A12 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A14 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFEE0(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0BFEE0 cmpi.w #$2, $b2(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0xB2u), 0x2u, 16u, 1, 0);
    /* 0BFEE6 bne.w $bff46 */
    if (!(*cc & ZERO))
        goto L_0BFF46;
    /* 0BFEEA move.l $76(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x76u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFEEE cmp.l $18(a3), d0 */
    (void)alu(cc, r->d[0], rd32(m, r->a[3] + 0x18u), 32u, 1, 0);
    /* 0BFEF2 seq.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & ZERO)) ? 0xFFu : 0u));
    /* 0BFEF4 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BFEF6 rts */
    r->a[7] += 4u;
    return 0;
L_0BFF46:
    /* 0BFF46 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF48 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFEF8(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0BFEF8 cmpi.w #$2, $b2(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0xB2u), 0x2u, 16u, 1, 0);
    /* 0BFEFE bne.w $bff46 */
    if (!(*cc & ZERO))
        goto L_0BFF46;
    /* 0BFF02 move.l $76(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x76u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF06 cmp.l $e(a3), d0 */
    (void)alu(cc, r->d[0], rd32(m, r->a[3] + 0xEu), 32u, 1, 0);
    /* 0BFF0A seq.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & ZERO)) ? 0xFFu : 0u));
    /* 0BFF0C ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BFF0E rts */
    r->a[7] += 4u;
    return 0;
L_0BFF46:
    /* 0BFF46 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF48 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFF10(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0BFF10 jsr $c2904.l */
    push_long(m, r, 0xBFF16u);
    if (rom_0C2904(m, r, cc) < 0)
        return -1;
    /* 0BFF16 beq.w $bff9a */
    if ((*cc & ZERO))
        goto L_0BFF9A;
    /* 0BFF1A cmpi.w #$1, $b2(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0xB2u), 0x1u, 16u, 1, 0);
    /* 0BFF20 bne.b $bff9a */
    if (!(*cc & ZERO))
        goto L_0BFF9A;
    /* 0BFF22 cmpi.w #$b, $108(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0x108u), 0xBu, 16u, 1, 0);
    /* 0BFF28 bge.b $bff9a */
    if (!signed_less(*cc))
        goto L_0BFF9A;
    /* 0BFF2A jmp $c2a16.l */
    goto L_0C2A16;
L_0BFF9A:
    /* 0BFF9A moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF9C rts */
    r->a[7] += 4u;
    return 0;
L_0C2A16:
    /* 0C2A16 tst.w $38(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x38u), 16u);
    /* 0C2A1A spl.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C2A1C ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A1E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFF1A(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0BFF1A cmpi.w #$1, $b2(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0xB2u), 0x1u, 16u, 1, 0);
    /* 0BFF20 bne.b $bff9a */
    if (!(*cc & ZERO))
        goto L_0BFF9A;
    /* 0BFF22 cmpi.w #$b, $108(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0x108u), 0xBu, 16u, 1, 0);
    /* 0BFF28 bge.b $bff9a */
    if (!signed_less(*cc))
        goto L_0BFF9A;
    /* 0BFF2A jmp $c2a16.l */
    goto L_0C2A16;
L_0BFF9A:
    /* 0BFF9A moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF9C rts */
    r->a[7] += 4u;
    return 0;
L_0C2A16:
    /* 0C2A16 tst.w $38(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x38u), 16u);
    /* 0C2A1A spl.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C2A1C ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A1E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFF30(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0BFF30 tst.w $b2(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0xB2u), 16u);
    /* 0BFF34 bne.b $bff46 */
    if (!(*cc & ZERO))
        goto L_0BFF46;
    /* 0BFF36 move.l $76(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x76u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF3A cmp.l $18(a3), d0 */
    (void)alu(cc, r->d[0], rd32(m, r->a[3] + 0x18u), 32u, 1, 0);
    /* 0BFF3E beq.b $bff4a */
    if ((*cc & ZERO))
        goto L_0BFF4A;
    /* 0BFF40 cmp.l $2c(a3), d0 */
    (void)alu(cc, r->d[0], rd32(m, r->a[3] + 0x2Cu), 32u, 1, 0);
    /* 0BFF44 beq.b $bff4a */
    if ((*cc & ZERO))
        goto L_0BFF4A;
L_0BFF46:
    /* 0BFF46 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF48 rts */
    r->a[7] += 4u;
    return 0;
L_0BFF4A:
    /* 0BFF4A moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF4C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFF4E(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0BFF4E tst.w $b2(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0xB2u), 16u);
    /* 0BFF52 bne.b $bff64 */
    if (!(*cc & ZERO))
        goto L_0BFF64;
    /* 0BFF54 move.l $76(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x76u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF58 cmp.l $e(a3), d0 */
    (void)alu(cc, r->d[0], rd32(m, r->a[3] + 0xEu), 32u, 1, 0);
    /* 0BFF5C beq.b $bff68 */
    if ((*cc & ZERO))
        goto L_0BFF68;
    /* 0BFF5E cmp.l $18(a3), d0 */
    (void)alu(cc, r->d[0], rd32(m, r->a[3] + 0x18u), 32u, 1, 0);
    /* 0BFF62 beq.b $bff68 */
    if ((*cc & ZERO))
        goto L_0BFF68;
L_0BFF64:
    /* 0BFF64 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF66 rts */
    r->a[7] += 4u;
    return 0;
L_0BFF68:
    /* 0BFF68 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF6A rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFF6C(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0BFF6C cmpi.w #$2, $b2(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0xB2u), 0x2u, 16u, 1, 0);
    /* 0BFF72 bne.b $bff9a */
    if (!(*cc & ZERO))
        goto L_0BFF9A;
    /* 0BFF74 jsr $c2904.l */
    push_long(m, r, 0xBFF7Au);
    if (rom_0C2904(m, r, cc) < 0)
        return -1;
    /* 0BFF7A beq.b $bff9a */
    if ((*cc & ZERO))
        goto L_0BFF9A;
    /* 0BFF7C bra.b $bff86 */
    goto L_0BFF86;
L_0BFF86:
    /* 0BFF86 cmpi.w #$b, $108(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0x108u), 0xBu, 16u, 1, 0);
    /* 0BFF8C bge.b $bff9a */
    if (!signed_less(*cc))
        goto L_0BFF9A;
    /* 0BFF8E jsr $c2a0c.l */
    push_long(m, r, 0xBFF94u);
    if (rom_0C2A0C(m, r, cc) < 0)
        return -1;
    /* 0BFF94 beq.b $bff9a */
    if ((*cc & ZERO))
        goto L_0BFF9A;
    /* 0BFF96 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF98 rts */
    r->a[7] += 4u;
    return 0;
L_0BFF9A:
    /* 0BFF9A moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF9C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFF74(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0BFF74 jsr $c2904.l */
    push_long(m, r, 0xBFF7Au);
    if (rom_0C2904(m, r, cc) < 0)
        return -1;
    /* 0BFF7A beq.b $bff9a */
    if ((*cc & ZERO))
        goto L_0BFF9A;
    /* 0BFF7C bra.b $bff86 */
    goto L_0BFF86;
L_0BFF86:
    /* 0BFF86 cmpi.w #$b, $108(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0x108u), 0xBu, 16u, 1, 0);
    /* 0BFF8C bge.b $bff9a */
    if (!signed_less(*cc))
        goto L_0BFF9A;
    /* 0BFF8E jsr $c2a0c.l */
    push_long(m, r, 0xBFF94u);
    if (rom_0C2A0C(m, r, cc) < 0)
        return -1;
    /* 0BFF94 beq.b $bff9a */
    if ((*cc & ZERO))
        goto L_0BFF9A;
    /* 0BFF96 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF98 rts */
    r->a[7] += 4u;
    return 0;
L_0BFF9A:
    /* 0BFF9A moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF9C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFF7E(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0BFF7E cmpi.w #$2, $b2(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0xB2u), 0x2u, 16u, 1, 0);
    /* 0BFF84 bne.b $bff9a */
    if (!(*cc & ZERO))
        goto L_0BFF9A;
    /* 0BFF86 cmpi.w #$b, $108(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0x108u), 0xBu, 16u, 1, 0);
    /* 0BFF8C bge.b $bff9a */
    if (!signed_less(*cc))
        goto L_0BFF9A;
    /* 0BFF8E jsr $c2a0c.l */
    push_long(m, r, 0xBFF94u);
    if (rom_0C2A0C(m, r, cc) < 0)
        return -1;
    /* 0BFF94 beq.b $bff9a */
    if ((*cc & ZERO))
        goto L_0BFF9A;
    /* 0BFF96 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF98 rts */
    r->a[7] += 4u;
    return 0;
L_0BFF9A:
    /* 0BFF9A moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF9C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFF86(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0BFF86 cmpi.w #$b, $108(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0x108u), 0xBu, 16u, 1, 0);
    /* 0BFF8C bge.b $bff9a */
    if (!signed_less(*cc))
        goto L_0BFF9A;
    /* 0BFF8E jsr $c2a0c.l */
    push_long(m, r, 0xBFF94u);
    if (rom_0C2A0C(m, r, cc) < 0)
        return -1;
    /* 0BFF94 beq.b $bff9a */
    if ((*cc & ZERO))
        goto L_0BFF9A;
    /* 0BFF96 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF98 rts */
    r->a[7] += 4u;
    return 0;
L_0BFF9A:
    /* 0BFF9A moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF9C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFFEE(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0BFFEE cmpi.w #$1, $b2(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0xB2u), 0x1u, 16u, 1, 0);
    /* 0BFFF4 bne.b $c000e */
    if (!(*cc & ZERO))
        goto L_0C000E;
    /* 0BFFF6 tst.w $b4(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0xB4u), 16u);
    /* 0BFFFA ble.b $c000e */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C000E;
    /* 0BFFFC jsr $c2904.l */
    push_long(m, r, 0xC0002u);
    if (rom_0C2904(m, r, cc) < 0)
        return -1;
    /* 0C0002 beq.b $c000e */
    if ((*cc & ZERO))
        goto L_0C000E;
    /* 0C0004 jmp $c2a16.l */
    goto L_0C2A16;
L_0C000E:
    /* 0C000E moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0010 rts */
    r->a[7] += 4u;
    return 0;
L_0C2A16:
    /* 0C2A16 tst.w $38(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x38u), 16u);
    /* 0C2A1A spl.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C2A1C ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A1E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C0012(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C0012 cmpi.w #$1, $b2(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0xB2u), 0x1u, 16u, 1, 0);
    /* 0C0018 bne.b $c0032 */
    if (!(*cc & ZERO))
        goto L_0C0032;
    /* 0C001A tst.w $b4(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0xB4u), 16u);
    /* 0C001E ble.b $c0032 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C0032;
    /* 0C0020 jsr $c290e.l */
    push_long(m, r, 0xC0026u);
    if (rom_0C290E(m, r, cc) < 0)
        return -1;
    /* 0C0026 beq.b $c0032 */
    if ((*cc & ZERO))
        goto L_0C0032;
    /* 0C0028 jmp $c2a16.l */
    goto L_0C2A16;
L_0C0032:
    /* 0C0032 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0034 rts */
    r->a[7] += 4u;
    return 0;
L_0C2A16:
    /* 0C2A16 tst.w $38(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x38u), 16u);
    /* 0C2A1A spl.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C2A1C ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A1E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C0036(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C0036 cmpi.w #$1, $b2(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0xB2u), 0x1u, 16u, 1, 0);
    /* 0C003C bne.b $c0056 */
    if (!(*cc & ZERO))
        goto L_0C0056;
    /* 0C003E tst.w $b4(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0xB4u), 16u);
    /* 0C0042 ble.b $c0056 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C0056;
    /* 0C0044 jsr $c2922.l */
    push_long(m, r, 0xC004Au);
    if (rom_0C2922(m, r, cc) < 0)
        return -1;
    /* 0C004A beq.b $c0056 */
    if ((*cc & ZERO))
        goto L_0C0056;
    /* 0C004C jmp $c2a16.l */
    goto L_0C2A16;
L_0C0056:
    /* 0C0056 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0058 rts */
    r->a[7] += 4u;
    return 0;
L_0C2A16:
    /* 0C2A16 tst.w $38(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x38u), 16u);
    /* 0C2A1A spl.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C2A1C ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A1E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C005A(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C005A jmp $c2a20.l */
    goto L_0C2A20;
L_0C2A20:
    /* 0C2A20 tst.w $38(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x38u), 16u);
    /* 0C2A24 smi.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C2A26 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A28 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C0068(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C0068 tst.w $106(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x106u), 16u);
    /* 0C006C bgt.w $c2a68 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C2A68;
    /* 0C0070 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0072 rts */
    r->a[7] += 4u;
    return 0;
L_0C28E4:
    /* 0C28E4 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C28E6 rts */
    r->a[7] += 4u;
    return 0;
L_0C28E8:
    /* 0C28E8 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C28EA rts */
    r->a[7] += 4u;
    return 0;
L_0C2A68:
    /* 0C2A68 move.l $38(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x38u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2A6C beq.w $c28e8 */
    if ((*cc & ZERO))
        goto L_0C28E8;
    /* 0C2A70 tst.w d0 */
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A72 beq.w $c2a9e */
    if ((*cc & ZERO))
        goto L_0C2A9E;
    /* 0C2A76 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2A78 tst.w d0 */
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A7A bne.w $c28e4 */
    if (!(*cc & ZERO))
        goto L_0C28E4;
    /* 0C2A7E moveq #$fc, d1 */
    r->d[1] = 0xFFFFFFFCu;
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C2A80 move.w $c(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xCu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A84 add.w d1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[1], 16u, 0, 1));
L_0C2A86:
    /* 0C2A86 andi.w #$1e, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1Eu);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A8A btst.b #$5, $e(a4, d0.w) */
    value = rd8(m, r->a[4] + (int16_t)r->d[0] + 0xEu);
    *cc = (*cc & ~ZERO) | ((value & (1u << ((0x5u) & 7u))) == 0u ? ZERO : 0u);
    /* 0C2A90 bne.w $c28e8 */
    if (!(*cc & ZERO))
        goto L_0C28E8;
    /* 0C2A94 addq.w #$2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x2u, 16u, 0, 1));
    /* 0C2A96 addq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 0, 1));
    /* 0C2A98 ble.b $c2a86 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C2A86;
    /* 0C2A9A moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2A9C rts */
    r->a[7] += 4u;
    return 0;
L_0C2A9E:
    /* 0C2A9E moveq #$fc, d1 */
    r->d[1] = 0xFFFFFFFCu;
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C2AA0 move.w $c(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xCu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2AA4 add.w d1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[1], 16u, 0, 1));
L_0C2AA6:
    /* 0C2AA6 andi.w #$1e, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1Eu);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2AAA btst.b #$4, $e(a4, d0.w) */
    value = rd8(m, r->a[4] + (int16_t)r->d[0] + 0xEu);
    *cc = (*cc & ~ZERO) | ((value & (1u << ((0x4u) & 7u))) == 0u ? ZERO : 0u);
    /* 0C2AB0 bne.w $c28e8 */
    if (!(*cc & ZERO))
        goto L_0C28E8;
    /* 0C2AB4 addq.w #$2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x2u, 16u, 0, 1));
    /* 0C2AB6 addq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 0, 1));
    /* 0C2AB8 ble.b $c2aa6 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C2AA6;
    /* 0C2ABA moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2ABC rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C0074(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 0C0074 tst.w $106(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x106u), 16u);
    /* 0C0078 bgt.w $c2a48 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C2A48;
    /* 0C007C moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C007E rts */
    r->a[7] += 4u;
    return 0;
L_0C28E4:
    /* 0C28E4 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C28E6 rts */
    r->a[7] += 4u;
    return 0;
L_0C28E8:
    /* 0C28E8 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C28EA rts */
    r->a[7] += 4u;
    return 0;
L_0C2A48:
    /* 0C2A48 tst.w $80(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x80u), 16u);
    /* 0C2A4C beq.b $c2a68 */
    if ((*cc & ZERO))
        goto L_0C2A68;
    /* 0C2A4E bftst ([$9c, a4], $20){9:1} */
    address = rd32(m, r->a[4] + 0x9Cu) + 0x20u;
    value = memory_field(m, address, (int32_t)9u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0C2A58 beq.b $c2a68 */
    if ((*cc & ZERO))
        goto L_0C2A68;
    /* 0C2A5A bftst ([$9c, a4], $20){12:1} */
    address = rd32(m, r->a[4] + 0x9Cu) + 0x20u;
    value = memory_field(m, address, (int32_t)12u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0C2A64 bne.w $c28e4 */
    if (!(*cc & ZERO))
        goto L_0C28E4;
L_0C2A68:
    /* 0C2A68 move.l $38(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x38u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2A6C beq.w $c28e8 */
    if ((*cc & ZERO))
        goto L_0C28E8;
    /* 0C2A70 tst.w d0 */
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A72 beq.w $c2a9e */
    if ((*cc & ZERO))
        goto L_0C2A9E;
    /* 0C2A76 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2A78 tst.w d0 */
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A7A bne.w $c28e4 */
    if (!(*cc & ZERO))
        goto L_0C28E4;
    /* 0C2A7E moveq #$fc, d1 */
    r->d[1] = 0xFFFFFFFCu;
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C2A80 move.w $c(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xCu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A84 add.w d1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[1], 16u, 0, 1));
L_0C2A86:
    /* 0C2A86 andi.w #$1e, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1Eu);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A8A btst.b #$5, $e(a4, d0.w) */
    value = rd8(m, r->a[4] + (int16_t)r->d[0] + 0xEu);
    *cc = (*cc & ~ZERO) | ((value & (1u << ((0x5u) & 7u))) == 0u ? ZERO : 0u);
    /* 0C2A90 bne.w $c28e8 */
    if (!(*cc & ZERO))
        goto L_0C28E8;
    /* 0C2A94 addq.w #$2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x2u, 16u, 0, 1));
    /* 0C2A96 addq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 0, 1));
    /* 0C2A98 ble.b $c2a86 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C2A86;
    /* 0C2A9A moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2A9C rts */
    r->a[7] += 4u;
    return 0;
L_0C2A9E:
    /* 0C2A9E moveq #$fc, d1 */
    r->d[1] = 0xFFFFFFFCu;
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C2AA0 move.w $c(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xCu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2AA4 add.w d1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[1], 16u, 0, 1));
L_0C2AA6:
    /* 0C2AA6 andi.w #$1e, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1Eu);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2AAA btst.b #$4, $e(a4, d0.w) */
    value = rd8(m, r->a[4] + (int16_t)r->d[0] + 0xEu);
    *cc = (*cc & ~ZERO) | ((value & (1u << ((0x4u) & 7u))) == 0u ? ZERO : 0u);
    /* 0C2AB0 bne.w $c28e8 */
    if (!(*cc & ZERO))
        goto L_0C28E8;
    /* 0C2AB4 addq.w #$2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x2u, 16u, 0, 1));
    /* 0C2AB6 addq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 0, 1));
    /* 0C2AB8 ble.b $c2aa6 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C2AA6;
    /* 0C2ABA moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2ABC rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C0080(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C0080 tst.w $3a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x3Au), 16u);
    /* 0C0084 seq.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C0086 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0088 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C008E(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C008E tst.w $32(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x32u), 16u);
    /* 0C0092 bpl.b $c009e */
    if (!(*cc & NEGATIVE))
        goto L_0C009E;
    /* 0C0094 tst.w $3a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x3Au), 16u);
    /* 0C0098 seq.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C009A ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C009C rts */
    r->a[7] += 4u;
    return 0;
L_0C009E:
    /* 0C009E moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C00A0 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C00A2(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 0C00A2 clr.w $7e(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x7Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C00A6 clr.w $80(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x80u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C00AA move.w $6a(a4), $a8(a4) */
    value = rd16(m, r->a[4] + 0x6Au);
    wr16(m, r->a[4] + 0xA8u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C00B0 move.l $9c(a4), $aa(a4) */
    value = rd32(m, r->a[4] + 0x9Cu);
    wr32(m, r->a[4] + 0xAAu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C00B6 move.w ccr, -(a7) */
    value = *cc;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    /* 0C00B8 addq.w #$1, $834(a4) */
    wr16(m, r->a[4] + 0x834u, alu(cc, rd16(m, r->a[4] + 0x834u), 0x1u, 16u, 0, 1));
    /* 0C00BC subq.w #$1, $84(a4) */
    wr16(m, r->a[4] + 0x84u, alu(cc, rd16(m, r->a[4] + 0x84u), 0x1u, 16u, 1, 1));
    /* 0C00C0 bgt.w $c0154 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C0154;
    /* 0C00C4 move.w #$ffff, $80(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x80u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C00CA addq.w #$1, $82(a4) */
    wr16(m, r->a[4] + 0x82u, alu(cc, rd16(m, r->a[4] + 0x82u), 0x1u, 16u, 0, 1));
    /* 0C00CE move.w $82(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x82u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C00D2 muls.w #$10, d0 */
    r->d[0] = (int16_t)r->d[0] * (int32_t)(int16_t)(0x10u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C00D6 movea.l ([$72, a4]), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x72u));
    /* 0C00DC tst.w (a0, d0.w) */
    *cc = logic_cc(*cc, rd16(m, r->a[0] + (int16_t)r->d[0]), 16u);
    /* 0C00E0 bpl.b $c011a */
    if (!(*cc & NEGATIVE))
        goto L_0C011A;
    /* 0C00E2 tst.w $7c(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x7Cu), 16u);
    /* 0C00E6 beq.b $c00ee */
    if ((*cc & ZERO))
        goto L_0C00EE;
    /* 0C00E8 eori.w #$1, $6a(a4) */
    value = rd16(m, r->a[4] + 0x6Au) ^ 0x1u;
    wr16(m, r->a[4] + 0x6Au, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C00EE:
    /* 0C00EE clr.w $7c(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x7Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C00F2 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C00F4 movea.l $76(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x76u);
    /* 0C00F8 move.l a0, $72(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x72u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C00FC move.l $8(a0), $76(a4) */
    value = rd32(m, r->a[0] + 0x8u);
    wr32(m, r->a[4] + 0x76u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0102 clr.w $82(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x82u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0106 movea.l ([$72, a4]), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x72u));
    /* 0C010C move.w #$ffff, $7e(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x7Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0112 clr.w $834(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x834u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0116 clr.w $7a(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x7Au, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C011A:
    /* 0C011A adda.w d0, a0 */
    r->a[0] += (int32_t)(int16_t)(r->d[0]);
    /* 0C011C move.l a0, $ae(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0xAEu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0120 move.w $b2(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xB2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C0124 lsl.w #$2, d1 */
    r->d[1] = set_word(r->d[1], shift(cc, r->d[1], 0x2u, 16u, SHIFT_LSL));
    /* 0C0126 movea.l (a0, d1.w), a0 */
    r->a[0] = rd32(m, r->a[0] + (int16_t)r->d[1]);
    /* 0C012A move.l a0, $9c(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x9Cu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C012E bftst $20(a0){10:1} */
    address = r->a[0] + 0x20u;
    value = memory_field(m, address, (int32_t)10u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0C0134 sne.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C0136 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1u);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C013A or.w d0, $7c(a4) */
    value = rd16(m, r->a[4] + 0x7Cu) | r->d[0];
    wr16(m, r->a[4] + 0x7Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C013E move.w $4(a0), $84(a4) */
    value = rd16(m, r->a[0] + 0x4u);
    wr16(m, r->a[4] + 0x84u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0144 move.l a0, -(a7) */
    value = r->a[0];
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0146 bsr.w $bfa96 */
    push_long(m, r, 0xC014Au);
    if (rom_0BFA96(m, r, cc) < 0)
        return -1;
    /* 0C014A bsr.w $c019e */
    push_long(m, r, 0xC014Eu);
    if (rom_0C019E(m, r, cc) < 0)
        return -1;
    /* 0C014E bsr.w $c04a2 */
    push_long(m, r, 0xC0152u);
    if (rom_0C04A2(m, r, cc) < 0)
        return -1;
    /* 0C0152 movea.l (a7)+, a0 */
    value = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[0] = value;
L_0C0154:
    /* 0C0154 move.w (a7)+, ccr */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    *cc = value;
    /* 0C0156 bne.b $c0194 */
    if (!(*cc & ZERO))
        goto L_0C0194;
    /* 0C0158 move.l a0, $aa(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0xAAu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C015C moveq #$4, d0 */
    r->d[0] = 0x4u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C015E move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0162 move.w #$4, -(a7) */
    value = 0x4u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0166 move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C016A jsr $bfa46.l */
    push_long(m, r, 0xC0170u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C0170 move.w (a7)+, d0 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[0] = set_word(r->d[0], value);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0172 move.w (a7)+, d1 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[1] = set_word(r->d[1], value);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C0174 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C0176 add.w $a0(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C017A add.w $a4(a4), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C017E move.w d0, $ba(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0xBAu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0182 move.w d1, $be(a4) */
    value = r->d[1];
    wr16(m, r->a[4] + 0xBEu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0186 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[0]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C0188 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C018A move.w d1, d0 */
    r->d[0] = set_word(r->d[0], r->d[1]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C018C move.l d0, $83e(a4) */
    value = r->d[0];
    wr32(m, r->a[4] + 0x83Eu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0190 move.l d0, $83e(a4) */
    value = r->d[0];
    wr32(m, r->a[4] + 0x83Eu, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C0194:
    /* 0C0194 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C0196(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C0196 tst.w $7e(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x7Eu), 16u);
    /* 0C019A bne.w $c03ca */
    if (!(*cc & ZERO))
        goto L_0C03CA;
    /* 0C019E tst.w $80(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x80u), 16u);
    /* 0C01A2 beq.w $c023a */
    if ((*cc & ZERO))
        goto L_0C023A;
    /* 0C01A6 lea.l ([$9c, a4], $18), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x9Cu) + 0x18u;
    /* 0C01AE move.b (a0)+, d0 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 0C01B0 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C01B2 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C01B4 move.b (a0)+, d0 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 0C01B6 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C01B8 move.b (a0)+, d1 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[1], 8u);
    /* 0C01BA ext.w d1 */
    r->d[1] = set_word(r->d[1], (int32_t)(int8_t)(r->d[1]));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C01BC swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C01BE move.b (a0)+, d1 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[1], 8u);
    /* 0C01C0 ext.w d1 */
    r->d[1] = set_word(r->d[1], (int32_t)(int8_t)(r->d[1]));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C01C2 move.b (a0)+, d2 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[2], 8u);
    /* 0C01C4 ext.w d2 */
    r->d[2] = set_word(r->d[2], (int32_t)(int8_t)(r->d[2]));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C01C6 swap d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C01C8 move.b (a0)+, d2 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[2], 8u);
    /* 0C01CA ext.w d2 */
    r->d[2] = set_word(r->d[2], (int32_t)(int8_t)(r->d[2]));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C01CC move.b (a0)+, d3 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[3], 8u);
    /* 0C01CE ext.w d3 */
    r->d[3] = set_word(r->d[3], (int32_t)(int8_t)(r->d[3]));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C01D0 swap d3 */
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    *cc = logic_cc(*cc, r->d[3], 32u);
    /* 0C01D2 move.b (a0)+, d3 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[3], 8u);
    /* 0C01D4 ext.w d3 */
    r->d[3] = set_word(r->d[3], (int32_t)(int8_t)(r->d[3]));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C01D6 tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C01DA beq.b $c0200 */
    if ((*cc & ZERO))
        goto L_0C0200;
    /* 0C01DC movea.l ([$9c, a4]), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x9Cu));
    /* 0C01E2 move.w $2(a0), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[0] + 0x2u));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0C01E6 addq.w #$1, d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], 0x1u, 16u, 0, 1));
    /* 0C01E8 lsl.w #$4, d4 */
    r->d[4] = set_word(r->d[4], shift(cc, r->d[4], 0x4u, 16u, SHIFT_LSL));
    /* 0C01EA subq.w #$1, d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], 0x1u, 16u, 1, 1));
    /* 0C01EC neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C01EE neg.w d2 */
    r->d[2] = set_word(r->d[2], alu(cc, 0u, r->d[2], 16u, 1, 1));
    /* 0C01F0 add.w d4, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[4], 16u, 0, 1));
    /* 0C01F2 add.w d4, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], r->d[4], 16u, 0, 1));
    /* 0C01F4 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C01F6 swap d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C01F8 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C01FA neg.w d2 */
    r->d[2] = set_word(r->d[2], alu(cc, 0u, r->d[2], 16u, 1, 1));
    /* 0C01FC add.w d4, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[4], 16u, 0, 1));
    /* 0C01FE add.w d4, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], r->d[4], 16u, 0, 1));
L_0C0200:
    /* 0C0200 move.l d0, $e6(a4) */
    value = r->d[0];
    wr32(m, r->a[4] + 0xE6u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0204 move.l d1, $ea(a4) */
    value = r->d[1];
    wr32(m, r->a[4] + 0xEAu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0208 move.l d2, $ee(a4) */
    value = r->d[2];
    wr32(m, r->a[4] + 0xEEu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C020C move.l d3, $f2(a4) */
    value = r->d[3];
    wr32(m, r->a[4] + 0xF2u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0210 move.w $e2(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0214 subq.w #$3, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x3u, 16u, 1, 1));
    /* 0C0216 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0218 move.w $e2(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C021C addq.w #$3, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x3u, 16u, 0, 1));
    /* 0C021E move.w $e4(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xE4u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C0222 subq.w #$6, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x6u, 16u, 1, 1));
    /* 0C0224 swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C0226 move.w $e4(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xE4u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C022A move.l d0, $f6(a4) */
    value = r->d[0];
    wr32(m, r->a[4] + 0xF6u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C022E move.l d1, $fa(a4) */
    value = r->d[1];
    wr32(m, r->a[4] + 0xFAu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0232 move.l d0, $fe(a4) */
    value = r->d[0];
    wr32(m, r->a[4] + 0xFEu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0236 move.l d1, $102(a4) */
    value = r->d[1];
    wr32(m, r->a[4] + 0x102u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C023A:
    /* 0C023A move.w $e6(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE6u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C023E sub.w $f6(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xF6u), 16u, 1, 1));
    /* 0C0242 beq.b $c025a */
    if ((*cc & ZERO))
        goto L_0C025A;
    /* 0C0244 bmi.b $c0254 */
    if ((*cc & NEGATIVE))
        goto L_0C0254;
    /* 0C0246 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C0248 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C024A neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C024C add.w d0, $f6(a4) */
    wr16(m, r->a[4] + 0xF6u, alu(cc, rd16(m, r->a[4] + 0xF6u), r->d[0], 16u, 0, 1));
    /* 0C0250 bra.w $c025a */
    goto L_0C025A;
L_0C0254:
    /* 0C0254 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C0256 add.w d0, $f6(a4) */
    wr16(m, r->a[4] + 0xF6u, alu(cc, rd16(m, r->a[4] + 0xF6u), r->d[0], 16u, 0, 1));
L_0C025A:
    /* 0C025A move.w $e8(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE8u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C025E sub.w $f8(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xF8u), 16u, 1, 1));
    /* 0C0262 beq.b $c027a */
    if ((*cc & ZERO))
        goto L_0C027A;
    /* 0C0264 bmi.b $c0274 */
    if ((*cc & NEGATIVE))
        goto L_0C0274;
    /* 0C0266 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C0268 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C026A neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C026C add.w d0, $f8(a4) */
    wr16(m, r->a[4] + 0xF8u, alu(cc, rd16(m, r->a[4] + 0xF8u), r->d[0], 16u, 0, 1));
    /* 0C0270 bra.w $c027a */
    goto L_0C027A;
L_0C0274:
    /* 0C0274 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C0276 add.w d0, $f8(a4) */
    wr16(m, r->a[4] + 0xF8u, alu(cc, rd16(m, r->a[4] + 0xF8u), r->d[0], 16u, 0, 1));
L_0C027A:
    /* 0C027A move.w $ea(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xEAu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C027E sub.w $fa(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xFAu), 16u, 1, 1));
    /* 0C0282 beq.b $c029a */
    if ((*cc & ZERO))
        goto L_0C029A;
    /* 0C0284 bmi.b $c0294 */
    if ((*cc & NEGATIVE))
        goto L_0C0294;
    /* 0C0286 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C0288 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C028A neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C028C add.w d0, $fa(a4) */
    wr16(m, r->a[4] + 0xFAu, alu(cc, rd16(m, r->a[4] + 0xFAu), r->d[0], 16u, 0, 1));
    /* 0C0290 bra.w $c029a */
    goto L_0C029A;
L_0C0294:
    /* 0C0294 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C0296 add.w d0, $fa(a4) */
    wr16(m, r->a[4] + 0xFAu, alu(cc, rd16(m, r->a[4] + 0xFAu), r->d[0], 16u, 0, 1));
L_0C029A:
    /* 0C029A move.w $ec(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xECu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C029E sub.w $fc(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xFCu), 16u, 1, 1));
    /* 0C02A2 beq.b $c02ba */
    if ((*cc & ZERO))
        goto L_0C02BA;
    /* 0C02A4 bmi.b $c02b4 */
    if ((*cc & NEGATIVE))
        goto L_0C02B4;
    /* 0C02A6 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C02A8 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C02AA neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C02AC add.w d0, $fc(a4) */
    wr16(m, r->a[4] + 0xFCu, alu(cc, rd16(m, r->a[4] + 0xFCu), r->d[0], 16u, 0, 1));
    /* 0C02B0 bra.w $c02ba */
    goto L_0C02BA;
L_0C02B4:
    /* 0C02B4 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C02B6 add.w d0, $fc(a4) */
    wr16(m, r->a[4] + 0xFCu, alu(cc, rd16(m, r->a[4] + 0xFCu), r->d[0], 16u, 0, 1));
L_0C02BA:
    /* 0C02BA move.w $ee(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xEEu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C02BE sub.w $fe(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xFEu), 16u, 1, 1));
    /* 0C02C2 beq.b $c02da */
    if ((*cc & ZERO))
        goto L_0C02DA;
    /* 0C02C4 bmi.b $c02d4 */
    if ((*cc & NEGATIVE))
        goto L_0C02D4;
    /* 0C02C6 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C02C8 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C02CA neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C02CC add.w d0, $fe(a4) */
    wr16(m, r->a[4] + 0xFEu, alu(cc, rd16(m, r->a[4] + 0xFEu), r->d[0], 16u, 0, 1));
    /* 0C02D0 bra.w $c02da */
    goto L_0C02DA;
L_0C02D4:
    /* 0C02D4 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C02D6 add.w d0, $fe(a4) */
    wr16(m, r->a[4] + 0xFEu, alu(cc, rd16(m, r->a[4] + 0xFEu), r->d[0], 16u, 0, 1));
L_0C02DA:
    /* 0C02DA move.w $f0(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xF0u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C02DE sub.w $100(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x100u), 16u, 1, 1));
    /* 0C02E2 beq.b $c02fa */
    if ((*cc & ZERO))
        goto L_0C02FA;
    /* 0C02E4 bmi.b $c02f4 */
    if ((*cc & NEGATIVE))
        goto L_0C02F4;
    /* 0C02E6 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C02E8 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C02EA neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C02EC add.w d0, $100(a4) */
    wr16(m, r->a[4] + 0x100u, alu(cc, rd16(m, r->a[4] + 0x100u), r->d[0], 16u, 0, 1));
    /* 0C02F0 bra.w $c02fa */
    goto L_0C02FA;
L_0C02F4:
    /* 0C02F4 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C02F6 add.w d0, $100(a4) */
    wr16(m, r->a[4] + 0x100u, alu(cc, rd16(m, r->a[4] + 0x100u), r->d[0], 16u, 0, 1));
L_0C02FA:
    /* 0C02FA move.w $f2(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xF2u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C02FE sub.w $102(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x102u), 16u, 1, 1));
    /* 0C0302 beq.b $c031a */
    if ((*cc & ZERO))
        goto L_0C031A;
    /* 0C0304 bmi.b $c0314 */
    if ((*cc & NEGATIVE))
        goto L_0C0314;
    /* 0C0306 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C0308 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C030A neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C030C add.w d0, $102(a4) */
    wr16(m, r->a[4] + 0x102u, alu(cc, rd16(m, r->a[4] + 0x102u), r->d[0], 16u, 0, 1));
    /* 0C0310 bra.w $c031a */
    goto L_0C031A;
L_0C0314:
    /* 0C0314 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C0316 add.w d0, $102(a4) */
    wr16(m, r->a[4] + 0x102u, alu(cc, rd16(m, r->a[4] + 0x102u), r->d[0], 16u, 0, 1));
L_0C031A:
    /* 0C031A move.w $f4(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xF4u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C031E sub.w $104(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x104u), 16u, 1, 1));
    /* 0C0322 beq.b $c033a */
    if ((*cc & ZERO))
        goto L_0C033A;
    /* 0C0324 bmi.b $c0334 */
    if ((*cc & NEGATIVE))
        goto L_0C0334;
    /* 0C0326 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C0328 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C032A neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C032C add.w d0, $104(a4) */
    wr16(m, r->a[4] + 0x104u, alu(cc, rd16(m, r->a[4] + 0x104u), r->d[0], 16u, 0, 1));
    /* 0C0330 bra.w $c033a */
    goto L_0C033A;
L_0C0334:
    /* 0C0334 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C0336 add.w d0, $104(a4) */
    wr16(m, r->a[4] + 0x104u, alu(cc, rd16(m, r->a[4] + 0x104u), r->d[0], 16u, 0, 1));
L_0C033A:
    /* 0C033A move.w $e6(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE6u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C033E add.w $a0(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C0342 sub.w $83e(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x83Eu), 16u, 1, 1));
    /* 0C0346 beq.b $c035e */
    if ((*cc & ZERO))
        goto L_0C035E;
    /* 0C0348 bmi.b $c0358 */
    if ((*cc & NEGATIVE))
        goto L_0C0358;
    /* 0C034A neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C034C asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C034E neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C0350 add.w d0, $83e(a4) */
    wr16(m, r->a[4] + 0x83Eu, alu(cc, rd16(m, r->a[4] + 0x83Eu), r->d[0], 16u, 0, 1));
    /* 0C0354 bra.w $c035e */
    goto L_0C035E;
L_0C0358:
    /* 0C0358 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C035A add.w d0, $83e(a4) */
    wr16(m, r->a[4] + 0x83Eu, alu(cc, rd16(m, r->a[4] + 0x83Eu), r->d[0], 16u, 0, 1));
L_0C035E:
    /* 0C035E move.w $e8(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE8u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0362 add.w $a0(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C0366 sub.w $840(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x840u), 16u, 1, 1));
    /* 0C036A beq.b $c0382 */
    if ((*cc & ZERO))
        goto L_0C0382;
    /* 0C036C bmi.b $c037c */
    if ((*cc & NEGATIVE))
        goto L_0C037C;
    /* 0C036E neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C0370 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C0372 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C0374 add.w d0, $840(a4) */
    wr16(m, r->a[4] + 0x840u, alu(cc, rd16(m, r->a[4] + 0x840u), r->d[0], 16u, 0, 1));
    /* 0C0378 bra.w $c0382 */
    goto L_0C0382;
L_0C037C:
    /* 0C037C asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C037E add.w d0, $840(a4) */
    wr16(m, r->a[4] + 0x840u, alu(cc, rd16(m, r->a[4] + 0x840u), r->d[0], 16u, 0, 1));
L_0C0382:
    /* 0C0382 move.w $ee(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xEEu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0386 add.w $a0(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C038A sub.w $842(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x842u), 16u, 1, 1));
    /* 0C038E beq.b $c03a6 */
    if ((*cc & ZERO))
        goto L_0C03A6;
    /* 0C0390 bmi.b $c03a0 */
    if ((*cc & NEGATIVE))
        goto L_0C03A0;
    /* 0C0392 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C0394 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C0396 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C0398 add.w d0, $842(a4) */
    wr16(m, r->a[4] + 0x842u, alu(cc, rd16(m, r->a[4] + 0x842u), r->d[0], 16u, 0, 1));
    /* 0C039C bra.w $c03a6 */
    goto L_0C03A6;
L_0C03A0:
    /* 0C03A0 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C03A2 add.w d0, $842(a4) */
    wr16(m, r->a[4] + 0x842u, alu(cc, rd16(m, r->a[4] + 0x842u), r->d[0], 16u, 0, 1));
L_0C03A6:
    /* 0C03A6 move.w $f0(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xF0u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C03AA add.w $a0(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C03AE sub.w $844(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x844u), 16u, 1, 1));
    /* 0C03B2 beq.b $c03ca */
    if ((*cc & ZERO))
        goto L_0C03CA;
    /* 0C03B4 bmi.b $c03c4 */
    if ((*cc & NEGATIVE))
        goto L_0C03C4;
    /* 0C03B6 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C03B8 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C03BA neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C03BC add.w d0, $844(a4) */
    wr16(m, r->a[4] + 0x844u, alu(cc, rd16(m, r->a[4] + 0x844u), r->d[0], 16u, 0, 1));
    /* 0C03C0 bra.w $c03ca */
    goto L_0C03CA;
L_0C03C4:
    /* 0C03C4 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C03C6 add.w d0, $844(a4) */
    wr16(m, r->a[4] + 0x844u, alu(cc, rd16(m, r->a[4] + 0x844u), r->d[0], 16u, 0, 1));
L_0C03CA:
    /* 0C03CA rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C019E(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C019E tst.w $80(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x80u), 16u);
    /* 0C01A2 beq.w $c023a */
    if ((*cc & ZERO))
        goto L_0C023A;
    /* 0C01A6 lea.l ([$9c, a4], $18), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x9Cu) + 0x18u;
    /* 0C01AE move.b (a0)+, d0 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 0C01B0 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C01B2 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C01B4 move.b (a0)+, d0 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 0C01B6 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C01B8 move.b (a0)+, d1 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[1], 8u);
    /* 0C01BA ext.w d1 */
    r->d[1] = set_word(r->d[1], (int32_t)(int8_t)(r->d[1]));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C01BC swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C01BE move.b (a0)+, d1 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[1], 8u);
    /* 0C01C0 ext.w d1 */
    r->d[1] = set_word(r->d[1], (int32_t)(int8_t)(r->d[1]));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C01C2 move.b (a0)+, d2 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[2], 8u);
    /* 0C01C4 ext.w d2 */
    r->d[2] = set_word(r->d[2], (int32_t)(int8_t)(r->d[2]));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C01C6 swap d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C01C8 move.b (a0)+, d2 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[2], 8u);
    /* 0C01CA ext.w d2 */
    r->d[2] = set_word(r->d[2], (int32_t)(int8_t)(r->d[2]));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C01CC move.b (a0)+, d3 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[3], 8u);
    /* 0C01CE ext.w d3 */
    r->d[3] = set_word(r->d[3], (int32_t)(int8_t)(r->d[3]));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C01D0 swap d3 */
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    *cc = logic_cc(*cc, r->d[3], 32u);
    /* 0C01D2 move.b (a0)+, d3 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[3], 8u);
    /* 0C01D4 ext.w d3 */
    r->d[3] = set_word(r->d[3], (int32_t)(int8_t)(r->d[3]));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C01D6 tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C01DA beq.b $c0200 */
    if ((*cc & ZERO))
        goto L_0C0200;
    /* 0C01DC movea.l ([$9c, a4]), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x9Cu));
    /* 0C01E2 move.w $2(a0), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[0] + 0x2u));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0C01E6 addq.w #$1, d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], 0x1u, 16u, 0, 1));
    /* 0C01E8 lsl.w #$4, d4 */
    r->d[4] = set_word(r->d[4], shift(cc, r->d[4], 0x4u, 16u, SHIFT_LSL));
    /* 0C01EA subq.w #$1, d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], 0x1u, 16u, 1, 1));
    /* 0C01EC neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C01EE neg.w d2 */
    r->d[2] = set_word(r->d[2], alu(cc, 0u, r->d[2], 16u, 1, 1));
    /* 0C01F0 add.w d4, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[4], 16u, 0, 1));
    /* 0C01F2 add.w d4, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], r->d[4], 16u, 0, 1));
    /* 0C01F4 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C01F6 swap d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C01F8 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C01FA neg.w d2 */
    r->d[2] = set_word(r->d[2], alu(cc, 0u, r->d[2], 16u, 1, 1));
    /* 0C01FC add.w d4, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[4], 16u, 0, 1));
    /* 0C01FE add.w d4, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], r->d[4], 16u, 0, 1));
L_0C0200:
    /* 0C0200 move.l d0, $e6(a4) */
    value = r->d[0];
    wr32(m, r->a[4] + 0xE6u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0204 move.l d1, $ea(a4) */
    value = r->d[1];
    wr32(m, r->a[4] + 0xEAu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0208 move.l d2, $ee(a4) */
    value = r->d[2];
    wr32(m, r->a[4] + 0xEEu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C020C move.l d3, $f2(a4) */
    value = r->d[3];
    wr32(m, r->a[4] + 0xF2u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0210 move.w $e2(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0214 subq.w #$3, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x3u, 16u, 1, 1));
    /* 0C0216 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0218 move.w $e2(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C021C addq.w #$3, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x3u, 16u, 0, 1));
    /* 0C021E move.w $e4(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xE4u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C0222 subq.w #$6, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x6u, 16u, 1, 1));
    /* 0C0224 swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C0226 move.w $e4(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xE4u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C022A move.l d0, $f6(a4) */
    value = r->d[0];
    wr32(m, r->a[4] + 0xF6u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C022E move.l d1, $fa(a4) */
    value = r->d[1];
    wr32(m, r->a[4] + 0xFAu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0232 move.l d0, $fe(a4) */
    value = r->d[0];
    wr32(m, r->a[4] + 0xFEu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0236 move.l d1, $102(a4) */
    value = r->d[1];
    wr32(m, r->a[4] + 0x102u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C023A:
    /* 0C023A move.w $e6(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE6u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C023E sub.w $f6(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xF6u), 16u, 1, 1));
    /* 0C0242 beq.b $c025a */
    if ((*cc & ZERO))
        goto L_0C025A;
    /* 0C0244 bmi.b $c0254 */
    if ((*cc & NEGATIVE))
        goto L_0C0254;
    /* 0C0246 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C0248 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C024A neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C024C add.w d0, $f6(a4) */
    wr16(m, r->a[4] + 0xF6u, alu(cc, rd16(m, r->a[4] + 0xF6u), r->d[0], 16u, 0, 1));
    /* 0C0250 bra.w $c025a */
    goto L_0C025A;
L_0C0254:
    /* 0C0254 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C0256 add.w d0, $f6(a4) */
    wr16(m, r->a[4] + 0xF6u, alu(cc, rd16(m, r->a[4] + 0xF6u), r->d[0], 16u, 0, 1));
L_0C025A:
    /* 0C025A move.w $e8(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE8u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C025E sub.w $f8(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xF8u), 16u, 1, 1));
    /* 0C0262 beq.b $c027a */
    if ((*cc & ZERO))
        goto L_0C027A;
    /* 0C0264 bmi.b $c0274 */
    if ((*cc & NEGATIVE))
        goto L_0C0274;
    /* 0C0266 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C0268 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C026A neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C026C add.w d0, $f8(a4) */
    wr16(m, r->a[4] + 0xF8u, alu(cc, rd16(m, r->a[4] + 0xF8u), r->d[0], 16u, 0, 1));
    /* 0C0270 bra.w $c027a */
    goto L_0C027A;
L_0C0274:
    /* 0C0274 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C0276 add.w d0, $f8(a4) */
    wr16(m, r->a[4] + 0xF8u, alu(cc, rd16(m, r->a[4] + 0xF8u), r->d[0], 16u, 0, 1));
L_0C027A:
    /* 0C027A move.w $ea(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xEAu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C027E sub.w $fa(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xFAu), 16u, 1, 1));
    /* 0C0282 beq.b $c029a */
    if ((*cc & ZERO))
        goto L_0C029A;
    /* 0C0284 bmi.b $c0294 */
    if ((*cc & NEGATIVE))
        goto L_0C0294;
    /* 0C0286 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C0288 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C028A neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C028C add.w d0, $fa(a4) */
    wr16(m, r->a[4] + 0xFAu, alu(cc, rd16(m, r->a[4] + 0xFAu), r->d[0], 16u, 0, 1));
    /* 0C0290 bra.w $c029a */
    goto L_0C029A;
L_0C0294:
    /* 0C0294 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C0296 add.w d0, $fa(a4) */
    wr16(m, r->a[4] + 0xFAu, alu(cc, rd16(m, r->a[4] + 0xFAu), r->d[0], 16u, 0, 1));
L_0C029A:
    /* 0C029A move.w $ec(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xECu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C029E sub.w $fc(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xFCu), 16u, 1, 1));
    /* 0C02A2 beq.b $c02ba */
    if ((*cc & ZERO))
        goto L_0C02BA;
    /* 0C02A4 bmi.b $c02b4 */
    if ((*cc & NEGATIVE))
        goto L_0C02B4;
    /* 0C02A6 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C02A8 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C02AA neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C02AC add.w d0, $fc(a4) */
    wr16(m, r->a[4] + 0xFCu, alu(cc, rd16(m, r->a[4] + 0xFCu), r->d[0], 16u, 0, 1));
    /* 0C02B0 bra.w $c02ba */
    goto L_0C02BA;
L_0C02B4:
    /* 0C02B4 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C02B6 add.w d0, $fc(a4) */
    wr16(m, r->a[4] + 0xFCu, alu(cc, rd16(m, r->a[4] + 0xFCu), r->d[0], 16u, 0, 1));
L_0C02BA:
    /* 0C02BA move.w $ee(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xEEu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C02BE sub.w $fe(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xFEu), 16u, 1, 1));
    /* 0C02C2 beq.b $c02da */
    if ((*cc & ZERO))
        goto L_0C02DA;
    /* 0C02C4 bmi.b $c02d4 */
    if ((*cc & NEGATIVE))
        goto L_0C02D4;
    /* 0C02C6 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C02C8 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C02CA neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C02CC add.w d0, $fe(a4) */
    wr16(m, r->a[4] + 0xFEu, alu(cc, rd16(m, r->a[4] + 0xFEu), r->d[0], 16u, 0, 1));
    /* 0C02D0 bra.w $c02da */
    goto L_0C02DA;
L_0C02D4:
    /* 0C02D4 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C02D6 add.w d0, $fe(a4) */
    wr16(m, r->a[4] + 0xFEu, alu(cc, rd16(m, r->a[4] + 0xFEu), r->d[0], 16u, 0, 1));
L_0C02DA:
    /* 0C02DA move.w $f0(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xF0u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C02DE sub.w $100(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x100u), 16u, 1, 1));
    /* 0C02E2 beq.b $c02fa */
    if ((*cc & ZERO))
        goto L_0C02FA;
    /* 0C02E4 bmi.b $c02f4 */
    if ((*cc & NEGATIVE))
        goto L_0C02F4;
    /* 0C02E6 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C02E8 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C02EA neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C02EC add.w d0, $100(a4) */
    wr16(m, r->a[4] + 0x100u, alu(cc, rd16(m, r->a[4] + 0x100u), r->d[0], 16u, 0, 1));
    /* 0C02F0 bra.w $c02fa */
    goto L_0C02FA;
L_0C02F4:
    /* 0C02F4 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C02F6 add.w d0, $100(a4) */
    wr16(m, r->a[4] + 0x100u, alu(cc, rd16(m, r->a[4] + 0x100u), r->d[0], 16u, 0, 1));
L_0C02FA:
    /* 0C02FA move.w $f2(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xF2u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C02FE sub.w $102(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x102u), 16u, 1, 1));
    /* 0C0302 beq.b $c031a */
    if ((*cc & ZERO))
        goto L_0C031A;
    /* 0C0304 bmi.b $c0314 */
    if ((*cc & NEGATIVE))
        goto L_0C0314;
    /* 0C0306 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C0308 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C030A neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C030C add.w d0, $102(a4) */
    wr16(m, r->a[4] + 0x102u, alu(cc, rd16(m, r->a[4] + 0x102u), r->d[0], 16u, 0, 1));
    /* 0C0310 bra.w $c031a */
    goto L_0C031A;
L_0C0314:
    /* 0C0314 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C0316 add.w d0, $102(a4) */
    wr16(m, r->a[4] + 0x102u, alu(cc, rd16(m, r->a[4] + 0x102u), r->d[0], 16u, 0, 1));
L_0C031A:
    /* 0C031A move.w $f4(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xF4u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C031E sub.w $104(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x104u), 16u, 1, 1));
    /* 0C0322 beq.b $c033a */
    if ((*cc & ZERO))
        goto L_0C033A;
    /* 0C0324 bmi.b $c0334 */
    if ((*cc & NEGATIVE))
        goto L_0C0334;
    /* 0C0326 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C0328 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C032A neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C032C add.w d0, $104(a4) */
    wr16(m, r->a[4] + 0x104u, alu(cc, rd16(m, r->a[4] + 0x104u), r->d[0], 16u, 0, 1));
    /* 0C0330 bra.w $c033a */
    goto L_0C033A;
L_0C0334:
    /* 0C0334 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C0336 add.w d0, $104(a4) */
    wr16(m, r->a[4] + 0x104u, alu(cc, rd16(m, r->a[4] + 0x104u), r->d[0], 16u, 0, 1));
L_0C033A:
    /* 0C033A move.w $e6(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE6u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C033E add.w $a0(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C0342 sub.w $83e(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x83Eu), 16u, 1, 1));
    /* 0C0346 beq.b $c035e */
    if ((*cc & ZERO))
        goto L_0C035E;
    /* 0C0348 bmi.b $c0358 */
    if ((*cc & NEGATIVE))
        goto L_0C0358;
    /* 0C034A neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C034C asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C034E neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C0350 add.w d0, $83e(a4) */
    wr16(m, r->a[4] + 0x83Eu, alu(cc, rd16(m, r->a[4] + 0x83Eu), r->d[0], 16u, 0, 1));
    /* 0C0354 bra.w $c035e */
    goto L_0C035E;
L_0C0358:
    /* 0C0358 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C035A add.w d0, $83e(a4) */
    wr16(m, r->a[4] + 0x83Eu, alu(cc, rd16(m, r->a[4] + 0x83Eu), r->d[0], 16u, 0, 1));
L_0C035E:
    /* 0C035E move.w $e8(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE8u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0362 add.w $a0(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C0366 sub.w $840(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x840u), 16u, 1, 1));
    /* 0C036A beq.b $c0382 */
    if ((*cc & ZERO))
        goto L_0C0382;
    /* 0C036C bmi.b $c037c */
    if ((*cc & NEGATIVE))
        goto L_0C037C;
    /* 0C036E neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C0370 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C0372 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C0374 add.w d0, $840(a4) */
    wr16(m, r->a[4] + 0x840u, alu(cc, rd16(m, r->a[4] + 0x840u), r->d[0], 16u, 0, 1));
    /* 0C0378 bra.w $c0382 */
    goto L_0C0382;
L_0C037C:
    /* 0C037C asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C037E add.w d0, $840(a4) */
    wr16(m, r->a[4] + 0x840u, alu(cc, rd16(m, r->a[4] + 0x840u), r->d[0], 16u, 0, 1));
L_0C0382:
    /* 0C0382 move.w $ee(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xEEu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0386 add.w $a0(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C038A sub.w $842(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x842u), 16u, 1, 1));
    /* 0C038E beq.b $c03a6 */
    if ((*cc & ZERO))
        goto L_0C03A6;
    /* 0C0390 bmi.b $c03a0 */
    if ((*cc & NEGATIVE))
        goto L_0C03A0;
    /* 0C0392 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C0394 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C0396 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C0398 add.w d0, $842(a4) */
    wr16(m, r->a[4] + 0x842u, alu(cc, rd16(m, r->a[4] + 0x842u), r->d[0], 16u, 0, 1));
    /* 0C039C bra.w $c03a6 */
    goto L_0C03A6;
L_0C03A0:
    /* 0C03A0 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C03A2 add.w d0, $842(a4) */
    wr16(m, r->a[4] + 0x842u, alu(cc, rd16(m, r->a[4] + 0x842u), r->d[0], 16u, 0, 1));
L_0C03A6:
    /* 0C03A6 move.w $f0(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xF0u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C03AA add.w $a0(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C03AE sub.w $844(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x844u), 16u, 1, 1));
    /* 0C03B2 beq.b $c03ca */
    if ((*cc & ZERO))
        goto L_0C03CA;
    /* 0C03B4 bmi.b $c03c4 */
    if ((*cc & NEGATIVE))
        goto L_0C03C4;
    /* 0C03B6 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C03B8 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C03BA neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C03BC add.w d0, $844(a4) */
    wr16(m, r->a[4] + 0x844u, alu(cc, rd16(m, r->a[4] + 0x844u), r->d[0], 16u, 0, 1));
    /* 0C03C0 bra.w $c03ca */
    goto L_0C03CA;
L_0C03C4:
    /* 0C03C4 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C03C6 add.w d0, $844(a4) */
    wr16(m, r->a[4] + 0x844u, alu(cc, rd16(m, r->a[4] + 0x844u), r->d[0], 16u, 0, 1));
L_0C03CA:
    /* 0C03CA rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C03CC(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 0C03CC bfextu ([$9c, a4], $20){14:2}, d0 */
    address = rd32(m, r->a[4] + 0x9Cu) + 0x20u;
    value = memory_field(m, address, (int32_t)14u, 2u);
    *cc = logic_cc(*cc, value << (32u - (2u)), 32u);
    r->d[0] = value;
    /* 0C03D6 jmp ([$c03e0, pc, d0.w * 4]) */
    address = rd32(m, 0xC03E0u + ((int16_t)r->d[0] * 4));
    switch (address) {
    case 0x0C03F0u:
        return rom_0C03F0(m, r, cc);
    case 0x0C03F6u:
        return rom_0C03F6(m, r, cc);
    case 0x0C0426u:
        return rom_0C0426(m, r, cc);
    case 0x0C0488u:
        return rom_0C0488(m, r, cc);
    default:
        return -1;
    }
}

static int rom_0C03F0(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C03F0 tst.w $80(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x80u), 16u);
    /* 0C03F4 beq.b $c0416 */
    if ((*cc & ZERO))
        goto L_0C0416;
    /* 0C03F6 move.w ([$9c, a4], $22), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, r->a[4] + 0x9Cu) + 0x22u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C03FE tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C0402 beq.b $c0406 */
    if ((*cc & ZERO))
        goto L_0C0406;
    /* 0C0404 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
L_0C0406:
    /* 0C0406 add.w d0, $a0(a4) */
    wr16(m, r->a[4] + 0xA0u, alu(cc, rd16(m, r->a[4] + 0xA0u), r->d[0], 16u, 0, 1));
    /* 0C040A move.w ([$9c, a4], $26), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, r->a[4] + 0x9Cu) + 0x26u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0412 add.w d0, $a4(a4) */
    wr16(m, r->a[4] + 0xA4u, alu(cc, rd16(m, r->a[4] + 0xA4u), r->d[0], 16u, 0, 1));
L_0C0416:
    /* 0C0416 tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C041A bmi.b $c0424 */
    if ((*cc & NEGATIVE))
        goto L_0C0424;
    /* 0C041C clr.l $c2(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC2u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0420 clr.l $c6(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC6u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C0424:
    /* 0C0424 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C03F6(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C03F6 move.w ([$9c, a4], $22), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, r->a[4] + 0x9Cu) + 0x22u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C03FE tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C0402 beq.b $c0406 */
    if ((*cc & ZERO))
        goto L_0C0406;
    /* 0C0404 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
L_0C0406:
    /* 0C0406 add.w d0, $a0(a4) */
    wr16(m, r->a[4] + 0xA0u, alu(cc, rd16(m, r->a[4] + 0xA0u), r->d[0], 16u, 0, 1));
    /* 0C040A move.w ([$9c, a4], $26), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, r->a[4] + 0x9Cu) + 0x26u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0412 add.w d0, $a4(a4) */
    wr16(m, r->a[4] + 0xA4u, alu(cc, rd16(m, r->a[4] + 0xA4u), r->d[0], 16u, 0, 1));
    /* 0C0416 tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C041A bmi.b $c0424 */
    if ((*cc & NEGATIVE))
        goto L_0C0424;
    /* 0C041C clr.l $c2(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC2u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0420 clr.l $c6(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC6u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C0424:
    /* 0C0424 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C0426(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C0426 tst.w $80(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x80u), 16u);
    /* 0C042A beq.b $c0488 */
    if ((*cc & ZERO))
        goto L_0C0488;
    /* 0C042C tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C0430 bmi.b $c0488 */
    if ((*cc & NEGATIVE))
        goto L_0C0488;
    /* 0C0432 clr.w $a2(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0xA2u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0436 clr.w $a6(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0xA6u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C043A move.l ([$9c, a4], $22), $c2(a4) */
    value = rd32(m, rd32(m, r->a[4] + 0x9Cu) + 0x22u);
    wr32(m, r->a[4] + 0xC2u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0444 move.l ([$9c, a4], $26), $c6(a4) */
    value = rd32(m, rd32(m, r->a[4] + 0x9Cu) + 0x26u);
    wr32(m, r->a[4] + 0xC6u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C044E tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C0452 beq.b $c0458 */
    if ((*cc & ZERO))
        goto L_0C0458;
    /* 0C0454 neg.l $c2(a4) */
    wr32(m, r->a[4] + 0xC2u, alu(cc, 0u, rd32(m, r->a[4] + 0xC2u), 32u, 1, 1));
L_0C0458:
    /* 0C0458 move.l ([$ae, a4], $c), d0 */
    r->d[0] = rd32(m, rd32(m, r->a[4] + 0xAEu) + 0xCu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0460 andi.l #$400, d0 */
    r->d[0] = r->d[0] & 0x400u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0466 beq.b $c0488 */
    if ((*cc & ZERO))
        goto L_0C0488;
    /* 0C0468 move.l $48(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x48u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C046C move.l $4a(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0x4Au);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C0470 clr.w d0 */
    r->d[0] = set_word(r->d[0], 0u);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0472 clr.w d1 */
    r->d[1] = set_word(r->d[1], 0u);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C0474 add.l d0, $c2(a4) */
    wr32(m, r->a[4] + 0xC2u, alu(cc, rd32(m, r->a[4] + 0xC2u), r->d[0], 32u, 0, 1));
    /* 0C0478 add.l d1, $c6(a4) */
    wr32(m, r->a[4] + 0xC6u, alu(cc, rd32(m, r->a[4] + 0xC6u), r->d[1], 32u, 0, 1));
    /* 0C047C clr.l $42(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0480 clr.w $48(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x48u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0484 clr.w $4a(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x4Au, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C0488:
    /* 0C0488 addi.l #$2000, $c6(a4) */
    wr32(m, r->a[4] + 0xC6u, alu(cc, rd32(m, r->a[4] + 0xC6u), 0x2000u, 32u, 0, 1));
    /* 0C0490 move.l $c2(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xC2u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0494 add.l d0, $a0(a4) */
    wr32(m, r->a[4] + 0xA0u, alu(cc, rd32(m, r->a[4] + 0xA0u), r->d[0], 32u, 0, 1));
    /* 0C0498 move.l $c6(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xC6u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C049C add.l d0, $a4(a4) */
    wr32(m, r->a[4] + 0xA4u, alu(cc, rd32(m, r->a[4] + 0xA4u), r->d[0], 32u, 0, 1));
    /* 0C04A0 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C0488(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C0488 addi.l #$2000, $c6(a4) */
    wr32(m, r->a[4] + 0xC6u, alu(cc, rd32(m, r->a[4] + 0xC6u), 0x2000u, 32u, 0, 1));
    /* 0C0490 move.l $c2(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xC2u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0494 add.l d0, $a0(a4) */
    wr32(m, r->a[4] + 0xA0u, alu(cc, rd32(m, r->a[4] + 0xA0u), r->d[0], 32u, 0, 1));
    /* 0C0498 move.l $c6(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xC6u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C049C add.l d0, $a4(a4) */
    wr32(m, r->a[4] + 0xA4u, alu(cc, rd32(m, r->a[4] + 0xA4u), r->d[0], 32u, 0, 1));
    /* 0C04A0 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C04A2(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C04A2 tst.w ([$72, a4], $c) */
    *cc = logic_cc(*cc, rd16(m, rd32(m, r->a[4] + 0x72u) + 0xCu), 16u);
    /* 0C04AA beq.b $c04f0 */
    if ((*cc & ZERO))
        goto L_0C04F0;
    /* 0C04AC lea.l ([$9c, a4], $1c), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x9Cu) + 0x1Cu;
    /* 0C04B4 move.b (a0)+, d0 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 0C04B6 move.b (a0)+, d1 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[1], 8u);
    /* 0C04B8 move.w (a0)+, d2 */
    value = rd16(m, r->a[0]);
    r->a[0] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C04BA ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C04BC ext.w d1 */
    r->d[1] = set_word(r->d[1], (int32_t)(int8_t)(r->d[1]));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C04BE ext.w d2 */
    r->d[2] = set_word(r->d[2], (int32_t)(int8_t)(r->d[2]));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C04C0 add.w d1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[1], 16u, 0, 1));
    /* 0C04C2 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C04C4 tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C04C8 beq.b $c04de */
    if ((*cc & ZERO))
        goto L_0C04DE;
    /* 0C04CA movea.l ([$9c, a4]), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x9Cu));
    /* 0C04D0 move.w $2(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C04D4 addq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 0, 1));
    /* 0C04D6 lsl.w #$4, d1 */
    r->d[1] = set_word(r->d[1], shift(cc, r->d[1], 0x4u, 16u, SHIFT_LSL));
    /* 0C04D8 subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
    /* 0C04DA neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C04DC add.w d1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[1], 16u, 0, 1));
L_0C04DE:
    /* 0C04DE move.w d0, $8e(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x8Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C04E2 move.w d2, $90(a4) */
    value = r->d[2];
    wr16(m, r->a[4] + 0x90u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C04E6 move.w d0, $92(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x92u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C04EA move.w d2, $94(a4) */
    value = r->d[2];
    wr16(m, r->a[4] + 0x94u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C04EE rts */
    r->a[7] += 4u;
    return 0;
L_0C04F0:
    /* 0C04F0 move.w ([$9c, a4], $8), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, rd32(m, r->a[4] + 0x9Cu) + 0x8u));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C04F8 cmpi.w #$3, d3 */
    (void)alu(cc, r->d[3], 0x3u, 16u, 1, 0);
    /* 0C04FC bhi.b $c0508 */
    if (!(*cc & (CARRY | ZERO)))
        goto L_0C0508;
    /* 0C04FE tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C0502 beq.b $c0508 */
    if ((*cc & ZERO))
        goto L_0C0508;
    /* 0C0504 eori.w #$1, d3 */
    r->d[3] = set_word(r->d[3], r->d[3] ^ 0x1u);
    *cc = logic_cc(*cc, r->d[3], 16u);
L_0C0508:
    /* 0C0508 move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C050C move.w d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C050E move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0512 jsr $bfa46.l */
    push_long(m, r, 0xC0518u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C0518 move.w (a7)+, d0 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[0] = set_word(r->d[0], value);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C051A move.w (a7)+, d1 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[1] = set_word(r->d[1], value);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C051C addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C051E move.w $e6(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xE6u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C0522 cmp.w $ee(a4), d2 */
    (void)alu(cc, r->d[2], rd16(m, r->a[4] + 0xEEu), 16u, 1, 0);
    /* 0C0526 ble.b $c052c */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C052C;
    /* 0C0528 move.w $ee(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xEEu));
    *cc = logic_cc(*cc, r->d[2], 16u);
L_0C052C:
    /* 0C052C cmp.w d2, d0 */
    (void)alu(cc, r->d[0], r->d[2], 16u, 1, 0);
    /* 0C052E bge.b $c0532 */
    if (!signed_less(*cc))
        goto L_0C0532;
    /* 0C0530 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C0532:
    /* 0C0532 move.w $e8(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xE8u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C0536 cmp.w $f0(a4), d2 */
    (void)alu(cc, r->d[2], rd16(m, r->a[4] + 0xF0u), 16u, 1, 0);
    /* 0C053A bge.b $c0540 */
    if (!signed_less(*cc))
        goto L_0C0540;
    /* 0C053C move.w $f0(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xF0u));
    *cc = logic_cc(*cc, r->d[2], 16u);
L_0C0540:
    /* 0C0540 cmp.w d2, d0 */
    (void)alu(cc, r->d[0], r->d[2], 16u, 1, 0);
    /* 0C0542 ble.b $c0546 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C0546;
    /* 0C0544 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C0546:
    /* 0C0546 move.w d0, $8e(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x8Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C054A move.w d1, $90(a4) */
    value = r->d[1];
    wr16(m, r->a[4] + 0x90u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C054E cmpi.w #$3, d4 */
    (void)alu(cc, r->d[4], 0x3u, 16u, 1, 0);
    /* 0C0552 bhi.w $c0598 */
    if (!(*cc & (CARRY | ZERO)))
        goto L_0C0598;
    /* 0C0556 eori.w #$1, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] ^ 0x1u);
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0C055A move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C055E move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0560 move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0564 jsr $bfa46.l */
    push_long(m, r, 0xC056Au);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C056A move.w (a7)+, d0 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[0] = set_word(r->d[0], value);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C056C move.w (a7)+, d1 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[1] = set_word(r->d[1], value);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C056E addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C0570 move.w $e6(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xE6u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C0574 cmp.w $ee(a4), d2 */
    (void)alu(cc, r->d[2], rd16(m, r->a[4] + 0xEEu), 16u, 1, 0);
    /* 0C0578 ble.b $c057e */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C057E;
    /* 0C057A move.w $ee(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xEEu));
    *cc = logic_cc(*cc, r->d[2], 16u);
L_0C057E:
    /* 0C057E cmp.w d2, d0 */
    (void)alu(cc, r->d[0], r->d[2], 16u, 1, 0);
    /* 0C0580 bge.b $c0584 */
    if (!signed_less(*cc))
        goto L_0C0584;
    /* 0C0582 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C0584:
    /* 0C0584 move.w $e8(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xE8u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C0588 cmp.w $f0(a4), d2 */
    (void)alu(cc, r->d[2], rd16(m, r->a[4] + 0xF0u), 16u, 1, 0);
    /* 0C058C bge.b $c0592 */
    if (!signed_less(*cc))
        goto L_0C0592;
    /* 0C058E move.w $f0(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xF0u));
    *cc = logic_cc(*cc, r->d[2], 16u);
L_0C0592:
    /* 0C0592 cmp.w d2, d0 */
    (void)alu(cc, r->d[0], r->d[2], 16u, 1, 0);
    /* 0C0594 ble.b $c0598 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C0598;
    /* 0C0596 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C0598:
    /* 0C0598 move.w d0, $92(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x92u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C059C move.w d1, $94(a4) */
    value = r->d[1];
    wr16(m, r->a[4] + 0x94u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C05A0 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C04AC(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C04AC lea.l ([$9c, a4], $1c), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x9Cu) + 0x1Cu;
    /* 0C04B4 move.b (a0)+, d0 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 0C04B6 move.b (a0)+, d1 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[1], 8u);
    /* 0C04B8 move.w (a0)+, d2 */
    value = rd16(m, r->a[0]);
    r->a[0] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C04BA ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C04BC ext.w d1 */
    r->d[1] = set_word(r->d[1], (int32_t)(int8_t)(r->d[1]));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C04BE ext.w d2 */
    r->d[2] = set_word(r->d[2], (int32_t)(int8_t)(r->d[2]));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C04C0 add.w d1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[1], 16u, 0, 1));
    /* 0C04C2 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C04C4 tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C04C8 beq.b $c04de */
    if ((*cc & ZERO))
        goto L_0C04DE;
    /* 0C04CA movea.l ([$9c, a4]), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x9Cu));
    /* 0C04D0 move.w $2(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C04D4 addq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 0, 1));
    /* 0C04D6 lsl.w #$4, d1 */
    r->d[1] = set_word(r->d[1], shift(cc, r->d[1], 0x4u, 16u, SHIFT_LSL));
    /* 0C04D8 subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
    /* 0C04DA neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C04DC add.w d1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[1], 16u, 0, 1));
L_0C04DE:
    /* 0C04DE move.w d0, $8e(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x8Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C04E2 move.w d2, $90(a4) */
    value = r->d[2];
    wr16(m, r->a[4] + 0x90u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C04E6 move.w d0, $92(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x92u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C04EA move.w d2, $94(a4) */
    value = r->d[2];
    wr16(m, r->a[4] + 0x94u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C04EE rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C05A2(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 0C05A2 moveq #$0, d5 */
    r->d[5] = 0x0u;
    *cc = logic_cc(*cc, r->d[5], 32u);
    /* 0C05A4 move.w ([$9c, a4], $8), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, rd32(m, r->a[4] + 0x9Cu) + 0x8u));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0C05AC cmpi.w #$3, d4 */
    (void)alu(cc, r->d[4], 0x3u, 16u, 1, 0);
    /* 0C05B0 bhi.b $c05bc */
    if (!(*cc & (CARRY | ZERO)))
        goto L_0C05BC;
    /* 0C05B2 tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C05B6 beq.b $c05bc */
    if ((*cc & ZERO))
        goto L_0C05BC;
    /* 0C05B8 eori.w #$1, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] ^ 0x1u);
    *cc = logic_cc(*cc, r->d[4], 16u);
L_0C05BC:
    /* 0C05BC move.w $a8(a4), -(a7) */
    value = rd16(m, r->a[4] + 0xA8u);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C05C0 move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C05C2 move.l $aa(a4), -(a7) */
    value = rd32(m, r->a[4] + 0xAAu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C05C6 jsr $bfa46.l */
    push_long(m, r, 0xC05CCu);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C05CC move.w (a7)+, d0 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[0] = set_word(r->d[0], value);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C05CE move.w (a7)+, d1 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[1] = set_word(r->d[1], value);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C05D0 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C05D2 move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C05D6 move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C05D8 move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C05DC jsr $bfa46.l */
    push_long(m, r, 0xC05E2u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C05E2 move.w (a7)+, d2 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C05E4 move.w (a7)+, d3 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], value);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C05E6 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C05E8 sub.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 1, 1));
    /* 0C05EA sub.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 1, 1));
    /* 0C05EC move.w $e6(a4), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0xE6u));
    *cc = logic_cc(*cc, r->d[6], 16u);
    /* 0C05F0 cmp.w $ee(a4), d6 */
    (void)alu(cc, r->d[6], rd16(m, r->a[4] + 0xEEu), 16u, 1, 0);
    /* 0C05F4 ble.b $c05fa */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C05FA;
    /* 0C05F6 move.w $ee(a4), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0xEEu));
    *cc = logic_cc(*cc, r->d[6], 16u);
L_0C05FA:
    /* 0C05FA cmp.w d6, d2 */
    (void)alu(cc, r->d[2], r->d[6], 16u, 1, 0);
    /* 0C05FC bge.b $c0600 */
    if (!signed_less(*cc))
        goto L_0C0600;
    /* 0C05FE move.w d6, d2 */
    r->d[2] = set_word(r->d[2], r->d[6]);
    *cc = logic_cc(*cc, r->d[2], 16u);
L_0C0600:
    /* 0C0600 move.w $e8(a4), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0xE8u));
    *cc = logic_cc(*cc, r->d[6], 16u);
    /* 0C0604 cmp.w $f0(a4), d6 */
    (void)alu(cc, r->d[6], rd16(m, r->a[4] + 0xF0u), 16u, 1, 0);
    /* 0C0608 bge.b $c060e */
    if (!signed_less(*cc))
        goto L_0C060E;
    /* 0C060A move.w $f0(a4), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0xF0u));
    *cc = logic_cc(*cc, r->d[6], 16u);
L_0C060E:
    /* 0C060E cmp.w d6, d2 */
    (void)alu(cc, r->d[2], r->d[6], 16u, 1, 0);
    /* 0C0610 ble.b $c0614 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C0614;
    /* 0C0612 move.w d6, d2 */
    r->d[2] = set_word(r->d[2], r->d[6]);
    *cc = logic_cc(*cc, r->d[2], 16u);
L_0C0614:
    /* 0C0614 move.w d2, $8e(a4) */
    value = r->d[2];
    wr16(m, r->a[4] + 0x8Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0618 move.w d3, $90(a4) */
    value = r->d[3];
    wr16(m, r->a[4] + 0x90u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C061C add.w $a0(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C0620 add.w $a4(a4), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C0624 move.w d0, $a0(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0xA0u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0628 move.w d1, $a4(a4) */
    value = r->d[1];
    wr16(m, r->a[4] + 0xA4u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C062C add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
    /* 0C062E add.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 0, 1));
    /* 0C0630 subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
    /* 0C0632 jsr $bd546.l */
    push_long(m, r, 0xC0638u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C0638 sne.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C063A move.b d0, $8c(a4) */
    value = r->d[0];
    wr8(m, r->a[4] + 0x8Cu, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 0C063E andi.w #$4, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x4u);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0642 or.w d0, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] | r->d[0]);
    *cc = logic_cc(*cc, r->d[5], 16u);
    /* 0C0644 cmpi.w #$3, d4 */
    (void)alu(cc, r->d[4], 0x3u, 16u, 1, 0);
    /* 0C0648 bhi.b $c064e */
    if (!(*cc & (CARRY | ZERO)))
        goto L_0C064E;
    /* 0C064A eori.w #$1, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] ^ 0x1u);
    *cc = logic_cc(*cc, r->d[4], 16u);
L_0C064E:
    /* 0C064E move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0652 move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0654 move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0658 jsr $bfa46.l */
    push_long(m, r, 0xC065Eu);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C065E move.w (a7)+, d2 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C0660 move.w (a7)+, d3 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], value);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C0662 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C0664 move.w $e6(a4), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0xE6u));
    *cc = logic_cc(*cc, r->d[6], 16u);
    /* 0C0668 cmp.w $ee(a4), d6 */
    (void)alu(cc, r->d[6], rd16(m, r->a[4] + 0xEEu), 16u, 1, 0);
    /* 0C066C ble.b $c0672 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C0672;
    /* 0C066E move.w $ee(a4), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0xEEu));
    *cc = logic_cc(*cc, r->d[6], 16u);
L_0C0672:
    /* 0C0672 cmp.w d6, d2 */
    (void)alu(cc, r->d[2], r->d[6], 16u, 1, 0);
    /* 0C0674 bge.b $c0678 */
    if (!signed_less(*cc))
        goto L_0C0678;
    /* 0C0676 move.w d6, d2 */
    r->d[2] = set_word(r->d[2], r->d[6]);
    *cc = logic_cc(*cc, r->d[2], 16u);
L_0C0678:
    /* 0C0678 move.w $e8(a4), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0xE8u));
    *cc = logic_cc(*cc, r->d[6], 16u);
    /* 0C067C cmp.w $f0(a4), d6 */
    (void)alu(cc, r->d[6], rd16(m, r->a[4] + 0xF0u), 16u, 1, 0);
    /* 0C0680 bge.b $c0686 */
    if (!signed_less(*cc))
        goto L_0C0686;
    /* 0C0682 move.w $f0(a4), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0xF0u));
    *cc = logic_cc(*cc, r->d[6], 16u);
L_0C0686:
    /* 0C0686 cmp.w d6, d2 */
    (void)alu(cc, r->d[2], r->d[6], 16u, 1, 0);
    /* 0C0688 ble.b $c068c */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C068C;
    /* 0C068A move.w d6, d2 */
    r->d[2] = set_word(r->d[2], r->d[6]);
    *cc = logic_cc(*cc, r->d[2], 16u);
L_0C068C:
    /* 0C068C move.w d2, $92(a4) */
    value = r->d[2];
    wr16(m, r->a[4] + 0x92u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0690 move.w d3, $94(a4) */
    value = r->d[3];
    wr16(m, r->a[4] + 0x94u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0694 add.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C0698 add.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C069C move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C069E move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C06A0 subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
    /* 0C06A2 jsr $bd546.l */
    push_long(m, r, 0xC06A8u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C06A8 sne.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C06AA move.b d0, $8d(a4) */
    value = r->d[0];
    wr8(m, r->a[4] + 0x8Du, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 0C06AE andi.w #$2, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x2u);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C06B2 or.w d0, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] | r->d[0]);
    *cc = logic_cc(*cc, r->d[5], 16u);
    /* 0C06B4 move.w $94(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x94u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C06B8 cmp.w $90(a4), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[4] + 0x90u), 16u, 1, 0);
    /* 0C06BC slt.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((signed_less(*cc)) ? 0xFFu : 0u));
    /* 0C06BE andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1u);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C06C2 or.w d0, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] | r->d[0]);
    *cc = logic_cc(*cc, r->d[5], 16u);
    /* 0C06C4 tst.w ([$72, a4], $c) */
    *cc = logic_cc(*cc, rd16(m, rd32(m, r->a[4] + 0x72u) + 0xCu), 16u);
    /* 0C06CC beq.b $c06f2 */
    if ((*cc & ZERO))
        goto L_0C06F2;
    /* 0C06CE bsr.w $c04ac */
    push_long(m, r, 0xC06D2u);
    if (rom_0C04AC(m, r, cc) < 0)
        return -1;
    /* 0C06D2 move.w $8e(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x8Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C06D6 move.w $90(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x90u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C06DA add.w $a0(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C06DE add.w $a4(a4), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C06E2 subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
    /* 0C06E4 jsr $bd546.l */
    push_long(m, r, 0xC06EAu);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C06EA bne.w $c079a */
    if (!(*cc & ZERO))
        goto L_0C079A;
    /* 0C06EE bra.w $c071a */
    goto L_0C071A;
L_0C06F2:
    /* 0C06F2 jmp ([$c06fa, pc, d5.w * 4]) */
    address = rd32(m, 0xC06FAu + ((int16_t)r->d[5] * 4));
    switch (address) {
    case 0x0C071Au:
        return rom_0C071A(m, r, cc);
    case 0x0C0792u:
        return rom_0C0792(m, r, cc);
    case 0x0C079Au:
        return rom_0C079A(m, r, cc);
    default:
        return -1;
    }
L_0C071A:
    /* 0C071A move.l ([$ae, a4], $c), d0 */
    r->d[0] = rd32(m, rd32(m, r->a[4] + 0xAEu) + 0xCu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0722 andi.l #$400, d0 */
    r->d[0] = r->d[0] & 0x400u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0728 beq.b $c0766 */
    if ((*cc & ZERO))
        goto L_0C0766;
    /* 0C072A move.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xA0u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C072E move.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0xA4u));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C0732 add.w $8e(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0x8Eu), 16u, 0, 1));
    /* 0C0736 add.w $90(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0x90u), 16u, 0, 1));
    /* 0C073A move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C073C move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C073E addq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 0, 1));
    /* 0C0740 jsr $bd546.l */
    push_long(m, r, 0xC0746u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C0746 bne.b $c0760 */
    if (!(*cc & ZERO))
        goto L_0C0760;
    /* 0C0748 move.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xA0u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C074C add.w $92(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0x92u), 16u, 0, 1));
    /* 0C0750 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C0752 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0754 addq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 0, 1));
    /* 0C0756 jsr $bd546.l */
    push_long(m, r, 0xC075Cu);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C075C bne.b $c0760 */
    if (!(*cc & ZERO))
        goto L_0C0760;
    /* 0C075E beq.b $c0766 */
    if ((*cc & ZERO))
        goto L_0C0766;
L_0C0760:
    /* 0C0760 clr.w $86(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x86u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0764 rts */
    r->a[7] += 4u;
    return 0;
L_0C0766:
    /* 0C0766 bftst ([$9c, a4], $20){15:1} */
    address = rd32(m, r->a[4] + 0x9Cu) + 0x20u;
    value = memory_field(m, address, (int32_t)15u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0C0770 bne.b $c078a */
    if (!(*cc & ZERO))
        goto L_0C078A;
    /* 0C0772 move.l $c2(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xC2u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0776 add.l d0, $a0(a4) */
    wr32(m, r->a[4] + 0xA0u, alu(cc, rd32(m, r->a[4] + 0xA0u), r->d[0], 32u, 0, 1));
    /* 0C077A addi.l #$2000, $c6(a4) */
    wr32(m, r->a[4] + 0xC6u, alu(cc, rd32(m, r->a[4] + 0xC6u), 0x2000u, 32u, 0, 1));
    /* 0C0782 move.l $c6(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xC6u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0786 add.l d0, $a4(a4) */
    wr32(m, r->a[4] + 0xA4u, alu(cc, rd32(m, r->a[4] + 0xA4u), r->d[0], 32u, 0, 1));
L_0C078A:
    /* 0C078A move.w #$ffff, $86(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x86u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0790 rts */
    r->a[7] += 4u;
    return 0;
L_0C079A:
    /* 0C079A clr.w $86(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x86u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C079E moveq #$fa, d3 */
    r->d[3] = 0xFFFFFFFAu;
    *cc = logic_cc(*cc, r->d[3], 32u);
    /* 0C07A0 move.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xA0u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C07A4 add.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C07A8 move.w $94(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x94u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C07AC move.w $92(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x92u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C07B0 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
    /* 0C07B2 add.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 0, 1));
    /* 0C07B4 jsr $bd546.l */
    push_long(m, r, 0xC07BAu);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C07BA beq.w $c07d4 */
    if ((*cc & ZERO))
        goto L_0C07D4;
    /* 0C07BE move.w $90(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x90u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C07C2 move.w $8e(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x8Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C07C6 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
    /* 0C07C8 add.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 0, 1));
    /* 0C07CA jsr $bd546.l */
    push_long(m, r, 0xC07D0u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C07D0 bne.w $c071a */
    if (!(*cc & ZERO))
        goto L_0C071A;
L_0C07D4:
    /* 0C07D4 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C071A(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 0C071A move.l ([$ae, a4], $c), d0 */
    r->d[0] = rd32(m, rd32(m, r->a[4] + 0xAEu) + 0xCu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0722 andi.l #$400, d0 */
    r->d[0] = r->d[0] & 0x400u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0728 beq.b $c0766 */
    if ((*cc & ZERO))
        goto L_0C0766;
    /* 0C072A move.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xA0u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C072E move.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0xA4u));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C0732 add.w $8e(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0x8Eu), 16u, 0, 1));
    /* 0C0736 add.w $90(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0x90u), 16u, 0, 1));
    /* 0C073A move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C073C move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C073E addq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 0, 1));
    /* 0C0740 jsr $bd546.l */
    push_long(m, r, 0xC0746u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C0746 bne.b $c0760 */
    if (!(*cc & ZERO))
        goto L_0C0760;
    /* 0C0748 move.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xA0u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C074C add.w $92(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0x92u), 16u, 0, 1));
    /* 0C0750 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C0752 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0754 addq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 0, 1));
    /* 0C0756 jsr $bd546.l */
    push_long(m, r, 0xC075Cu);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C075C bne.b $c0760 */
    if (!(*cc & ZERO))
        goto L_0C0760;
    /* 0C075E beq.b $c0766 */
    if ((*cc & ZERO))
        goto L_0C0766;
L_0C0760:
    /* 0C0760 clr.w $86(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x86u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0764 rts */
    r->a[7] += 4u;
    return 0;
L_0C0766:
    /* 0C0766 bftst ([$9c, a4], $20){15:1} */
    address = rd32(m, r->a[4] + 0x9Cu) + 0x20u;
    value = memory_field(m, address, (int32_t)15u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0C0770 bne.b $c078a */
    if (!(*cc & ZERO))
        goto L_0C078A;
    /* 0C0772 move.l $c2(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xC2u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0776 add.l d0, $a0(a4) */
    wr32(m, r->a[4] + 0xA0u, alu(cc, rd32(m, r->a[4] + 0xA0u), r->d[0], 32u, 0, 1));
    /* 0C077A addi.l #$2000, $c6(a4) */
    wr32(m, r->a[4] + 0xC6u, alu(cc, rd32(m, r->a[4] + 0xC6u), 0x2000u, 32u, 0, 1));
    /* 0C0782 move.l $c6(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xC6u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0786 add.l d0, $a4(a4) */
    wr32(m, r->a[4] + 0xA4u, alu(cc, rd32(m, r->a[4] + 0xA4u), r->d[0], 32u, 0, 1));
L_0C078A:
    /* 0C078A move.w #$ffff, $86(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x86u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0790 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C0792(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;
    goto L_0C0792;

L_0C071A:
    /* 0C071A move.l ([$ae, a4], $c), d0 */
    r->d[0] = rd32(m, rd32(m, r->a[4] + 0xAEu) + 0xCu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0722 andi.l #$400, d0 */
    r->d[0] = r->d[0] & 0x400u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0728 beq.b $c0766 */
    if ((*cc & ZERO))
        goto L_0C0766;
    /* 0C072A move.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xA0u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C072E move.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0xA4u));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C0732 add.w $8e(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0x8Eu), 16u, 0, 1));
    /* 0C0736 add.w $90(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0x90u), 16u, 0, 1));
    /* 0C073A move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C073C move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C073E addq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 0, 1));
    /* 0C0740 jsr $bd546.l */
    push_long(m, r, 0xC0746u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C0746 bne.b $c0760 */
    if (!(*cc & ZERO))
        goto L_0C0760;
    /* 0C0748 move.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xA0u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C074C add.w $92(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0x92u), 16u, 0, 1));
    /* 0C0750 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C0752 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0754 addq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 0, 1));
    /* 0C0756 jsr $bd546.l */
    push_long(m, r, 0xC075Cu);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C075C bne.b $c0760 */
    if (!(*cc & ZERO))
        goto L_0C0760;
    /* 0C075E beq.b $c0766 */
    if ((*cc & ZERO))
        goto L_0C0766;
L_0C0760:
    /* 0C0760 clr.w $86(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x86u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0764 rts */
    r->a[7] += 4u;
    return 0;
L_0C0766:
    /* 0C0766 bftst ([$9c, a4], $20){15:1} */
    address = rd32(m, r->a[4] + 0x9Cu) + 0x20u;
    value = memory_field(m, address, (int32_t)15u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0C0770 bne.b $c078a */
    if (!(*cc & ZERO))
        goto L_0C078A;
    /* 0C0772 move.l $c2(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xC2u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0776 add.l d0, $a0(a4) */
    wr32(m, r->a[4] + 0xA0u, alu(cc, rd32(m, r->a[4] + 0xA0u), r->d[0], 32u, 0, 1));
    /* 0C077A addi.l #$2000, $c6(a4) */
    wr32(m, r->a[4] + 0xC6u, alu(cc, rd32(m, r->a[4] + 0xC6u), 0x2000u, 32u, 0, 1));
    /* 0C0782 move.l $c6(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xC6u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0786 add.l d0, $a4(a4) */
    wr32(m, r->a[4] + 0xA4u, alu(cc, rd32(m, r->a[4] + 0xA4u), r->d[0], 32u, 0, 1));
L_0C078A:
    /* 0C078A move.w #$ffff, $86(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x86u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0790 rts */
    r->a[7] += 4u;
    return 0;
L_0C0792:
    /* 0C0792 move.w #$1, $86(a4) */
    value = 0x1u;
    wr16(m, r->a[4] + 0x86u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0798 bra.b $c079e */
    goto L_0C079E;
L_0C079E:
    /* 0C079E moveq #$fa, d3 */
    r->d[3] = 0xFFFFFFFAu;
    *cc = logic_cc(*cc, r->d[3], 32u);
    /* 0C07A0 move.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xA0u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C07A4 add.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C07A8 move.w $94(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x94u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C07AC move.w $92(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x92u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C07B0 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
    /* 0C07B2 add.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 0, 1));
    /* 0C07B4 jsr $bd546.l */
    push_long(m, r, 0xC07BAu);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C07BA beq.w $c07d4 */
    if ((*cc & ZERO))
        goto L_0C07D4;
    /* 0C07BE move.w $90(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x90u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C07C2 move.w $8e(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x8Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C07C6 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
    /* 0C07C8 add.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 0, 1));
    /* 0C07CA jsr $bd546.l */
    push_long(m, r, 0xC07D0u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C07D0 bne.w $c071a */
    if (!(*cc & ZERO))
        goto L_0C071A;
L_0C07D4:
    /* 0C07D4 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C079A(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;
    goto L_0C079A;

L_0C071A:
    /* 0C071A move.l ([$ae, a4], $c), d0 */
    r->d[0] = rd32(m, rd32(m, r->a[4] + 0xAEu) + 0xCu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0722 andi.l #$400, d0 */
    r->d[0] = r->d[0] & 0x400u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0728 beq.b $c0766 */
    if ((*cc & ZERO))
        goto L_0C0766;
    /* 0C072A move.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xA0u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C072E move.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0xA4u));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C0732 add.w $8e(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0x8Eu), 16u, 0, 1));
    /* 0C0736 add.w $90(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0x90u), 16u, 0, 1));
    /* 0C073A move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C073C move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C073E addq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 0, 1));
    /* 0C0740 jsr $bd546.l */
    push_long(m, r, 0xC0746u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C0746 bne.b $c0760 */
    if (!(*cc & ZERO))
        goto L_0C0760;
    /* 0C0748 move.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xA0u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C074C add.w $92(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0x92u), 16u, 0, 1));
    /* 0C0750 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C0752 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0754 addq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 0, 1));
    /* 0C0756 jsr $bd546.l */
    push_long(m, r, 0xC075Cu);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C075C bne.b $c0760 */
    if (!(*cc & ZERO))
        goto L_0C0760;
    /* 0C075E beq.b $c0766 */
    if ((*cc & ZERO))
        goto L_0C0766;
L_0C0760:
    /* 0C0760 clr.w $86(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x86u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0764 rts */
    r->a[7] += 4u;
    return 0;
L_0C0766:
    /* 0C0766 bftst ([$9c, a4], $20){15:1} */
    address = rd32(m, r->a[4] + 0x9Cu) + 0x20u;
    value = memory_field(m, address, (int32_t)15u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0C0770 bne.b $c078a */
    if (!(*cc & ZERO))
        goto L_0C078A;
    /* 0C0772 move.l $c2(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xC2u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0776 add.l d0, $a0(a4) */
    wr32(m, r->a[4] + 0xA0u, alu(cc, rd32(m, r->a[4] + 0xA0u), r->d[0], 32u, 0, 1));
    /* 0C077A addi.l #$2000, $c6(a4) */
    wr32(m, r->a[4] + 0xC6u, alu(cc, rd32(m, r->a[4] + 0xC6u), 0x2000u, 32u, 0, 1));
    /* 0C0782 move.l $c6(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xC6u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0786 add.l d0, $a4(a4) */
    wr32(m, r->a[4] + 0xA4u, alu(cc, rd32(m, r->a[4] + 0xA4u), r->d[0], 32u, 0, 1));
L_0C078A:
    /* 0C078A move.w #$ffff, $86(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x86u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0790 rts */
    r->a[7] += 4u;
    return 0;
L_0C079A:
    /* 0C079A clr.w $86(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x86u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C079E moveq #$fa, d3 */
    r->d[3] = 0xFFFFFFFAu;
    *cc = logic_cc(*cc, r->d[3], 32u);
    /* 0C07A0 move.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xA0u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C07A4 add.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C07A8 move.w $94(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x94u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C07AC move.w $92(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x92u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C07B0 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
    /* 0C07B2 add.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 0, 1));
    /* 0C07B4 jsr $bd546.l */
    push_long(m, r, 0xC07BAu);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C07BA beq.w $c07d4 */
    if ((*cc & ZERO))
        goto L_0C07D4;
    /* 0C07BE move.w $90(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x90u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C07C2 move.w $8e(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x8Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C07C6 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
    /* 0C07C8 add.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 0, 1));
    /* 0C07CA jsr $bd546.l */
    push_long(m, r, 0xC07D0u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C07D0 bne.w $c071a */
    if (!(*cc & ZERO))
        goto L_0C071A;
L_0C07D4:
    /* 0C07D4 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C0E92(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C0E92 moveq #$0, d7 */
    r->d[7] = 0x0u;
    *cc = logic_cc(*cc, r->d[7], 32u);
    /* 0C0E94 tst.l $c6(a4) */
    *cc = logic_cc(*cc, rd32(m, r->a[4] + 0xC6u), 32u);
    /* 0C0E98 ble.w $c0ea4 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C0EA4;
    /* 0C0E9C move.w $c6(a4), d7 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[4] + 0xC6u));
    *cc = logic_cc(*cc, r->d[7], 16u);
    /* 0C0EA0 neg.w d7 */
    r->d[7] = set_word(r->d[7], alu(cc, 0u, r->d[7], 16u, 1, 1));
    /* 0C0EA2 subq.w #$1, d7 */
    r->d[7] = set_word(r->d[7], alu(cc, r->d[7], 0x1u, 16u, 1, 1));
L_0C0EA4:
    /* 0C0EA4 subq.w #$4, d7 */
    r->d[7] = set_word(r->d[7], alu(cc, r->d[7], 0x4u, 16u, 1, 1));
    /* 0C0EA6 tst.w ([$72, a4], $c) */
    *cc = logic_cc(*cc, rd16(m, rd32(m, r->a[4] + 0x72u) + 0xCu), 16u);
    /* 0C0EAE beq.w $c0f68 */
    if ((*cc & ZERO))
        goto L_0C0F68;
    /* 0C0EB2 move.w $8e(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x8Eu));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0C0EB6 move.w $90(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x90u));
    *cc = logic_cc(*cc, r->d[5], 16u);
    /* 0C0EBA add.w $a0(a4), d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C0EBE tst.b $6d(a4) */
    *cc = logic_cc(*cc, rd8(m, r->a[4] + 0x6Du), 8u);
    /* 0C0EC2 beq.b $c0ec8 */
    if ((*cc & ZERO))
        goto L_0C0EC8;
    /* 0C0EC4 move.w $f4(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0xF4u));
    *cc = logic_cc(*cc, r->d[5], 16u);
L_0C0EC8:
    /* 0C0EC8 add.w $a4(a4), d5 */
    r->d[5] = set_word(r->d[5], alu(cc, r->d[5], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C0ECC move.w d5, d0 */
    r->d[0] = set_word(r->d[0], r->d[5]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0ECE sub.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x8Au), 16u, 1, 1));
    /* 0C0ED2 cmpi.w #$c, d0 */
    (void)alu(cc, r->d[0], 0xCu, 16u, 1, 0);
    /* 0C0ED6 bcc.b $c0ede */
    if (!(*cc & CARRY))
        goto L_0C0EDE;
    /* 0C0ED8 move.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x8Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0EDC bra.b $c0ee0 */
    goto L_0C0EE0;
L_0C0EDE:
    /* 0C0EDE move.w d5, d0 */
    r->d[0] = set_word(r->d[0], r->d[5]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C0EE0:
    /* 0C0EE0 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[0]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C0EE2 move.w d4, d0 */
    r->d[0] = set_word(r->d[0], r->d[4]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0EE4 add.w d7, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[7], 16u, 0, 1));
    /* 0C0EE6 jsr $bd9f2.l */
    push_long(m, r, 0xC0EECu);
    if (Ea_0BD9F2(m, r) < 0)
        return -1;
    /* 0C0EEC move.w $2(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C0EF0 sub.w (a0), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[0]), 16u, 1, 1));
    /* 0C0EF2 cmpi.w #$8, d1 */
    (void)alu(cc, r->d[1], 0x8u, 16u, 1, 0);
    /* 0C0EF6 bls.b $c0f66 */
    if ((*cc & (CARRY | ZERO)))
        goto L_0C0F66;
    /* 0C0EF8 ext.l d5 */
    r->d[5] = (int32_t)(int16_t)(r->d[5]);
    *cc = logic_cc(*cc, r->d[5], 32u);
    /* 0C0EFA ext.l d0 */
    r->d[0] = (int32_t)(int16_t)(r->d[0]);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0EFC subq.l #$1, d5 */
    r->d[5] = alu(cc, r->d[5], 0x1u, 32u, 1, 1);
    /* 0C0EFE sub.l d0, d5 */
    r->d[5] = alu(cc, r->d[5], r->d[0], 32u, 1, 1);
    /* 0C0F00 blt.b $c0f66 */
    if (signed_less(*cc))
        goto L_0C0F66;
    /* 0C0F02 cmpi.w #$c, d5 */
    (void)alu(cc, r->d[5], 0xCu, 16u, 1, 0);
    /* 0C0F06 bgt.b $c0f66 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C0F66;
    /* 0C0F08 sub.w d5, $a4(a4) */
    wr16(m, r->a[4] + 0xA4u, alu(cc, rd16(m, r->a[4] + 0xA4u), r->d[5], 16u, 1, 1));
    /* 0C0F0C move.l $4a(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0x4Au);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C0F10 clr.w d1 */
    r->d[1] = set_word(r->d[1], 0u);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C0F12 add.l $c6(a4), d1 */
    r->d[1] = alu(cc, r->d[1], rd32(m, r->a[4] + 0xC6u), 32u, 0, 1);
    /* 0C0F16 blt.b $c0f1c */
    if (signed_less(*cc))
        goto L_0C0F1C;
    /* 0C0F18 clr.l $c6(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC6u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C0F1C:
    /* 0C0F1C clr.l $42(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0F20 clr.w $46(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0F24 cmp2.l $c0e86(pc), a0 */
    *cc = range_cc(m, *cc, 0xC0E88u, (int32_t)(int32_t)(r->a[0]), 32u);
    /* 0C0F2A bcs.b $c0f56 */
    if ((*cc & CARRY))
        goto L_0C0F56;
    /* 0C0F2C move.l a0, d1 */
    r->d[1] = r->a[0];
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C0F2E subi.l #$24, d1 */
    r->d[1] = alu(cc, r->d[1], 0x24u, 32u, 1, 1);
    /* 0C0F34 clr.w $46(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0F38 move.l d1, d2 */
    r->d[2] = r->d[1];
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C0F3A subi.l #$41b920, d2 */
    r->d[2] = alu(cc, r->d[2], 0x41B920u, 32u, 1, 1);
    /* 0C0F40 andi.w #$7f, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] & 0x7Fu);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C0F44 beq.b $c0f52 */
    if ((*cc & ZERO))
        goto L_0C0F52;
    /* 0C0F46 subi.l #$10, d1 */
    r->d[1] = alu(cc, r->d[1], 0x10u, 32u, 1, 1);
    /* 0C0F4C move.w #$ffff, $46(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C0F52:
    /* 0C0F52 move.l d1, $42(a4) */
    value = r->d[1];
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C0F56:
    /* 0C0F56 clr.w $86(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x86u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0F5A cmp2.w $97a(a5), d0 */
    *cc = range_cc(m, *cc, r->a[5] + 0x97Au, (int32_t)(int16_t)(r->d[0]), 16u);
    /* 0C0F60 bcs.b $c0f66 */
    if ((*cc & CARRY))
        goto L_0C0F66;
    /* 0C0F62 move.w d0, $66(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x66u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C0F66:
    /* 0C0F66 rts */
    r->a[7] += 4u;
    return 0;
L_0C0F68:
    /* 0C0F68 move.w ([$9c, a4], $8), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, r->a[4] + 0x9Cu) + 0x8u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0F70 cmpi.w #$3, d0 */
    (void)alu(cc, r->d[0], 0x3u, 16u, 1, 0);
    /* 0C0F74 bhi.b $c0f80 */
    if (!(*cc & (CARRY | ZERO)))
        goto L_0C0F80;
    /* 0C0F76 tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C0F7A beq.b $c0f80 */
    if ((*cc & ZERO))
        goto L_0C0F80;
    /* 0C0F7C eori.w #$1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] ^ 0x1u);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C0F80:
    /* 0C0F80 cmp2.w $c0e82(pc), d0 */
    *cc = range_cc(m, *cc, 0xC0E84u, (int32_t)(int16_t)(r->d[0]), 16u);
    /* 0C0F86 bcs.w $c1456 */
    if ((*cc & CARRY))
        goto L_0C1456;
    /* 0C0F8A cmpi.w #$2, d0 */
    (void)alu(cc, r->d[0], 0x2u, 16u, 1, 0);
    /* 0C0F8E bne.w $c11f4 */
    if (!(*cc & ZERO))
        goto L_0C11F4;
    /* 0C0F92 move.w $da(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0xDAu));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0C0F96 move.w $dc(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0xDCu));
    *cc = logic_cc(*cc, r->d[5], 16u);
    /* 0C0F9A move.w d5, d3 */
    r->d[3] = set_word(r->d[3], r->d[5]);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C0F9C tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C0FA0 bpl.b $c0fbe */
    if (!(*cc & NEGATIVE))
        goto L_0C0FBE;
    /* 0C0FA2 tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C0FA6 bne.b $c0fb4 */
    if (!(*cc & ZERO))
        goto L_0C0FB4;
    /* 0C0FA8 cmp.w $e2(a4), d4 */
    (void)alu(cc, r->d[4], rd16(m, r->a[4] + 0xE2u), 16u, 1, 0);
    /* 0C0FAC bge.b $c0fbe */
    if (!signed_less(*cc))
        goto L_0C0FBE;
    /* 0C0FAE move.w $e2(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0C0FB2 bra.b $c0fbe */
    goto L_0C0FBE;
L_0C0FB4:
    /* 0C0FB4 cmp.w $e2(a4), d4 */
    (void)alu(cc, r->d[4], rd16(m, r->a[4] + 0xE2u), 16u, 1, 0);
    /* 0C0FB8 ble.b $c0fbe */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C0FBE;
    /* 0C0FBA move.w $e2(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[4], 16u);
L_0C0FBE:
    /* 0C0FBE move.w $e6(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE6u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0FC2 cmp.w $ee(a4), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[4] + 0xEEu), 16u, 1, 0);
    /* 0C0FC6 ble.b $c0fcc */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C0FCC;
    /* 0C0FC8 move.w $ee(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xEEu));
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C0FCC:
    /* 0C0FCC cmp.w d0, d4 */
    (void)alu(cc, r->d[4], r->d[0], 16u, 1, 0);
    /* 0C0FCE bge.b $c0fd2 */
    if (!signed_less(*cc))
        goto L_0C0FD2;
    /* 0C0FD0 move.w d0, d4 */
    r->d[4] = set_word(r->d[4], r->d[0]);
    *cc = logic_cc(*cc, r->d[4], 16u);
L_0C0FD2:
    /* 0C0FD2 move.w $e8(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE8u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0FD6 cmp.w $f0(a4), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[4] + 0xF0u), 16u, 1, 0);
    /* 0C0FDA bge.b $c0fe0 */
    if (!signed_less(*cc))
        goto L_0C0FE0;
    /* 0C0FDC move.w $f0(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xF0u));
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C0FE0:
    /* 0C0FE0 cmp.w d0, d4 */
    (void)alu(cc, r->d[4], r->d[0], 16u, 1, 0);
    /* 0C0FE2 ble.b $c0fe6 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C0FE6;
    /* 0C0FE4 move.w d0, d4 */
    r->d[4] = set_word(r->d[4], r->d[0]);
    *cc = logic_cc(*cc, r->d[4], 16u);
L_0C0FE6:
    /* 0C0FE6 add.w $a0(a4), d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C0FEA add.w $cc(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xCCu), 16u, 0, 1));
    /* 0C0FEE add.w $a4(a4), d5 */
    r->d[5] = set_word(r->d[5], alu(cc, r->d[5], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C0FF2 move.w d3, d0 */
    r->d[0] = set_word(r->d[0], r->d[3]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0FF4 sub.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x8Au), 16u, 1, 1));
    /* 0C0FF8 cmpi.w #$c, d0 */
    (void)alu(cc, r->d[0], 0xCu, 16u, 1, 0);
    /* 0C0FFC bcc.b $c1004 */
    if (!(*cc & CARRY))
        goto L_0C1004;
    /* 0C0FFE move.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x8Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1002 bra.b $c1006 */
    goto L_0C1006;
L_0C1004:
    /* 0C1004 move.w d3, d0 */
    r->d[0] = set_word(r->d[0], r->d[3]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C1006:
    /* 0C1006 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[0]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1008 move.w d4, d0 */
    r->d[0] = set_word(r->d[0], r->d[4]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C100A add.w d7, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[7], 16u, 0, 1));
    /* 0C100C jsr $bd9f2.l */
    push_long(m, r, 0xC1012u);
    if (Ea_0BD9F2(m, r) < 0)
        return -1;
    /* 0C1012 move.w $2(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1016 sub.w (a0), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[0]), 16u, 1, 1));
    /* 0C1018 cmpi.w #$8, d1 */
    (void)alu(cc, r->d[1], 0x8u, 16u, 1, 0);
    /* 0C101C bls.w $c10c2 */
    if ((*cc & (CARRY | ZERO)))
        goto L_0C10C2;
    /* 0C1020 move.w d0, d6 */
    r->d[6] = set_word(r->d[6], r->d[0]);
    *cc = logic_cc(*cc, r->d[6], 16u);
    /* 0C1022 move.w d5, d0 */
    r->d[0] = set_word(r->d[0], r->d[5]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1024 sub.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x8Au), 16u, 1, 1));
    /* 0C1028 cmpi.w #$c, d0 */
    (void)alu(cc, r->d[0], 0xCu, 16u, 1, 0);
    /* 0C102C bcc.b $c1034 */
    if (!(*cc & CARRY))
        goto L_0C1034;
    /* 0C102E move.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x8Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1032 bra.b $c1036 */
    goto L_0C1036;
L_0C1034:
    /* 0C1034 move.w d5, d0 */
    r->d[0] = set_word(r->d[0], r->d[5]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C1036:
    /* 0C1036 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[0]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1038 move.w d4, d0 */
    r->d[0] = set_word(r->d[0], r->d[4]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C103A add.w d7, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[7], 16u, 0, 1));
    /* 0C103C jsr $bd9f2.l */
    push_long(m, r, 0xC1042u);
    if (Ea_0BD9F2(m, r) < 0)
        return -1;
    /* 0C1042 move.w $2(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1046 sub.w (a0), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[0]), 16u, 1, 1));
    /* 0C1048 cmpi.w #$8, d1 */
    (void)alu(cc, r->d[1], 0x8u, 16u, 1, 0);
    /* 0C104C bls.b $c10c2 */
    if ((*cc & (CARRY | ZERO)))
        goto L_0C10C2;
    /* 0C104E cmp.w d6, d0 */
    (void)alu(cc, r->d[0], r->d[6], 16u, 1, 0);
    /* 0C1050 ble.b $c1054 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C1054;
    /* 0C1052 move.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[6]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C1054:
    /* 0C1054 ext.l d5 */
    r->d[5] = (int32_t)(int16_t)(r->d[5]);
    *cc = logic_cc(*cc, r->d[5], 32u);
    /* 0C1056 ext.l d0 */
    r->d[0] = (int32_t)(int16_t)(r->d[0]);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C1058 subq.l #$1, d5 */
    r->d[5] = alu(cc, r->d[5], 0x1u, 32u, 1, 1);
    /* 0C105A sub.l d0, d5 */
    r->d[5] = alu(cc, r->d[5], r->d[0], 32u, 1, 1);
    /* 0C105C blt.b $c10c2 */
    if (signed_less(*cc))
        goto L_0C10C2;
    /* 0C105E cmpi.w #$c, d5 */
    (void)alu(cc, r->d[5], 0xCu, 16u, 1, 0);
    /* 0C1062 bgt.b $c10c2 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C10C2;
    /* 0C1064 sub.w d5, $a4(a4) */
    wr16(m, r->a[4] + 0xA4u, alu(cc, rd16(m, r->a[4] + 0xA4u), r->d[5], 16u, 1, 1));
    /* 0C1068 move.l $4a(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0x4Au);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C106C clr.w d1 */
    r->d[1] = set_word(r->d[1], 0u);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C106E add.l $c6(a4), d1 */
    r->d[1] = alu(cc, r->d[1], rd32(m, r->a[4] + 0xC6u), 32u, 0, 1);
    /* 0C1072 blt.b $c1078 */
    if (signed_less(*cc))
        goto L_0C1078;
    /* 0C1074 clr.l $c6(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC6u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C1078:
    /* 0C1078 clr.l $42(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C107C clr.w $46(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1080 cmp2.l $c0e86(pc), a0 */
    *cc = range_cc(m, *cc, 0xC0E88u, (int32_t)(int32_t)(r->a[0]), 32u);
    /* 0C1086 bcs.b $c10b2 */
    if ((*cc & CARRY))
        goto L_0C10B2;
    /* 0C1088 move.l a0, d1 */
    r->d[1] = r->a[0];
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C108A subi.l #$24, d1 */
    r->d[1] = alu(cc, r->d[1], 0x24u, 32u, 1, 1);
    /* 0C1090 clr.w $46(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1094 move.l d1, d2 */
    r->d[2] = r->d[1];
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C1096 subi.l #$41b920, d2 */
    r->d[2] = alu(cc, r->d[2], 0x41B920u, 32u, 1, 1);
    /* 0C109C andi.w #$7f, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] & 0x7Fu);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C10A0 beq.b $c10ae */
    if ((*cc & ZERO))
        goto L_0C10AE;
    /* 0C10A2 subi.l #$10, d1 */
    r->d[1] = alu(cc, r->d[1], 0x10u, 32u, 1, 1);
    /* 0C10A8 move.w #$ffff, $46(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C10AE:
    /* 0C10AE move.l d1, $42(a4) */
    value = r->d[1];
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C10B2:
    /* 0C10B2 clr.w $86(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x86u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C10B6 cmp2.w $97a(a5), d0 */
    *cc = range_cc(m, *cc, r->a[5] + 0x97Au, (int32_t)(int16_t)(r->d[0]), 16u);
    /* 0C10BC bcs.b $c10c2 */
    if ((*cc & CARRY))
        goto L_0C10C2;
    /* 0C10BE move.w d0, $66(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x66u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C10C2:
    /* 0C10C2 move.w $de(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0xDEu));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0C10C6 move.w $e0(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0xE0u));
    *cc = logic_cc(*cc, r->d[5], 16u);
    /* 0C10CA move.w d5, d3 */
    r->d[3] = set_word(r->d[3], r->d[5]);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C10CC tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C10D0 bpl.b $c10ee */
    if (!(*cc & NEGATIVE))
        goto L_0C10EE;
    /* 0C10D2 tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C10D6 bne.b $c10e4 */
    if (!(*cc & ZERO))
        goto L_0C10E4;
    /* 0C10D8 cmp.w $e2(a4), d4 */
    (void)alu(cc, r->d[4], rd16(m, r->a[4] + 0xE2u), 16u, 1, 0);
    /* 0C10DC bge.b $c10ee */
    if (!signed_less(*cc))
        goto L_0C10EE;
    /* 0C10DE move.w $e2(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0C10E2 bra.b $c10ee */
    goto L_0C10EE;
L_0C10E4:
    /* 0C10E4 cmp.w $e2(a4), d4 */
    (void)alu(cc, r->d[4], rd16(m, r->a[4] + 0xE2u), 16u, 1, 0);
    /* 0C10E8 ble.b $c10ee */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C10EE;
    /* 0C10EA move.w $e2(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[4], 16u);
L_0C10EE:
    /* 0C10EE move.w $e6(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE6u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C10F2 cmp.w $ee(a4), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[4] + 0xEEu), 16u, 1, 0);
    /* 0C10F6 ble.b $c10fc */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C10FC;
    /* 0C10F8 move.w $ee(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xEEu));
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C10FC:
    /* 0C10FC cmp.w d0, d4 */
    (void)alu(cc, r->d[4], r->d[0], 16u, 1, 0);
    /* 0C10FE bge.b $c1102 */
    if (!signed_less(*cc))
        goto L_0C1102;
    /* 0C1100 move.w d0, d4 */
    r->d[4] = set_word(r->d[4], r->d[0]);
    *cc = logic_cc(*cc, r->d[4], 16u);
L_0C1102:
    /* 0C1102 move.w $e8(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE8u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1106 cmp.w $f0(a4), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[4] + 0xF0u), 16u, 1, 0);
    /* 0C110A bge.b $c1110 */
    if (!signed_less(*cc))
        goto L_0C1110;
    /* 0C110C move.w $f0(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xF0u));
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C1110:
    /* 0C1110 cmp.w d0, d4 */
    (void)alu(cc, r->d[4], r->d[0], 16u, 1, 0);
    /* 0C1112 ble.b $c1116 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C1116;
    /* 0C1114 move.w d0, d4 */
    r->d[4] = set_word(r->d[4], r->d[0]);
    *cc = logic_cc(*cc, r->d[4], 16u);
L_0C1116:
    /* 0C1116 add.w $a0(a4), d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C111A add.w $cc(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xCCu), 16u, 0, 1));
    /* 0C111E add.w $a4(a4), d5 */
    r->d[5] = set_word(r->d[5], alu(cc, r->d[5], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C1122 move.w d3, d0 */
    r->d[0] = set_word(r->d[0], r->d[3]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1124 sub.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x8Au), 16u, 1, 1));
    /* 0C1128 cmpi.w #$c, d0 */
    (void)alu(cc, r->d[0], 0xCu, 16u, 1, 0);
    /* 0C112C bcc.b $c1134 */
    if (!(*cc & CARRY))
        goto L_0C1134;
    /* 0C112E move.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x8Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1132 bra.b $c1136 */
    goto L_0C1136;
L_0C1134:
    /* 0C1134 move.w d3, d0 */
    r->d[0] = set_word(r->d[0], r->d[3]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C1136:
    /* 0C1136 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[0]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1138 move.w d4, d0 */
    r->d[0] = set_word(r->d[0], r->d[4]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C113A add.w d7, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[7], 16u, 0, 1));
    /* 0C113C jsr $bd9f2.l */
    push_long(m, r, 0xC1142u);
    if (Ea_0BD9F2(m, r) < 0)
        return -1;
    /* 0C1142 move.w $2(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1146 sub.w (a0), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[0]), 16u, 1, 1));
    /* 0C1148 cmpi.w #$8, d1 */
    (void)alu(cc, r->d[1], 0x8u, 16u, 1, 0);
    /* 0C114C bls.w $c11f2 */
    if ((*cc & (CARRY | ZERO)))
        goto L_0C11F2;
    /* 0C1150 move.w d0, d6 */
    r->d[6] = set_word(r->d[6], r->d[0]);
    *cc = logic_cc(*cc, r->d[6], 16u);
    /* 0C1152 move.w d5, d0 */
    r->d[0] = set_word(r->d[0], r->d[5]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1154 sub.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x8Au), 16u, 1, 1));
    /* 0C1158 cmpi.w #$c, d0 */
    (void)alu(cc, r->d[0], 0xCu, 16u, 1, 0);
    /* 0C115C bcc.b $c1164 */
    if (!(*cc & CARRY))
        goto L_0C1164;
    /* 0C115E move.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x8Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1162 bra.b $c1166 */
    goto L_0C1166;
L_0C1164:
    /* 0C1164 move.w d5, d0 */
    r->d[0] = set_word(r->d[0], r->d[5]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C1166:
    /* 0C1166 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[0]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1168 move.w d4, d0 */
    r->d[0] = set_word(r->d[0], r->d[4]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C116A add.w d7, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[7], 16u, 0, 1));
    /* 0C116C jsr $bd9f2.l */
    push_long(m, r, 0xC1172u);
    if (Ea_0BD9F2(m, r) < 0)
        return -1;
    /* 0C1172 move.w $2(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1176 sub.w (a0), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[0]), 16u, 1, 1));
    /* 0C1178 cmpi.w #$8, d1 */
    (void)alu(cc, r->d[1], 0x8u, 16u, 1, 0);
    /* 0C117C bls.b $c11f2 */
    if ((*cc & (CARRY | ZERO)))
        goto L_0C11F2;
    /* 0C117E cmp.w d6, d0 */
    (void)alu(cc, r->d[0], r->d[6], 16u, 1, 0);
    /* 0C1180 ble.b $c1184 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C1184;
    /* 0C1182 move.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[6]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C1184:
    /* 0C1184 ext.l d5 */
    r->d[5] = (int32_t)(int16_t)(r->d[5]);
    *cc = logic_cc(*cc, r->d[5], 32u);
    /* 0C1186 ext.l d0 */
    r->d[0] = (int32_t)(int16_t)(r->d[0]);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C1188 subq.l #$1, d5 */
    r->d[5] = alu(cc, r->d[5], 0x1u, 32u, 1, 1);
    /* 0C118A sub.l d0, d5 */
    r->d[5] = alu(cc, r->d[5], r->d[0], 32u, 1, 1);
    /* 0C118C blt.b $c11f2 */
    if (signed_less(*cc))
        goto L_0C11F2;
    /* 0C118E cmpi.w #$c, d5 */
    (void)alu(cc, r->d[5], 0xCu, 16u, 1, 0);
    /* 0C1192 bgt.b $c11f2 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C11F2;
    /* 0C1194 sub.w d5, $a4(a4) */
    wr16(m, r->a[4] + 0xA4u, alu(cc, rd16(m, r->a[4] + 0xA4u), r->d[5], 16u, 1, 1));
    /* 0C1198 move.l $4a(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0x4Au);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C119C clr.w d1 */
    r->d[1] = set_word(r->d[1], 0u);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C119E add.l $c6(a4), d1 */
    r->d[1] = alu(cc, r->d[1], rd32(m, r->a[4] + 0xC6u), 32u, 0, 1);
    /* 0C11A2 blt.b $c11a8 */
    if (signed_less(*cc))
        goto L_0C11A8;
    /* 0C11A4 clr.l $c6(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC6u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C11A8:
    /* 0C11A8 clr.l $42(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C11AC clr.w $46(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C11B0 cmp2.l $c0e86(pc), a0 */
    *cc = range_cc(m, *cc, 0xC0E88u, (int32_t)(int32_t)(r->a[0]), 32u);
    /* 0C11B6 bcs.b $c11e2 */
    if ((*cc & CARRY))
        goto L_0C11E2;
    /* 0C11B8 move.l a0, d1 */
    r->d[1] = r->a[0];
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C11BA subi.l #$24, d1 */
    r->d[1] = alu(cc, r->d[1], 0x24u, 32u, 1, 1);
    /* 0C11C0 clr.w $46(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C11C4 move.l d1, d2 */
    r->d[2] = r->d[1];
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C11C6 subi.l #$41b920, d2 */
    r->d[2] = alu(cc, r->d[2], 0x41B920u, 32u, 1, 1);
    /* 0C11CC andi.w #$7f, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] & 0x7Fu);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C11D0 beq.b $c11de */
    if ((*cc & ZERO))
        goto L_0C11DE;
    /* 0C11D2 subi.l #$10, d1 */
    r->d[1] = alu(cc, r->d[1], 0x10u, 32u, 1, 1);
    /* 0C11D8 move.w #$ffff, $46(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C11DE:
    /* 0C11DE move.l d1, $42(a4) */
    value = r->d[1];
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C11E2:
    /* 0C11E2 clr.w $86(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x86u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C11E6 cmp2.w $97a(a5), d0 */
    *cc = range_cc(m, *cc, r->a[5] + 0x97Au, (int32_t)(int16_t)(r->d[0]), 16u);
    /* 0C11EC bcs.b $c11f2 */
    if ((*cc & CARRY))
        goto L_0C11F2;
    /* 0C11EE move.w d0, $66(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x66u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C11F2:
    /* 0C11F2 rts */
    r->a[7] += 4u;
    return 0;
L_0C11F4:
    /* 0C11F4 move.w $de(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0xDEu));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0C11F8 move.w $e0(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0xE0u));
    *cc = logic_cc(*cc, r->d[5], 16u);
    /* 0C11FC move.w d5, d3 */
    r->d[3] = set_word(r->d[3], r->d[5]);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C11FE tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C1202 bpl.b $c1220 */
    if (!(*cc & NEGATIVE))
        goto L_0C1220;
    /* 0C1204 tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C1208 bne.b $c1216 */
    if (!(*cc & ZERO))
        goto L_0C1216;
    /* 0C120A cmp.w $e2(a4), d4 */
    (void)alu(cc, r->d[4], rd16(m, r->a[4] + 0xE2u), 16u, 1, 0);
    /* 0C120E bge.b $c1220 */
    if (!signed_less(*cc))
        goto L_0C1220;
    /* 0C1210 move.w $e2(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0C1214 bra.b $c1220 */
    goto L_0C1220;
L_0C1216:
    /* 0C1216 cmp.w $e2(a4), d4 */
    (void)alu(cc, r->d[4], rd16(m, r->a[4] + 0xE2u), 16u, 1, 0);
    /* 0C121A ble.b $c1220 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C1220;
    /* 0C121C move.w $e2(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[4], 16u);
L_0C1220:
    /* 0C1220 move.w $e6(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE6u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1224 cmp.w $ee(a4), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[4] + 0xEEu), 16u, 1, 0);
    /* 0C1228 ble.b $c122e */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C122E;
    /* 0C122A move.w $ee(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xEEu));
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C122E:
    /* 0C122E cmp.w d0, d4 */
    (void)alu(cc, r->d[4], r->d[0], 16u, 1, 0);
    /* 0C1230 bge.b $c1234 */
    if (!signed_less(*cc))
        goto L_0C1234;
    /* 0C1232 move.w d0, d4 */
    r->d[4] = set_word(r->d[4], r->d[0]);
    *cc = logic_cc(*cc, r->d[4], 16u);
L_0C1234:
    /* 0C1234 move.w $e8(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE8u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1238 cmp.w $f0(a4), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[4] + 0xF0u), 16u, 1, 0);
    /* 0C123C bge.b $c1242 */
    if (!signed_less(*cc))
        goto L_0C1242;
    /* 0C123E move.w $f0(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xF0u));
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C1242:
    /* 0C1242 cmp.w d0, d4 */
    (void)alu(cc, r->d[4], r->d[0], 16u, 1, 0);
    /* 0C1244 ble.b $c1248 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C1248;
    /* 0C1246 move.w d0, d4 */
    r->d[4] = set_word(r->d[4], r->d[0]);
    *cc = logic_cc(*cc, r->d[4], 16u);
L_0C1248:
    /* 0C1248 add.w $a0(a4), d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C124C add.w $cc(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xCCu), 16u, 0, 1));
    /* 0C1250 add.w $a4(a4), d5 */
    r->d[5] = set_word(r->d[5], alu(cc, r->d[5], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C1254 move.w d3, d0 */
    r->d[0] = set_word(r->d[0], r->d[3]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1256 sub.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x8Au), 16u, 1, 1));
    /* 0C125A cmpi.w #$c, d0 */
    (void)alu(cc, r->d[0], 0xCu, 16u, 1, 0);
    /* 0C125E bcc.b $c1266 */
    if (!(*cc & CARRY))
        goto L_0C1266;
    /* 0C1260 move.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x8Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1264 bra.b $c1268 */
    goto L_0C1268;
L_0C1266:
    /* 0C1266 move.w d3, d0 */
    r->d[0] = set_word(r->d[0], r->d[3]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C1268:
    /* 0C1268 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[0]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C126A move.w d4, d0 */
    r->d[0] = set_word(r->d[0], r->d[4]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C126C add.w d7, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[7], 16u, 0, 1));
    /* 0C126E jsr $bd9f2.l */
    push_long(m, r, 0xC1274u);
    if (Ea_0BD9F2(m, r) < 0)
        return -1;
    /* 0C1274 move.w $2(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1278 sub.w (a0), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[0]), 16u, 1, 1));
    /* 0C127A cmpi.w #$8, d1 */
    (void)alu(cc, r->d[1], 0x8u, 16u, 1, 0);
    /* 0C127E bls.w $c1324 */
    if ((*cc & (CARRY | ZERO)))
        goto L_0C1324;
    /* 0C1282 move.w d0, d6 */
    r->d[6] = set_word(r->d[6], r->d[0]);
    *cc = logic_cc(*cc, r->d[6], 16u);
    /* 0C1284 move.w d5, d0 */
    r->d[0] = set_word(r->d[0], r->d[5]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1286 sub.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x8Au), 16u, 1, 1));
    /* 0C128A cmpi.w #$c, d0 */
    (void)alu(cc, r->d[0], 0xCu, 16u, 1, 0);
    /* 0C128E bcc.b $c1296 */
    if (!(*cc & CARRY))
        goto L_0C1296;
    /* 0C1290 move.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x8Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1294 bra.b $c1298 */
    goto L_0C1298;
L_0C1296:
    /* 0C1296 move.w d5, d0 */
    r->d[0] = set_word(r->d[0], r->d[5]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C1298:
    /* 0C1298 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[0]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C129A move.w d4, d0 */
    r->d[0] = set_word(r->d[0], r->d[4]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C129C add.w d7, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[7], 16u, 0, 1));
    /* 0C129E jsr $bd9f2.l */
    push_long(m, r, 0xC12A4u);
    if (Ea_0BD9F2(m, r) < 0)
        return -1;
    /* 0C12A4 move.w $2(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C12A8 sub.w (a0), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[0]), 16u, 1, 1));
    /* 0C12AA cmpi.w #$8, d1 */
    (void)alu(cc, r->d[1], 0x8u, 16u, 1, 0);
    /* 0C12AE bls.b $c1324 */
    if ((*cc & (CARRY | ZERO)))
        goto L_0C1324;
    /* 0C12B0 cmp.w d6, d0 */
    (void)alu(cc, r->d[0], r->d[6], 16u, 1, 0);
    /* 0C12B2 ble.b $c12b6 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C12B6;
    /* 0C12B4 move.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[6]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C12B6:
    /* 0C12B6 ext.l d5 */
    r->d[5] = (int32_t)(int16_t)(r->d[5]);
    *cc = logic_cc(*cc, r->d[5], 32u);
    /* 0C12B8 ext.l d0 */
    r->d[0] = (int32_t)(int16_t)(r->d[0]);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C12BA subq.l #$1, d5 */
    r->d[5] = alu(cc, r->d[5], 0x1u, 32u, 1, 1);
    /* 0C12BC sub.l d0, d5 */
    r->d[5] = alu(cc, r->d[5], r->d[0], 32u, 1, 1);
    /* 0C12BE blt.b $c1324 */
    if (signed_less(*cc))
        goto L_0C1324;
    /* 0C12C0 cmpi.w #$c, d5 */
    (void)alu(cc, r->d[5], 0xCu, 16u, 1, 0);
    /* 0C12C4 bgt.b $c1324 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C1324;
    /* 0C12C6 sub.w d5, $a4(a4) */
    wr16(m, r->a[4] + 0xA4u, alu(cc, rd16(m, r->a[4] + 0xA4u), r->d[5], 16u, 1, 1));
    /* 0C12CA move.l $4a(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0x4Au);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C12CE clr.w d1 */
    r->d[1] = set_word(r->d[1], 0u);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C12D0 add.l $c6(a4), d1 */
    r->d[1] = alu(cc, r->d[1], rd32(m, r->a[4] + 0xC6u), 32u, 0, 1);
    /* 0C12D4 blt.b $c12da */
    if (signed_less(*cc))
        goto L_0C12DA;
    /* 0C12D6 clr.l $c6(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC6u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C12DA:
    /* 0C12DA clr.l $42(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C12DE clr.w $46(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C12E2 cmp2.l $c0e86(pc), a0 */
    *cc = range_cc(m, *cc, 0xC0E88u, (int32_t)(int32_t)(r->a[0]), 32u);
    /* 0C12E8 bcs.b $c1314 */
    if ((*cc & CARRY))
        goto L_0C1314;
    /* 0C12EA move.l a0, d1 */
    r->d[1] = r->a[0];
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C12EC subi.l #$24, d1 */
    r->d[1] = alu(cc, r->d[1], 0x24u, 32u, 1, 1);
    /* 0C12F2 clr.w $46(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C12F6 move.l d1, d2 */
    r->d[2] = r->d[1];
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C12F8 subi.l #$41b920, d2 */
    r->d[2] = alu(cc, r->d[2], 0x41B920u, 32u, 1, 1);
    /* 0C12FE andi.w #$7f, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] & 0x7Fu);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C1302 beq.b $c1310 */
    if ((*cc & ZERO))
        goto L_0C1310;
    /* 0C1304 subi.l #$10, d1 */
    r->d[1] = alu(cc, r->d[1], 0x10u, 32u, 1, 1);
    /* 0C130A move.w #$ffff, $46(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C1310:
    /* 0C1310 move.l d1, $42(a4) */
    value = r->d[1];
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C1314:
    /* 0C1314 clr.w $86(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x86u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1318 cmp2.w $97a(a5), d0 */
    *cc = range_cc(m, *cc, r->a[5] + 0x97Au, (int32_t)(int16_t)(r->d[0]), 16u);
    /* 0C131E bcs.b $c1324 */
    if ((*cc & CARRY))
        goto L_0C1324;
    /* 0C1320 move.w d0, $66(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x66u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C1324:
    /* 0C1324 move.w $da(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0xDAu));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0C1328 move.w $dc(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0xDCu));
    *cc = logic_cc(*cc, r->d[5], 16u);
    /* 0C132C move.w d5, d3 */
    r->d[3] = set_word(r->d[3], r->d[5]);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C132E tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C1332 bpl.b $c1350 */
    if (!(*cc & NEGATIVE))
        goto L_0C1350;
    /* 0C1334 tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C1338 bne.b $c1346 */
    if (!(*cc & ZERO))
        goto L_0C1346;
    /* 0C133A cmp.w $e2(a4), d4 */
    (void)alu(cc, r->d[4], rd16(m, r->a[4] + 0xE2u), 16u, 1, 0);
    /* 0C133E bge.b $c1350 */
    if (!signed_less(*cc))
        goto L_0C1350;
    /* 0C1340 move.w $e2(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0C1344 bra.b $c1350 */
    goto L_0C1350;
L_0C1346:
    /* 0C1346 cmp.w $e2(a4), d4 */
    (void)alu(cc, r->d[4], rd16(m, r->a[4] + 0xE2u), 16u, 1, 0);
    /* 0C134A ble.b $c1350 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C1350;
    /* 0C134C move.w $e2(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[4], 16u);
L_0C1350:
    /* 0C1350 move.w $e6(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE6u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1354 cmp.w $ee(a4), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[4] + 0xEEu), 16u, 1, 0);
    /* 0C1358 ble.b $c135e */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C135E;
    /* 0C135A move.w $ee(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xEEu));
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C135E:
    /* 0C135E cmp.w d0, d4 */
    (void)alu(cc, r->d[4], r->d[0], 16u, 1, 0);
    /* 0C1360 bge.b $c1364 */
    if (!signed_less(*cc))
        goto L_0C1364;
    /* 0C1362 move.w d0, d4 */
    r->d[4] = set_word(r->d[4], r->d[0]);
    *cc = logic_cc(*cc, r->d[4], 16u);
L_0C1364:
    /* 0C1364 move.w $e8(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE8u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1368 cmp.w $f0(a4), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[4] + 0xF0u), 16u, 1, 0);
    /* 0C136C bge.b $c1372 */
    if (!signed_less(*cc))
        goto L_0C1372;
    /* 0C136E move.w $f0(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xF0u));
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C1372:
    /* 0C1372 cmp.w d0, d4 */
    (void)alu(cc, r->d[4], r->d[0], 16u, 1, 0);
    /* 0C1374 ble.b $c1378 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C1378;
    /* 0C1376 move.w d0, d4 */
    r->d[4] = set_word(r->d[4], r->d[0]);
    *cc = logic_cc(*cc, r->d[4], 16u);
L_0C1378:
    /* 0C1378 add.w $a0(a4), d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C137C add.w $cc(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xCCu), 16u, 0, 1));
    /* 0C1380 add.w $a4(a4), d5 */
    r->d[5] = set_word(r->d[5], alu(cc, r->d[5], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C1384 move.w d3, d0 */
    r->d[0] = set_word(r->d[0], r->d[3]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1386 sub.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x8Au), 16u, 1, 1));
    /* 0C138A cmpi.w #$c, d0 */
    (void)alu(cc, r->d[0], 0xCu, 16u, 1, 0);
    /* 0C138E bcc.b $c1396 */
    if (!(*cc & CARRY))
        goto L_0C1396;
    /* 0C1390 move.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x8Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1394 bra.b $c1398 */
    goto L_0C1398;
L_0C1396:
    /* 0C1396 move.w d3, d0 */
    r->d[0] = set_word(r->d[0], r->d[3]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C1398:
    /* 0C1398 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[0]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C139A move.w d4, d0 */
    r->d[0] = set_word(r->d[0], r->d[4]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C139C add.w d7, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[7], 16u, 0, 1));
    /* 0C139E jsr $bd9f2.l */
    push_long(m, r, 0xC13A4u);
    if (Ea_0BD9F2(m, r) < 0)
        return -1;
    /* 0C13A4 move.w $2(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C13A8 sub.w (a0), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[0]), 16u, 1, 1));
    /* 0C13AA cmpi.w #$8, d1 */
    (void)alu(cc, r->d[1], 0x8u, 16u, 1, 0);
    /* 0C13AE bls.w $c1454 */
    if ((*cc & (CARRY | ZERO)))
        goto L_0C1454;
    /* 0C13B2 move.w d0, d6 */
    r->d[6] = set_word(r->d[6], r->d[0]);
    *cc = logic_cc(*cc, r->d[6], 16u);
    /* 0C13B4 move.w d5, d0 */
    r->d[0] = set_word(r->d[0], r->d[5]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C13B6 sub.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x8Au), 16u, 1, 1));
    /* 0C13BA cmpi.w #$c, d0 */
    (void)alu(cc, r->d[0], 0xCu, 16u, 1, 0);
    /* 0C13BE bcc.b $c13c6 */
    if (!(*cc & CARRY))
        goto L_0C13C6;
    /* 0C13C0 move.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x8Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C13C4 bra.b $c13c8 */
    goto L_0C13C8;
L_0C13C6:
    /* 0C13C6 move.w d5, d0 */
    r->d[0] = set_word(r->d[0], r->d[5]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C13C8:
    /* 0C13C8 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[0]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C13CA move.w d4, d0 */
    r->d[0] = set_word(r->d[0], r->d[4]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C13CC add.w d7, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[7], 16u, 0, 1));
    /* 0C13CE jsr $bd9f2.l */
    push_long(m, r, 0xC13D4u);
    if (Ea_0BD9F2(m, r) < 0)
        return -1;
    /* 0C13D4 move.w $2(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C13D8 sub.w (a0), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[0]), 16u, 1, 1));
    /* 0C13DA cmpi.w #$8, d1 */
    (void)alu(cc, r->d[1], 0x8u, 16u, 1, 0);
    /* 0C13DE bls.b $c1454 */
    if ((*cc & (CARRY | ZERO)))
        goto L_0C1454;
    /* 0C13E0 cmp.w d6, d0 */
    (void)alu(cc, r->d[0], r->d[6], 16u, 1, 0);
    /* 0C13E2 ble.b $c13e6 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C13E6;
    /* 0C13E4 move.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[6]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C13E6:
    /* 0C13E6 ext.l d5 */
    r->d[5] = (int32_t)(int16_t)(r->d[5]);
    *cc = logic_cc(*cc, r->d[5], 32u);
    /* 0C13E8 ext.l d0 */
    r->d[0] = (int32_t)(int16_t)(r->d[0]);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C13EA subq.l #$1, d5 */
    r->d[5] = alu(cc, r->d[5], 0x1u, 32u, 1, 1);
    /* 0C13EC sub.l d0, d5 */
    r->d[5] = alu(cc, r->d[5], r->d[0], 32u, 1, 1);
    /* 0C13EE blt.b $c1454 */
    if (signed_less(*cc))
        goto L_0C1454;
    /* 0C13F0 cmpi.w #$c, d5 */
    (void)alu(cc, r->d[5], 0xCu, 16u, 1, 0);
    /* 0C13F4 bgt.b $c1454 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C1454;
    /* 0C13F6 sub.w d5, $a4(a4) */
    wr16(m, r->a[4] + 0xA4u, alu(cc, rd16(m, r->a[4] + 0xA4u), r->d[5], 16u, 1, 1));
    /* 0C13FA move.l $4a(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0x4Au);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C13FE clr.w d1 */
    r->d[1] = set_word(r->d[1], 0u);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1400 add.l $c6(a4), d1 */
    r->d[1] = alu(cc, r->d[1], rd32(m, r->a[4] + 0xC6u), 32u, 0, 1);
    /* 0C1404 blt.b $c140a */
    if (signed_less(*cc))
        goto L_0C140A;
    /* 0C1406 clr.l $c6(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC6u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C140A:
    /* 0C140A clr.l $42(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C140E clr.w $46(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1412 cmp2.l $c0e86(pc), a0 */
    *cc = range_cc(m, *cc, 0xC0E88u, (int32_t)(int32_t)(r->a[0]), 32u);
    /* 0C1418 bcs.b $c1444 */
    if ((*cc & CARRY))
        goto L_0C1444;
    /* 0C141A move.l a0, d1 */
    r->d[1] = r->a[0];
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C141C subi.l #$24, d1 */
    r->d[1] = alu(cc, r->d[1], 0x24u, 32u, 1, 1);
    /* 0C1422 clr.w $46(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1426 move.l d1, d2 */
    r->d[2] = r->d[1];
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C1428 subi.l #$41b920, d2 */
    r->d[2] = alu(cc, r->d[2], 0x41B920u, 32u, 1, 1);
    /* 0C142E andi.w #$7f, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] & 0x7Fu);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C1432 beq.b $c1440 */
    if ((*cc & ZERO))
        goto L_0C1440;
    /* 0C1434 subi.l #$10, d1 */
    r->d[1] = alu(cc, r->d[1], 0x10u, 32u, 1, 1);
    /* 0C143A move.w #$ffff, $46(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C1440:
    /* 0C1440 move.l d1, $42(a4) */
    value = r->d[1];
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C1444:
    /* 0C1444 clr.w $86(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x86u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1448 cmp2.w $97a(a5), d0 */
    *cc = range_cc(m, *cc, r->a[5] + 0x97Au, (int32_t)(int16_t)(r->d[0]), 16u);
    /* 0C144E bcs.b $c1454 */
    if ((*cc & CARRY))
        goto L_0C1454;
    /* 0C1450 move.w d0, $66(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x66u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C1454:
    /* 0C1454 rts */
    r->a[7] += 4u;
    return 0;
L_0C1456:
    /* 0C1456 move.w $e2(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0C145A move.w $e4(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0xE4u));
    *cc = logic_cc(*cc, r->d[5], 16u);
    /* 0C145E move.w d5, d3 */
    r->d[3] = set_word(r->d[3], r->d[5]);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C1460 add.w $a0(a4), d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C1464 add.w $cc(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xCCu), 16u, 0, 1));
    /* 0C1468 add.w $a4(a4), d5 */
    r->d[5] = set_word(r->d[5], alu(cc, r->d[5], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C146C move.w d3, d0 */
    r->d[0] = set_word(r->d[0], r->d[3]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C146E sub.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x8Au), 16u, 1, 1));
    /* 0C1472 cmpi.w #$c, d0 */
    (void)alu(cc, r->d[0], 0xCu, 16u, 1, 0);
    /* 0C1476 bcc.b $c147e */
    if (!(*cc & CARRY))
        goto L_0C147E;
    /* 0C1478 move.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x8Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C147C bra.b $c1480 */
    goto L_0C1480;
L_0C147E:
    /* 0C147E move.w d3, d0 */
    r->d[0] = set_word(r->d[0], r->d[3]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C1480:
    /* 0C1480 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[0]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1482 move.w d4, d0 */
    r->d[0] = set_word(r->d[0], r->d[4]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1484 add.w d7, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[7], 16u, 0, 1));
    /* 0C1486 jsr $bd9f2.l */
    push_long(m, r, 0xC148Cu);
    if (Ea_0BD9F2(m, r) < 0)
        return -1;
    /* 0C148C move.w $2(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1490 sub.w (a0), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[0]), 16u, 1, 1));
    /* 0C1492 cmpi.w #$8, d1 */
    (void)alu(cc, r->d[1], 0x8u, 16u, 1, 0);
    /* 0C1496 bls.w $c153c */
    if ((*cc & (CARRY | ZERO)))
        goto L_0C153C;
    /* 0C149A move.w d0, d6 */
    r->d[6] = set_word(r->d[6], r->d[0]);
    *cc = logic_cc(*cc, r->d[6], 16u);
    /* 0C149C move.w d5, d0 */
    r->d[0] = set_word(r->d[0], r->d[5]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C149E sub.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x8Au), 16u, 1, 1));
    /* 0C14A2 cmpi.w #$c, d0 */
    (void)alu(cc, r->d[0], 0xCu, 16u, 1, 0);
    /* 0C14A6 bcc.b $c14ae */
    if (!(*cc & CARRY))
        goto L_0C14AE;
    /* 0C14A8 move.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x8Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C14AC bra.b $c14b0 */
    goto L_0C14B0;
L_0C14AE:
    /* 0C14AE move.w d5, d0 */
    r->d[0] = set_word(r->d[0], r->d[5]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C14B0:
    /* 0C14B0 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[0]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C14B2 move.w d4, d0 */
    r->d[0] = set_word(r->d[0], r->d[4]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C14B4 add.w d7, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[7], 16u, 0, 1));
    /* 0C14B6 jsr $bd9f2.l */
    push_long(m, r, 0xC14BCu);
    if (Ea_0BD9F2(m, r) < 0)
        return -1;
    /* 0C14BC move.w $2(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C14C0 sub.w (a0), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[0]), 16u, 1, 1));
    /* 0C14C2 cmpi.w #$8, d1 */
    (void)alu(cc, r->d[1], 0x8u, 16u, 1, 0);
    /* 0C14C6 bls.b $c153c */
    if ((*cc & (CARRY | ZERO)))
        goto L_0C153C;
    /* 0C14C8 cmp.w d6, d0 */
    (void)alu(cc, r->d[0], r->d[6], 16u, 1, 0);
    /* 0C14CA ble.b $c14ce */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C14CE;
    /* 0C14CC move.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[6]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C14CE:
    /* 0C14CE ext.l d5 */
    r->d[5] = (int32_t)(int16_t)(r->d[5]);
    *cc = logic_cc(*cc, r->d[5], 32u);
    /* 0C14D0 ext.l d0 */
    r->d[0] = (int32_t)(int16_t)(r->d[0]);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C14D2 subq.l #$1, d5 */
    r->d[5] = alu(cc, r->d[5], 0x1u, 32u, 1, 1);
    /* 0C14D4 sub.l d0, d5 */
    r->d[5] = alu(cc, r->d[5], r->d[0], 32u, 1, 1);
    /* 0C14D6 blt.b $c153c */
    if (signed_less(*cc))
        goto L_0C153C;
    /* 0C14D8 cmpi.w #$c, d5 */
    (void)alu(cc, r->d[5], 0xCu, 16u, 1, 0);
    /* 0C14DC bgt.b $c153c */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C153C;
    /* 0C14DE sub.w d5, $a4(a4) */
    wr16(m, r->a[4] + 0xA4u, alu(cc, rd16(m, r->a[4] + 0xA4u), r->d[5], 16u, 1, 1));
    /* 0C14E2 move.l $4a(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0x4Au);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C14E6 clr.w d1 */
    r->d[1] = set_word(r->d[1], 0u);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C14E8 add.l $c6(a4), d1 */
    r->d[1] = alu(cc, r->d[1], rd32(m, r->a[4] + 0xC6u), 32u, 0, 1);
    /* 0C14EC blt.b $c14f2 */
    if (signed_less(*cc))
        goto L_0C14F2;
    /* 0C14EE clr.l $c6(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC6u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C14F2:
    /* 0C14F2 clr.l $42(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C14F6 clr.w $46(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C14FA cmp2.l $c0e86(pc), a0 */
    *cc = range_cc(m, *cc, 0xC0E88u, (int32_t)(int32_t)(r->a[0]), 32u);
    /* 0C1500 bcs.b $c152c */
    if ((*cc & CARRY))
        goto L_0C152C;
    /* 0C1502 move.l a0, d1 */
    r->d[1] = r->a[0];
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C1504 subi.l #$24, d1 */
    r->d[1] = alu(cc, r->d[1], 0x24u, 32u, 1, 1);
    /* 0C150A clr.w $46(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C150E move.l d1, d2 */
    r->d[2] = r->d[1];
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C1510 subi.l #$41b920, d2 */
    r->d[2] = alu(cc, r->d[2], 0x41B920u, 32u, 1, 1);
    /* 0C1516 andi.w #$7f, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] & 0x7Fu);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C151A beq.b $c1528 */
    if ((*cc & ZERO))
        goto L_0C1528;
    /* 0C151C subi.l #$10, d1 */
    r->d[1] = alu(cc, r->d[1], 0x10u, 32u, 1, 1);
    /* 0C1522 move.w #$ffff, $46(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C1528:
    /* 0C1528 move.l d1, $42(a4) */
    value = r->d[1];
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C152C:
    /* 0C152C clr.w $86(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x86u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1530 cmp2.w $97a(a5), d0 */
    *cc = range_cc(m, *cc, r->a[5] + 0x97Au, (int32_t)(int16_t)(r->d[0]), 16u);
    /* 0C1536 bcs.b $c153c */
    if ((*cc & CARRY))
        goto L_0C153C;
    /* 0C1538 move.w d0, $66(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x66u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C153C:
    /* 0C153C move.w $da(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0xDAu));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0C1540 move.w $dc(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0xDCu));
    *cc = logic_cc(*cc, r->d[5], 16u);
    /* 0C1544 move.w $ea(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0xEAu));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C1548 add.w $e4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xE4u), 16u, 0, 1));
    /* 0C154C asr.w #$1, d3 */
    r->d[3] = set_word(r->d[3], shift(cc, r->d[3], 0x1u, 16u, SHIFT_ASR));
    /* 0C154E move.w $e2(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1552 add.w $e2(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xE2u), 16u, 0, 1));
    /* 0C1556 add.w $e2(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xE2u), 16u, 0, 1));
    /* 0C155A add.w $ee(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xEEu), 16u, 0, 1));
    /* 0C155E asr.w #$2, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x2u, 16u, SHIFT_ASR));
    /* 0C1560 cmp.w d0, d4 */
    (void)alu(cc, r->d[4], r->d[0], 16u, 1, 0);
    /* 0C1562 bge.b $c1566 */
    if (!signed_less(*cc))
        goto L_0C1566;
    /* 0C1564 move.w d0, d4 */
    r->d[4] = set_word(r->d[4], r->d[0]);
    *cc = logic_cc(*cc, r->d[4], 16u);
L_0C1566:
    /* 0C1566 move.w $e2(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C156A add.w $e2(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xE2u), 16u, 0, 1));
    /* 0C156E add.w $e2(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xE2u), 16u, 0, 1));
    /* 0C1572 add.w $f0(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xF0u), 16u, 0, 1));
    /* 0C1576 asr.w #$2, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x2u, 16u, SHIFT_ASR));
    /* 0C1578 cmp.w d0, d4 */
    (void)alu(cc, r->d[4], r->d[0], 16u, 1, 0);
    /* 0C157A ble.b $c157e */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C157E;
    /* 0C157C move.w d0, d4 */
    r->d[4] = set_word(r->d[4], r->d[0]);
    *cc = logic_cc(*cc, r->d[4], 16u);
L_0C157E:
    /* 0C157E add.w $a0(a4), d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C1582 add.w $cc(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xCCu), 16u, 0, 1));
    /* 0C1586 add.w $a4(a4), d5 */
    r->d[5] = set_word(r->d[5], alu(cc, r->d[5], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C158A move.w d3, d0 */
    r->d[0] = set_word(r->d[0], r->d[3]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C158C sub.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x8Au), 16u, 1, 1));
    /* 0C1590 cmpi.w #$c, d0 */
    (void)alu(cc, r->d[0], 0xCu, 16u, 1, 0);
    /* 0C1594 bcc.b $c159c */
    if (!(*cc & CARRY))
        goto L_0C159C;
    /* 0C1596 move.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x8Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C159A bra.b $c159e */
    goto L_0C159E;
L_0C159C:
    /* 0C159C move.w d3, d0 */
    r->d[0] = set_word(r->d[0], r->d[3]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C159E:
    /* 0C159E move.w d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[0]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C15A0 move.w d4, d0 */
    r->d[0] = set_word(r->d[0], r->d[4]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C15A2 add.w d7, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[7], 16u, 0, 1));
    /* 0C15A4 jsr $bd9f2.l */
    push_long(m, r, 0xC15AAu);
    if (Ea_0BD9F2(m, r) < 0)
        return -1;
    /* 0C15AA move.w $2(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C15AE sub.w (a0), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[0]), 16u, 1, 1));
    /* 0C15B0 cmpi.w #$8, d1 */
    (void)alu(cc, r->d[1], 0x8u, 16u, 1, 0);
    /* 0C15B4 bls.w $c165a */
    if ((*cc & (CARRY | ZERO)))
        goto L_0C165A;
    /* 0C15B8 move.w d0, d6 */
    r->d[6] = set_word(r->d[6], r->d[0]);
    *cc = logic_cc(*cc, r->d[6], 16u);
    /* 0C15BA move.w d5, d0 */
    r->d[0] = set_word(r->d[0], r->d[5]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C15BC sub.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x8Au), 16u, 1, 1));
    /* 0C15C0 cmpi.w #$c, d0 */
    (void)alu(cc, r->d[0], 0xCu, 16u, 1, 0);
    /* 0C15C4 bcc.b $c15cc */
    if (!(*cc & CARRY))
        goto L_0C15CC;
    /* 0C15C6 move.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x8Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C15CA bra.b $c15ce */
    goto L_0C15CE;
L_0C15CC:
    /* 0C15CC move.w d5, d0 */
    r->d[0] = set_word(r->d[0], r->d[5]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C15CE:
    /* 0C15CE move.w d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[0]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C15D0 move.w d4, d0 */
    r->d[0] = set_word(r->d[0], r->d[4]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C15D2 add.w d7, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[7], 16u, 0, 1));
    /* 0C15D4 jsr $bd9f2.l */
    push_long(m, r, 0xC15DAu);
    if (Ea_0BD9F2(m, r) < 0)
        return -1;
    /* 0C15DA move.w $2(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C15DE sub.w (a0), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[0]), 16u, 1, 1));
    /* 0C15E0 cmpi.w #$8, d1 */
    (void)alu(cc, r->d[1], 0x8u, 16u, 1, 0);
    /* 0C15E4 bls.b $c165a */
    if ((*cc & (CARRY | ZERO)))
        goto L_0C165A;
    /* 0C15E6 cmp.w d6, d0 */
    (void)alu(cc, r->d[0], r->d[6], 16u, 1, 0);
    /* 0C15E8 ble.b $c15ec */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C15EC;
    /* 0C15EA move.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[6]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C15EC:
    /* 0C15EC ext.l d5 */
    r->d[5] = (int32_t)(int16_t)(r->d[5]);
    *cc = logic_cc(*cc, r->d[5], 32u);
    /* 0C15EE ext.l d0 */
    r->d[0] = (int32_t)(int16_t)(r->d[0]);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C15F0 subq.l #$1, d5 */
    r->d[5] = alu(cc, r->d[5], 0x1u, 32u, 1, 1);
    /* 0C15F2 sub.l d0, d5 */
    r->d[5] = alu(cc, r->d[5], r->d[0], 32u, 1, 1);
    /* 0C15F4 blt.b $c165a */
    if (signed_less(*cc))
        goto L_0C165A;
    /* 0C15F6 cmpi.w #$c, d5 */
    (void)alu(cc, r->d[5], 0xCu, 16u, 1, 0);
    /* 0C15FA bgt.b $c165a */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C165A;
    /* 0C15FC sub.w d5, $a4(a4) */
    wr16(m, r->a[4] + 0xA4u, alu(cc, rd16(m, r->a[4] + 0xA4u), r->d[5], 16u, 1, 1));
    /* 0C1600 move.l $4a(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0x4Au);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C1604 clr.w d1 */
    r->d[1] = set_word(r->d[1], 0u);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1606 add.l $c6(a4), d1 */
    r->d[1] = alu(cc, r->d[1], rd32(m, r->a[4] + 0xC6u), 32u, 0, 1);
    /* 0C160A blt.b $c1610 */
    if (signed_less(*cc))
        goto L_0C1610;
    /* 0C160C clr.l $c6(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC6u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C1610:
    /* 0C1610 clr.l $42(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1614 clr.w $46(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1618 cmp2.l $c0e86(pc), a0 */
    *cc = range_cc(m, *cc, 0xC0E88u, (int32_t)(int32_t)(r->a[0]), 32u);
    /* 0C161E bcs.b $c164a */
    if ((*cc & CARRY))
        goto L_0C164A;
    /* 0C1620 move.l a0, d1 */
    r->d[1] = r->a[0];
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C1622 subi.l #$24, d1 */
    r->d[1] = alu(cc, r->d[1], 0x24u, 32u, 1, 1);
    /* 0C1628 clr.w $46(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C162C move.l d1, d2 */
    r->d[2] = r->d[1];
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C162E subi.l #$41b920, d2 */
    r->d[2] = alu(cc, r->d[2], 0x41B920u, 32u, 1, 1);
    /* 0C1634 andi.w #$7f, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] & 0x7Fu);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C1638 beq.b $c1646 */
    if ((*cc & ZERO))
        goto L_0C1646;
    /* 0C163A subi.l #$10, d1 */
    r->d[1] = alu(cc, r->d[1], 0x10u, 32u, 1, 1);
    /* 0C1640 move.w #$ffff, $46(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C1646:
    /* 0C1646 move.l d1, $42(a4) */
    value = r->d[1];
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C164A:
    /* 0C164A clr.w $86(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x86u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C164E cmp2.w $97a(a5), d0 */
    *cc = range_cc(m, *cc, r->a[5] + 0x97Au, (int32_t)(int16_t)(r->d[0]), 16u);
    /* 0C1654 bcs.b $c165a */
    if ((*cc & CARRY))
        goto L_0C165A;
    /* 0C1656 move.w d0, $66(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x66u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C165A:
    /* 0C165A move.w $de(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0xDEu));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0C165E move.w $e0(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0xE0u));
    *cc = logic_cc(*cc, r->d[5], 16u);
    /* 0C1662 move.w $ea(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0xEAu));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C1666 add.w $e4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xE4u), 16u, 0, 1));
    /* 0C166A asr.w #$1, d3 */
    r->d[3] = set_word(r->d[3], shift(cc, r->d[3], 0x1u, 16u, SHIFT_ASR));
    /* 0C166C move.w $e2(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1670 add.w $e2(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xE2u), 16u, 0, 1));
    /* 0C1674 add.w $e2(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xE2u), 16u, 0, 1));
    /* 0C1678 add.w $ee(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xEEu), 16u, 0, 1));
    /* 0C167C asr.w #$2, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x2u, 16u, SHIFT_ASR));
    /* 0C167E cmp.w d0, d4 */
    (void)alu(cc, r->d[4], r->d[0], 16u, 1, 0);
    /* 0C1680 bge.b $c1684 */
    if (!signed_less(*cc))
        goto L_0C1684;
    /* 0C1682 move.w d0, d4 */
    r->d[4] = set_word(r->d[4], r->d[0]);
    *cc = logic_cc(*cc, r->d[4], 16u);
L_0C1684:
    /* 0C1684 move.w $e2(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1688 add.w $e2(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xE2u), 16u, 0, 1));
    /* 0C168C add.w $e2(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xE2u), 16u, 0, 1));
    /* 0C1690 add.w $f0(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xF0u), 16u, 0, 1));
    /* 0C1694 asr.w #$2, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x2u, 16u, SHIFT_ASR));
    /* 0C1696 cmp.w d0, d4 */
    (void)alu(cc, r->d[4], r->d[0], 16u, 1, 0);
    /* 0C1698 ble.b $c169c */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C169C;
    /* 0C169A move.w d0, d4 */
    r->d[4] = set_word(r->d[4], r->d[0]);
    *cc = logic_cc(*cc, r->d[4], 16u);
L_0C169C:
    /* 0C169C add.w $a0(a4), d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C16A0 add.w $cc(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xCCu), 16u, 0, 1));
    /* 0C16A4 add.w $a4(a4), d5 */
    r->d[5] = set_word(r->d[5], alu(cc, r->d[5], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C16A8 move.w d3, d0 */
    r->d[0] = set_word(r->d[0], r->d[3]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C16AA sub.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x8Au), 16u, 1, 1));
    /* 0C16AE cmpi.w #$c, d0 */
    (void)alu(cc, r->d[0], 0xCu, 16u, 1, 0);
    /* 0C16B2 bcc.b $c16ba */
    if (!(*cc & CARRY))
        goto L_0C16BA;
    /* 0C16B4 move.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x8Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C16B8 bra.b $c16bc */
    goto L_0C16BC;
L_0C16BA:
    /* 0C16BA move.w d3, d0 */
    r->d[0] = set_word(r->d[0], r->d[3]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C16BC:
    /* 0C16BC move.w d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[0]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C16BE move.w d4, d0 */
    r->d[0] = set_word(r->d[0], r->d[4]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C16C0 add.w d7, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[7], 16u, 0, 1));
    /* 0C16C2 jsr $bd9f2.l */
    push_long(m, r, 0xC16C8u);
    if (Ea_0BD9F2(m, r) < 0)
        return -1;
    /* 0C16C8 move.w $2(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C16CC sub.w (a0), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[0]), 16u, 1, 1));
    /* 0C16CE cmpi.w #$8, d1 */
    (void)alu(cc, r->d[1], 0x8u, 16u, 1, 0);
    /* 0C16D2 bls.w $c1778 */
    if ((*cc & (CARRY | ZERO)))
        goto L_0C1778;
    /* 0C16D6 move.w d0, d6 */
    r->d[6] = set_word(r->d[6], r->d[0]);
    *cc = logic_cc(*cc, r->d[6], 16u);
    /* 0C16D8 move.w d5, d0 */
    r->d[0] = set_word(r->d[0], r->d[5]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C16DA sub.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x8Au), 16u, 1, 1));
    /* 0C16DE cmpi.w #$c, d0 */
    (void)alu(cc, r->d[0], 0xCu, 16u, 1, 0);
    /* 0C16E2 bcc.b $c16ea */
    if (!(*cc & CARRY))
        goto L_0C16EA;
    /* 0C16E4 move.w $8a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x8Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C16E8 bra.b $c16ec */
    goto L_0C16EC;
L_0C16EA:
    /* 0C16EA move.w d5, d0 */
    r->d[0] = set_word(r->d[0], r->d[5]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C16EC:
    /* 0C16EC move.w d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[0]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C16EE move.w d4, d0 */
    r->d[0] = set_word(r->d[0], r->d[4]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C16F0 add.w d7, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[7], 16u, 0, 1));
    /* 0C16F2 jsr $bd9f2.l */
    push_long(m, r, 0xC16F8u);
    if (Ea_0BD9F2(m, r) < 0)
        return -1;
    /* 0C16F8 move.w $2(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C16FC sub.w (a0), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[0]), 16u, 1, 1));
    /* 0C16FE cmpi.w #$8, d1 */
    (void)alu(cc, r->d[1], 0x8u, 16u, 1, 0);
    /* 0C1702 bls.b $c1778 */
    if ((*cc & (CARRY | ZERO)))
        goto L_0C1778;
    /* 0C1704 cmp.w d6, d0 */
    (void)alu(cc, r->d[0], r->d[6], 16u, 1, 0);
    /* 0C1706 ble.b $c170a */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C170A;
    /* 0C1708 move.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[6]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C170A:
    /* 0C170A ext.l d5 */
    r->d[5] = (int32_t)(int16_t)(r->d[5]);
    *cc = logic_cc(*cc, r->d[5], 32u);
    /* 0C170C ext.l d0 */
    r->d[0] = (int32_t)(int16_t)(r->d[0]);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C170E subq.l #$1, d5 */
    r->d[5] = alu(cc, r->d[5], 0x1u, 32u, 1, 1);
    /* 0C1710 sub.l d0, d5 */
    r->d[5] = alu(cc, r->d[5], r->d[0], 32u, 1, 1);
    /* 0C1712 blt.b $c1778 */
    if (signed_less(*cc))
        goto L_0C1778;
    /* 0C1714 cmpi.w #$c, d5 */
    (void)alu(cc, r->d[5], 0xCu, 16u, 1, 0);
    /* 0C1718 bgt.b $c1778 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C1778;
    /* 0C171A sub.w d5, $a4(a4) */
    wr16(m, r->a[4] + 0xA4u, alu(cc, rd16(m, r->a[4] + 0xA4u), r->d[5], 16u, 1, 1));
    /* 0C171E move.l $4a(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0x4Au);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C1722 clr.w d1 */
    r->d[1] = set_word(r->d[1], 0u);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1724 add.l $c6(a4), d1 */
    r->d[1] = alu(cc, r->d[1], rd32(m, r->a[4] + 0xC6u), 32u, 0, 1);
    /* 0C1728 blt.b $c172e */
    if (signed_less(*cc))
        goto L_0C172E;
    /* 0C172A clr.l $c6(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC6u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C172E:
    /* 0C172E clr.l $42(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1732 clr.w $46(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1736 cmp2.l $c0e86(pc), a0 */
    *cc = range_cc(m, *cc, 0xC0E88u, (int32_t)(int32_t)(r->a[0]), 32u);
    /* 0C173C bcs.b $c1768 */
    if ((*cc & CARRY))
        goto L_0C1768;
    /* 0C173E move.l a0, d1 */
    r->d[1] = r->a[0];
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C1740 subi.l #$24, d1 */
    r->d[1] = alu(cc, r->d[1], 0x24u, 32u, 1, 1);
    /* 0C1746 clr.w $46(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C174A move.l d1, d2 */
    r->d[2] = r->d[1];
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C174C subi.l #$41b920, d2 */
    r->d[2] = alu(cc, r->d[2], 0x41B920u, 32u, 1, 1);
    /* 0C1752 andi.w #$7f, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] & 0x7Fu);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C1756 beq.b $c1764 */
    if ((*cc & ZERO))
        goto L_0C1764;
    /* 0C1758 subi.l #$10, d1 */
    r->d[1] = alu(cc, r->d[1], 0x10u, 32u, 1, 1);
    /* 0C175E move.w #$ffff, $46(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C1764:
    /* 0C1764 move.l d1, $42(a4) */
    value = r->d[1];
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C1768:
    /* 0C1768 clr.w $86(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x86u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C176C cmp2.w $97a(a5), d0 */
    *cc = range_cc(m, *cc, r->a[5] + 0x97Au, (int32_t)(int16_t)(r->d[0]), 16u);
    /* 0C1772 bcs.b $c1778 */
    if ((*cc & CARRY))
        goto L_0C1778;
    /* 0C1774 move.w d0, $66(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x66u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C1778:
    /* 0C1778 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C1A1E(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C1A1E move.l $42(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x42u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C1A22 ble.b $c1a4c */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C1A4C;
    /* 0C1A24 movea.l d0, a0 */
    r->a[0] = r->d[0];
    /* 0C1A26 tst.w $4(a0) */
    *cc = logic_cc(*cc, rd16(m, r->a[0] + 0x4u), 16u);
    /* 0C1A2A beq.b $c1a48 */
    if ((*cc & ZERO))
        goto L_0C1A48;
    /* 0C1A2C move.w $18(a0), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x18u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1A30 or.w $1a(a0), d0 */
    r->d[0] = set_word(r->d[0], r->d[0] | rd16(m, r->a[0] + 0x1Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1A34 beq.b $c1a48 */
    if ((*cc & ZERO))
        goto L_0C1A48;
    /* 0C1A36 move.w $18(a0), $48(a4) */
    value = rd16(m, r->a[0] + 0x18u);
    wr16(m, r->a[4] + 0x48u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1A3C move.w $1a(a0), $4a(a4) */
    value = rd16(m, r->a[0] + 0x1Au);
    wr16(m, r->a[4] + 0x4Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1A42 tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C1A46 bpl.b $c1a54 */
    if (!(*cc & NEGATIVE))
        goto L_0C1A54;
L_0C1A48:
    /* 0C1A48 clr.l $42(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C1A4C:
    /* 0C1A4C clr.w $48(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x48u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1A50 clr.w $4a(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x4Au, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C1A54:
    /* 0C1A54 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C1A56(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;
    goto L_0C1A56;

L_0C1A1E:
    /* 0C1A1E move.l $42(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x42u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C1A22 ble.b $c1a4c */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C1A4C;
    /* 0C1A24 movea.l d0, a0 */
    r->a[0] = r->d[0];
    /* 0C1A26 tst.w $4(a0) */
    *cc = logic_cc(*cc, rd16(m, r->a[0] + 0x4u), 16u);
    /* 0C1A2A beq.b $c1a48 */
    if ((*cc & ZERO))
        goto L_0C1A48;
    /* 0C1A2C move.w $18(a0), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x18u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1A30 or.w $1a(a0), d0 */
    r->d[0] = set_word(r->d[0], r->d[0] | rd16(m, r->a[0] + 0x1Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1A34 beq.b $c1a48 */
    if ((*cc & ZERO))
        goto L_0C1A48;
    /* 0C1A36 move.w $18(a0), $48(a4) */
    value = rd16(m, r->a[0] + 0x18u);
    wr16(m, r->a[4] + 0x48u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1A3C move.w $1a(a0), $4a(a4) */
    value = rd16(m, r->a[0] + 0x1Au);
    wr16(m, r->a[4] + 0x4Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1A42 tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C1A46 bpl.b $c1a54 */
    if (!(*cc & NEGATIVE))
        goto L_0C1A54;
L_0C1A48:
    /* 0C1A48 clr.l $42(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C1A4C:
    /* 0C1A4C clr.w $48(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x48u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1A50 clr.w $4a(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x4Au, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C1A54:
    /* 0C1A54 rts */
    r->a[7] += 4u;
    return 0;
L_0C1A56:
    /* 0C1A56 bftst ([$9c, a4], $20){14:1} */
    address = rd32(m, r->a[4] + 0x9Cu) + 0x20u;
    value = memory_field(m, address, (int32_t)14u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0C1A60 beq.b $c1a1e */
    if ((*cc & ZERO))
        goto L_0C1A1E;
    /* 0C1A62 move.l $42(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x42u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C1A66 ble.b $c1a8a */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C1A8A;
    /* 0C1A68 movea.l d0, a0 */
    r->a[0] = r->d[0];
    /* 0C1A6A move.w $18(a0), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x18u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1A6E or.w $1a(a0), d0 */
    r->d[0] = set_word(r->d[0], r->d[0] | rd16(m, r->a[0] + 0x1Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1A72 beq.b $c1a86 */
    if ((*cc & ZERO))
        goto L_0C1A86;
    /* 0C1A74 move.w $18(a0), $48(a4) */
    value = rd16(m, r->a[0] + 0x18u);
    wr16(m, r->a[4] + 0x48u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1A7A move.w $1a(a0), $4a(a4) */
    value = rd16(m, r->a[0] + 0x1Au);
    wr16(m, r->a[4] + 0x4Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1A80 tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C1A84 bpl.b $c1a8a */
    if (!(*cc & NEGATIVE))
        goto L_0C1A8A;
L_0C1A86:
    /* 0C1A86 clr.l $42(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C1A8A:
    /* 0C1A8A rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C1A8C(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C1A8C move.w $48(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x48u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1A90 move.w $4a(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x4Au));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1A94 add.w d0, $a0(a4) */
    wr16(m, r->a[4] + 0xA0u, alu(cc, rd16(m, r->a[4] + 0xA0u), r->d[0], 16u, 0, 1));
    /* 0C1A98 add.w d1, $a4(a4) */
    wr16(m, r->a[4] + 0xA4u, alu(cc, rd16(m, r->a[4] + 0xA4u), r->d[1], 16u, 0, 1));
    /* 0C1A9C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C1B7C(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 0C1B7C bftst ([$9c, a4], $20){12:1} */
    address = rd32(m, r->a[4] + 0x9Cu) + 0x20u;
    value = memory_field(m, address, (int32_t)12u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0C1B86 beq.b $c1b96 */
    if ((*cc & ZERO))
        goto L_0C1B96;
    /* 0C1B88 jsr $c3adc.l */
    push_long(m, r, 0xC1B8Eu);
    if (rom_0C3ADC(m, r, cc) < 0)
        return -1;
    /* 0C1B8E beq.b $c1b96 */
    if ((*cc & ZERO))
        goto L_0C1B96;
    /* 0C1B90 move.b #$1, $1d(a0) */
    value = 0x1u;
    wr8(m, r->a[0] + 0x1Du, value);
    *cc = logic_cc(*cc, value, 8u);
L_0C1B96:
    /* 0C1B96 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C1BDC(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C1BDC tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C1BE0 bmi.b $c1c4c */
    if ((*cc & NEGATIVE))
        goto L_0C1C4C;
    /* 0C1BE2 move.w $f4(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xF4u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1BE6 add.w $a4(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C1BEA subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 1, 1));
    /* 0C1BEC cmp.w $66(a4), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[4] + 0x66u), 16u, 1, 0);
    /* 0C1BF0 bne.w $c1c4c */
    if (!(*cc & ZERO))
        goto L_0C1C4C;
    /* 0C1BF4 jsr $c2904.l */
    push_long(m, r, 0xC1BFAu);
    if (rom_0C2904(m, r, cc) < 0)
        return -1;
    /* 0C1BFA beq.b $c1c4c */
    if ((*cc & ZERO))
        goto L_0C1C4C;
    /* 0C1BFC move.w $41d920.l, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x41D920u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1C02 bmi.b $c1c4c */
    if ((*cc & NEGATIVE))
        goto L_0C1C4C;
    /* 0C1C04 lea.l $41d924.l, a1 */
    r->a[1] = 0x41D924u;
    /* 0C1C0A move.w $a4(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xA4u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C1C0E add.w $dc(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xDCu), 16u, 0, 1));
L_0C1C12:
    /* 0C1C12 movea.l (a1)+, a0 */
    value = rd32(m, r->a[1]);
    r->a[1] += 4u;
    r->a[0] = value;
    /* 0C1C14 tst.b (a0) */
    *cc = logic_cc(*cc, rd8(m, r->a[0]), 8u);
    /* 0C1C16 bpl.b $c1c48 */
    if (!(*cc & NEGATIVE))
        goto L_0C1C48;
    /* 0C1C18 move.w ([$12, a0], $fffa), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, rd32(m, r->a[0] + 0x12u) - 0x6u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1C20 add.w $c(a0), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[0] + 0xCu), 16u, 0, 1));
    /* 0C1C24 sub.w d2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[2], 16u, 1, 1));
    /* 0C1C26 addq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 0, 1));
    /* 0C1C28 bne.w $c1c48 */
    if (!(*cc & ZERO))
        goto L_0C1C48;
    /* 0C1C2C move.w $a0(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xA0u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1C30 add.w $e2(a4), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[4] + 0xE2u), 16u, 0, 1));
    /* 0C1C34 sub.w ([$12, a0], $fff4), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, rd32(m, r->a[0] + 0x12u) - 0xCu), 16u, 1, 1));
    /* 0C1C3C sub.w $a(a0), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[0] + 0xAu), 16u, 1, 1));
    /* 0C1C40 cmp2.w $c1bd6(pc), d1 */
    *cc = range_cc(m, *cc, 0xC1BD8u, (int32_t)(int16_t)(r->d[1]), 16u);
    /* 0C1C46 bcc.b $c1c50 */
    if (!(*cc & CARRY))
        goto L_0C1C50;
L_0C1C48:
    /* 0C1C48 dbra d0, $c1c12 */
    if (!(0)) {
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));
        if ((uint16_t)r->d[0] != 0xFFFFu)
            goto L_0C1C12;
    }
L_0C1C4C:
    /* 0C1C4C moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C1C4E rts */
    r->a[7] += 4u;
    return 0;
L_0C1C50:
    /* 0C1C50 andi.b #$3, (a0) */
    value = rd8(m, r->a[0]) & 0x3u;
    wr8(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 8u);
    /* 0C1C54 cmpi.w #$2, $8(a0) */
    (void)alu(cc, rd16(m, r->a[0] + 0x8u), 0x2u, 16u, 1, 0);
    /* 0C1C5A blt.b $c1c9c */
    if (signed_less(*cc))
        goto L_0C1C9C;
    /* 0C1C5C clr.w $1c22(a5) */
    value = 0u;
    wr16(m, r->a[5] + 0x1C22u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1C60 clr.w $1c14(a5) */
    value = 0u;
    wr16(m, r->a[5] + 0x1C14u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1C64 cmpi.w #$3, $8(a0) */
    (void)alu(cc, rd16(m, r->a[0] + 0x8u), 0x3u, 16u, 1, 0);
    /* 0C1C6A bne.b $c1c70 */
    if (!(*cc & ZERO))
        goto L_0C1C70;
    /* 0C1C6C st.b $1bc2(a5) */
    wr8(m, r->a[5] + 0x1BC2u, (0xFFu));
L_0C1C70:
    /* 0C1C70 move.w -$6104(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x6104u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1C74 lea.l $c1cf0(pc), a1 */
    r->a[1] = 0xC1CF0u;
    /* 0C1C78 tst.l (a1, d0.w * 4) */
    *cc = logic_cc(*cc, rd32(m, r->a[1] + ((int16_t)r->d[0] * 4)), 32u);
    /* 0C1C7C beq.b $c1c9c */
    if ((*cc & ZERO))
        goto L_0C1C9C;
    /* 0C1C7E movea.l (a1, d0.w * 4), a1 */
    r->a[1] = rd32(m, r->a[1] + ((int16_t)r->d[0] * 4));
    /* 0C1C82 bra.b $c1c98 */
    goto L_0C1C98;
L_0C1C84:
    /* 0C1C84 cmp.w $1c02(a5), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[5] + 0x1C02u), 16u, 1, 0);
    /* 0C1C88 bne.b $c1c98 */
    if (!(*cc & ZERO))
        goto L_0C1C98;
    /* 0C1C8A clr.w d0 */
    r->d[0] = set_word(r->d[0], 0u);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1C8C cmp.l $1bac(a5), d0 */
    (void)alu(cc, r->d[0], rd32(m, r->a[5] + 0x1BACu), 32u, 1, 0);
    /* 0C1C90 blt.b $c1c98 */
    if (signed_less(*cc))
        goto L_0C1C98;
    /* 0C1C92 bsr.w $c1d48 */
    push_long(m, r, 0xC1C96u);
    if (rom_0C1D48(m, r, cc) < 0)
        return -1;
    /* 0C1C96 bra.b $c1c9c */
    goto L_0C1C9C;
L_0C1C98:
    /* 0C1C98 move.l (a1)+, d0 */
    value = rd32(m, r->a[1]);
    r->a[1] += 4u;
    r->d[0] = value;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C1C9A bge.b $c1c84 */
    if (!signed_less(*cc))
        goto L_0C1C84;
L_0C1C9C:
    /* 0C1C9C cmpi.w #$3, $8(a0) */
    (void)alu(cc, rd16(m, r->a[0] + 0x8u), 0x3u, 16u, 1, 0);
    /* 0C1CA2 beq.b $c1c4c */
    if ((*cc & ZERO))
        goto L_0C1C4C;
    /* 0C1CA4 move.l a0, $3e(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x3Eu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1CA8 clr.l $42(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1CAC clr.w $46(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1CB0 clr.w $48(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x48u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1CB4 clr.w $4a(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x4Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1CB8 clr.l $c2(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC2u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1CBC clr.l $c6(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC6u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1CC0 tst.w $4(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x4u), 16u);
    /* 0C1CC4 bne.b $c1cda */
    if (!(*cc & ZERO))
        goto L_0C1CDA;
    /* 0C1CC6 jsr $c76ea.l */
    push_long(m, r, 0xC1CCCu);
    if (rom_0C76EA(m, r, cc) < 0)
        return -1;
    /* 0C1CCC beq.b $c1cd8 */
    if ((*cc & ZERO))
        goto L_0C1CD8;
    /* 0C1CCE move.w #$72, $2(a0) */
    value = 0x72u;
    wr16(m, r->a[0] + 0x2u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1CD4 move.w #$1, (a0) */
    value = 0x1u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
L_0C1CD8:
    /* 0C1CD8 bra.b $c1cec */
    goto L_0C1CEC;
L_0C1CDA:
    /* 0C1CDA jsr $c76ea.l */
    push_long(m, r, 0xC1CE0u);
    if (rom_0C76EA(m, r, cc) < 0)
        return -1;
    /* 0C1CE0 beq.b $c1cec */
    if ((*cc & ZERO))
        goto L_0C1CEC;
    /* 0C1CE2 move.w #$c8, $2(a0) */
    value = 0xC8u;
    wr16(m, r->a[0] + 0x2u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1CE8 move.w #$1, (a0) */
    value = 0x1u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
L_0C1CEC:
    /* 0C1CEC moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C1CEE rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C1D48(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C1D48 sub.l $1bac(a5), d0 */
    r->d[0] = alu(cc, r->d[0], rd32(m, r->a[5] + 0x1BACu), 32u, 1, 1);
    /* 0C1D4C move.l d0, d1 */
    r->d[1] = r->d[0];
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C1D4E andi.l #$1ffff, d1 */
    r->d[1] = r->d[1] & 0x1FFFFu;
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C1D54 move.l d1, $1bb0(a5) */
    value = r->d[1];
    wr32(m, r->a[5] + 0x1BB0u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1D58 andi.l #$fffe0000, d0 */
    r->d[0] = r->d[0] & 0xFFFE0000u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C1D5E move.l d0, $1bdc(a5) */
    value = r->d[0];
    wr32(m, r->a[5] + 0x1BDCu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1D62 move.l #$20000, $1be0(a5) */
    value = 0x20000u;
    wr32(m, r->a[5] + 0x1BE0u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1D6A rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C1E20(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 0C1E20 move.w $6a(a4), $a8(a4) */
    value = rd16(m, r->a[4] + 0x6Au);
    wr16(m, r->a[4] + 0xA8u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1E26 move.l $9c(a4), $aa(a4) */
    value = rd32(m, r->a[4] + 0x9Cu);
    wr32(m, r->a[4] + 0xAAu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1E2C move.w $4e(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x4Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1E30 movea.l $c1e14(pc, d0.w), a1 */
    r->a[1] = rd32(m, 0xC1E32u + ((int16_t)r->d[0] * 4) - 0x1Eu);
    /* 0C1E34 tst.w $828(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x828u), 16u);
    /* 0C1E38 beq.b $c1e62 */
    if ((*cc & ZERO))
        goto L_0C1E62;
    /* 0C1E3A subq.w #$1, $c6(a4) */
    wr16(m, r->a[4] + 0xC6u, alu(cc, rd16(m, r->a[4] + 0xC6u), 0x1u, 16u, 1, 1));
    /* 0C1E3E subq.w #$1, $a4(a4) */
    wr16(m, r->a[4] + 0xA4u, alu(cc, rd16(m, r->a[4] + 0xA4u), 0x1u, 16u, 1, 1));
    /* 0C1E42 move.w #$ffff, $86(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x86u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1E48 lea.l $20(a1), a1 */
    r->a[1] = r->a[1] + 0x20u;
    /* 0C1E4C tst.b $827(a4) */
    *cc = logic_cc(*cc, rd8(m, r->a[4] + 0x827u), 8u);
    /* 0C1E50 smi.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C1E52 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1E54 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[0], 16u, 0, 1));
    /* 0C1E56 addq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 0, 1));
    /* 0C1E58 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C1E5A clr.w d0 */
    r->d[0] = set_word(r->d[0], 0u);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1E5C add.l d0, $c2(a4) */
    wr32(m, r->a[4] + 0xC2u, alu(cc, rd32(m, r->a[4] + 0xC2u), r->d[0], 32u, 0, 1));
    /* 0C1E60 bra.b $c1e8e */
    goto L_0C1E8E;
L_0C1E62:
    /* 0C1E62 move.w $82(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x82u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1E66 muls.w #$10, d0 */
    r->d[0] = (int16_t)r->d[0] * (int32_t)(int16_t)(0x10u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C1E6A movea.l ([$72, a4]), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x72u));
    /* 0C1E70 adda.w d0, a0 */
    r->a[0] += (int32_t)(int16_t)(r->d[0]);
    /* 0C1E72 move.l $c(a0), d0 */
    r->d[0] = rd32(m, r->a[0] + 0xCu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C1E76 andi.l #$180, d0 */
    r->d[0] = r->d[0] & 0x180u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C1E7C beq.b $c1e8e */
    if ((*cc & ZERO))
        goto L_0C1E8E;
    /* 0C1E7E lea.l $10(a1), a1 */
    r->a[1] = r->a[1] + 0x10u;
    /* 0C1E82 andi.l #$100, d0 */
    r->d[0] = r->d[0] & 0x100u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C1E88 beq.b $c1e8e */
    if ((*cc & ZERO))
        goto L_0C1E8E;
    /* 0C1E8A lea.l $10(a1), a1 */
    r->a[1] = r->a[1] + 0x10u;
L_0C1E8E:
    /* 0C1E8E tst.b $827(a4) */
    *cc = logic_cc(*cc, rd8(m, r->a[4] + 0x827u), 8u);
    /* 0C1E92 spl.b d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C1E94 smi.b d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((((*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C1E96 ext.w d3 */
    r->d[3] = set_word(r->d[3], (int32_t)(int8_t)(r->d[3]));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C1E98 add.w d3, d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], r->d[3], 16u, 0, 1));
    /* 0C1E9A addq.w #$1, d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], 0x1u, 16u, 0, 1));
    /* 0C1E9C swap d3 */
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    *cc = logic_cc(*cc, r->d[3], 32u);
    /* 0C1E9E clr.w d3 */
    r->d[3] = set_word(r->d[3], 0u);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C1EA0 add.l d3, $c2(a4) */
    wr32(m, r->a[4] + 0xC2u, alu(cc, rd32(m, r->a[4] + 0xC2u), r->d[3], 32u, 0, 1));
    /* 0C1EA4 ext.w d2 */
    r->d[2] = set_word(r->d[2], (int32_t)(int8_t)(r->d[2]));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C1EA6 move.w $6a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x6Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1EAA move.w $7c(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x7Cu));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1EAE eor.w d1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] ^ r->d[1]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1EB0 move.w d0, $6a(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x6Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1EB4 beq.b $c1eb8 */
    if ((*cc & ZERO))
        goto L_0C1EB8;
    /* 0C1EB6 not.w d2 */
    r->d[2] = set_word(r->d[2], ~r->d[2]);
    *cc = logic_cc(*cc, r->d[2], 16u);
L_0C1EB8:
    /* 0C1EB8 clr.w $7c(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x7Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1EBC tst.b $826(a4) */
    *cc = logic_cc(*cc, rd8(m, r->a[4] + 0x826u), 8u);
    /* 0C1EC0 smi.b d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((((*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C1EC2 ext.w d1 */
    r->d[1] = set_word(r->d[1], (int32_t)(int8_t)(r->d[1]));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1EC4 andi.w #$8, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] & 0x8u);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1EC8 andi.w #$4, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] & 0x4u);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C1ECC add.w d1, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], r->d[1], 16u, 0, 1));
    /* 0C1ECE tst.l $52(a4) */
    *cc = logic_cc(*cc, rd32(m, r->a[4] + 0x52u), 32u);
    /* 0C1ED2 bgt.b $c1ed8 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C1ED8;
    /* 0C1ED4 lea.l $30(a1), a1 */
    r->a[1] = r->a[1] + 0x30u;
L_0C1ED8:
    /* 0C1ED8 lea.l ([a1, d2.w]), a0 */
    r->a[0] = rd32(m, r->a[1] + (int16_t)r->d[2]);
    /* 0C1EDC move.l a0, $72(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x72u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1EE0 move.l $8(a0), $76(a4) */
    value = rd32(m, r->a[0] + 0x8u);
    wr32(m, r->a[4] + 0x76u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1EE6 clr.w $82(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x82u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1EEA clr.w $7a(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x7Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1EEE movea.l (a0), a0 */
    r->a[0] = rd32(m, r->a[0]);
    /* 0C1EF0 move.l a0, $ae(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0xAEu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1EF4 move.w $b2(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xB2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1EF8 lsl.w #$2, d1 */
    r->d[1] = set_word(r->d[1], shift(cc, r->d[1], 0x2u, 16u, SHIFT_LSL));
    /* 0C1EFA movea.l (a0, d1.w), a0 */
    r->a[0] = rd32(m, r->a[0] + (int16_t)r->d[1]);
    /* 0C1EFE move.l a0, $9c(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x9Cu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1F02 bftst $20(a0){10:1} */
    address = r->a[0] + 0x20u;
    value = memory_field(m, address, (int32_t)10u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0C1F08 sne.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C1F0A andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1u);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1F0E or.w d0, $7c(a4) */
    value = rd16(m, r->a[4] + 0x7Cu) | r->d[0];
    wr16(m, r->a[4] + 0x7Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1F12 move.w $4(a0), $84(a4) */
    value = rd16(m, r->a[0] + 0x4u);
    wr16(m, r->a[4] + 0x84u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1F18 move.w #$ffff, $80(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x80u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1F1E move.w #$ffff, $7e(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x7Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1F24 clr.w $834(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x834u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1F28 bsr.w $bfa96 */
    push_long(m, r, 0xC1F2Cu);
    if (rom_0BFA96(m, r, cc) < 0)
        return -1;
    /* 0C1F2C bsr.w $c019e */
    push_long(m, r, 0xC1F30u);
    if (rom_0C019E(m, r, cc) < 0)
        return -1;
    /* 0C1F30 bsr.w $c04a2 */
    push_long(m, r, 0xC1F34u);
    if (rom_0C04A2(m, r, cc) < 0)
        return -1;
    /* 0C1F34 clr.w $828(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x828u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1F38 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C205A(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C205A clr.w $814(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x814u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C205E bra.w $c2080 */
    goto L_0C2080;
L_0C2080:
    /* 0C2080 move.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xA0u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C2084 move.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0xA4u));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2088 move.l $e6(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xE6u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C208C move.l $ea(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xEAu);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C2090 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
    /* 0C2092 add.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 0, 1));
    /* 0C2094 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2096 swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C2098 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
    /* 0C209A add.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 0, 1));
    /* 0C209C swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C209E swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C20A0 move.l d0, $816(a4) */
    value = r->d[0];
    wr32(m, r->a[4] + 0x816u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C20A4 move.l d1, $81a(a4) */
    value = r->d[1];
    wr32(m, r->a[4] + 0x81Au, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C20A8 move.l $ee(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xEEu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C20AC move.l $f2(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xF2u);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C20B0 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
    /* 0C20B2 add.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 0, 1));
    /* 0C20B4 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C20B6 swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C20B8 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
    /* 0C20BA add.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 0, 1));
    /* 0C20BC swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C20BE swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C20C0 move.l d0, $81e(a4) */
    value = r->d[0];
    wr32(m, r->a[4] + 0x81Eu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C20C4 move.l d1, $822(a4) */
    value = r->d[1];
    wr32(m, r->a[4] + 0x822u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C20C8 clr.w $826(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x826u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C20CC clr.l $5a(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x5Au, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C20D0 clr.b $828(a4) */
    value = 0u;
    wr8(m, r->a[4] + 0x828u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 0C20D4 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2062(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;
    goto L_0C2062;

L_0C205A:
    /* 0C205A clr.w $814(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x814u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C205E bra.w $c2080 */
    goto L_0C2080;
L_0C2062:
    /* 0C2062 tst.w $82a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x82Au), 16u);
    /* 0C2066 bpl.b $c205a */
    if (!(*cc & NEGATIVE))
        goto L_0C205A;
    /* 0C2068 tst.w $80(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x80u), 16u);
    /* 0C206C beq.b $c2080 */
    if ((*cc & ZERO))
        goto L_0C2080;
    /* 0C206E bftst ([$9c, a4], $20){13:1} */
    address = rd32(m, r->a[4] + 0x9Cu) + 0x20u;
    value = memory_field(m, address, (int32_t)13u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0C2078 seq.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C207A ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C207C move.w d0, $814(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x814u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C2080:
    /* 0C2080 move.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xA0u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C2084 move.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0xA4u));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2088 move.l $e6(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xE6u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C208C move.l $ea(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xEAu);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C2090 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
    /* 0C2092 add.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 0, 1));
    /* 0C2094 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2096 swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C2098 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
    /* 0C209A add.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 0, 1));
    /* 0C209C swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C209E swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C20A0 move.l d0, $816(a4) */
    value = r->d[0];
    wr32(m, r->a[4] + 0x816u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C20A4 move.l d1, $81a(a4) */
    value = r->d[1];
    wr32(m, r->a[4] + 0x81Au, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C20A8 move.l $ee(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xEEu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C20AC move.l $f2(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xF2u);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C20B0 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
    /* 0C20B2 add.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 0, 1));
    /* 0C20B4 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C20B6 swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C20B8 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
    /* 0C20BA add.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 0, 1));
    /* 0C20BC swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C20BE swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C20C0 move.l d0, $81e(a4) */
    value = r->d[0];
    wr32(m, r->a[4] + 0x81Eu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C20C4 move.l d1, $822(a4) */
    value = r->d[1];
    wr32(m, r->a[4] + 0x822u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C20C8 clr.w $826(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x826u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C20CC clr.l $5a(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x5Au, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C20D0 clr.b $828(a4) */
    value = 0u;
    wr8(m, r->a[4] + 0x828u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 0C20D4 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C20D6(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C20D6 tst.l $9c(a4) */
    *cc = logic_cc(*cc, rd32(m, r->a[4] + 0x9Cu), 32u);
    /* 0C20DA beq.w $c216a */
    if ((*cc & ZERO))
        goto L_0C216A;
    /* 0C20DE tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C20E2 bmi.w $c216a */
    if ((*cc & NEGATIVE))
        goto L_0C216A;
    /* 0C20E6 tst.l $42(a4) */
    *cc = logic_cc(*cc, rd32(m, r->a[4] + 0x42u), 32u);
    /* 0C20EA ble.b $c216a */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C216A;
    /* 0C20EC tst.w $46(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x46u), 16u);
    /* 0C20F0 bne.b $c216a */
    if (!(*cc & ZERO))
        goto L_0C216A;
    /* 0C20F2 move.w $e2(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C20F6 add.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C20FA move.w $66(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x66u));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C20FE move.l ([$ae, a4], $c), d0 */
    r->d[0] = rd32(m, rd32(m, r->a[4] + 0xAEu) + 0xCu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2106 andi.l #$2000, d0 */
    r->d[0] = r->d[0] & 0x2000u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C210C beq.b $c211a */
    if ((*cc & ZERO))
        goto L_0C211A;
    /* 0C210E tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C2112 bne.b $c2118 */
    if (!(*cc & ZERO))
        goto L_0C2118;
    /* 0C2114 subq.w #$6, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], 0x6u, 16u, 1, 1));
    /* 0C2116 bra.b $c211a */
    goto L_0C211A;
L_0C2118:
    /* 0C2118 addq.w #$6, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], 0x6u, 16u, 0, 1));
L_0C211A:
    /* 0C211A move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C211C move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C211E addq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 0, 1));
    /* 0C2120 jsr $bd8ce.l */
    push_long(m, r, 0xC2126u);
    if (Ea_0BD8CE(m, r) < 0)
        return -1;
    /* 0C2126 move.w $ea(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xEAu));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C212A add.w $a4(a4), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C212E subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
    /* 0C2130 cmp.w d0, d1 */
    (void)alu(cc, r->d[1], r->d[0], 16u, 1, 0);
    /* 0C2132 bgt.b $c216a */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C216A;
    /* 0C2134 sub.w d0, d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], r->d[0], 16u, 1, 1));
    /* 0C2136 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[0]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2138 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C213A jsr $bd546.l */
    push_long(m, r, 0xC2140u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C2140 bpl.b $c216a */
    if (!(*cc & NEGATIVE))
        goto L_0C216A;
    /* 0C2142 move.w $f4(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xF4u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2146 add.w $a4(a4), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C214A move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C214C jsr $bd546.l */
    push_long(m, r, 0xC2152u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C2152 ble.b $c216a */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C216A;
    /* 0C2154 subq.w #$2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x2u, 16u, 1, 1));
    /* 0C2156 bne.b $c216a */
    if (!(*cc & ZERO))
        goto L_0C216A;
    /* 0C2158 tst.w $4(a0) */
    *cc = logic_cc(*cc, rd16(m, r->a[0] + 0x4u), 16u);
    /* 0C215C beq.b $c216a */
    if ((*cc & ZERO))
        goto L_0C216A;
    /* 0C215E tst.w $1e(a0) */
    *cc = logic_cc(*cc, rd16(m, r->a[0] + 0x1Eu), 16u);
    /* 0C2162 bge.b $c216a */
    if (!signed_less(*cc))
        goto L_0C216A;
    /* 0C2164 neg.w d3 */
    r->d[3] = set_word(r->d[3], alu(cc, 0u, r->d[3], 16u, 1, 1));
    /* 0C2166 moveq #$ff, d2 */
    r->d[2] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C2168 rts */
    r->a[7] += 4u;
    return 0;
L_0C216A:
    /* 0C216A moveq #$0, d2 */
    r->d[2] = 0x0u;
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C216C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C216E(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C216E tst.l $9c(a4) */
    *cc = logic_cc(*cc, rd32(m, r->a[4] + 0x9Cu), 32u);
    /* 0C2172 beq.w $c21e8 */
    if ((*cc & ZERO))
        goto L_0C21E8;
    /* 0C2176 tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C217A bmi.w $c21e8 */
    if ((*cc & NEGATIVE))
        goto L_0C21E8;
    /* 0C217E tst.l $42(a4) */
    *cc = logic_cc(*cc, rd32(m, r->a[4] + 0x42u), 32u);
    /* 0C2182 bgt.w $c21e8 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C21E8;
    /* 0C2186 move.w $e2(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C218A add.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C218E move.w $66(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x66u));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2192 move.l ([$ae, a4], $c), d0 */
    r->d[0] = rd32(m, rd32(m, r->a[4] + 0xAEu) + 0xCu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C219A andi.l #$2000, d0 */
    r->d[0] = r->d[0] & 0x2000u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C21A0 beq.b $c21ae */
    if ((*cc & ZERO))
        goto L_0C21AE;
    /* 0C21A2 tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C21A6 bne.b $c21ac */
    if (!(*cc & ZERO))
        goto L_0C21AC;
    /* 0C21A8 subq.w #$6, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], 0x6u, 16u, 1, 1));
    /* 0C21AA bra.b $c21ae */
    goto L_0C21AE;
L_0C21AC:
    /* 0C21AC addq.w #$6, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], 0x6u, 16u, 0, 1));
L_0C21AE:
    /* 0C21AE move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C21B0 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C21B2 jsr $bd8ce.l */
    push_long(m, r, 0xC21B8u);
    if (Ea_0BD8CE(m, r) < 0)
        return -1;
    /* 0C21B8 move.w $ea(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xEAu));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C21BC add.w $a4(a4), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C21C0 cmp.w d0, d1 */
    (void)alu(cc, r->d[1], r->d[0], 16u, 1, 0);
    /* 0C21C2 bgt.b $c21e8 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C21E8;
    /* 0C21C4 sub.w d0, d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], r->d[0], 16u, 1, 1));
    /* 0C21C6 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[0]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C21C8 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C21CA jsr $bd546.l */
    push_long(m, r, 0xC21D0u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C21D0 ble.b $c21e8 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C21E8;
    /* 0C21D2 subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 1, 1));
    /* 0C21D4 bne.b $c21e8 */
    if (!(*cc & ZERO))
        goto L_0C21E8;
    /* 0C21D6 tst.w $4(a0) */
    *cc = logic_cc(*cc, rd16(m, r->a[0] + 0x4u), 16u);
    /* 0C21DA beq.b $c21e8 */
    if ((*cc & ZERO))
        goto L_0C21E8;
    /* 0C21DC tst.w $1e(a0) */
    *cc = logic_cc(*cc, rd16(m, r->a[0] + 0x1Eu), 16u);
    /* 0C21E0 ble.b $c21e8 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C21E8;
    /* 0C21E2 neg.w d3 */
    r->d[3] = set_word(r->d[3], alu(cc, 0u, r->d[3], 16u, 1, 1));
    /* 0C21E4 moveq #$ff, d2 */
    r->d[2] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C21E6 rts */
    r->a[7] += 4u;
    return 0;
L_0C21E8:
    /* 0C21E8 moveq #$0, d2 */
    r->d[2] = 0x0u;
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C21EA rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2204(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C2204 movem.l d0-d5/a0/a3, -(a7) */
    push_movem(m, r, 0x093Fu);
    /* 0C2208 move.w $4e(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x4Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C220C movea.l $c21f8(pc, d0.w), a0 */
    r->a[0] = rd32(m, 0xC220Eu + ((int16_t)r->d[0] * 4) - 0x16u);
    /* 0C2210 move.l a0, $72(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x72u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2214 bra.b $c2226 */
    goto L_0C2226;
L_0C2226:
    /* 0C2226 move.w $6a(a4), $a8(a4) */
    value = rd16(m, r->a[4] + 0x6Au);
    wr16(m, r->a[4] + 0xA8u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C222C move.l $9c(a4), $aa(a4) */
    value = rd32(m, r->a[4] + 0x9Cu);
    wr32(m, r->a[4] + 0xAAu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2232 clr.w $7c(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x7Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2236 move.w #$ffff, $80(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x80u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C223C move.l $8(a0), $76(a4) */
    value = rd32(m, r->a[0] + 0x8u);
    wr32(m, r->a[4] + 0x76u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2242 movea.l ([$72, a4]), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x72u));
    /* 0C2248 move.w #$ffff, $7e(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x7Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C224E clr.w $834(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x834u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2252 clr.w $7a(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x7Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2256 moveq #$0, d4 */
    r->d[4] = 0x0u;
    *cc = logic_cc(*cc, r->d[4], 32u);
    /* 0C2258 tst.w $2(a3) */
    *cc = logic_cc(*cc, rd16(m, r->a[3] + 0x2u), 16u);
    /* 0C225C bpl.b $c227e */
    if (!(*cc & NEGATIVE))
        goto L_0C227E;
    /* 0C225E move.l $42(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x42u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2262 cmp.l $42(a4), d0 */
    (void)alu(cc, r->d[0], rd32(m, r->a[4] + 0x42u), 32u, 1, 0);
    /* 0C2266 bne.b $c227e */
    if (!(*cc & ZERO))
        goto L_0C227E;
    /* 0C2268 move.l ([$ae, a3], $c), d0 */
    r->d[0] = rd32(m, rd32(m, r->a[3] + 0xAEu) + 0xCu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2270 andi.l #$4000, d0 */
    r->d[0] = r->d[0] & 0x4000u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2276 beq.b $c227e */
    if ((*cc & ZERO))
        goto L_0C227E;
    /* 0C2278 moveq #$ff, d4 */
    r->d[4] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[4], 32u);
    /* 0C227A move.w $82(a3), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[3] + 0x82u));
    *cc = logic_cc(*cc, r->d[3], 16u);
L_0C227E:
    /* 0C227E move.w d3, $82(a4) */
    value = r->d[3];
    wr16(m, r->a[4] + 0x82u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2282 muls.w #$10, d3 */
    r->d[3] = (int16_t)r->d[3] * (int32_t)(int16_t)(0x10u);
    *cc = logic_cc(*cc, r->d[3], 32u);
    /* 0C2286 adda.w d3, a0 */
    r->a[0] += (int32_t)(int16_t)(r->d[3]);
    /* 0C2288 move.l a0, $ae(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0xAEu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C228C movea.l (a0), a0 */
    r->a[0] = rd32(m, r->a[0]);
    /* 0C228E move.l a0, $9c(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x9Cu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2292 move.w $4(a0), $84(a4) */
    value = rd16(m, r->a[0] + 0x4u);
    wr16(m, r->a[4] + 0x84u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2298 tst.w d4 */
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0C229A beq.b $c22b0 */
    if ((*cc & ZERO))
        goto L_0C22B0;
    /* 0C229C move.w $84(a3), $84(a4) */
    value = rd16(m, r->a[3] + 0x84u);
    wr16(m, r->a[4] + 0x84u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22A2 move.w $4(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x4u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C22A6 cmp.w $97e(a5), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[5] + 0x97Eu), 16u, 1, 0);
    /* 0C22AA beq.b $c22b0 */
    if ((*cc & ZERO))
        goto L_0C22B0;
    /* 0C22AC addq.w #$1, $84(a4) */
    wr16(m, r->a[4] + 0x84u, alu(cc, rd16(m, r->a[4] + 0x84u), 0x1u, 16u, 0, 1));
L_0C22B0:
    /* 0C22B0 clr.w $7c(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x7Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22B4 moveq #$4, d4 */
    r->d[4] = 0x4u;
    *cc = logic_cc(*cc, r->d[4], 32u);
    /* 0C22B6 move.w $a8(a4), -(a7) */
    value = rd16(m, r->a[4] + 0xA8u);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22BA move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22BC move.l $aa(a4), -(a7) */
    value = rd32(m, r->a[4] + 0xAAu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C22C0 jsr $bfa46.l */
    push_long(m, r, 0xC22C6u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C22C6 move.w (a7)+, d0 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[0] = set_word(r->d[0], value);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C22C8 move.w (a7)+, d1 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[1] = set_word(r->d[1], value);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C22CA addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C22CC move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22D0 move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22D2 move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C22D6 jsr $bfa46.l */
    push_long(m, r, 0xC22DCu);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C22DC move.w (a7)+, d2 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C22DE move.w (a7)+, d3 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], value);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C22E0 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C22E2 sub.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 1, 1));
    /* 0C22E4 add.w d0, $a0(a4) */
    wr16(m, r->a[4] + 0xA0u, alu(cc, rd16(m, r->a[4] + 0xA0u), r->d[0], 16u, 0, 1));
    /* 0C22E8 moveq #$2, d4 */
    r->d[4] = 0x2u;
    *cc = logic_cc(*cc, r->d[4], 32u);
    /* 0C22EA move.w $f4(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xF4u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C22EE move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22F2 move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22F4 move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C22F8 jsr $bfa46.l */
    push_long(m, r, 0xC22FEu);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C22FE move.w (a7)+, d2 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C2300 move.w (a7)+, d3 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], value);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2302 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C2304 sub.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 1, 1));
    /* 0C2306 add.w d1, $a4(a4) */
    wr16(m, r->a[4] + 0xA4u, alu(cc, rd16(m, r->a[4] + 0xA4u), r->d[1], 16u, 0, 1));
    /* 0C230A bsr.w $bfa96 */
    push_long(m, r, 0xC230Eu);
    if (rom_0BFA96(m, r, cc) < 0)
        return -1;
    /* 0C230E bsr.w $c019e */
    push_long(m, r, 0xC2312u);
    if (rom_0C019E(m, r, cc) < 0)
        return -1;
    /* 0C2312 bsr.w $c04a2 */
    push_long(m, r, 0xC2316u);
    if (rom_0C04A2(m, r, cc) < 0)
        return -1;
    /* 0C2316 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2318 movem.l (a7)+, d0-d5/a0/a3 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[3] = rd32(m, r->a[7] + 28u);
    r->a[7] += 32u;
    /* 0C231C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2216(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C2216 movem.l d0-d5/a0/a3, -(a7) */
    push_movem(m, r, 0x093Fu);
    /* 0C221A move.w $4e(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x4Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C221E movea.l $c21ec(pc, d0.w), a0 */
    r->a[0] = rd32(m, 0xC2220u + ((int16_t)r->d[0] * 4) - 0x34u);
    /* 0C2222 move.l a0, $72(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x72u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2226 move.w $6a(a4), $a8(a4) */
    value = rd16(m, r->a[4] + 0x6Au);
    wr16(m, r->a[4] + 0xA8u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C222C move.l $9c(a4), $aa(a4) */
    value = rd32(m, r->a[4] + 0x9Cu);
    wr32(m, r->a[4] + 0xAAu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2232 clr.w $7c(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x7Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2236 move.w #$ffff, $80(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x80u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C223C move.l $8(a0), $76(a4) */
    value = rd32(m, r->a[0] + 0x8u);
    wr32(m, r->a[4] + 0x76u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2242 movea.l ([$72, a4]), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x72u));
    /* 0C2248 move.w #$ffff, $7e(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x7Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C224E clr.w $834(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x834u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2252 clr.w $7a(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x7Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2256 moveq #$0, d4 */
    r->d[4] = 0x0u;
    *cc = logic_cc(*cc, r->d[4], 32u);
    /* 0C2258 tst.w $2(a3) */
    *cc = logic_cc(*cc, rd16(m, r->a[3] + 0x2u), 16u);
    /* 0C225C bpl.b $c227e */
    if (!(*cc & NEGATIVE))
        goto L_0C227E;
    /* 0C225E move.l $42(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x42u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2262 cmp.l $42(a4), d0 */
    (void)alu(cc, r->d[0], rd32(m, r->a[4] + 0x42u), 32u, 1, 0);
    /* 0C2266 bne.b $c227e */
    if (!(*cc & ZERO))
        goto L_0C227E;
    /* 0C2268 move.l ([$ae, a3], $c), d0 */
    r->d[0] = rd32(m, rd32(m, r->a[3] + 0xAEu) + 0xCu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2270 andi.l #$4000, d0 */
    r->d[0] = r->d[0] & 0x4000u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2276 beq.b $c227e */
    if ((*cc & ZERO))
        goto L_0C227E;
    /* 0C2278 moveq #$ff, d4 */
    r->d[4] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[4], 32u);
    /* 0C227A move.w $82(a3), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[3] + 0x82u));
    *cc = logic_cc(*cc, r->d[3], 16u);
L_0C227E:
    /* 0C227E move.w d3, $82(a4) */
    value = r->d[3];
    wr16(m, r->a[4] + 0x82u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2282 muls.w #$10, d3 */
    r->d[3] = (int16_t)r->d[3] * (int32_t)(int16_t)(0x10u);
    *cc = logic_cc(*cc, r->d[3], 32u);
    /* 0C2286 adda.w d3, a0 */
    r->a[0] += (int32_t)(int16_t)(r->d[3]);
    /* 0C2288 move.l a0, $ae(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0xAEu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C228C movea.l (a0), a0 */
    r->a[0] = rd32(m, r->a[0]);
    /* 0C228E move.l a0, $9c(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x9Cu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2292 move.w $4(a0), $84(a4) */
    value = rd16(m, r->a[0] + 0x4u);
    wr16(m, r->a[4] + 0x84u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2298 tst.w d4 */
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0C229A beq.b $c22b0 */
    if ((*cc & ZERO))
        goto L_0C22B0;
    /* 0C229C move.w $84(a3), $84(a4) */
    value = rd16(m, r->a[3] + 0x84u);
    wr16(m, r->a[4] + 0x84u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22A2 move.w $4(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x4u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C22A6 cmp.w $97e(a5), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[5] + 0x97Eu), 16u, 1, 0);
    /* 0C22AA beq.b $c22b0 */
    if ((*cc & ZERO))
        goto L_0C22B0;
    /* 0C22AC addq.w #$1, $84(a4) */
    wr16(m, r->a[4] + 0x84u, alu(cc, rd16(m, r->a[4] + 0x84u), 0x1u, 16u, 0, 1));
L_0C22B0:
    /* 0C22B0 clr.w $7c(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x7Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22B4 moveq #$4, d4 */
    r->d[4] = 0x4u;
    *cc = logic_cc(*cc, r->d[4], 32u);
    /* 0C22B6 move.w $a8(a4), -(a7) */
    value = rd16(m, r->a[4] + 0xA8u);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22BA move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22BC move.l $aa(a4), -(a7) */
    value = rd32(m, r->a[4] + 0xAAu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C22C0 jsr $bfa46.l */
    push_long(m, r, 0xC22C6u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C22C6 move.w (a7)+, d0 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[0] = set_word(r->d[0], value);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C22C8 move.w (a7)+, d1 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[1] = set_word(r->d[1], value);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C22CA addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C22CC move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22D0 move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22D2 move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C22D6 jsr $bfa46.l */
    push_long(m, r, 0xC22DCu);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C22DC move.w (a7)+, d2 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C22DE move.w (a7)+, d3 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], value);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C22E0 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C22E2 sub.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 1, 1));
    /* 0C22E4 add.w d0, $a0(a4) */
    wr16(m, r->a[4] + 0xA0u, alu(cc, rd16(m, r->a[4] + 0xA0u), r->d[0], 16u, 0, 1));
    /* 0C22E8 moveq #$2, d4 */
    r->d[4] = 0x2u;
    *cc = logic_cc(*cc, r->d[4], 32u);
    /* 0C22EA move.w $f4(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xF4u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C22EE move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22F2 move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22F4 move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C22F8 jsr $bfa46.l */
    push_long(m, r, 0xC22FEu);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C22FE move.w (a7)+, d2 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C2300 move.w (a7)+, d3 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], value);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2302 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C2304 sub.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 1, 1));
    /* 0C2306 add.w d1, $a4(a4) */
    wr16(m, r->a[4] + 0xA4u, alu(cc, rd16(m, r->a[4] + 0xA4u), r->d[1], 16u, 0, 1));
    /* 0C230A bsr.w $bfa96 */
    push_long(m, r, 0xC230Eu);
    if (rom_0BFA96(m, r, cc) < 0)
        return -1;
    /* 0C230E bsr.w $c019e */
    push_long(m, r, 0xC2312u);
    if (rom_0C019E(m, r, cc) < 0)
        return -1;
    /* 0C2312 bsr.w $c04a2 */
    push_long(m, r, 0xC2316u);
    if (rom_0C04A2(m, r, cc) < 0)
        return -1;
    /* 0C2316 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2318 movem.l (a7)+, d0-d5/a0/a3 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[3] = rd32(m, r->a[7] + 28u);
    r->a[7] += 32u;
    /* 0C231C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C231E(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C231E tst.w $80(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x80u), 16u);
    /* 0C2322 beq.b $c238e */
    if ((*cc & ZERO))
        goto L_0C238E;
    /* 0C2324 move.w $e6(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xE6u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C2328 add.w $e8(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xE8u), 16u, 0, 1));
    /* 0C232C asr.w #$1, d2 */
    r->d[2] = set_word(r->d[2], shift(cc, r->d[2], 0x1u, 16u, SHIFT_ASR));
    /* 0C232E move.w $ea(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0xEAu));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2332 add.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C2336 add.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C233A move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C233C move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C233E jsr $bd546.l */
    push_long(m, r, 0xC2344u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C2344 ble.b $c234a */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C234A;
    /* 0C2346 subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 1, 1));
    /* 0C2348 beq.b $c2382 */
    if ((*cc & ZERO))
        goto L_0C2382;
L_0C234A:
    /* 0C234A move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C234C move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C234E addq.w #$6, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x6u, 16u, 0, 1));
    /* 0C2350 jsr $bd546.l */
    push_long(m, r, 0xC2356u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C2356 ble.b $c235c */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C235C;
    /* 0C2358 subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 1, 1));
    /* 0C235A beq.b $c2382 */
    if ((*cc & ZERO))
        goto L_0C2382;
L_0C235C:
    /* 0C235C move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C235E move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2360 subq.w #$4, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x4u, 16u, 1, 1));
    /* 0C2362 jsr $bd546.l */
    push_long(m, r, 0xC2368u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C2368 ble.b $c236e */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C236E;
    /* 0C236A subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 1, 1));
    /* 0C236C beq.b $c2382 */
    if ((*cc & ZERO))
        goto L_0C2382;
L_0C236E:
    /* 0C236E move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2370 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2372 addi.w #$c, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0xCu, 16u, 0, 1));
    /* 0C2376 jsr $bd546.l */
    push_long(m, r, 0xC237Cu);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C237C ble.b $c238e */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C238E;
    /* 0C237E subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 1, 1));
    /* 0C2380 bne.b $c238e */
    if (!(*cc & ZERO))
        goto L_0C238E;
L_0C2382:
    /* 0C2382 move.w $1e(a0), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x1Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2386 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C2388 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[0], 16u, 0, 1));
    /* 0C238A move.w d0, $22(a0) */
    value = r->d[0];
    wr16(m, r->a[0] + 0x22u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C238E:
    /* 0C238E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2390(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C2390 tst.w $80(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x80u), 16u);
    /* 0C2394 beq.b $c2404 */
    if ((*cc & ZERO))
        goto L_0C2404;
    /* 0C2396 move.w $e6(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xE6u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C239A add.w $e8(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xE8u), 16u, 0, 1));
    /* 0C239E asr.w #$1, d2 */
    r->d[2] = set_word(r->d[2], shift(cc, r->d[2], 0x1u, 16u, SHIFT_ASR));
    /* 0C23A0 move.w $f4(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0xF4u));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C23A4 add.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C23A8 add.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C23AC move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C23AE move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C23B0 jsr $bd546.l */
    push_long(m, r, 0xC23B6u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C23B6 ble.b $c23bc */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C23BC;
    /* 0C23B8 subq.w #$2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x2u, 16u, 1, 1));
    /* 0C23BA beq.b $c23f4 */
    if ((*cc & ZERO))
        goto L_0C23F4;
L_0C23BC:
    /* 0C23BC move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C23BE move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C23C0 addq.w #$6, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x6u, 16u, 0, 1));
    /* 0C23C2 jsr $bd546.l */
    push_long(m, r, 0xC23C8u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C23C8 ble.b $c23ce */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C23CE;
    /* 0C23CA subq.w #$2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x2u, 16u, 1, 1));
    /* 0C23CC beq.b $c23f4 */
    if ((*cc & ZERO))
        goto L_0C23F4;
L_0C23CE:
    /* 0C23CE move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C23D0 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C23D2 subq.w #$4, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x4u, 16u, 1, 1));
    /* 0C23D4 jsr $bd546.l */
    push_long(m, r, 0xC23DAu);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C23DA ble.b $c23e0 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C23E0;
    /* 0C23DC subq.w #$2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x2u, 16u, 1, 1));
    /* 0C23DE beq.b $c23f4 */
    if ((*cc & ZERO))
        goto L_0C23F4;
L_0C23E0:
    /* 0C23E0 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C23E2 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C23E4 addi.w #$c, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0xCu, 16u, 0, 1));
    /* 0C23E8 jsr $bd546.l */
    push_long(m, r, 0xC23EEu);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C23EE ble.b $c2404 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C2404;
    /* 0C23F0 subq.w #$2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x2u, 16u, 1, 1));
    /* 0C23F2 bne.b $c2404 */
    if (!(*cc & ZERO))
        goto L_0C2404;
L_0C23F4:
    /* 0C23F4 move.l a0, $42(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C23F8 move.w $1e(a0), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x1Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C23FC neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C23FE add.w d0, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[0], 16u, 0, 1));
    /* 0C2400 move.w d0, $22(a0) */
    value = r->d[0];
    wr16(m, r->a[0] + 0x22u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C2404:
    /* 0C2404 move.l $42(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x42u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2408 ble.b $c2414 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C2414;
    /* 0C240A move.w $1a(d0.l), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x1Au + r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2410 move.w d0, $4a(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x4Au, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C2414:
    /* 0C2414 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2416(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 0C2416 bsr.w $c25a6 */
    push_long(m, r, 0xC241Au);
    if (Ea_0C25A6(m, r) < 0)
        return -1;
    /* 0C241A clr.w $846(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x846u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C241E tst.w $70(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x70u), 16u);
    /* 0C2422 bmi.b $c2428 */
    if ((*cc & NEGATIVE))
        goto L_0C2428;
    /* 0C2424 subq.w #$1, $70(a4) */
    wr16(m, r->a[4] + 0x70u, alu(cc, rd16(m, r->a[4] + 0x70u), 0x1u, 16u, 1, 1));
L_0C2428:
    /* 0C2428 tst.w $80(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x80u), 16u);
    /* 0C242C beq.w $c24cc */
    if ((*cc & ZERO))
        goto L_0C24CC;
    /* 0C2430 bftst ([$9c, a4], $20){9:1} */
    address = rd32(m, r->a[4] + 0x9Cu) + 0x20u;
    value = memory_field(m, address, (int32_t)9u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0C243A beq.w $c24cc */
    if ((*cc & ZERO))
        goto L_0C24CC;
    /* 0C243E tst.w ([$9c, a4], $2e) */
    *cc = logic_cc(*cc, rd16(m, rd32(m, r->a[4] + 0x9Cu) + 0x2Eu), 16u);
    /* 0C2446 bpl.b $c2462 */
    if (!(*cc & NEGATIVE))
        goto L_0C2462;
    /* 0C2448 tst.w $70(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x70u), 16u);
    /* 0C244C bmi.w $c24cc */
    if ((*cc & NEGATIVE))
        goto L_0C24CC;
    /* 0C2450 move.w $ba(a4), $82c(a4) */
    value = rd16(m, r->a[4] + 0xBAu);
    wr16(m, r->a[4] + 0x82Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2456 move.w $be(a4), $82e(a4) */
    value = rd16(m, r->a[4] + 0xBEu);
    wr16(m, r->a[4] + 0x82Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C245C move.w #$ffff, $70(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x70u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C2462:
    /* 0C2462 movea.l ([$9c, a4], $2a), a1 */
    r->a[1] = rd32(m, rd32(m, r->a[4] + 0x9Cu) + 0x2Au);
    /* 0C246A move.w (a1)+, d1 */
    value = rd16(m, r->a[1]);
    r->a[1] += 2u;
    r->d[1] = set_word(r->d[1], value);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C246C beq.b $c2484 */
    if ((*cc & ZERO))
        goto L_0C2484;
    /* 0C246E move.w -$785e(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x785Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2472 rol.w #$8, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x8u, 16u, SHIFT_ROL));
    /* 0C2474 mulu.w d1, d0 */
    r->d[0] = (uint16_t)r->d[0] * (uint32_t)(uint16_t)(r->d[1]);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2476 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2478 lsl.w #$3, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x3u, 16u, SHIFT_LSL));
    /* 0C247A tst.l (a1, d0.w) */
    *cc = logic_cc(*cc, rd32(m, r->a[1] + (int16_t)r->d[0]), 32u);
    /* 0C247E ble.w $c24cc */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C24CC;
    /* 0C2482 adda.w d0, a1 */
    r->a[1] += (int32_t)(int16_t)(r->d[0]);
L_0C2484:
    /* 0C2484 move.w $4(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x4u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2488 movea.l (a1, d0.w * 4), a1 */
    r->a[1] = rd32(m, r->a[1] + ((int16_t)r->d[0] * 4));
    /* 0C248C move.w $82e(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x82Eu));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2490 move.w $82c(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x82Cu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2494 jsr $bde8c.l */
    push_long(m, r, 0xC249Au);
    if (rom_0BDE8C(m, r, cc) < 0)
        return -1;
    /* 0C249A move.w (a1, d0.w * 2), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[1] + ((int16_t)r->d[0] * 2)));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C249E move.w $82c(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x82Cu));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C24A2 sub.w $1bc8(a5), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[5] + 0x1BC8u), 16u, 1, 1));
    /* 0C24A6 subi.w #$a0, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], 0xA0u, 16u, 1, 1));
    /* 0C24AA asr.w #$1, d2 */
    r->d[2] = set_word(r->d[2], shift(cc, r->d[2], 0x1u, 16u, SHIFT_ASR));
    /* 0C24AC move.w d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C24AE jsr $2f3a.l */
    push_long(m, r, 0xC24B4u);
    if (rom_002F3A(m, r, cc) < 0)
        return -1;
    /* 0C24B4 addq.l #$2, a7 */
    r->a[7] += 0x2u;
    /* 0C24B6 tst.w ([$9c, a4], $30) */
    *cc = logic_cc(*cc, rd16(m, rd32(m, r->a[4] + 0x9Cu) + 0x30u), 16u);
    /* 0C24BE bpl.b $c24cc */
    if (!(*cc & NEGATIVE))
        goto L_0C24CC;
    /* 0C24C0 move.w d2, -(a7) */
    value = r->d[2];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C24C2 move.w d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C24C4 jsr $34a0.l */
    push_long(m, r, 0xC24CAu);
    if (rom_0034A0(m, r, cc) < 0)
        return -1;
    /* 0C24CA addq.l #$4, a7 */
    r->a[7] += 0x4u;
L_0C24CC:
    /* 0C24CC move.w $80(a4), $830(a4) */
    value = rd16(m, r->a[4] + 0x80u);
    wr16(m, r->a[4] + 0x830u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C24D2 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2706(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C2706 movea.l ([$72, a4]), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x72u));
    /* 0C270C move.l $c(a0), d0 */
    r->d[0] = rd32(m, r->a[0] + 0xCu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2710 andi.l #$1000, d0 */
    r->d[0] = r->d[0] & 0x1000u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2716 beq.b $c272a */
    if ((*cc & ZERO))
        goto L_0C272A;
    /* 0C2718 movem.l d1-d3/a0-a1/a4, -(a7) */
    push_movem(m, r, 0x130Eu);
    /* 0C271C move.l a4, -(a7) */
    value = r->a[4];
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C271E jsr $14fd52.l */
    push_long(m, r, 0xC2724u);
    if (rom_14FD52(m, r, cc) < 0)
        return -1;
    /* 0C2724 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C2726 movem.l (a7)+, d1-d3/a0-a1/a4 */
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[4] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
L_0C272A:
    /* 0C272A rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2734(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C2734 jsr $c2a16.l */
    push_long(m, r, 0xC273Au);
    if (rom_0C2A16(m, r, cc) < 0)
        return -1;
    /* 0C273A bne.b $c274c */
    if (!(*cc & ZERO))
        goto L_0C274C;
    /* 0C273C jsr $c29ae.l */
    push_long(m, r, 0xC2742u);
    if (rom_0C29AE(m, r, cc) < 0)
        return -1;
    /* 0C2742 beq.b $c274c */
    if ((*cc & ZERO))
        goto L_0C274C;
    /* 0C2744 jsr $c2776.l */
    push_long(m, r, 0xC274Au);
    if (rom_0C2776(m, r, cc) < 0)
        return -1;
    /* 0C274A rts */
    r->a[7] += 4u;
    return 0;
L_0C274C:
    /* 0C274C moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C274E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C273C(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C273C jsr $c29ae.l */
    push_long(m, r, 0xC2742u);
    if (rom_0C29AE(m, r, cc) < 0)
        return -1;
    /* 0C2742 beq.b $c274c */
    if ((*cc & ZERO))
        goto L_0C274C;
    /* 0C2744 jsr $c2776.l */
    push_long(m, r, 0xC274Au);
    if (rom_0C2776(m, r, cc) < 0)
        return -1;
    /* 0C274A rts */
    r->a[7] += 4u;
    return 0;
L_0C274C:
    /* 0C274C moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C274E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2776(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C2776 move.w $e2(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C277A move.w $4e(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x4Eu));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C277E move.w $c2770(pc, d3.w), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, 0xC2780u + ((int16_t)r->d[3] * 2) - 0x10u));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2782 add.w d3, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], r->d[3], 16u, 0, 1));
    /* 0C2784 tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C2788 beq.b $c278e */
    if ((*cc & ZERO))
        goto L_0C278E;
    /* 0C278A sub.w d3, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], r->d[3], 16u, 1, 1));
    /* 0C278C sub.w d3, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], r->d[3], 16u, 1, 1));
L_0C278E:
    /* 0C278E move.w $dc(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0xDCu));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2792 cmp.w $e0(a4), d3 */
    (void)alu(cc, r->d[3], rd16(m, r->a[4] + 0xE0u), 16u, 1, 0);
    /* 0C2796 bge.b $c279c */
    if (!signed_less(*cc))
        goto L_0C279C;
    /* 0C2798 move.w $e0(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0xE0u));
    *cc = logic_cc(*cc, r->d[3], 16u);
L_0C279C:
    /* 0C279C add.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C27A0 add.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C27A4 subq.w #$1, d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], 0x1u, 16u, 1, 1));
    /* 0C27A6 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C27A8 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C27AA subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
    /* 0C27AC jsr $bd546.l */
    push_long(m, r, 0xC27B2u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C27B2 bne.b $c27c4 */
    if (!(*cc & ZERO))
        goto L_0C27C4;
    /* 0C27B4 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C27B6 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C27B8 jsr $bd546.l */
    push_long(m, r, 0xC27BEu);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C27BE beq.b $c27c8 */
    if ((*cc & ZERO))
        goto L_0C27C8;
    /* 0C27C0 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C27C2 rts */
    r->a[7] += 4u;
    return 0;
L_0C27C4:
    /* 0C27C4 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C27C6 rts */
    r->a[7] += 4u;
    return 0;
L_0C27C8:
    /* 0C27C8 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C27CA move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C27CC addq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 0, 1));
    /* 0C27CE jsr $bd546.l */
    push_long(m, r, 0xC27D4u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C27D4 beq.w $c27dc */
    if ((*cc & ZERO))
        goto L_0C27DC;
    /* 0C27D8 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C27DA rts */
    r->a[7] += 4u;
    return 0;
L_0C27DC:
    /* 0C27DC moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C27DE rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2904(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C2904 tst.w $30(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x30u), 16u);
    /* 0C2908 spl.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C290A ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C290C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C290E(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C290E tst.w $30(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x30u), 16u);
    /* 0C2912 smi.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C2914 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2916 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2922(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C2922 tst.w $32(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x32u), 16u);
    /* 0C2926 spl.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C2928 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C292A rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C292C(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C292C tst.w $32(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x32u), 16u);
    /* 0C2930 smi.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C2932 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2934 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2948(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C2948 tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C294C seq.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C294E ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2950 tst.w $36(a4, d0.w) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + ((int16_t)r->d[0] * 2) + 0x36u), 16u);
    /* 0C2954 spl.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C2956 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2958 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C29AE(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C29AE tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C29B2 sne.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C29B4 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C29B6 tst.w $36(a4, d0.w) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + ((int16_t)r->d[0] * 2) + 0x36u), 16u);
    /* 0C29BA spl.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C29BC ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C29BE rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C29D2(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;
    goto L_0C29D2;

L_0C28E4:
    /* 0C28E4 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C28E6 rts */
    r->a[7] += 4u;
    return 0;
L_0C28E8:
    /* 0C28E8 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C28EA rts */
    r->a[7] += 4u;
    return 0;
L_0C29D2:
    /* 0C29D2 tst.w $38(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x38u), 16u);
    /* 0C29D6 bpl.b $c2a08 */
    if (!(*cc & NEGATIVE))
        goto L_0C2A08;
    /* 0C29D8 tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C29DC sne.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C29DE ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C29E0 tst.w $36(a4, d0.w) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + ((int16_t)r->d[0] * 2) + 0x36u), 16u);
    /* 0C29E4 bne.w $c28e4 */
    if (!(*cc & ZERO))
        goto L_0C28E4;
    /* 0C29E8 moveq #$3, d2 */
    r->d[2] = 0x3u;
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C29EA add.w d0, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], r->d[0], 16u, 0, 1));
    /* 0C29EC moveq #$e8, d1 */
    r->d[1] = 0xFFFFFFE8u;
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C29EE move.w $c(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xCu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C29F2 add.w d1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[1], 16u, 0, 1));
L_0C29F4:
    /* 0C29F4 andi.w #$1e, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1Eu);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C29F8 btst.l d2, $e(a4, d0.w) */
    value = rd8(m, r->a[4] + (int16_t)r->d[0] + 0xEu);
    *cc = (*cc & ~ZERO) | ((value & (1u << ((r->d[2]) & 7u))) == 0u ? ZERO : 0u);
    /* 0C29FC bne.w $c28e8 */
    if (!(*cc & ZERO))
        goto L_0C28E8;
    /* 0C2A00 addq.w #$2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x2u, 16u, 0, 1));
    /* 0C2A02 addq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 0, 1));
    /* 0C2A04 bmi.b $c29f4 */
    if ((*cc & NEGATIVE))
        goto L_0C29F4;
    /* 0C2A06 rts */
    r->a[7] += 4u;
    return 0;
L_0C2A08:
    /* 0C2A08 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2A0A rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C29D8(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;
    goto L_0C29D8;

L_0C28E4:
    /* 0C28E4 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C28E6 rts */
    r->a[7] += 4u;
    return 0;
L_0C28E8:
    /* 0C28E8 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C28EA rts */
    r->a[7] += 4u;
    return 0;
L_0C29D8:
    /* 0C29D8 tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C29DC sne.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C29DE ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C29E0 tst.w $36(a4, d0.w) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + ((int16_t)r->d[0] * 2) + 0x36u), 16u);
    /* 0C29E4 bne.w $c28e4 */
    if (!(*cc & ZERO))
        goto L_0C28E4;
    /* 0C29E8 moveq #$3, d2 */
    r->d[2] = 0x3u;
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C29EA add.w d0, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], r->d[0], 16u, 0, 1));
    /* 0C29EC moveq #$e8, d1 */
    r->d[1] = 0xFFFFFFE8u;
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C29EE move.w $c(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xCu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C29F2 add.w d1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[1], 16u, 0, 1));
L_0C29F4:
    /* 0C29F4 andi.w #$1e, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1Eu);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C29F8 btst.l d2, $e(a4, d0.w) */
    value = rd8(m, r->a[4] + (int16_t)r->d[0] + 0xEu);
    *cc = (*cc & ~ZERO) | ((value & (1u << ((r->d[2]) & 7u))) == 0u ? ZERO : 0u);
    /* 0C29FC bne.w $c28e8 */
    if (!(*cc & ZERO))
        goto L_0C28E8;
    /* 0C2A00 addq.w #$2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x2u, 16u, 0, 1));
    /* 0C2A02 addq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 0, 1));
    /* 0C2A04 bmi.b $c29f4 */
    if ((*cc & NEGATIVE))
        goto L_0C29F4;
    /* 0C2A06 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2A0C(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C2A0C tst.w $38(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x38u), 16u);
    /* 0C2A10 seq.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C2A12 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A14 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2A16(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C2A16 tst.w $38(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x38u), 16u);
    /* 0C2A1A spl.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C2A1C ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A1E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2A2A(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C2A2A tst.w $3a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x3Au), 16u);
    /* 0C2A2E seq.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C2A30 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A32 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C35B6(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;
    goto L_0C35B6;

L_0C24D4:
    /* 0C24D4 tst.b $832(a4) */
    *cc = logic_cc(*cc, rd8(m, r->a[4] + 0x832u), 8u);
    /* 0C24D8 bne.w $c2598 */
    if (!(*cc & ZERO))
        goto L_0C2598;
    /* 0C24DC tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C24E0 bmi.w $c25a2 */
    if ((*cc & NEGATIVE))
        goto L_0C25A2;
    /* 0C24E4 move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C24E8 move.w #$2, -(a7) */
    value = 0x2u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C24EC move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C24F0 jsr $bfa46.l */
    push_long(m, r, 0xC24F6u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C24F6 move.w (a7)+, d2 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C24F8 move.w (a7)+, d3 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], value);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C24FA addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C24FC add.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C2500 add.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C2504 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2506 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2508 subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
    /* 0C250A jsr $bd546.l */
    push_long(m, r, 0xC2510u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C2510 bne.b $c2542 */
    if (!(*cc & ZERO))
        goto L_0C2542;
    /* 0C2512 move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2516 move.w #$3, -(a7) */
    value = 0x3u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C251A move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C251E jsr $bfa46.l */
    push_long(m, r, 0xC2524u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C2524 move.w (a7)+, d2 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C2526 move.w (a7)+, d3 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], value);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2528 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C252A add.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C252E add.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C2532 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2534 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2536 subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
    /* 0C2538 jsr $bd546.l */
    push_long(m, r, 0xC253Eu);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C253E beq.w $c25a2 */
    if ((*cc & ZERO))
        goto L_0C25A2;
L_0C2542:
    /* 0C2542 lea.l $c4e9e.l, a1 */
    r->a[1] = 0xC4E9Eu;
    /* 0C2548 st.b $832(a4) */
    wr8(m, r->a[4] + 0x832u, (0xFFu));
    /* 0C254C not.b $833(a4) */
    value = ~rd8(m, r->a[4] + 0x833u);
    wr8(m, r->a[4] + 0x833u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 0C2550 bne.b $c2558 */
    if (!(*cc & ZERO))
        goto L_0C2558;
    /* 0C2552 lea.l $c4ede.l, a1 */
    r->a[1] = 0xC4EDEu;
L_0C2558:
    /* 0C2558 move.w $4e(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x4Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C255C add.w d0, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[0], 16u, 0, 1));
    /* 0C255E add.w $4(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x4u), 16u, 0, 1));
    /* 0C2562 movea.l (a1, d0.w * 4), a1 */
    r->a[1] = rd32(m, r->a[1] + ((int16_t)r->d[0] * 4));
    /* 0C2566 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2568 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C256A subq.w #$4, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x4u, 16u, 1, 1));
    /* 0C256C jsr $bde8c.l */
    push_long(m, r, 0xC2572u);
    if (rom_0BDE8C(m, r, cc) < 0)
        return -1;
    /* 0C2572 move.w (a1, d0.w * 2), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[1] + ((int16_t)r->d[0] * 2)));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2576 sub.w $1bc8(a5), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[5] + 0x1BC8u), 16u, 1, 1));
    /* 0C257A subi.w #$a0, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], 0xA0u, 16u, 1, 1));
    /* 0C257E asr.w #$1, d2 */
    r->d[2] = set_word(r->d[2], shift(cc, r->d[2], 0x1u, 16u, SHIFT_ASR));
    /* 0C2580 move.w d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2582 jsr $2f3a.l */
    push_long(m, r, 0xC2588u);
    if (rom_002F3A(m, r, cc) < 0)
        return -1;
    /* 0C2588 addq.l #$2, a7 */
    r->a[7] += 0x2u;
    /* 0C258A move.w d2, -(a7) */
    value = r->d[2];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C258C move.w d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C258E jsr $34a0.l */
    push_long(m, r, 0xC2594u);
    if (rom_0034A0(m, r, cc) < 0)
        return -1;
    /* 0C2594 addq.l #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C2596 bra.b $c25a2 */
    goto L_0C25A2;
L_0C2598:
    /* 0C2598 tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C259C bpl.b $c25a2 */
    if (!(*cc & NEGATIVE))
        goto L_0C25A2;
    /* 0C259E sf.b $832(a4) */
    wr8(m, r->a[4] + 0x832u, (0u));
L_0C25A2:
    /* 0C25A2 rts */
    r->a[7] += 4u;
    return 0;
L_0C2AD8:
    /* 0C2AD8 move.w #$258, $70(a4) */
    value = 0x258u;
    wr16(m, r->a[4] + 0x70u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2ADE move.w $ba(a4), $82c(a4) */
    value = rd16(m, r->a[4] + 0xBAu);
    wr16(m, r->a[4] + 0x82Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2AE4 move.w $be(a4), $82e(a4) */
    value = rd16(m, r->a[4] + 0xBEu);
    wr16(m, r->a[4] + 0x82Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2AEA subq.w #$4, $82e(a4) */
    wr16(m, r->a[4] + 0x82Eu, alu(cc, rd16(m, r->a[4] + 0x82Eu), 0x4u, 16u, 1, 1));
    /* 0C2AEE jsr $bfa38.l */
    push_long(m, r, 0xC2AF4u);
    if (rom_0BFA38(m, r, cc) < 0)
        return -1;
    /* 0C2AF4 jsr $c1a1e.l */
    push_long(m, r, 0xC2AFAu);
    if (rom_0C1A1E(m, r, cc) < 0)
        return -1;
    /* 0C2AFA jsr $c18f2.l */
    push_long(m, r, 0xC2B00u);
    if (Ea_0C18F2(m, r) < 0)
        return -1;
    /* 0C2B00 jsr $c1e20.l */
    push_long(m, r, 0xC2B06u);
    if (rom_0C1E20(m, r, cc) < 0)
        return -1;
    /* 0C2B06 bra.w $c2b48 */
    goto L_0C2B48;
L_0C2B48:
    /* 0C2B48 jsr $c1a8c.l */
    push_long(m, r, 0xC2B4Eu);
    if (rom_0C1A8C(m, r, cc) < 0)
        return -1;
    /* 0C2B4E jsr $c05a2.l */
    push_long(m, r, 0xC2B54u);
    if (rom_0C05A2(m, r, cc) < 0)
        return -1;
    /* 0C2B54 jsr $c03cc.l */
    push_long(m, r, 0xC2B5Au);
    if (rom_0C03CC(m, r, cc) < 0)
        return -1;
    /* 0C2B5A jsr $bfa96.l */
    push_long(m, r, 0xC2B60u);
    if (rom_0BFA96(m, r, cc) < 0)
        return -1;
    /* 0C2B60 jsr $c0196.l */
    push_long(m, r, 0xC2B66u);
    if (rom_0C0196(m, r, cc) < 0)
        return -1;
    /* 0C2B66 tst.w $848(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x848u), 16u);
    /* 0C2B6A bne.b $c2b7e */
    if (!(*cc & ZERO))
        goto L_0C2B7E;
    /* 0C2B6C jsr $c07d6.l */
    push_long(m, r, 0xC2B72u);
    if (Ea_0C07D6(m, r) < 0)
        return -1;
    /* 0C2B72 jsr $c177a.l */
    push_long(m, r, 0xC2B78u);
    if (Ea_0C177A(m, r) < 0)
        return -1;
    /* 0C2B78 jsr $c0e92.l */
    push_long(m, r, 0xC2B7Eu);
    if (rom_0C0E92(m, r, cc) < 0)
        return -1;
L_0C2B7E:
    /* 0C2B7E jsr $c205a.l */
    push_long(m, r, 0xC2B84u);
    if (rom_0C205A(m, r, cc) < 0)
        return -1;
    /* 0C2B84 move.l ([$ae, a4], $c), d0 */
    r->d[0] = rd32(m, rd32(m, r->a[4] + 0xAEu) + 0xCu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2B8C andi.l #$800, d0 */
    r->d[0] = r->d[0] & 0x800u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2B92 beq.b $c2ba0 */
    if ((*cc & ZERO))
        goto L_0C2BA0;
    /* 0C2B94 move.l $52(a4), $56(a4) */
    value = rd32(m, r->a[4] + 0x52u);
    wr32(m, r->a[4] + 0x56u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2B9A move.w #$b4, $82a(a4) */
    value = 0xB4u;
    wr16(m, r->a[4] + 0x82Au, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C2BA0:
    /* 0C2BA0 tst.w $1bee(a5) */
    *cc = logic_cc(*cc, rd16(m, r->a[5] + 0x1BEEu), 16u);
    /* 0C2BA4 bne.b $c2be8 */
    if (!(*cc & ZERO))
        goto L_0C2BE8;
    /* 0C2BA6 jsr $c216e.l */
    push_long(m, r, 0xC2BACu);
    if (rom_0C216E(m, r, cc) < 0)
        return -1;
    /* 0C2BAC beq.b $c2bc8 */
    if ((*cc & ZERO))
        goto L_0C2BC8;
    /* 0C2BAE jsr $c2216.l */
    push_long(m, r, 0xC2BB4u);
    if (rom_0C2216(m, r, cc) < 0)
        return -1;
    /* 0C2BB4 clr.l $52(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x52u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2BB8 bsr.w $c38f0 */
    push_long(m, r, 0xC2BBCu);
    if (rom_0C38F0(m, r, cc) < 0)
        return -1;
    /* 0C2BBC movea.l ([$72, a4], $4), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x72u) + 0x4u);
    /* 0C2BC4 jmp (a0) */
    address = r->a[0];
    switch (address) {
    case 0x0C382Au:
        return rom_0C382A(m, r, cc);
    case 0x0C3880u:
        return rom_0C3880(m, r, cc);
    default:
        return -1;
    }
L_0C2BC8:
    /* 0C2BC8 jsr $c20d6.l */
    push_long(m, r, 0xC2BCEu);
    if (rom_0C20D6(m, r, cc) < 0)
        return -1;
    /* 0C2BCE beq.b $c2be8 */
    if ((*cc & ZERO))
        goto L_0C2BE8;
    /* 0C2BD0 jsr $c2204.l */
    push_long(m, r, 0xC2BD6u);
    if (rom_0C2204(m, r, cc) < 0)
        return -1;
    /* 0C2BD6 clr.l $52(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x52u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2BDA bsr.w $c38f0 */
    push_long(m, r, 0xC2BDEu);
    if (rom_0C38F0(m, r, cc) < 0)
        return -1;
    /* 0C2BDE movea.l ([$72, a4], $4), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x72u) + 0x4u);
    /* 0C2BE6 jmp (a0) */
    address = r->a[0];
    switch (address) {
    case 0x0C382Au:
        return rom_0C382A(m, r, cc);
    case 0x0C3880u:
        return rom_0C3880(m, r, cc);
    default:
        return -1;
    }
L_0C2BE8:
    /* 0C2BE8 jsr $c2416.l */
    push_long(m, r, 0xC2BEEu);
    if (rom_0C2416(m, r, cc) < 0)
        return -1;
    /* 0C2BEE jsr $c2706.l */
    push_long(m, r, 0xC2BF4u);
    if (rom_0C2706(m, r, cc) < 0)
        return -1;
    /* 0C2BF4 jmp $c24d4.l */
    goto L_0C24D4;
L_0C35B6:
    /* 0C35B6 tst.w $1bee(a5) */
    *cc = logic_cc(*cc, rd16(m, r->a[5] + 0x1BEEu), 16u);
    /* 0C35BA bne.b $c35e4 */
    if (!(*cc & ZERO))
        goto L_0C35E4;
    /* 0C35BC tst.l $9c(a4) */
    *cc = logic_cc(*cc, rd32(m, r->a[4] + 0x9Cu), 32u);
    /* 0C35C0 ble.b $c35ea */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C35EA;
    /* 0C35C2 tst.w $828(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x828u), 16u);
    /* 0C35C6 bne.w $c2ad8 */
    if (!(*cc & ZERO))
        goto L_0C2AD8;
    /* 0C35CA tst.w $82a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x82Au), 16u);
    /* 0C35CE bpl.b $c35ea */
    if (!(*cc & NEGATIVE))
        goto L_0C35EA;
    /* 0C35D0 tst.w $826(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x826u), 16u);
    /* 0C35D4 beq.w $c35ea */
    if ((*cc & ZERO))
        goto L_0C35EA;
    /* 0C35D8 move.l $5a(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x5Au);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C35DC sub.l d0, $52(a4) */
    wr32(m, r->a[4] + 0x52u, alu(cc, rd32(m, r->a[4] + 0x52u), r->d[0], 32u, 1, 1));
    /* 0C35E0 bra.w $c2ad8 */
    goto L_0C2AD8;
L_0C35E4:
    /* 0C35E4 move.w #$b4, $82a(a4) */
    value = 0xB4u;
    wr16(m, r->a[4] + 0x82Au, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C35EA:
    /* 0C35EA jsr $bfa38.l */
    push_long(m, r, 0xC35F0u);
    if (rom_0BFA38(m, r, cc) < 0)
        return -1;
    /* 0C35F0 jsr $c1a56.l */
    push_long(m, r, 0xC35F6u);
    if (rom_0C1A56(m, r, cc) < 0)
        return -1;
    /* 0C35F6 jsr $c18f2.l */
    push_long(m, r, 0xC35FCu);
    if (Ea_0C18F2(m, r) < 0)
        return -1;
    /* 0C35FC jsr $c00a2.l */
    push_long(m, r, 0xC3602u);
    if (rom_0C00A2(m, r, cc) < 0)
        return -1;
    /* 0C3602 jsr $c1a8c.l */
    push_long(m, r, 0xC3608u);
    if (rom_0C1A8C(m, r, cc) < 0)
        return -1;
    /* 0C3608 jsr $c05a2.l */
    push_long(m, r, 0xC360Eu);
    if (rom_0C05A2(m, r, cc) < 0)
        return -1;
    /* 0C360E jsr $c03cc.l */
    push_long(m, r, 0xC3614u);
    if (rom_0C03CC(m, r, cc) < 0)
        return -1;
    /* 0C3614 jsr $bfb20.l */
    push_long(m, r, 0xC361Au);
    if (rom_0BFB20(m, r, cc) < 0)
        return -1;
    /* 0C361A jsr $bfa96.l */
    push_long(m, r, 0xC3620u);
    if (rom_0BFA96(m, r, cc) < 0)
        return -1;
    /* 0C3620 jsr $c0196.l */
    push_long(m, r, 0xC3626u);
    if (rom_0C0196(m, r, cc) < 0)
        return -1;
    /* 0C3626 tst.w $848(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x848u), 16u);
    /* 0C362A bne.b $c363e */
    if (!(*cc & ZERO))
        goto L_0C363E;
    /* 0C362C jsr $c07d6.l */
    push_long(m, r, 0xC3632u);
    if (Ea_0C07D6(m, r) < 0)
        return -1;
    /* 0C3632 jsr $c177a.l */
    push_long(m, r, 0xC3638u);
    if (Ea_0C177A(m, r) < 0)
        return -1;
    /* 0C3638 jsr $c0e92.l */
    push_long(m, r, 0xC363Eu);
    if (rom_0C0E92(m, r, cc) < 0)
        return -1;
L_0C363E:
    /* 0C363E jsr $c1b7c.l */
    push_long(m, r, 0xC3644u);
    if (rom_0C1B7C(m, r, cc) < 0)
        return -1;
    /* 0C3644 jsr $c2062.l */
    push_long(m, r, 0xC364Au);
    if (rom_0C2062(m, r, cc) < 0)
        return -1;
    /* 0C364A move.w $ba(a4), $82c(a4) */
    value = rd16(m, r->a[4] + 0xBAu);
    wr16(m, r->a[4] + 0x82Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3650 move.w $be(a4), $82e(a4) */
    value = rd16(m, r->a[4] + 0xBEu);
    wr16(m, r->a[4] + 0x82Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3656 tst.w $1bee(a5) */
    *cc = logic_cc(*cc, rd16(m, r->a[5] + 0x1BEEu), 16u);
    /* 0C365A bne.b $c369e */
    if (!(*cc & ZERO))
        goto L_0C369E;
    /* 0C365C jsr $c216e.l */
    push_long(m, r, 0xC3662u);
    if (rom_0C216E(m, r, cc) < 0)
        return -1;
    /* 0C3662 beq.b $c367e */
    if ((*cc & ZERO))
        goto L_0C367E;
    /* 0C3664 jsr $c2216.l */
    push_long(m, r, 0xC366Au);
    if (rom_0C2216(m, r, cc) < 0)
        return -1;
    /* 0C366A clr.l $52(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x52u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C366E bsr.w $c38f0 */
    push_long(m, r, 0xC3672u);
    if (rom_0C38F0(m, r, cc) < 0)
        return -1;
    /* 0C3672 movea.l ([$72, a4], $4), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x72u) + 0x4u);
    /* 0C367A jmp (a0) */
    address = r->a[0];
    switch (address) {
    case 0x0C382Au:
        return rom_0C382A(m, r, cc);
    case 0x0C3880u:
        return rom_0C3880(m, r, cc);
    default:
        return -1;
    }
L_0C367E:
    /* 0C367E jsr $c20d6.l */
    push_long(m, r, 0xC3684u);
    if (rom_0C20D6(m, r, cc) < 0)
        return -1;
    /* 0C3684 beq.b $c369e */
    if ((*cc & ZERO))
        goto L_0C369E;
    /* 0C3686 jsr $c2204.l */
    push_long(m, r, 0xC368Cu);
    if (rom_0C2204(m, r, cc) < 0)
        return -1;
    /* 0C368C clr.l $52(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x52u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C3690 bsr.w $c38f0 */
    push_long(m, r, 0xC3694u);
    if (rom_0C38F0(m, r, cc) < 0)
        return -1;
    /* 0C3694 movea.l ([$72, a4], $4), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x72u) + 0x4u);
    /* 0C369C jmp (a0) */
    address = r->a[0];
    switch (address) {
    case 0x0C382Au:
        return rom_0C382A(m, r, cc);
    case 0x0C3880u:
        return rom_0C3880(m, r, cc);
    default:
        return -1;
    }
L_0C369E:
    /* 0C369E jsr $c2416.l */
    push_long(m, r, 0xC36A4u);
    if (rom_0C2416(m, r, cc) < 0)
        return -1;
    /* 0C36A4 jsr $c2706.l */
    push_long(m, r, 0xC36AAu);
    if (rom_0C2706(m, r, cc) < 0)
        return -1;
    /* 0C36AA jmp $c24d4.l */
    goto L_0C24D4;
}

static int rom_0C382A(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;
    goto L_0C382A;

L_0C24D4:
    /* 0C24D4 tst.b $832(a4) */
    *cc = logic_cc(*cc, rd8(m, r->a[4] + 0x832u), 8u);
    /* 0C24D8 bne.w $c2598 */
    if (!(*cc & ZERO))
        goto L_0C2598;
    /* 0C24DC tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C24E0 bmi.w $c25a2 */
    if ((*cc & NEGATIVE))
        goto L_0C25A2;
    /* 0C24E4 move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C24E8 move.w #$2, -(a7) */
    value = 0x2u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C24EC move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C24F0 jsr $bfa46.l */
    push_long(m, r, 0xC24F6u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C24F6 move.w (a7)+, d2 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C24F8 move.w (a7)+, d3 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], value);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C24FA addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C24FC add.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C2500 add.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C2504 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2506 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2508 subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
    /* 0C250A jsr $bd546.l */
    push_long(m, r, 0xC2510u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C2510 bne.b $c2542 */
    if (!(*cc & ZERO))
        goto L_0C2542;
    /* 0C2512 move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2516 move.w #$3, -(a7) */
    value = 0x3u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C251A move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C251E jsr $bfa46.l */
    push_long(m, r, 0xC2524u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C2524 move.w (a7)+, d2 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C2526 move.w (a7)+, d3 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], value);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2528 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C252A add.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C252E add.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C2532 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2534 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2536 subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
    /* 0C2538 jsr $bd546.l */
    push_long(m, r, 0xC253Eu);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C253E beq.w $c25a2 */
    if ((*cc & ZERO))
        goto L_0C25A2;
L_0C2542:
    /* 0C2542 lea.l $c4e9e.l, a1 */
    r->a[1] = 0xC4E9Eu;
    /* 0C2548 st.b $832(a4) */
    wr8(m, r->a[4] + 0x832u, (0xFFu));
    /* 0C254C not.b $833(a4) */
    value = ~rd8(m, r->a[4] + 0x833u);
    wr8(m, r->a[4] + 0x833u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 0C2550 bne.b $c2558 */
    if (!(*cc & ZERO))
        goto L_0C2558;
    /* 0C2552 lea.l $c4ede.l, a1 */
    r->a[1] = 0xC4EDEu;
L_0C2558:
    /* 0C2558 move.w $4e(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x4Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C255C add.w d0, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[0], 16u, 0, 1));
    /* 0C255E add.w $4(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x4u), 16u, 0, 1));
    /* 0C2562 movea.l (a1, d0.w * 4), a1 */
    r->a[1] = rd32(m, r->a[1] + ((int16_t)r->d[0] * 4));
    /* 0C2566 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2568 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C256A subq.w #$4, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x4u, 16u, 1, 1));
    /* 0C256C jsr $bde8c.l */
    push_long(m, r, 0xC2572u);
    if (rom_0BDE8C(m, r, cc) < 0)
        return -1;
    /* 0C2572 move.w (a1, d0.w * 2), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[1] + ((int16_t)r->d[0] * 2)));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2576 sub.w $1bc8(a5), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[5] + 0x1BC8u), 16u, 1, 1));
    /* 0C257A subi.w #$a0, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], 0xA0u, 16u, 1, 1));
    /* 0C257E asr.w #$1, d2 */
    r->d[2] = set_word(r->d[2], shift(cc, r->d[2], 0x1u, 16u, SHIFT_ASR));
    /* 0C2580 move.w d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2582 jsr $2f3a.l */
    push_long(m, r, 0xC2588u);
    if (rom_002F3A(m, r, cc) < 0)
        return -1;
    /* 0C2588 addq.l #$2, a7 */
    r->a[7] += 0x2u;
    /* 0C258A move.w d2, -(a7) */
    value = r->d[2];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C258C move.w d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C258E jsr $34a0.l */
    push_long(m, r, 0xC2594u);
    if (rom_0034A0(m, r, cc) < 0)
        return -1;
    /* 0C2594 addq.l #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C2596 bra.b $c25a2 */
    goto L_0C25A2;
L_0C2598:
    /* 0C2598 tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C259C bpl.b $c25a2 */
    if (!(*cc & NEGATIVE))
        goto L_0C25A2;
    /* 0C259E sf.b $832(a4) */
    wr8(m, r->a[4] + 0x832u, (0u));
L_0C25A2:
    /* 0C25A2 rts */
    r->a[7] += 4u;
    return 0;
L_0C382A:
    /* 0C382A jsr $bfa38.l */
    push_long(m, r, 0xC3830u);
    if (rom_0BFA38(m, r, cc) < 0)
        return -1;
    /* 0C3830 jsr $c00a2.l */
    push_long(m, r, 0xC3836u);
    if (rom_0C00A2(m, r, cc) < 0)
        return -1;
    /* 0C3836 jsr $c05a2.l */
    push_long(m, r, 0xC383Cu);
    if (rom_0C05A2(m, r, cc) < 0)
        return -1;
    /* 0C383C jsr $c03cc.l */
    push_long(m, r, 0xC3842u);
    if (rom_0C03CC(m, r, cc) < 0)
        return -1;
    /* 0C3842 jsr $bfa96.l */
    push_long(m, r, 0xC3848u);
    if (rom_0BFA96(m, r, cc) < 0)
        return -1;
    /* 0C3848 jsr $c0196.l */
    push_long(m, r, 0xC384Eu);
    if (rom_0C0196(m, r, cc) < 0)
        return -1;
    /* 0C384E clr.w $46(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3852 clr.l $42(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C3856 clr.l $c2(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC2u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C385A clr.l $c6(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC6u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C385E jsr $c231e.l */
    push_long(m, r, 0xC3864u);
    if (rom_0C231E(m, r, cc) < 0)
        return -1;
    /* 0C3864 jsr $c205a.l */
    push_long(m, r, 0xC386Au);
    if (rom_0C205A(m, r, cc) < 0)
        return -1;
    /* 0C386A bsr.w $c38d4 */
    push_long(m, r, 0xC386Eu);
    if (rom_0C38D4(m, r, cc) < 0)
        return -1;
    /* 0C386E jsr $c2416.l */
    push_long(m, r, 0xC3874u);
    if (rom_0C2416(m, r, cc) < 0)
        return -1;
    /* 0C3874 jsr $c2706.l */
    push_long(m, r, 0xC387Au);
    if (rom_0C2706(m, r, cc) < 0)
        return -1;
    /* 0C387A jmp $c24d4.l */
    goto L_0C24D4;
}

static int rom_0C3880(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;
    goto L_0C3880;

L_0C24D4:
    /* 0C24D4 tst.b $832(a4) */
    *cc = logic_cc(*cc, rd8(m, r->a[4] + 0x832u), 8u);
    /* 0C24D8 bne.w $c2598 */
    if (!(*cc & ZERO))
        goto L_0C2598;
    /* 0C24DC tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C24E0 bmi.w $c25a2 */
    if ((*cc & NEGATIVE))
        goto L_0C25A2;
    /* 0C24E4 move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C24E8 move.w #$2, -(a7) */
    value = 0x2u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C24EC move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C24F0 jsr $bfa46.l */
    push_long(m, r, 0xC24F6u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C24F6 move.w (a7)+, d2 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C24F8 move.w (a7)+, d3 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], value);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C24FA addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C24FC add.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C2500 add.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C2504 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2506 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2508 subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
    /* 0C250A jsr $bd546.l */
    push_long(m, r, 0xC2510u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C2510 bne.b $c2542 */
    if (!(*cc & ZERO))
        goto L_0C2542;
    /* 0C2512 move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2516 move.w #$3, -(a7) */
    value = 0x3u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C251A move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C251E jsr $bfa46.l */
    push_long(m, r, 0xC2524u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C2524 move.w (a7)+, d2 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C2526 move.w (a7)+, d3 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], value);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2528 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C252A add.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C252E add.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C2532 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2534 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2536 subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
    /* 0C2538 jsr $bd546.l */
    push_long(m, r, 0xC253Eu);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C253E beq.w $c25a2 */
    if ((*cc & ZERO))
        goto L_0C25A2;
L_0C2542:
    /* 0C2542 lea.l $c4e9e.l, a1 */
    r->a[1] = 0xC4E9Eu;
    /* 0C2548 st.b $832(a4) */
    wr8(m, r->a[4] + 0x832u, (0xFFu));
    /* 0C254C not.b $833(a4) */
    value = ~rd8(m, r->a[4] + 0x833u);
    wr8(m, r->a[4] + 0x833u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 0C2550 bne.b $c2558 */
    if (!(*cc & ZERO))
        goto L_0C2558;
    /* 0C2552 lea.l $c4ede.l, a1 */
    r->a[1] = 0xC4EDEu;
L_0C2558:
    /* 0C2558 move.w $4e(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x4Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C255C add.w d0, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[0], 16u, 0, 1));
    /* 0C255E add.w $4(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x4u), 16u, 0, 1));
    /* 0C2562 movea.l (a1, d0.w * 4), a1 */
    r->a[1] = rd32(m, r->a[1] + ((int16_t)r->d[0] * 4));
    /* 0C2566 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2568 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C256A subq.w #$4, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x4u, 16u, 1, 1));
    /* 0C256C jsr $bde8c.l */
    push_long(m, r, 0xC2572u);
    if (rom_0BDE8C(m, r, cc) < 0)
        return -1;
    /* 0C2572 move.w (a1, d0.w * 2), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[1] + ((int16_t)r->d[0] * 2)));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2576 sub.w $1bc8(a5), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[5] + 0x1BC8u), 16u, 1, 1));
    /* 0C257A subi.w #$a0, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], 0xA0u, 16u, 1, 1));
    /* 0C257E asr.w #$1, d2 */
    r->d[2] = set_word(r->d[2], shift(cc, r->d[2], 0x1u, 16u, SHIFT_ASR));
    /* 0C2580 move.w d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2582 jsr $2f3a.l */
    push_long(m, r, 0xC2588u);
    if (rom_002F3A(m, r, cc) < 0)
        return -1;
    /* 0C2588 addq.l #$2, a7 */
    r->a[7] += 0x2u;
    /* 0C258A move.w d2, -(a7) */
    value = r->d[2];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C258C move.w d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C258E jsr $34a0.l */
    push_long(m, r, 0xC2594u);
    if (rom_0034A0(m, r, cc) < 0)
        return -1;
    /* 0C2594 addq.l #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C2596 bra.b $c25a2 */
    goto L_0C25A2;
L_0C2598:
    /* 0C2598 tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C259C bpl.b $c25a2 */
    if (!(*cc & NEGATIVE))
        goto L_0C25A2;
    /* 0C259E sf.b $832(a4) */
    wr8(m, r->a[4] + 0x832u, (0u));
L_0C25A2:
    /* 0C25A2 rts */
    r->a[7] += 4u;
    return 0;
L_0C3880:
    /* 0C3880 jsr $bfa38.l */
    push_long(m, r, 0xC3886u);
    if (rom_0BFA38(m, r, cc) < 0)
        return -1;
    /* 0C3886 jsr $c00a2.l */
    push_long(m, r, 0xC388Cu);
    if (rom_0C00A2(m, r, cc) < 0)
        return -1;
    /* 0C388C jsr $c05a2.l */
    push_long(m, r, 0xC3892u);
    if (rom_0C05A2(m, r, cc) < 0)
        return -1;
    /* 0C3892 jsr $c03cc.l */
    push_long(m, r, 0xC3898u);
    if (rom_0C03CC(m, r, cc) < 0)
        return -1;
    /* 0C3898 jsr $bfa96.l */
    push_long(m, r, 0xC389Eu);
    if (rom_0BFA96(m, r, cc) < 0)
        return -1;
    /* 0C389E jsr $c0196.l */
    push_long(m, r, 0xC38A4u);
    if (rom_0C0196(m, r, cc) < 0)
        return -1;
    /* 0C38A4 clr.l $c2(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC2u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C38A8 clr.l $c6(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC6u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C38AC jsr $c2390.l */
    push_long(m, r, 0xC38B2u);
    if (rom_0C2390(m, r, cc) < 0)
        return -1;
    /* 0C38B2 jsr $c1a8c.l */
    push_long(m, r, 0xC38B8u);
    if (rom_0C1A8C(m, r, cc) < 0)
        return -1;
    /* 0C38B8 jsr $c205a.l */
    push_long(m, r, 0xC38BEu);
    if (rom_0C205A(m, r, cc) < 0)
        return -1;
    /* 0C38BE bsr.w $c38d4 */
    push_long(m, r, 0xC38C2u);
    if (rom_0C38D4(m, r, cc) < 0)
        return -1;
    /* 0C38C2 jsr $c2416.l */
    push_long(m, r, 0xC38C8u);
    if (rom_0C2416(m, r, cc) < 0)
        return -1;
    /* 0C38C8 jsr $c2706.l */
    push_long(m, r, 0xC38CEu);
    if (rom_0C2706(m, r, cc) < 0)
        return -1;
    /* 0C38CE jmp $c24d4.l */
    goto L_0C24D4;
}

static int rom_0C38D4(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C38D4 move.l ([$ae, a4], $c), d0 */
    r->d[0] = rd32(m, rd32(m, r->a[4] + 0xAEu) + 0xCu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C38DC andi.l #$800, d0 */
    r->d[0] = r->d[0] & 0x800u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C38E2 beq.b $c38e8 */
    if ((*cc & ZERO))
        goto L_0C38E8;
    /* 0C38E4 clr.l $56(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x56u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C38E8:
    /* 0C38E8 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C38F0(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C38F0 move.w $4e(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x4Eu));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C38F4 move.w $c38ea(pc, d3.w), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, 0xC38F6u + ((int16_t)r->d[3] * 2) - 0xCu));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C38F8 move.w d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C38FA jsr $2f3a.l */
    push_long(m, r, 0xC3900u);
    if (rom_002F3A(m, r, cc) < 0)
        return -1;
    /* 0C3900 addq.l #$2, a7 */
    r->a[7] += 0x2u;
    /* 0C3902 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C3A08(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C3A08 movem.l d0-d1/a1, -(a7) */
    push_movem(m, r, 0x0203u);
    /* 0C3A0C bra.b $c3a1a */
    goto L_0C3A1A;
L_0C3A1A:
    /* 0C3A1A cmpi.w #$f, $14c(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0x14Cu), 0xFu, 16u, 1, 0);
    /* 0C3A20 bge.b $c3a88 */
    if (!signed_less(*cc))
        goto L_0C3A88;
    /* 0C3A22 move.w $210(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x210u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C3A26 lea.l $214(a4), a0 */
    r->a[0] = r->a[4] + 0x214u;
L_0C3A2A:
    /* 0C3A2A addq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 0, 1));
    /* 0C3A2C andi.w #$f, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFu);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C3A30 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[0]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C3A32 lsl.w #$5, d1 */
    r->d[1] = set_word(r->d[1], shift(cc, r->d[1], 0x5u, 16u, SHIFT_LSL));
    /* 0C3A34 tst.b (a0, d1.w) */
    *cc = logic_cc(*cc, rd8(m, r->a[0] + (int16_t)r->d[1]), 8u);
    /* 0C3A38 bmi.b $c3a2a */
    if ((*cc & NEGATIVE))
        goto L_0C3A2A;
    /* 0C3A3A move.w d0, $210(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x210u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3A3E adda.w d1, a0 */
    r->a[0] += (int32_t)(int16_t)(r->d[1]);
    /* 0C3A40 addq.w #$1, $14c(a4) */
    wr16(m, r->a[4] + 0x14Cu, alu(cc, rd16(m, r->a[4] + 0x14Cu), 0x1u, 16u, 0, 1));
    /* 0C3A44 addq.w #$1, $108(a4) */
    wr16(m, r->a[4] + 0x108u, alu(cc, rd16(m, r->a[4] + 0x108u), 0x1u, 16u, 0, 1));
    /* 0C3A48 addq.w #$1, $10a(a4) */
    wr16(m, r->a[4] + 0x10Au, alu(cc, rd16(m, r->a[4] + 0x10Au), 0x1u, 16u, 0, 1));
    /* 0C3A4C move.w $14c(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x14Cu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C3A50 lea.l $150(a4), a1 */
    r->a[1] = r->a[4] + 0x150u;
    /* 0C3A54 move.l a0, (a1, d0.w * 4) */
    value = r->a[0];
    wr32(m, r->a[1] + ((int16_t)r->d[0] * 4), value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C3A58 move.w $108(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x108u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C3A5C lea.l $10c(a4), a1 */
    r->a[1] = r->a[4] + 0x10Cu;
    /* 0C3A60 move.l a0, (a1, d0.w * 4) */
    value = r->a[0];
    wr32(m, r->a[1] + ((int16_t)r->d[0] * 4), value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C3A64 st.b $1e(a0) */
    wr8(m, r->a[0] + 0x1Eu, (0xFFu));
    /* 0C3A68 st.b (a0) */
    wr8(m, r->a[0], (0xFFu));
    /* 0C3A6A sf.b $1f(a0) */
    wr8(m, r->a[0] + 0x1Fu, (0u));
    /* 0C3A6E clr.w $1c(a0) */
    value = 0u;
    wr16(m, r->a[0] + 0x1Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3A72 move.l #$8000, d0 */
    r->d[0] = 0x8000u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C3A78 move.l d0, $8(a0) */
    value = r->d[0];
    wr32(m, r->a[0] + 0x8u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C3A7C move.l d0, $c(a0) */
    value = r->d[0];
    wr32(m, r->a[0] + 0xCu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C3A80 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C3A82 movem.l (a7)+, d0-d1/a1 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 0C3A86 rts */
    r->a[7] += 4u;
    return 0;
L_0C3A88:
    /* 0C3A88 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C3A8A movem.l (a7)+, d0-d1/a1 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 0C3A8E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C3ADC(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C3ADC bsr.w $c3a08 */
    push_long(m, r, 0xC3AE0u);
    if (rom_0C3A08(m, r, cc) < 0)
        return -1;
    /* 0C3AE0 beq.b $c3b1c */
    if ((*cc & ZERO))
        goto L_0C3B1C;
    /* 0C3AE2 move.w $6a(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x6Au));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C3AE6 move.w d2, -(a7) */
    value = r->d[2];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3AE8 move.w #$5, -(a7) */
    value = 0x5u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3AEC move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C3AF0 jsr $bfa46.l */
    push_long(m, r, 0xC3AF6u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C3AF6 move.w (a7)+, d0 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[0] = set_word(r->d[0], value);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C3AF8 move.w (a7)+, d1 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[1] = set_word(r->d[1], value);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C3AFA addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C3AFC add.w $a0(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C3B00 add.w $a4(a4), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C3B04 move.w d0, $8(a0) */
    value = r->d[0];
    wr16(m, r->a[0] + 0x8u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3B08 move.w d1, $c(a0) */
    value = r->d[1];
    wr16(m, r->a[0] + 0xCu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3B0C move.b d2, $1(a0) */
    value = r->d[2];
    wr8(m, r->a[0] + 0x1u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 0C3B10 st.b $1d(a0) */
    wr8(m, r->a[0] + 0x1Du, (0xFFu));
    /* 0C3B14 move.l #$c3ee0, $4(a0) */
    value = 0xC3EE0u;
    wr32(m, r->a[0] + 0x4u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C3B1C:
    /* 0C3B1C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C76EA(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C76EA movem.l d0-d1/a1, -(a7) */
    push_movem(m, r, 0x0203u);
    /* 0C76EE moveq #$f, d0 */
    r->d[0] = 0xFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C76F0 lea.l $1b1c(a5), a0 */
    r->a[0] = r->a[5] + 0x1B1Cu;
    /* 0C76F4 move.w $1cac(a5), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x1CACu));
    *cc = logic_cc(*cc, r->d[1], 16u);
L_0C76F8:
    /* 0C76F8 addq.w #$4, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x4u, 16u, 0, 1));
    /* 0C76FA andi.w #$3c, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] & 0x3Cu);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C76FE tst.w (a0, d1.w) */
    *cc = logic_cc(*cc, rd16(m, r->a[0] + (int16_t)r->d[1]), 16u);
    /* 0C7702 beq.b $c7710 */
    if ((*cc & ZERO))
        goto L_0C7710;
    /* 0C7704 dbra d0, $c76f8 */
    if (!(0)) {
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));
        if ((uint16_t)r->d[0] != 0xFFFFu)
            goto L_0C76F8;
    }
    /* 0C7708 movem.l (a7)+, d0-d1/a1 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 0C770C moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C770E rts */
    r->a[7] += 4u;
    return 0;
L_0C7710:
    /* 0C7710 move.w d1, $1cac(a5) */
    value = r->d[1];
    wr16(m, r->a[5] + 0x1CACu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C7714 lea.l (a0, d1.w), a0 */
    r->a[0] = r->a[0] + (int16_t)r->d[1];
    /* 0C7718 addq.w #$1, $1cae(a5) */
    wr16(m, r->a[5] + 0x1CAEu, alu(cc, rd16(m, r->a[5] + 0x1CAEu), 0x1u, 16u, 0, 1));
    /* 0C771C move.w $1cae(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x1CAEu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C7720 lea.l $1adc(a5), a1 */
    r->a[1] = r->a[5] + 0x1ADCu;
    /* 0C7724 move.l a0, (a1, d0.w * 4) */
    value = r->a[0];
    wr32(m, r->a[1] + ((int16_t)r->d[0] * 4), value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C7728 movem.l (a7)+, d0-d1/a1 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 0C772C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_14FD52(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 14FD52 movea.l $4(a7), a0 */
    r->a[0] = rd32(m, r->a[7] + 0x4u);
    /* 14FD56 lea.l $4dca(a5), a1 */
    r->a[1] = r->a[5] + 0x4DCAu;
    /* 14FD5A move.w #$7, d3 */
    r->d[3] = set_word(r->d[3], 0x7u);
    *cc = logic_cc(*cc, r->d[3], 16u);
L_14FD5E:
    /* 14FD5E tst.l (a1) */
    *cc = logic_cc(*cc, rd32(m, r->a[1]), 32u);
    /* 14FD60 beq.w $14fd84 */
    if ((*cc & ZERO))
        goto L_14FD84;
    /* 14FD64 movea.l (a1), a4 */
    r->a[4] = rd32(m, r->a[1]);
    /* 14FD66 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 14FD68 bsr.w $150172 */
    push_long(m, r, 0x14FD6Cu);
    if (rom_150172(m, r, cc) < 0)
        return -1;
    /* 14FD6C tst.w d0 */
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 14FD6E beq.w $14fd84 */
    if ((*cc & ZERO))
        goto L_14FD84;
    /* 14FD72 move.l a0, $d4(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0xD4u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 14FD76 move.w #$0, $56(a4) */
    value = 0x0u;
    wr16(m, r->a[4] + 0x56u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 14FD7C move.l #$0, (a1) */
    value = 0x0u;
    wr32(m, r->a[1], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 14FD82 bra.b $14fd8e */
    goto L_14FD8E;
L_14FD84:
    /* 14FD84 lea.l $4(a1), a1 */
    r->a[1] = r->a[1] + 0x4u;
    /* 14FD88 dbra d3, $14fd5e */
    if (!(0)) {
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));
        if ((uint16_t)r->d[3] != 0xFFFFu)
            goto L_14FD5E;
    }
    /* 14FD8C moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
L_14FD8E:
    /* 14FD8E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_150172(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 150172 bsr.w $150266 */
    push_long(m, r, 0x150176u);
    if (rom_150266(m, r, cc) < 0)
        return -1;
    /* 150176 move.w $816(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x816u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 15017A cmp2.w $3776(a5), d1 */
    *cc = range_cc(m, *cc, r->a[5] + 0x3776u, (int32_t)(int16_t)(r->d[1]), 16u);
    /* 150180 bcc.b $15018e */
    if (!(*cc & CARRY))
        goto L_15018E;
    /* 150182 move.w $818(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x818u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 150186 cmp2.w $3776(a5), d1 */
    *cc = range_cc(m, *cc, r->a[5] + 0x3776u, (int32_t)(int16_t)(r->d[1]), 16u);
    /* 15018C bcs.b $1501ac */
    if ((*cc & CARRY))
        goto L_1501AC;
L_15018E:
    /* 15018E move.w $81a(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x81Au));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 150192 cmp2.w $377a(a5), d1 */
    *cc = range_cc(m, *cc, r->a[5] + 0x377Au, (int32_t)(int16_t)(r->d[1]), 16u);
    /* 150198 bcc.b $1501a6 */
    if (!(*cc & CARRY))
        goto L_1501A6;
    /* 15019A move.w $81c(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x81Cu));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 15019E cmp2.w $377a(a5), d1 */
    *cc = range_cc(m, *cc, r->a[5] + 0x377Au, (int32_t)(int16_t)(r->d[1]), 16u);
    /* 1501A4 bcs.b $1501ac */
    if ((*cc & CARRY))
        goto L_1501AC;
L_1501A6:
    /* 1501A6 ori.w #$1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] | 0x1u);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 1501AA rts */
    r->a[7] += 4u;
    return 0;
L_1501AC:
    /* 1501AC move.w $81e(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x81Eu));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 1501B0 cmp2.w $3776(a5), d1 */
    *cc = range_cc(m, *cc, r->a[5] + 0x3776u, (int32_t)(int16_t)(r->d[1]), 16u);
    /* 1501B6 bcc.b $1501c4 */
    if (!(*cc & CARRY))
        goto L_1501C4;
    /* 1501B8 move.w $820(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x820u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 1501BC cmp2.w $3776(a5), d1 */
    *cc = range_cc(m, *cc, r->a[5] + 0x3776u, (int32_t)(int16_t)(r->d[1]), 16u);
    /* 1501C2 bcs.b $1501e2 */
    if ((*cc & CARRY))
        goto L_1501E2;
L_1501C4:
    /* 1501C4 move.w $822(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x822u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 1501C8 cmp2.w $377a(a5), d1 */
    *cc = range_cc(m, *cc, r->a[5] + 0x377Au, (int32_t)(int16_t)(r->d[1]), 16u);
    /* 1501CE bcc.b $1501dc */
    if (!(*cc & CARRY))
        goto L_1501DC;
    /* 1501D0 move.w $824(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x824u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 1501D4 cmp2.w $377a(a5), d1 */
    *cc = range_cc(m, *cc, r->a[5] + 0x377Au, (int32_t)(int16_t)(r->d[1]), 16u);
    /* 1501DA bcs.b $1501e2 */
    if ((*cc & CARRY))
        goto L_1501E2;
L_1501DC:
    /* 1501DC ori.w #$1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] | 0x1u);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 1501E0 rts */
    r->a[7] += 4u;
    return 0;
L_1501E2:
    /* 1501E2 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_150266(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 150266 tst.w $ac(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0xACu), 16u);
    /* 15026A bne.b $150272 */
    if (!(*cc & ZERO))
        goto L_150272;
    /* 15026C move.w $70(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x70u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 150270 bra.b $150276 */
    goto L_150276;
L_150272:
    /* 150272 move.w $72(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x72u));
    *cc = logic_cc(*cc, r->d[2], 16u);
L_150276:
    /* 150276 move.w d2, $3776(a5) */
    value = r->d[2];
    wr16(m, r->a[5] + 0x3776u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 15027A add.w $76(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0x76u), 16u, 0, 1));
    /* 15027E move.w d2, $3778(a5) */
    value = r->d[2];
    wr16(m, r->a[5] + 0x3778u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 150282 move.w $74(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x74u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 150286 move.w d2, $377a(a5) */
    value = r->d[2];
    wr16(m, r->a[5] + 0x377Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 15028A add.w $78(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0x78u), 16u, 0, 1));
    /* 15028E move.w d2, $377c(a5) */
    value = r->d[2];
    wr16(m, r->a[5] + 0x377Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 150292 move.w $46(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x46u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 150296 move.w $4a(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x4Au));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 15029A add.w $52(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0x52u), 16u, 0, 1));
    /* 15029E add.w $54(a4), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[4] + 0x54u), 16u, 0, 1));
    /* 1502A2 add.w d2, $3776(a5) */
    wr16(m, r->a[5] + 0x3776u, alu(cc, rd16(m, r->a[5] + 0x3776u), r->d[2], 16u, 0, 1));
    /* 1502A6 add.w d2, $3778(a5) */
    wr16(m, r->a[5] + 0x3778u, alu(cc, rd16(m, r->a[5] + 0x3778u), r->d[2], 16u, 0, 1));
    /* 1502AA add.w d1, $377a(a5) */
    wr16(m, r->a[5] + 0x377Au, alu(cc, rd16(m, r->a[5] + 0x377Au), r->d[1], 16u, 0, 1));
    /* 1502AE add.w d1, $377c(a5) */
    wr16(m, r->a[5] + 0x377Cu, alu(cc, rd16(m, r->a[5] + 0x377Cu), r->d[1], 16u, 0, 1));
    /* 1502B2 rts */
    r->a[7] += 4u;
    return 0;
}

int Ea_0C35B6(const f3mem_t *m, f3regs_t *r)
{
    unsigned cc = r->sr & 0x1Fu;
    return rom_0C35B6(m, r, &cc);
}
