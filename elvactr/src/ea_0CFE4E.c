/* ROM 0x0CFE4E: Cull and enqueue a stage sprite and maintain its attached object. */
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

static int rom_0BE090(const f3mem_t *m, f3regs_t *r, unsigned *cc);

static int rom_0BE090(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0BE090 movem.l d0-d2/a0-a1, -(a7) */
    push_movem(m, r, 0x0307u);
    /* 0BE094 lea.l $41d964.l, a0 */
    r->a[0] = 0x41D964u;
    /* 0BE09A move.w $41d922.l, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x41D922u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BE0A0 moveq #$f, d1 */
    r->d[1] = 0xFu;
    *cc = logic_cc(*cc, r->d[1], 32u);
L_0BE0A2:
    /* 0BE0A2 addq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 0, 1));
    /* 0BE0A4 andi.w #$f, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFu);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BE0A8 move.w d0, d2 */
    r->d[2] = set_word(r->d[2], r->d[0]);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0BE0AA lsl.w #$5, d2 */
    r->d[2] = set_word(r->d[2], shift(cc, r->d[2], 0x5u, 16u, SHIFT_LSL));
    /* 0BE0AC tst.b (a0, d2.w) */
    *cc = logic_cc(*cc, rd8(m, r->a[0] + (int16_t)r->d[2]), 8u);
    /* 0BE0B0 beq.b $be0c0 */
    if ((*cc & ZERO))
        goto L_0BE0C0;
    /* 0BE0B2 dbra d1, $be0a2 */
    if (!(0)) {
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));
        if ((uint16_t)r->d[1] != 0xFFFFu)
            goto L_0BE0A2;
    }
    /* 0BE0B6 clr.l $18(a7) */
    value = 0u;
    wr32(m, r->a[7] + 0x18u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BE0BA movem.l (a7)+, d0-d2/a0-a1 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    /* 0BE0BE rts */
    r->a[7] += 4u;
    return 0;
L_0BE0C0:
    /* 0BE0C0 adda.w d2, a0 */
    r->a[0] += (int32_t)(int16_t)(r->d[2]);
    /* 0BE0C2 move.w d0, $41d922.l */
    value = r->d[0];
    wr16(m, 0x41D922u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BE0C8 addq.w #$1, $41d920.l */
    wr16(m, 0x41D920u, alu(cc, rd16(m, 0x41D920u), 0x1u, 16u, 0, 1));
    /* 0BE0CE lea.l $41d924.l, a1 */
    r->a[1] = 0x41D924u;
    /* 0BE0D4 move.w $41d920.l, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x41D920u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BE0DA move.l a0, (a1, d0.w * 4) */
    value = r->a[0];
    wr32(m, r->a[1] + ((int16_t)r->d[0] * 4), value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BE0DE move.l a0, $18(a7) */
    value = r->a[0];
    wr32(m, r->a[7] + 0x18u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BE0E2 movem.l (a7)+, d0-d2/a0-a1 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    /* 0BE0E6 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0CFE4E(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0CFE4E move.w $a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xAu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0CFE52 move.w $c(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xCu));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0CFE56 sub.w $1bc4(a5), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[5] + 0x1BC4u), 16u, 1, 1));
    /* 0CFE5A sub.w $1bc6(a5), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[5] + 0x1BC6u), 16u, 1, 1));
    /* 0CFE5E movea.l $12(a4), a3 */
    r->a[3] = rd32(m, r->a[4] + 0x12u);
    /* 0CFE62 move.l -$8(a3), d2 */
    r->d[2] = rd32(m, r->a[3] - 0x8u);
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0CFE66 add.w d1, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], r->d[1], 16u, 0, 1));
    /* 0CFE68 blt.w $cffba */
    if (signed_less(*cc))
        goto L_0CFFBA;
    /* 0CFE6C swap d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0CFE6E add.w d1, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], r->d[1], 16u, 0, 1));
    /* 0CFE70 cmpi.w #$e8, d2 */
    (void)alu(cc, r->d[2], 0xE8u, 16u, 1, 0);
    /* 0CFE74 bge.w $cffba */
    if (!signed_less(*cc))
        goto L_0CFFBA;
    /* 0CFE78 move.l -$c(a3), d2 */
    r->d[2] = rd32(m, r->a[3] - 0xCu);
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0CFE7C add.w d0, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], r->d[0], 16u, 0, 1));
    /* 0CFE7E blt.w $cffba */
    if (signed_less(*cc))
        goto L_0CFFBA;
    /* 0CFE82 swap d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0CFE84 add.w d0, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], r->d[0], 16u, 0, 1));
    /* 0CFE86 cmpi.w #$140, d2 */
    (void)alu(cc, r->d[2], 0x140u, 16u, 1, 0);
    /* 0CFE8A bge.w $cffba */
    if (!signed_less(*cc))
        goto L_0CFFBA;
    /* 0CFE8E movem.l d0-d2, -(a7) */
    push_movem(m, r, 0x0007u);
    /* 0CFE92 move.w (a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4]));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0CFE94 ble.w $cff1e */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0CFF1E;
    /* 0CFE98 cmpi.w #$3ff, d3 */
    (void)alu(cc, r->d[3], 0x3FFu, 16u, 1, 0);
    /* 0CFE9C beq.b $cfeb8 */
    if ((*cc & ZERO))
        goto L_0CFEB8;
    /* 0CFE9E andi.w #$200, d3 */
    r->d[3] = set_word(r->d[3], r->d[3] & 0x200u);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0CFEA2 bne.b $cff1e */
    if (!(*cc & ZERO))
        goto L_0CFF1E;
    /* 0CFEA4 ori.w #$200, (a4) */
    value = rd16(m, r->a[4]) | 0x200u;
    wr16(m, r->a[4], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0CFEA8 move.l $18(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x18u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0CFEAC ble.b $cff1e */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0CFF1E;
    /* 0CFEAE movea.l d0, a0 */
    r->a[0] = r->d[0];
    /* 0CFEB0 move.w #$ffff, $18(a0) */
    value = 0xFFFFu;
    wr16(m, r->a[0] + 0x18u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0CFEB6 bra.b $cff1e */
    goto L_0CFF1E;
L_0CFEB8:
    /* 0CFEB8 subq.w #$4, a7 */
    r->a[7] -= 0x4u;
    /* 0CFEBA jsr $be090.l */
    push_long(m, r, 0xCFEC0u);
    if (rom_0BE090(m, r, cc) < 0)
        return -1;
    /* 0CFEC0 movea.l (a7)+, a0 */
    value = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[0] = value;
    /* 0CFEC2 beq.b $cff1e */
    if ((*cc & ZERO))
        goto L_0CFF1E;
    /* 0CFEC4 move.l a0, $18(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x18u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0CFEC8 move.l #$cffc0, $4(a0) */
    value = 0xCFFC0u;
    wr32(m, r->a[0] + 0x4u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0CFED0 move.w #$101, (a0) */
    value = 0x101u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0CFED4 clr.w $18(a0) */
    value = 0u;
    wr16(m, r->a[0] + 0x18u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0CFED8 move.w -$c(a3), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] - 0xCu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0CFEDC add.w -$a(a3), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[3] - 0xAu), 16u, 0, 1));
    /* 0CFEE0 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0CFEE2 add.w $a(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xAu), 16u, 0, 1));
    /* 0CFEE6 move.w d0, $a(a0) */
    value = r->d[0];
    wr16(m, r->a[0] + 0xAu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0CFEEA move.w -$8(a3), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] - 0x8u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0CFEEE add.w -$6(a3), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[3] - 0x6u), 16u, 0, 1));
    /* 0CFEF2 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0CFEF4 add.w $c(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xCu), 16u, 0, 1));
    /* 0CFEF8 move.w d0, $c(a0) */
    value = r->d[0];
    wr16(m, r->a[0] + 0xCu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0CFEFC move.w #$ffff, $16(a0) */
    value = 0xFFFFu;
    wr16(m, r->a[0] + 0x16u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0CFF02 move.b $1e(a4), $1e(a0) */
    value = rd8(m, r->a[4] + 0x1Eu);
    wr8(m, r->a[0] + 0x1Eu, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 0CFF08 move.l #$4077be, $1a(a0) */
    value = 0x4077BEu;
    wr32(m, r->a[0] + 0x1Au, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0CFF10 cmpa.l -$804(a5), a4 */
    (void)alu(cc, r->a[4], rd32(m, r->a[5] - 0x804u), 32u, 1, 0);
    /* 0CFF14 beq.b $cff1e */
    if ((*cc & ZERO))
        goto L_0CFF1E;
    /* 0CFF16 move.l #$40809a, $1a(a0) */
    value = 0x40809Au;
    wr32(m, r->a[0] + 0x1Au, value);
    *cc = logic_cc(*cc, value, 32u);
L_0CFF1E:
    /* 0CFF1E movem.l (a7)+, d0-d2 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 0CFF22 move.w $10(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x10u));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0CFF26 movea.l (a3, d3.w * 4), a0 */
    r->a[0] = rd32(m, r->a[3] + ((int16_t)r->d[3] * 4));
    /* 0CFF2A move.w $2(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x2u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0CFF2E moveq #$6, d3 */
    r->d[3] = 0x6u;
    *cc = logic_cc(*cc, r->d[3], 32u);
    /* 0CFF30 tst.w $10(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x10u), 16u);
    /* 0CFF34 beq.b $cff80 */
    if ((*cc & ZERO))
        goto L_0CFF80;
    /* 0CFF36 movea.l -$4(a3), a1 */
    r->a[1] = rd32(m, r->a[3] - 0x4u);
    /* 0CFF3A move.w d0, d4 */
    r->d[4] = set_word(r->d[4], r->d[0]);
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0CFF3C add.w -$c(a3), d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], rd16(m, r->a[3] - 0xCu), 16u, 0, 1));
    /* 0CFF40 subq.w #$4, d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], 0x4u, 16u, 1, 1));
    /* 0CFF42 andi.w #$7, d3 */
    r->d[3] = set_word(r->d[3], r->d[3] & 0x7u);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0CFF46 lea.l $1cf0(a5), a2 */
    r->a[2] = r->a[5] + 0x1CF0u;
    /* 0CFF4A lea.l (a2, d3.w * 2), a2 */
    r->a[2] = r->a[2] + ((int16_t)r->d[3] * 2);
    /* 0CFF4E tst.w (a2) */
    *cc = logic_cc(*cc, rd16(m, r->a[2]), 16u);
    /* 0CFF50 beq.b $cff7e */
    if ((*cc & ZERO))
        goto L_0CFF7E;
    /* 0CFF52 subq.w #$1, (a2) */
    wr16(m, r->a[2], alu(cc, rd16(m, r->a[2]), 0x1u, 16u, 1, 1));
    /* 0CFF54 lea.l $1d00(a5), a2 */
    r->a[2] = r->a[5] + 0x1D00u;
    /* 0CFF58 lea.l (a2, d3.w * 4), a2 */
    r->a[2] = r->a[2] + ((int16_t)r->d[3] * 4);
    /* 0CFF5C move.l a2, d3 */
    r->d[3] = r->a[2];
    *cc = logic_cc(*cc, r->d[3], 32u);
    /* 0CFF5E movea.l (a2), a2 */
    r->a[2] = rd32(m, r->a[2]);
    /* 0CFF60 move.w #$0, -(a2) */
    value = 0x0u;
    r->a[2] -= 2u;
    wr16(m, r->a[2], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0CFF64 move.w #$0, -(a2) */
    value = 0x0u;
    r->a[2] -= 2u;
    wr16(m, r->a[2], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0CFF68 move.w #$48, -(a2) */
    value = 0x48u;
    r->a[2] -= 2u;
    wr16(m, r->a[2], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0CFF6C move.w d1, -(a2) */
    value = r->d[1];
    r->a[2] -= 2u;
    wr16(m, r->a[2], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0CFF6E move.w d4, -(a2) */
    value = r->d[4];
    r->a[2] -= 2u;
    wr16(m, r->a[2], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0CFF70 move.w #$0, -(a2) */
    value = 0x0u;
    r->a[2] -= 2u;
    wr16(m, r->a[2], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0CFF74 move.w #$0, -(a2) */
    value = 0x0u;
    r->a[2] -= 2u;
    wr16(m, r->a[2], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0CFF78 move.l a1, -(a2) */
    value = r->a[1];
    r->a[2] -= 4u;
    wr32(m, r->a[2], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0CFF7A move.l a2, (d3.l) */
    value = r->a[2];
    wr32(m, r->d[3], value);
    *cc = logic_cc(*cc, value, 32u);
L_0CFF7E:
    /* 0CFF7E moveq #$3, d3 */
    r->d[3] = 0x3u;
    *cc = logic_cc(*cc, r->d[3], 32u);
L_0CFF80:
    /* 0CFF80 andi.w #$7, d3 */
    r->d[3] = set_word(r->d[3], r->d[3] & 0x7u);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0CFF84 lea.l $1cf0(a5), a2 */
    r->a[2] = r->a[5] + 0x1CF0u;
    /* 0CFF88 lea.l (a2, d3.w * 2), a2 */
    r->a[2] = r->a[2] + ((int16_t)r->d[3] * 2);
    /* 0CFF8C tst.w (a2) */
    *cc = logic_cc(*cc, rd16(m, r->a[2]), 16u);
    /* 0CFF8E beq.b $cffba */
    if ((*cc & ZERO))
        goto L_0CFFBA;
    /* 0CFF90 subq.w #$1, (a2) */
    wr16(m, r->a[2], alu(cc, rd16(m, r->a[2]), 0x1u, 16u, 1, 1));
    /* 0CFF92 lea.l $1d00(a5), a2 */
    r->a[2] = r->a[5] + 0x1D00u;
    /* 0CFF96 lea.l (a2, d3.w * 4), a2 */
    r->a[2] = r->a[2] + ((int16_t)r->d[3] * 4);
    /* 0CFF9A move.l a2, d3 */
    r->d[3] = r->a[2];
    *cc = logic_cc(*cc, r->d[3], 32u);
    /* 0CFF9C movea.l (a2), a2 */
    r->a[2] = rd32(m, r->a[2]);
    /* 0CFF9E move.w #$0, -(a2) */
    value = 0x0u;
    r->a[2] -= 2u;
    wr16(m, r->a[2], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0CFFA2 move.w #$0, -(a2) */
    value = 0x0u;
    r->a[2] -= 2u;
    wr16(m, r->a[2], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0CFFA6 move.w d2, -(a2) */
    value = r->d[2];
    r->a[2] -= 2u;
    wr16(m, r->a[2], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0CFFA8 move.w d1, -(a2) */
    value = r->d[1];
    r->a[2] -= 2u;
    wr16(m, r->a[2], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0CFFAA move.w d0, -(a2) */
    value = r->d[0];
    r->a[2] -= 2u;
    wr16(m, r->a[2], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0CFFAC move.w #$0, -(a2) */
    value = 0x0u;
    r->a[2] -= 2u;
    wr16(m, r->a[2], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0CFFB0 move.w #$0, -(a2) */
    value = 0x0u;
    r->a[2] -= 2u;
    wr16(m, r->a[2], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0CFFB4 move.l a0, -(a2) */
    value = r->a[0];
    r->a[2] -= 4u;
    wr32(m, r->a[2], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0CFFB6 move.l a2, (d3.l) */
    value = r->a[2];
    wr32(m, r->d[3], value);
    *cc = logic_cc(*cc, value, 32u);
L_0CFFBA:
    /* 0CFFBA move.b (a4), $1(a4) */
    value = rd8(m, r->a[4]);
    wr8(m, r->a[4] + 0x1u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 0CFFBE rts */
    r->a[7] += 4u;
    return 0;
}

int Ea_0CFE4E(const f3mem_t *m, f3regs_t *r)
{
    unsigned cc = r->sr & 0x1Fu;
    return rom_0CFE4E(m, r, &cc);
}
