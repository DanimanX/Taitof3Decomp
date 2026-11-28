/* ROM 0x0C3DF8: Emit a timed effect with its X coordinate clipped against the stage. */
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

static int rom_00393C(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0039C0(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0A68FE(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0A6954(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BD8A4(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BD9C8(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFA46(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_14FCDC(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_1641B0(const f3mem_t *m, f3regs_t *r, unsigned *cc);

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
    case 0x158724u:
        if (Ea_158724(m, r) < 0)
            return -1;
        break;
    case 0x1641B0u:
        if (rom_1641B0(m, r, cc) < 0)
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

static int rom_0BD8A4(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;
    goto L_0BD8A4;

L_0BD896:
    /* 0BD896 move.w #$8000, d0 */
    r->d[0] = set_word(r->d[0], 0x8000u);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BD89A movea.l #$bd5ae, a0 */
    r->a[0] = 0xBD5AEu;
    /* 0BD8A0 bra.w $bd90c */
    goto L_0BD90C;
L_0BD8A4:
    /* 0BD8A4 movem.l d2-d4/a1-a2, -(a7) */
    push_movem(m, r, 0x061Cu);
    /* 0BD8A8 moveq #$0, d3 */
    r->d[3] = 0x0u;
    *cc = logic_cc(*cc, r->d[3], 32u);
    /* 0BD8AA move.w d0, d2 */
    r->d[2] = set_word(r->d[2], r->d[0]);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0BD8AC move.w d1, d4 */
    r->d[4] = set_word(r->d[4], r->d[1]);
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0BD8AE sub.w $998(a5), d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], rd16(m, r->a[5] + 0x998u), 16u, 1, 1));
    /* 0BD8B2 asr.w #$2, d4 */
    r->d[4] = set_word(r->d[4], shift(cc, r->d[4], 0x2u, 16u, SHIFT_ASR));
    /* 0BD8B4 cmp.w $99c(a5), d4 */
    (void)alu(cc, r->d[4], rd16(m, r->a[5] + 0x99Cu), 16u, 1, 0);
    /* 0BD8B8 bcc.b $bd896 */
    if (!(*cc & CARRY))
        goto L_0BD896;
    /* 0BD8BA move.w d0, d4 */
    r->d[4] = set_word(r->d[4], r->d[0]);
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0BD8BC sub.w $99a(a5), d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], rd16(m, r->a[5] + 0x99Au), 16u, 1, 1));
    /* 0BD8C0 asr.w #$1, d4 */
    r->d[4] = set_word(r->d[4], shift(cc, r->d[4], 0x1u, 16u, SHIFT_ASR));
    /* 0BD8C2 cmp.w $99e(a5), d4 */
    (void)alu(cc, r->d[4], rd16(m, r->a[5] + 0x99Eu), 16u, 1, 0);
    /* 0BD8C6 bcc.b $bd896 */
    if (!(*cc & CARRY))
        goto L_0BD896;
    /* 0BD8C8 movea.l $98c(a5), a0 */
    r->a[0] = rd32(m, r->a[5] + 0x98Cu);
    /* 0BD8CC bra.b $bd8f6 */
    goto L_0BD8F6;
L_0BD8F6:
    /* 0BD8F6 move.w (a0, d4.w * 2), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[0] + ((int16_t)r->d[4] * 2)));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0BD8FA neg.w d4 */
    r->d[4] = set_word(r->d[4], alu(cc, 0u, r->d[4], 16u, 1, 1));
    /* 0BD8FC adda.w -$2(a0, d4.w), a0 */
    r->a[0] += rd16(m, r->a[0] + ((int16_t)r->d[4] * 2) - 0x2u);
    /* 0BD900 subq.w #$4, a0 */
    r->a[0] -= 0x4u;
L_0BD902:
    /* 0BD902 addq.w #$4, a0 */
    r->a[0] += 0x4u;
    /* 0BD904 cmp.w (a0), d1 */
    (void)alu(cc, r->d[1], rd16(m, r->a[0]), 16u, 1, 0);
    /* 0BD906 blt.b $bd902 */
    if (signed_less(*cc))
        goto L_0BD902;
    /* 0BD908 move.w (a0)+, d0 */
    value = rd16(m, r->a[0]);
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], value);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BD90A adda.w (a0), a0 */
    r->a[0] += rd16(m, r->a[0]);
L_0BD90C:
    /* 0BD90C lea.l $41b81c.l, a2 */
    r->a[2] = 0x41B81Cu;
    /* 0BD912 tst.w d3 */
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0BD914 bne.b $bd96a */
    if (!(*cc & ZERO))
        goto L_0BD96A;
    /* 0BD916 move.w $41b818.l, d3 */
    r->d[3] = set_word(r->d[3], rd16(m, 0x41B818u));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0BD91C bmi.w $bd9b6 */
    if ((*cc & NEGATIVE))
        goto L_0BD9B6;
L_0BD920:
    /* 0BD920 movea.l (a2)+, a1 */
    value = rd32(m, r->a[2]);
    r->a[2] += 4u;
    r->a[1] = value;
    /* 0BD922 tst.l $24(a1) */
    *cc = logic_cc(*cc, rd32(m, r->a[1] + 0x24u), 32u);
    /* 0BD926 beq.b $bd944 */
    if ((*cc & ZERO))
        goto L_0BD944;
    /* 0BD928 cmp2.w $2c(a1), d2 */
    *cc = range_cc(m, *cc, r->a[1] + 0x2Cu, (int32_t)(int16_t)(r->d[2]), 16u);
    /* 0BD92E bcs.b $bd944 */
    if ((*cc & CARRY))
        goto L_0BD944;
    /* 0BD930 cmp.w $26(a1), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[1] + 0x26u), 16u, 1, 0);
    /* 0BD934 bge.b $bd944 */
    if (!signed_less(*cc))
        goto L_0BD944;
    /* 0BD936 cmp.w $26(a1), d1 */
    (void)alu(cc, r->d[1], rd16(m, r->a[1] + 0x26u), 16u, 1, 0);
    /* 0BD93A blt.b $bd944 */
    if (signed_less(*cc))
        goto L_0BD944;
    /* 0BD93C move.w $26(a1), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x26u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BD940 lea.l $2c(a1), a0 */
    r->a[0] = r->a[1] + 0x2Cu;
L_0BD944:
    /* 0BD944 cmp2.w $3c(a1), d2 */
    *cc = range_cc(m, *cc, r->a[1] + 0x3Cu, (int32_t)(int16_t)(r->d[2]), 16u);
    /* 0BD94A bcs.b $bd960 */
    if ((*cc & CARRY))
        goto L_0BD960;
    /* 0BD94C cmp.w $36(a1), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[1] + 0x36u), 16u, 1, 0);
    /* 0BD950 bge.b $bd960 */
    if (!signed_less(*cc))
        goto L_0BD960;
    /* 0BD952 cmp.w $36(a1), d1 */
    (void)alu(cc, r->d[1], rd16(m, r->a[1] + 0x36u), 16u, 1, 0);
    /* 0BD956 blt.b $bd960 */
    if (signed_less(*cc))
        goto L_0BD960;
    /* 0BD958 move.w $36(a1), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x36u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BD95C lea.l $3c(a1), a0 */
    r->a[0] = r->a[1] + 0x3Cu;
L_0BD960:
    /* 0BD960 dbra d3, $bd920 */
    if (!(0)) {
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));
        if ((uint16_t)r->d[3] != 0xFFFFu)
            goto L_0BD920;
    }
    /* 0BD964 movem.l (a7)+, d2-d4/a1-a2 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    /* 0BD968 rts */
    r->a[7] += 4u;
    return 0;
L_0BD96A:
    /* 0BD96A move.w $41b818.l, d3 */
    r->d[3] = set_word(r->d[3], rd16(m, 0x41B818u));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0BD970 bmi.b $bd9b6 */
    if ((*cc & NEGATIVE))
        goto L_0BD9B6;
L_0BD972:
    /* 0BD972 movea.l (a2)+, a1 */
    value = rd32(m, r->a[2]);
    r->a[2] += 4u;
    r->a[1] = value;
    /* 0BD974 tst.l $24(a1) */
    *cc = logic_cc(*cc, rd32(m, r->a[1] + 0x24u), 32u);
    /* 0BD978 beq.b $bd996 */
    if ((*cc & ZERO))
        goto L_0BD996;
    /* 0BD97A cmp2.w $24(a1), d2 */
    *cc = range_cc(m, *cc, r->a[1] + 0x24u, (int32_t)(int16_t)(r->d[2]), 16u);
    /* 0BD980 bcs.b $bd996 */
    if ((*cc & CARRY))
        goto L_0BD996;
    /* 0BD982 cmp.w $2e(a1), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[1] + 0x2Eu), 16u, 1, 0);
    /* 0BD986 bge.b $bd996 */
    if (!signed_less(*cc))
        goto L_0BD996;
    /* 0BD988 cmp.w $2e(a1), d1 */
    (void)alu(cc, r->d[1], rd16(m, r->a[1] + 0x2Eu), 16u, 1, 0);
    /* 0BD98C blt.b $bd996 */
    if (signed_less(*cc))
        goto L_0BD996;
    /* 0BD98E move.w $2e(a1), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x2Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BD992 lea.l $24(a1), a0 */
    r->a[0] = r->a[1] + 0x24u;
L_0BD996:
    /* 0BD996 cmp2.w $34(a1), d2 */
    *cc = range_cc(m, *cc, r->a[1] + 0x34u, (int32_t)(int16_t)(r->d[2]), 16u);
    /* 0BD99C bcs.b $bd9b2 */
    if ((*cc & CARRY))
        goto L_0BD9B2;
    /* 0BD99E cmp.w $3e(a1), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[1] + 0x3Eu), 16u, 1, 0);
    /* 0BD9A2 bge.b $bd9b2 */
    if (!signed_less(*cc))
        goto L_0BD9B2;
    /* 0BD9A4 cmp.w $3e(a1), d1 */
    (void)alu(cc, r->d[1], rd16(m, r->a[1] + 0x3Eu), 16u, 1, 0);
    /* 0BD9A8 blt.b $bd9b2 */
    if (signed_less(*cc))
        goto L_0BD9B2;
    /* 0BD9AA move.w $3e(a1), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x3Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BD9AE lea.l $34(a1), a0 */
    r->a[0] = r->a[1] + 0x34u;
L_0BD9B2:
    /* 0BD9B2 dbra d3, $bd972 */
    if (!(0)) {
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));
        if ((uint16_t)r->d[3] != 0xFFFFu)
            goto L_0BD972;
    }
L_0BD9B6:
    /* 0BD9B6 movem.l (a7)+, d2-d4/a1-a2 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    /* 0BD9BA rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BD9C8(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;
    goto L_0BD9C8;

L_0BD9BC:
    /* 0BD9BC move.w #$7fff, d0 */
    r->d[0] = set_word(r->d[0], 0x7FFFu);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BD9C0 movea.l #$bd5ae, a0 */
    r->a[0] = 0xBD5AEu;
    /* 0BD9C6 bra.b $bda30 */
    goto L_0BDA30;
L_0BD9C8:
    /* 0BD9C8 movem.l d2-d4/a1-a2, -(a7) */
    push_movem(m, r, 0x061Cu);
    /* 0BD9CC moveq #$0, d3 */
    r->d[3] = 0x0u;
    *cc = logic_cc(*cc, r->d[3], 32u);
    /* 0BD9CE move.w d0, d2 */
    r->d[2] = set_word(r->d[2], r->d[0]);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0BD9D0 move.w d1, d4 */
    r->d[4] = set_word(r->d[4], r->d[1]);
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0BD9D2 sub.w $998(a5), d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], rd16(m, r->a[5] + 0x998u), 16u, 1, 1));
    /* 0BD9D6 asr.w #$2, d4 */
    r->d[4] = set_word(r->d[4], shift(cc, r->d[4], 0x2u, 16u, SHIFT_ASR));
    /* 0BD9D8 cmp.w $99c(a5), d4 */
    (void)alu(cc, r->d[4], rd16(m, r->a[5] + 0x99Cu), 16u, 1, 0);
    /* 0BD9DC bcc.b $bd9bc */
    if (!(*cc & CARRY))
        goto L_0BD9BC;
    /* 0BD9DE move.w d0, d4 */
    r->d[4] = set_word(r->d[4], r->d[0]);
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0BD9E0 sub.w $99a(a5), d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], rd16(m, r->a[5] + 0x99Au), 16u, 1, 1));
    /* 0BD9E4 asr.w #$1, d4 */
    r->d[4] = set_word(r->d[4], shift(cc, r->d[4], 0x1u, 16u, SHIFT_ASR));
    /* 0BD9E6 cmp.w $99e(a5), d4 */
    (void)alu(cc, r->d[4], rd16(m, r->a[5] + 0x99Eu), 16u, 1, 0);
    /* 0BD9EA bcc.b $bd9bc */
    if (!(*cc & CARRY))
        goto L_0BD9BC;
    /* 0BD9EC movea.l $990(a5), a0 */
    r->a[0] = rd32(m, r->a[5] + 0x990u);
    /* 0BD9F0 bra.b $bda1a */
    goto L_0BDA1A;
L_0BDA1A:
    /* 0BDA1A move.w (a0, d4.w * 2), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[0] + ((int16_t)r->d[4] * 2)));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0BDA1E neg.w d4 */
    r->d[4] = set_word(r->d[4], alu(cc, 0u, r->d[4], 16u, 1, 1));
    /* 0BDA20 adda.w -$2(a0, d4.w), a0 */
    r->a[0] += rd16(m, r->a[0] + ((int16_t)r->d[4] * 2) - 0x2u);
    /* 0BDA24 subq.w #$4, a0 */
    r->a[0] -= 0x4u;
L_0BDA26:
    /* 0BDA26 addq.w #$4, a0 */
    r->a[0] += 0x4u;
    /* 0BDA28 cmp.w (a0), d1 */
    (void)alu(cc, r->d[1], rd16(m, r->a[0]), 16u, 1, 0);
    /* 0BDA2A bgt.b $bda26 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0BDA26;
    /* 0BDA2C move.w (a0)+, d0 */
    value = rd16(m, r->a[0]);
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], value);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BDA2E adda.w (a0), a0 */
    r->a[0] += rd16(m, r->a[0]);
L_0BDA30:
    /* 0BDA30 lea.l $41b81c.l, a2 */
    r->a[2] = 0x41B81Cu;
    /* 0BDA36 tst.w d3 */
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0BDA38 bne.b $bda8e */
    if (!(*cc & ZERO))
        goto L_0BDA8E;
    /* 0BDA3A move.w $41b818.l, d3 */
    r->d[3] = set_word(r->d[3], rd16(m, 0x41B818u));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0BDA40 bmi.w $bdada */
    if ((*cc & NEGATIVE))
        goto L_0BDADA;
L_0BDA44:
    /* 0BDA44 movea.l (a2)+, a1 */
    value = rd32(m, r->a[2]);
    r->a[2] += 4u;
    r->a[1] = value;
    /* 0BDA46 tst.l $24(a1) */
    *cc = logic_cc(*cc, rd32(m, r->a[1] + 0x24u), 32u);
    /* 0BDA4A beq.b $bda68 */
    if ((*cc & ZERO))
        goto L_0BDA68;
    /* 0BDA4C cmp2.w $2c(a1), d2 */
    *cc = range_cc(m, *cc, r->a[1] + 0x2Cu, (int32_t)(int16_t)(r->d[2]), 16u);
    /* 0BDA52 bcs.b $bda68 */
    if ((*cc & CARRY))
        goto L_0BDA68;
    /* 0BDA54 cmp.w $24(a1), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[1] + 0x24u), 16u, 1, 0);
    /* 0BDA58 ble.b $bda68 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0BDA68;
    /* 0BDA5A cmp.w $24(a1), d1 */
    (void)alu(cc, r->d[1], rd16(m, r->a[1] + 0x24u), 16u, 1, 0);
    /* 0BDA5E bgt.b $bda68 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0BDA68;
    /* 0BDA60 move.w $24(a1), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x24u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BDA64 lea.l $2c(a1), a0 */
    r->a[0] = r->a[1] + 0x2Cu;
L_0BDA68:
    /* 0BDA68 cmp2.w $3c(a1), d2 */
    *cc = range_cc(m, *cc, r->a[1] + 0x3Cu, (int32_t)(int16_t)(r->d[2]), 16u);
    /* 0BDA6E bcs.b $bda84 */
    if ((*cc & CARRY))
        goto L_0BDA84;
    /* 0BDA70 cmp.w $34(a1), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[1] + 0x34u), 16u, 1, 0);
    /* 0BDA74 ble.b $bda84 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0BDA84;
    /* 0BDA76 cmp.w $34(a1), d1 */
    (void)alu(cc, r->d[1], rd16(m, r->a[1] + 0x34u), 16u, 1, 0);
    /* 0BDA7A bgt.b $bda84 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0BDA84;
    /* 0BDA7C move.w $34(a1), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x34u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BDA80 lea.l $3c(a1), a0 */
    r->a[0] = r->a[1] + 0x3Cu;
L_0BDA84:
    /* 0BDA84 dbra d3, $bda44 */
    if (!(0)) {
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));
        if ((uint16_t)r->d[3] != 0xFFFFu)
            goto L_0BDA44;
    }
    /* 0BDA88 movem.l (a7)+, d2-d4/a1-a2 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    /* 0BDA8C rts */
    r->a[7] += 4u;
    return 0;
L_0BDA8E:
    /* 0BDA8E move.w $41b818.l, d3 */
    r->d[3] = set_word(r->d[3], rd16(m, 0x41B818u));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0BDA94 bmi.b $bdada */
    if ((*cc & NEGATIVE))
        goto L_0BDADA;
L_0BDA96:
    /* 0BDA96 movea.l (a2)+, a1 */
    value = rd32(m, r->a[2]);
    r->a[2] += 4u;
    r->a[1] = value;
    /* 0BDA98 tst.l $24(a1) */
    *cc = logic_cc(*cc, rd32(m, r->a[1] + 0x24u), 32u);
    /* 0BDA9C beq.b $bdaba */
    if ((*cc & ZERO))
        goto L_0BDABA;
    /* 0BDA9E cmp2.w $24(a1), d2 */
    *cc = range_cc(m, *cc, r->a[1] + 0x24u, (int32_t)(int16_t)(r->d[2]), 16u);
    /* 0BDAA4 bcs.b $bdaba */
    if ((*cc & CARRY))
        goto L_0BDABA;
    /* 0BDAA6 cmp.w $2c(a1), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[1] + 0x2Cu), 16u, 1, 0);
    /* 0BDAAA ble.b $bdaba */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0BDABA;
    /* 0BDAAC cmp.w $2c(a1), d1 */
    (void)alu(cc, r->d[1], rd16(m, r->a[1] + 0x2Cu), 16u, 1, 0);
    /* 0BDAB0 bgt.b $bdaba */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0BDABA;
    /* 0BDAB2 move.w $2c(a1), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x2Cu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BDAB6 lea.l $24(a1), a0 */
    r->a[0] = r->a[1] + 0x24u;
L_0BDABA:
    /* 0BDABA cmp2.w $34(a1), d2 */
    *cc = range_cc(m, *cc, r->a[1] + 0x34u, (int32_t)(int16_t)(r->d[2]), 16u);
    /* 0BDAC0 bcs.b $bdad6 */
    if ((*cc & CARRY))
        goto L_0BDAD6;
    /* 0BDAC2 cmp.w $3c(a1), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[1] + 0x3Cu), 16u, 1, 0);
    /* 0BDAC6 ble.b $bdad6 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0BDAD6;
    /* 0BDAC8 cmp.w $3c(a1), d1 */
    (void)alu(cc, r->d[1], rd16(m, r->a[1] + 0x3Cu), 16u, 1, 0);
    /* 0BDACC bgt.b $bdad6 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0BDAD6;
    /* 0BDACE move.w $3c(a1), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x3Cu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BDAD2 lea.l $34(a1), a0 */
    r->a[0] = r->a[1] + 0x34u;
L_0BDAD6:
    /* 0BDAD6 dbra d3, $bda96 */
    if (!(0)) {
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));
        if ((uint16_t)r->d[3] != 0xFFFFu)
            goto L_0BDA96;
    }
L_0BDADA:
    /* 0BDADA movem.l (a7)+, d2-d4/a1-a2 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    /* 0BDADE rts */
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

static int rom_0C3DF8(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 0C3DF8 tst.w $80(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x80u), 16u);
    /* 0C3DFC beq.w $c3ed6 */
    if ((*cc & ZERO))
        goto L_0C3ED6;
    /* 0C3E00 bftst ([$9c, a4], $20){12:1} */
    address = rd32(m, r->a[4] + 0x9Cu) + 0x20u;
    value = memory_field(m, address, (int32_t)12u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0C3E0A beq.w $c3ed6 */
    if ((*cc & ZERO))
        goto L_0C3ED6;
    /* 0C3E0E tst.w $106(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x106u), 16u);
    /* 0C3E12 bgt.b $c3e20 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C3E20;
    /* 0C3E14 clr.w $80(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x80u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3E18 clr.w $106(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x106u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3E1C bra.w $c3ed6 */
    goto L_0C3ED6;
L_0C3E20:
    /* 0C3E20 subq.w #$1, $106(a4) */
    wr16(m, r->a[4] + 0x106u, alu(cc, rd16(m, r->a[4] + 0x106u), 0x1u, 16u, 1, 1));
    /* 0C3E24 bgt.b $c3e2a */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C3E2A;
    /* 0C3E26 clr.w $106(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x106u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C3E2A:
    /* 0C3E2A move.w $6a(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x6Au));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C3E2E move.w d2, -(a7) */
    value = r->d[2];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3E30 move.w #$5, -(a7) */
    value = 0x5u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3E34 move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C3E38 jsr $bfa46.l */
    push_long(m, r, 0xC3E3Eu);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C3E3E move.w (a7)+, d0 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[0] = set_word(r->d[0], value);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C3E40 move.w (a7)+, d1 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[1] = set_word(r->d[1], value);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C3E42 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C3E44 eori.w #$1, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] ^ 0x1u);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C3E48 add.w $a0(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C3E4C add.w $a4(a4), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C3E50 move.w d0, $82c(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x82Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3E54 move.w d1, $82e(a4) */
    value = r->d[1];
    wr16(m, r->a[4] + 0x82Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3E58 move.l ([$ae, a4], $c), d3 */
    r->d[3] = rd32(m, rd32(m, r->a[4] + 0xAEu) + 0xCu);
    *cc = logic_cc(*cc, r->d[3], 32u);
    /* 0C3E60 andi.l #$80, d3 */
    r->d[3] = r->d[3] & 0x80u;
    *cc = logic_cc(*cc, r->d[3], 32u);
    /* 0C3E66 sne.b d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C3E68 ext.w d3 */
    r->d[3] = set_word(r->d[3], (int32_t)(int8_t)(r->d[3]));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C3E6A movem.l d0-d1, -(a7) */
    push_movem(m, r, 0x0003u);
    /* 0C3E6E tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C3E72 bne.b $c3e94 */
    if (!(*cc & ZERO))
        goto L_0C3E94;
    /* 0C3E74 move.w $82e(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x82Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C3E78 move.w $e2(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C3E7C add.w $a0(a4), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C3E80 jsr $bd9c8.l */
    push_long(m, r, 0xC3E86u);
    if (rom_0BD9C8(m, r, cc) < 0)
        return -1;
    /* 0C3E86 cmp.w $82c(a4), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[4] + 0x82Cu), 16u, 1, 0);
    /* 0C3E8A bgt.b $c3eb2 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C3EB2;
    /* 0C3E8C subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 1, 1));
    /* 0C3E8E move.w d0, $82c(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x82Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3E92 bra.b $c3eb2 */
    goto L_0C3EB2;
L_0C3E94:
    /* 0C3E94 move.w $82e(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x82Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C3E98 move.w $e2(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C3E9C add.w $a0(a4), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C3EA0 jsr $bd8a4.l */
    push_long(m, r, 0xC3EA6u);
    if (rom_0BD8A4(m, r, cc) < 0)
        return -1;
    /* 0C3EA6 cmp.w $82c(a4), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[4] + 0x82Cu), 16u, 1, 0);
    /* 0C3EAA blt.b $c3eb2 */
    if (signed_less(*cc))
        goto L_0C3EB2;
    /* 0C3EAC addq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 0, 1));
    /* 0C3EAE move.w d0, $82c(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x82Cu, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C3EB2:
    /* 0C3EB2 movem.l (a7)+, d0-d1 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    /* 0C3EB6 move.w $82c(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x82Cu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C3EBA move.l a4, -(a7) */
    value = r->a[4];
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C3EBC move.w $4e(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x4Eu);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3EC0 move.w d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3EC2 move.w d2, -(a7) */
    value = r->d[2];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3EC4 move.w d1, -(a7) */
    value = r->d[1];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3EC6 move.w d0, -(a7) */
    value = r->d[0];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3EC8 jsr $14fcdc.l */
    push_long(m, r, 0xC3ECEu);
    if (rom_14FCDC(m, r, cc) < 0)
        return -1;
    /* 0C3ECE lea.l $e(a7), a7 */
    r->a[7] = r->a[7] + 0xEu;
    /* 0C3ED2 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C3ED4 rts */
    r->a[7] += 4u;
    return 0;
L_0C3ED6:
    /* 0C3ED6 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C3ED8 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_14FCDC(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 14FCDC movem.l d0-d2/a0, -(a7) */
    push_movem(m, r, 0x0107u);
    /* 14FCE0 move.w $14(a7), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 0x14u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 14FCE4 move.w $16(a7), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[7] + 0x16u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 14FCE8 move.w $18(a7), $4dc2(a5) */
    value = rd16(m, r->a[7] + 0x18u);
    wr16(m, r->a[5] + 0x4DC2u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 14FCEE move.w $1a(a7), $4dc0(a5) */
    value = rd16(m, r->a[7] + 0x1Au);
    wr16(m, r->a[5] + 0x4DC0u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 14FCF4 move.w $1c(a7), $4dbe(a5) */
    value = rd16(m, r->a[7] + 0x1Cu);
    wr16(m, r->a[5] + 0x4DBEu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 14FCFA move.l $1e(a7), $4dc4(a5) */
    value = rd32(m, r->a[7] + 0x1Eu);
    wr32(m, r->a[5] + 0x4DC4u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 14FD00 move.w d0, -$60c6(a5) */
    value = r->d[0];
    wr16(m, r->a[5] - 0x60C6u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 14FD04 move.w d1, -$60c4(a5) */
    value = r->d[1];
    wr16(m, r->a[5] - 0x60C4u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 14FD08 move.w #$13e, -$60c2(a5) */
    value = 0x13Eu;
    wr16(m, r->a[5] - 0x60C2u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 14FD0E jsr $393c.l */
    push_long(m, r, 0x14FD14u);
    if (rom_00393C(m, r, cc) < 0)
        return -1;
    /* 14FD14 movem.l (a7)+, d0-d2/a0 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    /* 14FD18 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_1641B0(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;
    goto L_1641B0;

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
L_1641B0:
    /* 1641B0 move.l $4df0(a5), d0 */
    r->d[0] = rd32(m, r->a[5] + 0x4DF0u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 1641B4 cmpi.l #$4077be, d0 */
    (void)alu(cc, r->d[0], 0x4077BEu, 32u, 1, 0);
    /* 1641BA beq.w $1641c4 */
    if ((*cc & ZERO))
        goto L_1641C4;
    /* 1641BE move.w #$1, $cc(a4) */
    value = 0x1u;
    wr16(m, r->a[4] + 0xCCu, value);
    *cc = logic_cc(*cc, value, 16u);
L_1641C4:
    /* 1641C4 tst.w $4dee(a5) */
    *cc = logic_cc(*cc, rd16(m, r->a[5] + 0x4DEEu), 16u);
    /* 1641C8 bne.w $1641e2 */
    if (!(*cc & ZERO))
        goto L_1641E2;
    /* 1641CC subi.w #$e, $46(a4) */
    wr16(m, r->a[4] + 0x46u, alu(cc, rd16(m, r->a[4] + 0x46u), 0xEu, 16u, 1, 1));
    /* 1641D2 move.w #$1e, $52(a4) */
    value = 0x1Eu;
    wr16(m, r->a[4] + 0x52u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 1641D8 bset.b #$0, $ad(a4) */
    address = r->a[4] + 0xADu;
    value = rd8(m, address);
    *cc = (*cc & ~ZERO) | ((value & (1u << ((0x0u) & 7u))) == 0u ? ZERO : 0u);
    wr8(m, address, value | (1u << ((0x0u) & 7u)));
    /* 1641DE bra.w $1641f4 */
    goto L_1641F4;
L_1641E2:
    /* 1641E2 addi.w #$e, $46(a4) */
    wr16(m, r->a[4] + 0x46u, alu(cc, rd16(m, r->a[4] + 0x46u), 0xEu, 16u, 0, 1));
    /* 1641E8 move.w #$ffe0, $52(a4) */
    value = 0xFFE0u;
    wr16(m, r->a[4] + 0x52u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 1641EE bclr.b #$0, $ad(a4) */
    address = r->a[4] + 0xADu;
    value = rd8(m, address);
    *cc = (*cc & ~ZERO) | ((value & (1u << ((0x0u) & 7u))) == 0u ? ZERO : 0u);
    wr8(m, address, value & ~ (1u << ((0x0u) & 7u)));
L_1641F4:
    /* 1641F4 clr.w $5e(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x5Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 1641F8 move.w #$2, $4e(a4) */
    value = 0x2u;
    wr16(m, r->a[4] + 0x4Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 1641FE jsr $a6954.l */
    push_long(m, r, 0x164204u);
    if (rom_0A6954(m, r, cc) < 0)
        return -1;
    /* 164204 move.l #$0, $4(a4) */
    value = 0x0u;
    wr32(m, r->a[4] + 0x4u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 16420C tst.w $4dec(a5) */
    *cc = logic_cc(*cc, rd16(m, r->a[5] + 0x4DECu), 16u);
    /* 164210 beq.w $164236 */
    if ((*cc & ZERO))
        goto L_164236;
    /* 164214 move.w #$20, $54(a4) */
    value = 0x20u;
    wr16(m, r->a[4] + 0x54u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 16421A subi.w #$8, $4a(a4) */
    wr16(m, r->a[4] + 0x4Au, alu(cc, rd16(m, r->a[4] + 0x4Au), 0x8u, 16u, 1, 1));
    /* 164220 move.l #$16438a, $1c(a4) */
    value = 0x16438Au;
    wr32(m, r->a[4] + 0x1Cu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 164228 lea.l $34(a4), a0 */
    r->a[0] = r->a[4] + 0x34u;
    /* 16422C move.l a0, $20(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x20u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 164230 clr.w $44(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x44u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 164234 bra.b $164256 */
    goto L_164256;
L_164236:
    /* 164236 move.w #$0, $54(a4) */
    value = 0x0u;
    wr16(m, r->a[4] + 0x54u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 16423C addi.w #$a, $4a(a4) */
    wr16(m, r->a[4] + 0x4Au, alu(cc, rd16(m, r->a[4] + 0x4Au), 0xAu, 16u, 0, 1));
    /* 164242 move.l #$164350, $1c(a4) */
    value = 0x164350u;
    wr32(m, r->a[4] + 0x1Cu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 16424A lea.l $34(a4), a0 */
    r->a[0] = r->a[4] + 0x34u;
    /* 16424E move.l a0, $20(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x20u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 164252 clr.w $44(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x44u, value);
    *cc = logic_cc(*cc, value, 16u);
L_164256:
    /* 164256 jmp $3a4a.l */
    goto L_003A4A;
}

int Ea_0C3DF8(const f3mem_t *m, f3regs_t *r)
{
    unsigned cc = r->sr & 0x1Fu;
    return rom_0C3DF8(m, r, &cc);
}
