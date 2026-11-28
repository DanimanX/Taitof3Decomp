/* ROM 0x154E0C: Integrate object motion, probe the stage floor, and dispatch the next tick. */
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

static int rom_003AA0(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_003AA6(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_154EEE(const f3mem_t *m, f3regs_t *r, unsigned *cc);

static int rom_003AA0(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;

    /* 003AA0 movea.l $14(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x14u);
    /* 003AA4 jmp (a0) */
    address = r->a[0];
    switch (address) {
    case 0x003AA6u:
        return rom_003AA6(m, r, cc);
    case 0x003AACu:
        return Ea_003AAC(m, r);
    default:
        return -1;
    }
}

static int rom_003AA6(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;

    /* 003AA6 movea.l $18(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x18u);
    /* 003AAA jmp (a0) */
    address = r->a[0];
    switch (address) {
    case 0x154EEEu:
        return rom_154EEE(m, r, cc);
    default:
        return -1;
    }
}

static int rom_154E0C(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;
    goto L_154E0C;

L_003A9A:
    /* 003A9A movea.l $10(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x10u);
    /* 003A9E jmp (a0) */
    address = r->a[0];
    switch (address) {
    case 0x003AA0u:
        return rom_003AA0(m, r, cc);
    default:
        return -1;
    }
L_154E0C:
    /* 154E0C move.l $90(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x90u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 154E10 tst.w $68(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x68u), 16u);
    /* 154E14 bne.w $154e20 */
    if (!(*cc & ZERO))
        goto L_154E20;
    /* 154E18 neg.l $90(a4) */
    wr32(m, r->a[4] + 0x90u, alu(cc, 0u, rd32(m, r->a[4] + 0x90u), 32u, 1, 1));
    /* 154E1C move.l $90(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x90u);
    *cc = logic_cc(*cc, r->d[0], 32u);
L_154E20:
    /* 154E20 sub.l d0, $68(a4) */
    wr32(m, r->a[4] + 0x68u, alu(cc, rd32(m, r->a[4] + 0x68u), r->d[0], 32u, 1, 1));
    /* 154E24 move.w $bc(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xBCu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 154E28 cmp.w $4a(a4), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[4] + 0x4Au), 16u, 1, 0);
    /* 154E2C bge.w $154e5a */
    if (!signed_less(*cc))
        goto L_154E5A;
    /* 154E30 subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 1, 1));
    /* 154E32 move.w d0, $4a(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x4Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 154E36 neg.l $90(a4) */
    wr32(m, r->a[4] + 0x90u, alu(cc, 0u, rd32(m, r->a[4] + 0x90u), 32u, 1, 1));
    /* 154E3A move.l $de(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xDEu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 154E3E asr.l #$2, d0 */
    r->d[0] = shift(cc, r->d[0], 0x2u, 32u, SHIFT_ASR);
    /* 154E40 sub.l d0, $de(a4) */
    wr32(m, r->a[4] + 0xDEu, alu(cc, rd32(m, r->a[4] + 0xDEu), r->d[0], 32u, 1, 1));
    /* 154E44 move.l $de(a4), $68(a4) */
    value = rd32(m, r->a[4] + 0xDEu);
    wr32(m, r->a[4] + 0x68u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 154E4A move.l $da(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xDAu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 154E4E asr.l #$2, d0 */
    r->d[0] = shift(cc, r->d[0], 0x2u, 32u, SHIFT_ASR);
    /* 154E50 sub.l d0, $da(a4) */
    wr32(m, r->a[4] + 0xDAu, alu(cc, rd32(m, r->a[4] + 0xDAu), r->d[0], 32u, 1, 1));
    /* 154E54 move.l $da(a4), $64(a4) */
    value = rd32(m, r->a[4] + 0xDAu);
    wr32(m, r->a[4] + 0x64u, value);
    *cc = logic_cc(*cc, value, 32u);
L_154E5A:
    /* 154E5A move.w $46(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x46u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 154E5E tst.l $64(a4) */
    *cc = logic_cc(*cc, rd32(m, r->a[4] + 0x64u), 32u);
    /* 154E62 bpl.w $154e7a */
    if (!(*cc & NEGATIVE))
        goto L_154E7A;
    /* 154E66 cmp.w $be(a4), d1 */
    (void)alu(cc, r->d[1], rd16(m, r->a[4] + 0xBEu), 16u, 1, 0);
    /* 154E6A bgt.w $154e8e */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_154E8E;
    /* 154E6E tst.w $c2(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0xC2u), 16u);
    /* 154E72 beq.w $154e8e */
    if ((*cc & ZERO))
        goto L_154E8E;
    /* 154E76 bra.w $154ee2 */
    goto L_154EE2;
L_154E7A:
    /* 154E7A cmp.w $c0(a4), d1 */
    (void)alu(cc, r->d[1], rd16(m, r->a[4] + 0xC0u), 16u, 1, 0);
    /* 154E7E blt.w $154e8e */
    if (signed_less(*cc))
        goto L_154E8E;
    /* 154E82 tst.w $c4(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0xC4u), 16u);
    /* 154E86 beq.w $154e8e */
    if ((*cc & ZERO))
        goto L_154E8E;
    /* 154E8A bra.w $154ee2 */
    goto L_154EE2;
L_154E8E:
    /* 154E8E move.l $64(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0x64u);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 154E92 add.l d1, $46(a4) */
    wr32(m, r->a[4] + 0x46u, alu(cc, rd32(m, r->a[4] + 0x46u), r->d[1], 32u, 0, 1));
    /* 154E96 move.w $46(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x46u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 154E9A move.w $4a(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x4Au));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 154E9E jsr $bd8ce.l */
    push_long(m, r, 0x154EA4u);
    if (Ea_0BD8CE(m, r) < 0)
        return -1;
    /* 154EA4 move.w d0, d2 */
    r->d[2] = set_word(r->d[2], r->d[0]);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 154EA6 move.w $46(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x46u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 154EAA move.w $4a(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x4Au));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 154EAE jsr $bd9f2.l */
    push_long(m, r, 0x154EB4u);
    if (Ea_0BD9F2(m, r) < 0)
        return -1;
    /* 154EB4 move.w d0, $bc(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0xBCu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 154EB8 move.l $68(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x68u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 154EBC tst.l $90(a4) */
    *cc = logic_cc(*cc, rd32(m, r->a[4] + 0x90u), 32u);
    /* 154EC0 blt.w $154ecc */
    if (signed_less(*cc))
        goto L_154ECC;
    /* 154EC4 sub.l d0, $4a(a4) */
    wr32(m, r->a[4] + 0x4Au, alu(cc, rd32(m, r->a[4] + 0x4Au), r->d[0], 32u, 1, 1));
    /* 154EC8 bra.w $154ed0 */
    goto L_154ED0;
L_154ECC:
    /* 154ECC add.l d0, $4a(a4) */
    wr32(m, r->a[4] + 0x4Au, alu(cc, rd32(m, r->a[4] + 0x4Au), r->d[0], 32u, 0, 1));
L_154ED0:
    /* 154ED0 cmp.w $4a(a4), d2 */
    (void)alu(cc, r->d[2], rd16(m, r->a[4] + 0x4Au), 16u, 1, 0);
    /* 154ED4 bge.w $154ee2 */
    if (!signed_less(*cc))
        goto L_154EE2;
    /* 154ED8 subq.w #$1, $56(a4) */
    wr16(m, r->a[4] + 0x56u, alu(cc, rd16(m, r->a[4] + 0x56u), 0x1u, 16u, 1, 1));
    /* 154EDC jmp $3a9a.l */
    goto L_003A9A;
L_154EE2:
    /* 154EE2 move.w #$0, $56(a4) */
    value = 0x0u;
    wr16(m, r->a[4] + 0x56u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 154EE8 jmp $3a9a.l */
    goto L_003A9A;
}

static int rom_154EEE(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    goto L_154EEE;

L_003AAC:
    return Ea_003AAC(m, r);
L_003B96:
    return Ea_003B96(m, r);
L_154EEE:
    /* 154EEE tst.w $56(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x56u), 16u);
    /* 154EF2 bgt.w $154efc */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_154EFC;
    /* 154EF6 jmp $3b96.l */
    goto L_003B96;
L_154EFC:
    /* 154EFC jmp $3aac.l */
    goto L_003AAC;
}

int Ea_154E0C(const f3mem_t *m, f3regs_t *r)
{
    unsigned cc = r->sr & 0x1Fu;
    return rom_154E0C(m, r, &cc);
}
