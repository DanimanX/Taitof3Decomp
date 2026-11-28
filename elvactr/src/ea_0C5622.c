/* ROM 0x0C5622: Probe three points and queue a sprite at the detected stage surface. */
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

static int rom_0BD516(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BD546(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BD790(const f3mem_t *m, f3regs_t *r, unsigned *cc);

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

static int rom_0BD790(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0BD790 movem.l d0-d3/a0-a2, -(a7) */
    push_movem(m, r, 0x070Fu);
    /* 0BD794 move.w $20(a7), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 0x20u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BD798 sub.w $99a(a5), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[5] + 0x99Au), 16u, 1, 1));
    /* 0BD79C asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0BD79E cmp.w $99e(a5), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[5] + 0x99Eu), 16u, 1, 0);
    /* 0BD7A2 bcc.w $bd882 */
    if (!(*cc & CARRY))
        goto L_0BD882;
    /* 0BD7A6 move.w $24(a7), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7] + 0x24u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0BD7AA sub.w $998(a5), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[5] + 0x998u), 16u, 1, 1));
    /* 0BD7AE bpl.b $bd7b4 */
    if (!(*cc & NEGATIVE))
        goto L_0BD7B4;
    /* 0BD7B0 moveq #$0, d2 */
    r->d[2] = 0x0u;
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0BD7B2 bra.b $bd7c2 */
    goto L_0BD7C2;
L_0BD7B4:
    /* 0BD7B4 asr.w #$2, d2 */
    r->d[2] = set_word(r->d[2], shift(cc, r->d[2], 0x2u, 16u, SHIFT_ASR));
    /* 0BD7B6 cmp.w $99c(a5), d2 */
    (void)alu(cc, r->d[2], rd16(m, r->a[5] + 0x99Cu), 16u, 1, 0);
    /* 0BD7BA bcs.b $bd7c2 */
    if ((*cc & CARRY))
        goto L_0BD7C2;
    /* 0BD7BC move.w $99c(a5), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[5] + 0x99Cu));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0BD7C0 subq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], 0x1u, 16u, 1, 1));
L_0BD7C2:
    /* 0BD7C2 move.w $22(a7), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[7] + 0x22u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0BD7C6 sub.w $998(a5), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[5] + 0x998u), 16u, 1, 1));
    /* 0BD7CA bpl.b $bd7d0 */
    if (!(*cc & NEGATIVE))
        goto L_0BD7D0;
    /* 0BD7CC moveq #$0, d1 */
    r->d[1] = 0x0u;
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0BD7CE bra.b $bd7de */
    goto L_0BD7DE;
L_0BD7D0:
    /* 0BD7D0 asr.w #$2, d1 */
    r->d[1] = set_word(r->d[1], shift(cc, r->d[1], 0x2u, 16u, SHIFT_ASR));
    /* 0BD7D2 cmp.w $99c(a5), d1 */
    (void)alu(cc, r->d[1], rd16(m, r->a[5] + 0x99Cu), 16u, 1, 0);
    /* 0BD7D6 bcs.b $bd7de */
    if ((*cc & CARRY))
        goto L_0BD7DE;
    /* 0BD7D8 move.w $99c(a5), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x99Cu));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0BD7DC subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
L_0BD7DE:
    /* 0BD7DE movea.l $988(a5), a1 */
    r->a[1] = rd32(m, r->a[5] + 0x988u);
    /* 0BD7E2 bra.w $bd838 */
    goto L_0BD838;
L_0BD838:
    /* 0BD838 move.w (a1, d1.w * 2), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[1] + ((int16_t)r->d[1] * 2)));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0BD83C move.w (a1, d2.w * 2), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[1] + ((int16_t)r->d[2] * 2)));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0BD840 sub.w d1, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], r->d[1], 16u, 1, 1));
    /* 0BD842 move.w #$7fff, d0 */
    r->d[0] = set_word(r->d[0], 0x7FFFu);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BD846 move.w $20(a7), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[7] + 0x20u));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0BD84A movea.l #$bd5ae, a0 */
    r->a[0] = 0xBD5AEu;
    /* 0BD850 neg.w d1 */
    r->d[1] = set_word(r->d[1], alu(cc, 0u, r->d[1], 16u, 1, 1));
    /* 0BD852 subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
    /* 0BD854 add.w d1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[1], 16u, 0, 1));
L_0BD856:
    /* 0BD856 movea.l a1, a2 */
    r->a[2] = r->a[1];
    /* 0BD858 adda.w (a1, d1.w), a2 */
    r->a[2] += rd16(m, r->a[1] + (int16_t)r->d[1]);
    /* 0BD85C subq.w #$4, a2 */
    r->a[2] -= 0x4u;
L_0BD85E:
    /* 0BD85E addq.w #$4, a2 */
    r->a[2] += 0x4u;
    /* 0BD860 cmp.w (a2), d3 */
    (void)alu(cc, r->d[3], rd16(m, r->a[2]), 16u, 1, 0);
    /* 0BD862 bgt.b $bd85e */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0BD85E;
    /* 0BD864 cmp.w (a2), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[2]), 16u, 1, 0);
    /* 0BD866 ble.b $bd86e */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0BD86E;
    /* 0BD868 move.w (a2)+, d0 */
    value = rd16(m, r->a[2]);
    r->a[2] += 2u;
    r->d[0] = set_word(r->d[0], value);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BD86A lea.l (a2), a0 */
    r->a[0] = r->a[2];
    /* 0BD86C adda.w (a2), a0 */
    r->a[0] += rd16(m, r->a[2]);
L_0BD86E:
    /* 0BD86E subq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 1, 1));
    /* 0BD870 dbra d2, $bd856 */
    if (!(0)) {
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));
        if ((uint16_t)r->d[2] != 0xFFFFu)
            goto L_0BD856;
    }
    /* 0BD874 move.w d0, $20(a7) */
    value = r->d[0];
    wr16(m, r->a[7] + 0x20u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BD878 move.l a0, $22(a7) */
    value = r->a[0];
    wr32(m, r->a[7] + 0x22u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BD87C movem.l (a7)+, d0-d3/a0-a2 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[1] = rd32(m, r->a[7] + 20u);
    r->a[2] = rd32(m, r->a[7] + 24u);
    r->a[7] += 28u;
    /* 0BD880 rts */
    r->a[7] += 4u;
    return 0;
L_0BD882:
    /* 0BD882 move.w #$7fff, $20(a7) */
    value = 0x7FFFu;
    wr16(m, r->a[7] + 0x20u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BD888 move.l #$bd5ae, $22(a7) */
    value = 0xBD5AEu;
    wr32(m, r->a[7] + 0x22u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BD890 movem.l (a7)+, d0-d3/a0-a2 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[1] = rd32(m, r->a[7] + 20u);
    r->a[2] = rd32(m, r->a[7] + 24u);
    r->a[7] += 28u;
    /* 0BD894 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C5622(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C5622 moveq #$4, d2 */
    r->d[2] = 0x4u;
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C5624 moveq #$0, d3 */
    r->d[3] = 0x0u;
    *cc = logic_cc(*cc, r->d[3], 32u);
    /* 0C5626 add.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C562A add.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C562E move.w d6, d4 */
    r->d[4] = set_word(r->d[4], r->d[6]);
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0C5630 add.w d7, d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], r->d[7], 16u, 0, 1));
    /* 0C5632 move.w d3, d5 */
    r->d[5] = set_word(r->d[5], r->d[3]);
    *cc = logic_cc(*cc, r->d[5], 16u);
    /* 0C5634 asr.w #$1, d4 */
    r->d[4] = set_word(r->d[4], shift(cc, r->d[4], 0x1u, 16u, SHIFT_ASR));
    /* 0C5636 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C5638 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C563A add.w d4, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[4], 16u, 0, 1));
    /* 0C563C jsr $bd546.l */
    push_long(m, r, 0xC5642u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C5642 subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 1, 1));
    /* 0C5644 beq.w $c56c0 */
    if ((*cc & ZERO))
        goto L_0C56C0;
    /* 0C5648 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C564A move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C564C jsr $bd546.l */
    push_long(m, r, 0xC5652u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C5652 subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 1, 1));
    /* 0C5654 beq.w $c56c0 */
    if ((*cc & ZERO))
        goto L_0C56C0;
    /* 0C5658 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C565A move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C565C add.w d6, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[6], 16u, 0, 1));
    /* 0C565E jsr $bd546.l */
    push_long(m, r, 0xC5664u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C5664 subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 1, 1));
    /* 0C5666 beq.w $c56c0 */
    if ((*cc & ZERO))
        goto L_0C56C0;
    /* 0C566A subq.w #$4, d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], 0x4u, 16u, 1, 1));
    /* 0C566C move.w d2, d4 */
    r->d[4] = set_word(r->d[4], r->d[2]);
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0C566E add.w d6, d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], r->d[6], 16u, 0, 1));
    /* 0C5670 move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C5672 move.w d2, -(a7) */
    value = r->d[2];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C5674 move.w d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C5676 jsr $bd790.l */
    push_long(m, r, 0xC567Cu);
    if (rom_0BD790(m, r, cc) < 0)
        return -1;
    /* 0C567C move.w (a7)+, d0 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[0] = set_word(r->d[0], value);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C567E movea.l (a7)+, a0 */
    value = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[0] = value;
    /* 0C5680 subq.w #$1, d5 */
    r->d[5] = set_word(r->d[5], alu(cc, r->d[5], 0x1u, 16u, 1, 1));
    /* 0C5682 cmp.w d0, d5 */
    (void)alu(cc, r->d[5], r->d[0], 16u, 1, 0);
    /* 0C5684 blt.b $c56be */
    if (signed_less(*cc))
        goto L_0C56BE;
    /* 0C5686 sub.w $1bc4(a5), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[5] + 0x1BC4u), 16u, 1, 1));
    /* 0C568A sub.w $1bc6(a5), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[5] + 0x1BC6u), 16u, 1, 1));
    /* 0C568E tst.w $1cfa(a5) */
    *cc = logic_cc(*cc, rd16(m, r->a[5] + 0x1CFAu), 16u);
    /* 0C5692 beq.b $c56be */
    if ((*cc & ZERO))
        goto L_0C56BE;
    /* 0C5694 movea.l $1d14(a5), a0 */
    r->a[0] = rd32(m, r->a[5] + 0x1D14u);
    /* 0C5698 move.w #$0, -(a0) */
    value = 0x0u;
    r->a[0] -= 2u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C569C move.w #$0, -(a0) */
    value = 0x0u;
    r->a[0] -= 2u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C56A0 move.w #$c0, -(a0) */
    value = 0xC0u;
    r->a[0] -= 2u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C56A4 move.w d0, -(a0) */
    value = r->d[0];
    r->a[0] -= 2u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C56A6 move.w d2, -(a0) */
    value = r->d[2];
    r->a[0] -= 2u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C56A8 move.w #$0, -(a0) */
    value = 0x0u;
    r->a[0] -= 2u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C56AC move.w #$0, -(a0) */
    value = 0x0u;
    r->a[0] -= 2u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C56B0 move.l #$340b2, -(a0) */
    value = 0x340B2u;
    r->a[0] -= 4u;
    wr32(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C56B6 subq.w #$1, $1cfa(a5) */
    wr16(m, r->a[5] + 0x1CFAu, alu(cc, rd16(m, r->a[5] + 0x1CFAu), 0x1u, 16u, 1, 1));
    /* 0C56BA move.l a0, $1d14(a5) */
    value = r->a[0];
    wr32(m, r->a[5] + 0x1D14u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C56BE:
    /* 0C56BE rts */
    r->a[7] += 4u;
    return 0;
L_0C56C0:
    /* 0C56C0 move.w $c(a0), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0xCu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C56C4 move.w $3c(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x3Cu));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C56C8 sub.w $1bc4(a5), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[5] + 0x1BC4u), 16u, 1, 1));
    /* 0C56CC sub.w $1bc6(a5), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[5] + 0x1BC6u), 16u, 1, 1));
    /* 0C56D0 tst.w $1cfa(a5) */
    *cc = logic_cc(*cc, rd16(m, r->a[5] + 0x1CFAu), 16u);
    /* 0C56D4 beq.b $c5700 */
    if ((*cc & ZERO))
        goto L_0C5700;
    /* 0C56D6 movea.l $1d14(a5), a0 */
    r->a[0] = rd32(m, r->a[5] + 0x1D14u);
    /* 0C56DA move.w #$0, -(a0) */
    value = 0x0u;
    r->a[0] -= 2u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C56DE move.w #$0, -(a0) */
    value = 0x0u;
    r->a[0] -= 2u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C56E2 move.w #$c0, -(a0) */
    value = 0xC0u;
    r->a[0] -= 2u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C56E6 move.w d1, -(a0) */
    value = r->d[1];
    r->a[0] -= 2u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C56E8 move.w d0, -(a0) */
    value = r->d[0];
    r->a[0] -= 2u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C56EA move.w #$0, -(a0) */
    value = 0x0u;
    r->a[0] -= 2u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C56EE move.w #$0, -(a0) */
    value = 0x0u;
    r->a[0] -= 2u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C56F2 move.l #$340a6, -(a0) */
    value = 0x340A6u;
    r->a[0] -= 4u;
    wr32(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C56F8 subq.w #$1, $1cfa(a5) */
    wr16(m, r->a[5] + 0x1CFAu, alu(cc, rd16(m, r->a[5] + 0x1CFAu), 0x1u, 16u, 1, 1));
    /* 0C56FC move.l a0, $1d14(a5) */
    value = r->a[0];
    wr32(m, r->a[5] + 0x1D14u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C5700:
    /* 0C5700 rts */
    r->a[7] += 4u;
    return 0;
}

int Ea_0C5622(const f3mem_t *m, f3regs_t *r)
{
    unsigned cc = r->sr & 0x1Fu;
    return rom_0C5622(m, r, &cc);
}
