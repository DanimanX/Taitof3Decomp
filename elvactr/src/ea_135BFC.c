/* ROM 0x135BFC: Draw the mode indicator or format and display two state values. */
#include "ea_auto.h"

/* The drafts pass the condition codes between translated ROM helpers. */
enum {
    CARRY = 1u, OVERFLOW = 2u, ZERO = 4u, NEGATIVE = 8u, EXTEND = 16u
};

static uint32_t width_mask(unsigned bits)
{
    return UINT32_MAX >> (32u - bits);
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

static int rom_12C348(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_12C40A(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_12C48C(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_12C4BE(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_12D6EE(const f3mem_t *m, f3regs_t *r, unsigned *cc);

static int rom_12C348(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;

    /* 12C348 link.w a6, #$0 */
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];
    /* 12C34C movem.l d0-d7/a0-a3, -(a7) */
    push_movem(m, r, 0x0FFFu);
    /* 12C350 tst.l $8(a6) */
    *cc = logic_cc(*cc, rd32(m, r->a[6] + 0x8u), 32u);
    /* 12C354 beq.w $12c382 */
    if ((*cc & ZERO))
        goto L_12C382;
    /* 12C358 movea.l $8(a6), a1 */
    r->a[1] = rd32(m, r->a[6] + 0x8u);
    /* 12C35C move.w $18(a6), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 0x18u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 12C360 andi.w #$f, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFu);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 12C364 tst.l $12c38a(pc, d0.w) */
    *cc = logic_cc(*cc, rd32(m, 0x12C366u + ((int16_t)r->d[0] * 8) + 0x24u), 32u);
    /* 12C36C beq.w $12c382 */
    if ((*cc & ZERO))
        goto L_12C382;
    /* 12C370 movea.l $12c38a(pc, d0.w), a2 */
    r->a[2] = rd32(m, 0x12C372u + ((int16_t)r->d[0] * 8) + 0x18u);
    /* 12C378 movea.l $12c38e(pc, d0.w), a0 */
    r->a[0] = rd32(m, 0x12C37Au + ((int16_t)r->d[0] * 8) + 0x14u);
    /* 12C380 jsr (a2) */
    address = r->a[2];
    push_long(m, r, 0x12C382u);
    switch (address) {
    case 0x12C40Au:
        if (rom_12C40A(m, r, cc) < 0)
            return -1;
        break;
    case 0x12C48Cu:
        if (rom_12C48C(m, r, cc) < 0)
            return -1;
        break;
    case 0x12C4BEu:
        if (rom_12C4BE(m, r, cc) < 0)
            return -1;
        break;
    default:
        return -1;
    }
L_12C382:
    /* 12C382 movem.l (a7)+, d0-d7/a0-a3 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->d[6] = rd32(m, r->a[7] + 24u);
    r->d[7] = rd32(m, r->a[7] + 28u);
    r->a[0] = rd32(m, r->a[7] + 32u);
    r->a[1] = rd32(m, r->a[7] + 36u);
    r->a[2] = rd32(m, r->a[7] + 40u);
    r->a[3] = rd32(m, r->a[7] + 44u);
    r->a[7] += 48u;
    /* 12C386 unlk a6 */
    r->a[7] = r->a[6];
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 12C388 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_12C40A(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 12C40A clr.l d0 */
    r->d[0] = 0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 12C40C clr.l d1 */
    r->d[1] = 0u;
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 12C40E move.w $c(a6), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 0xCu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 12C412 move.w $e(a6), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] + 0xEu));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 12C416 move.w $12(a6), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[6] + 0x12u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 12C41A not.w d2 */
    r->d[2] = set_word(r->d[2], ~r->d[2]);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 12C41C andi.w #$ff, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] & 0xFFu);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 12C420 addq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], 0x1u, 16u, 0, 1));
L_12C422:
    /* 12C422 move.b (a1)+, d4 */
    value = rd8(m, r->a[1]);
    r->a[1] += 1u;
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[4], 8u);
    /* 12C424 beq.w $12c48a */
    if ((*cc & ZERO))
        goto L_12C48A;
    /* 12C428 ext.w d4 */
    r->d[4] = set_word(r->d[4], (int32_t)(int8_t)(r->d[4]));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 12C42A subi.w #$20, d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], 0x20u, 16u, 1, 1));
    /* 12C42E lsl.w #$4, d4 */
    r->d[4] = set_word(r->d[4], shift(cc, r->d[4], 0x4u, 16u, SHIFT_LSL));
    /* 12C430 lea.l (a0, d4.w), a2 */
    r->a[2] = r->a[0] + (int16_t)r->d[4];
    /* 12C434 move.w $4(a2), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[2] + 0x4u));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 12C438 muls.w d2, d4 */
    r->d[4] = (int16_t)r->d[4] * (int32_t)(int16_t)(r->d[2]);
    *cc = logic_cc(*cc, r->d[4], 32u);
    /* 12C43A asr.l #$8, d4 */
    r->d[4] = shift(cc, r->d[4], 0x8u, 32u, SHIFT_ASR);
    /* 12C43C add.w d0, d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], r->d[0], 16u, 0, 1));
    /* 12C43E move.w $16(a6), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[6] + 0x16u));
    *cc = logic_cc(*cc, r->d[6], 16u);
    /* 12C442 andi.w #$7, d6 */
    r->d[6] = set_word(r->d[6], r->d[6] & 0x7u);
    *cc = logic_cc(*cc, r->d[6], 16u);
    /* 12C446 lea.l $1cf0(a5), a3 */
    r->a[3] = r->a[5] + 0x1CF0u;
    /* 12C44A lea.l (a3, d6.w * 2), a3 */
    r->a[3] = r->a[3] + ((int16_t)r->d[6] * 2);
    /* 12C44E tst.w (a3) */
    *cc = logic_cc(*cc, rd16(m, r->a[3]), 16u);
    /* 12C450 beq.b $12c47a */
    if ((*cc & ZERO))
        goto L_12C47A;
    /* 12C452 subq.w #$1, (a3) */
    wr16(m, r->a[3], alu(cc, rd16(m, r->a[3]), 0x1u, 16u, 1, 1));
    /* 12C454 lea.l $1d00(a5), a3 */
    r->a[3] = r->a[5] + 0x1D00u;
    /* 12C458 lea.l (a3, d6.w * 4), a3 */
    r->a[3] = r->a[3] + ((int16_t)r->d[6] * 4);
    /* 12C45C move.l a3, d6 */
    r->d[6] = r->a[3];
    *cc = logic_cc(*cc, r->d[6], 32u);
    /* 12C45E movea.l (a3), a3 */
    r->a[3] = rd32(m, r->a[3]);
    /* 12C460 clr.w -(a3) */
    r->a[3] -= 2u;
    value = 0u;
    wr16(m, r->a[3], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12C462 clr.w -(a3) */
    r->a[3] -= 2u;
    value = 0u;
    wr16(m, r->a[3], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12C464 move.w $10(a6), -(a3) */
    value = rd16(m, r->a[6] + 0x10u);
    r->a[3] -= 2u;
    wr16(m, r->a[3], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12C468 move.w d1, -(a3) */
    value = r->d[1];
    r->a[3] -= 2u;
    wr16(m, r->a[3], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12C46A move.w d4, -(a3) */
    value = r->d[4];
    r->a[3] -= 2u;
    wr16(m, r->a[3], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12C46C move.w $12(a6), -(a3) */
    value = rd16(m, r->a[6] + 0x12u);
    r->a[3] -= 2u;
    wr16(m, r->a[3], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12C470 move.w $14(a6), -(a3) */
    value = rd16(m, r->a[6] + 0x14u);
    r->a[3] -= 2u;
    wr16(m, r->a[3], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12C474 move.l (a2), -(a3) */
    value = rd32(m, r->a[2]);
    r->a[3] -= 4u;
    wr32(m, r->a[3], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 12C476 move.l a3, (d6.l) */
    value = r->a[3];
    wr32(m, r->d[6], value);
    *cc = logic_cc(*cc, value, 32u);
L_12C47A:
    /* 12C47A move.w $8(a2), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[2] + 0x8u));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 12C47E muls.w d2, d4 */
    r->d[4] = (int16_t)r->d[4] * (int32_t)(int16_t)(r->d[2]);
    *cc = logic_cc(*cc, r->d[4], 32u);
    /* 12C480 asl.l #$8, d4 */
    r->d[4] = shift(cc, r->d[4], 0x8u, 32u, SHIFT_ASL);
    /* 12C482 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 12C484 add.l d4, d0 */
    r->d[0] = alu(cc, r->d[0], r->d[4], 32u, 0, 1);
    /* 12C486 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 12C488 bra.b $12c422 */
    goto L_12C422;
L_12C48A:
    /* 12C48A rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_12C48C(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;
    goto L_12C48C;

L_12C40A:
    /* 12C40A clr.l d0 */
    r->d[0] = 0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 12C40C clr.l d1 */
    r->d[1] = 0u;
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 12C40E move.w $c(a6), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 0xCu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 12C412 move.w $e(a6), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] + 0xEu));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 12C416 move.w $12(a6), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[6] + 0x12u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 12C41A not.w d2 */
    r->d[2] = set_word(r->d[2], ~r->d[2]);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 12C41C andi.w #$ff, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] & 0xFFu);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 12C420 addq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], 0x1u, 16u, 0, 1));
L_12C422:
    /* 12C422 move.b (a1)+, d4 */
    value = rd8(m, r->a[1]);
    r->a[1] += 1u;
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[4], 8u);
    /* 12C424 beq.w $12c48a */
    if ((*cc & ZERO))
        goto L_12C48A;
    /* 12C428 ext.w d4 */
    r->d[4] = set_word(r->d[4], (int32_t)(int8_t)(r->d[4]));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 12C42A subi.w #$20, d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], 0x20u, 16u, 1, 1));
    /* 12C42E lsl.w #$4, d4 */
    r->d[4] = set_word(r->d[4], shift(cc, r->d[4], 0x4u, 16u, SHIFT_LSL));
    /* 12C430 lea.l (a0, d4.w), a2 */
    r->a[2] = r->a[0] + (int16_t)r->d[4];
    /* 12C434 move.w $4(a2), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[2] + 0x4u));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 12C438 muls.w d2, d4 */
    r->d[4] = (int16_t)r->d[4] * (int32_t)(int16_t)(r->d[2]);
    *cc = logic_cc(*cc, r->d[4], 32u);
    /* 12C43A asr.l #$8, d4 */
    r->d[4] = shift(cc, r->d[4], 0x8u, 32u, SHIFT_ASR);
    /* 12C43C add.w d0, d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], r->d[0], 16u, 0, 1));
    /* 12C43E move.w $16(a6), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[6] + 0x16u));
    *cc = logic_cc(*cc, r->d[6], 16u);
    /* 12C442 andi.w #$7, d6 */
    r->d[6] = set_word(r->d[6], r->d[6] & 0x7u);
    *cc = logic_cc(*cc, r->d[6], 16u);
    /* 12C446 lea.l $1cf0(a5), a3 */
    r->a[3] = r->a[5] + 0x1CF0u;
    /* 12C44A lea.l (a3, d6.w * 2), a3 */
    r->a[3] = r->a[3] + ((int16_t)r->d[6] * 2);
    /* 12C44E tst.w (a3) */
    *cc = logic_cc(*cc, rd16(m, r->a[3]), 16u);
    /* 12C450 beq.b $12c47a */
    if ((*cc & ZERO))
        goto L_12C47A;
    /* 12C452 subq.w #$1, (a3) */
    wr16(m, r->a[3], alu(cc, rd16(m, r->a[3]), 0x1u, 16u, 1, 1));
    /* 12C454 lea.l $1d00(a5), a3 */
    r->a[3] = r->a[5] + 0x1D00u;
    /* 12C458 lea.l (a3, d6.w * 4), a3 */
    r->a[3] = r->a[3] + ((int16_t)r->d[6] * 4);
    /* 12C45C move.l a3, d6 */
    r->d[6] = r->a[3];
    *cc = logic_cc(*cc, r->d[6], 32u);
    /* 12C45E movea.l (a3), a3 */
    r->a[3] = rd32(m, r->a[3]);
    /* 12C460 clr.w -(a3) */
    r->a[3] -= 2u;
    value = 0u;
    wr16(m, r->a[3], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12C462 clr.w -(a3) */
    r->a[3] -= 2u;
    value = 0u;
    wr16(m, r->a[3], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12C464 move.w $10(a6), -(a3) */
    value = rd16(m, r->a[6] + 0x10u);
    r->a[3] -= 2u;
    wr16(m, r->a[3], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12C468 move.w d1, -(a3) */
    value = r->d[1];
    r->a[3] -= 2u;
    wr16(m, r->a[3], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12C46A move.w d4, -(a3) */
    value = r->d[4];
    r->a[3] -= 2u;
    wr16(m, r->a[3], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12C46C move.w $12(a6), -(a3) */
    value = rd16(m, r->a[6] + 0x12u);
    r->a[3] -= 2u;
    wr16(m, r->a[3], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12C470 move.w $14(a6), -(a3) */
    value = rd16(m, r->a[6] + 0x14u);
    r->a[3] -= 2u;
    wr16(m, r->a[3], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12C474 move.l (a2), -(a3) */
    value = rd32(m, r->a[2]);
    r->a[3] -= 4u;
    wr32(m, r->a[3], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 12C476 move.l a3, (d6.l) */
    value = r->a[3];
    wr32(m, r->d[6], value);
    *cc = logic_cc(*cc, value, 32u);
L_12C47A:
    /* 12C47A move.w $8(a2), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[2] + 0x8u));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 12C47E muls.w d2, d4 */
    r->d[4] = (int16_t)r->d[4] * (int32_t)(int16_t)(r->d[2]);
    *cc = logic_cc(*cc, r->d[4], 32u);
    /* 12C480 asl.l #$8, d4 */
    r->d[4] = shift(cc, r->d[4], 0x8u, 32u, SHIFT_ASL);
    /* 12C482 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 12C484 add.l d4, d0 */
    r->d[0] = alu(cc, r->d[0], r->d[4], 32u, 0, 1);
    /* 12C486 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 12C488 bra.b $12c422 */
    goto L_12C422;
L_12C48A:
    /* 12C48A rts */
    r->a[7] += 4u;
    return 0;
L_12C48C:
    /* 12C48C movea.l a1, a2 */
    r->a[2] = r->a[1];
    /* 12C48E clr.w d0 */
    r->d[0] = set_word(r->d[0], 0u);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_12C490:
    /* 12C490 move.b (a2)+, d1 */
    value = rd8(m, r->a[2]);
    r->a[2] += 1u;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[1], 8u);
    /* 12C492 beq.w $12c4a4 */
    if ((*cc & ZERO))
        goto L_12C4A4;
    /* 12C496 ext.w d1 */
    r->d[1] = set_word(r->d[1], (int32_t)(int8_t)(r->d[1]));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 12C498 subi.w #$20, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x20u, 16u, 1, 1));
    /* 12C49C lsl.w #$4, d1 */
    r->d[1] = set_word(r->d[1], shift(cc, r->d[1], 0x4u, 16u, SHIFT_LSL));
    /* 12C49E add.w $8(a0, d1.w), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[0] + (int16_t)r->d[1] + 0x8u), 16u, 0, 1));
    /* 12C4A2 bra.b $12c490 */
    goto L_12C490;
L_12C4A4:
    /* 12C4A4 move.w $12(a6), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] + 0x12u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 12C4A8 not.w d1 */
    r->d[1] = set_word(r->d[1], ~r->d[1]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 12C4AA andi.w #$ff, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] & 0xFFu);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 12C4AE addq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 0, 1));
    /* 12C4B0 muls.w d1, d0 */
    r->d[0] = (int16_t)r->d[0] * (int32_t)(int16_t)(r->d[1]);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 12C4B2 asr.l #$8, d0 */
    r->d[0] = shift(cc, r->d[0], 0x8u, 32u, SHIFT_ASR);
    /* 12C4B4 asr.l #$1, d0 */
    r->d[0] = shift(cc, r->d[0], 0x1u, 32u, SHIFT_ASR);
    /* 12C4B6 sub.w d0, $c(a6) */
    wr16(m, r->a[6] + 0xCu, alu(cc, rd16(m, r->a[6] + 0xCu), r->d[0], 16u, 1, 1));
    /* 12C4BA bra.w $12c40a */
    goto L_12C40A;
}

static int rom_12C4BE(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;
    goto L_12C4BE;

L_12C40A:
    /* 12C40A clr.l d0 */
    r->d[0] = 0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 12C40C clr.l d1 */
    r->d[1] = 0u;
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 12C40E move.w $c(a6), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 0xCu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 12C412 move.w $e(a6), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] + 0xEu));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 12C416 move.w $12(a6), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[6] + 0x12u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 12C41A not.w d2 */
    r->d[2] = set_word(r->d[2], ~r->d[2]);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 12C41C andi.w #$ff, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] & 0xFFu);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 12C420 addq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], 0x1u, 16u, 0, 1));
L_12C422:
    /* 12C422 move.b (a1)+, d4 */
    value = rd8(m, r->a[1]);
    r->a[1] += 1u;
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[4], 8u);
    /* 12C424 beq.w $12c48a */
    if ((*cc & ZERO))
        goto L_12C48A;
    /* 12C428 ext.w d4 */
    r->d[4] = set_word(r->d[4], (int32_t)(int8_t)(r->d[4]));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 12C42A subi.w #$20, d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], 0x20u, 16u, 1, 1));
    /* 12C42E lsl.w #$4, d4 */
    r->d[4] = set_word(r->d[4], shift(cc, r->d[4], 0x4u, 16u, SHIFT_LSL));
    /* 12C430 lea.l (a0, d4.w), a2 */
    r->a[2] = r->a[0] + (int16_t)r->d[4];
    /* 12C434 move.w $4(a2), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[2] + 0x4u));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 12C438 muls.w d2, d4 */
    r->d[4] = (int16_t)r->d[4] * (int32_t)(int16_t)(r->d[2]);
    *cc = logic_cc(*cc, r->d[4], 32u);
    /* 12C43A asr.l #$8, d4 */
    r->d[4] = shift(cc, r->d[4], 0x8u, 32u, SHIFT_ASR);
    /* 12C43C add.w d0, d4 */
    r->d[4] = set_word(r->d[4], alu(cc, r->d[4], r->d[0], 16u, 0, 1));
    /* 12C43E move.w $16(a6), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[6] + 0x16u));
    *cc = logic_cc(*cc, r->d[6], 16u);
    /* 12C442 andi.w #$7, d6 */
    r->d[6] = set_word(r->d[6], r->d[6] & 0x7u);
    *cc = logic_cc(*cc, r->d[6], 16u);
    /* 12C446 lea.l $1cf0(a5), a3 */
    r->a[3] = r->a[5] + 0x1CF0u;
    /* 12C44A lea.l (a3, d6.w * 2), a3 */
    r->a[3] = r->a[3] + ((int16_t)r->d[6] * 2);
    /* 12C44E tst.w (a3) */
    *cc = logic_cc(*cc, rd16(m, r->a[3]), 16u);
    /* 12C450 beq.b $12c47a */
    if ((*cc & ZERO))
        goto L_12C47A;
    /* 12C452 subq.w #$1, (a3) */
    wr16(m, r->a[3], alu(cc, rd16(m, r->a[3]), 0x1u, 16u, 1, 1));
    /* 12C454 lea.l $1d00(a5), a3 */
    r->a[3] = r->a[5] + 0x1D00u;
    /* 12C458 lea.l (a3, d6.w * 4), a3 */
    r->a[3] = r->a[3] + ((int16_t)r->d[6] * 4);
    /* 12C45C move.l a3, d6 */
    r->d[6] = r->a[3];
    *cc = logic_cc(*cc, r->d[6], 32u);
    /* 12C45E movea.l (a3), a3 */
    r->a[3] = rd32(m, r->a[3]);
    /* 12C460 clr.w -(a3) */
    r->a[3] -= 2u;
    value = 0u;
    wr16(m, r->a[3], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12C462 clr.w -(a3) */
    r->a[3] -= 2u;
    value = 0u;
    wr16(m, r->a[3], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12C464 move.w $10(a6), -(a3) */
    value = rd16(m, r->a[6] + 0x10u);
    r->a[3] -= 2u;
    wr16(m, r->a[3], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12C468 move.w d1, -(a3) */
    value = r->d[1];
    r->a[3] -= 2u;
    wr16(m, r->a[3], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12C46A move.w d4, -(a3) */
    value = r->d[4];
    r->a[3] -= 2u;
    wr16(m, r->a[3], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12C46C move.w $12(a6), -(a3) */
    value = rd16(m, r->a[6] + 0x12u);
    r->a[3] -= 2u;
    wr16(m, r->a[3], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12C470 move.w $14(a6), -(a3) */
    value = rd16(m, r->a[6] + 0x14u);
    r->a[3] -= 2u;
    wr16(m, r->a[3], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12C474 move.l (a2), -(a3) */
    value = rd32(m, r->a[2]);
    r->a[3] -= 4u;
    wr32(m, r->a[3], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 12C476 move.l a3, (d6.l) */
    value = r->a[3];
    wr32(m, r->d[6], value);
    *cc = logic_cc(*cc, value, 32u);
L_12C47A:
    /* 12C47A move.w $8(a2), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[2] + 0x8u));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 12C47E muls.w d2, d4 */
    r->d[4] = (int16_t)r->d[4] * (int32_t)(int16_t)(r->d[2]);
    *cc = logic_cc(*cc, r->d[4], 32u);
    /* 12C480 asl.l #$8, d4 */
    r->d[4] = shift(cc, r->d[4], 0x8u, 32u, SHIFT_ASL);
    /* 12C482 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 12C484 add.l d4, d0 */
    r->d[0] = alu(cc, r->d[0], r->d[4], 32u, 0, 1);
    /* 12C486 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 12C488 bra.b $12c422 */
    goto L_12C422;
L_12C48A:
    /* 12C48A rts */
    r->a[7] += 4u;
    return 0;
L_12C4BE:
    /* 12C4BE movea.l a1, a2 */
    r->a[2] = r->a[1];
    /* 12C4C0 clr.w d0 */
    r->d[0] = set_word(r->d[0], 0u);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_12C4C2:
    /* 12C4C2 move.b (a2)+, d1 */
    value = rd8(m, r->a[2]);
    r->a[2] += 1u;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[1], 8u);
    /* 12C4C4 beq.w $12c4d6 */
    if ((*cc & ZERO))
        goto L_12C4D6;
    /* 12C4C8 ext.w d1 */
    r->d[1] = set_word(r->d[1], (int32_t)(int8_t)(r->d[1]));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 12C4CA subi.w #$20, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x20u, 16u, 1, 1));
    /* 12C4CE lsl.w #$4, d1 */
    r->d[1] = set_word(r->d[1], shift(cc, r->d[1], 0x4u, 16u, SHIFT_LSL));
    /* 12C4D0 add.w $8(a0, d1.w), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[0] + (int16_t)r->d[1] + 0x8u), 16u, 0, 1));
    /* 12C4D4 bra.b $12c4c2 */
    goto L_12C4C2;
L_12C4D6:
    /* 12C4D6 move.w $12(a6), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] + 0x12u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 12C4DA not.w d1 */
    r->d[1] = set_word(r->d[1], ~r->d[1]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 12C4DC andi.w #$ff, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] & 0xFFu);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 12C4E0 addq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 0, 1));
    /* 12C4E2 muls.w d1, d0 */
    r->d[0] = (int16_t)r->d[0] * (int32_t)(int16_t)(r->d[1]);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 12C4E4 asr.l #$8, d0 */
    r->d[0] = shift(cc, r->d[0], 0x8u, 32u, SHIFT_ASR);
    /* 12C4E6 sub.w d0, $c(a6) */
    wr16(m, r->a[6] + 0xCu, alu(cc, rd16(m, r->a[6] + 0xCu), r->d[0], 16u, 1, 1));
    /* 12C4EA bra.w $12c40a */
    goto L_12C40A;
}

static int rom_12D6EE(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t operand;
    uint32_t value;

    /* 12D6EE link.w a6, #$0 */
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];
    /* 12D6F2 movem.l d0-d7/a0-a4, -(a7) */
    push_movem(m, r, 0x1FFFu);
    /* 12D6F6 move.w $1c(a6), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 0x1Cu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 12D6FA andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x3u);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 12D6FE movea.l $12d770(pc, d0.w), a0 */
    r->a[0] = rd32(m, 0x12D700u + ((int16_t)r->d[0] * 4) + 0x70u);
    /* 12D706 lea.l $1cc4(a5), a1 */
    r->a[1] = r->a[5] + 0x1CC4u;
    /* 12D70A move.l $8(a6), d0 */
    r->d[0] = rd32(m, r->a[6] + 0x8u);
    *cc = logic_cc(*cc, r->d[0], 32u);
L_12D70E:
    /* 12D70E move.l (a0)+, d1 */
    value = rd32(m, r->a[0]);
    r->a[0] += 4u;
    r->d[1] = value;
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 12D710 beq.w $12d73a */
    if ((*cc & ZERO))
        goto L_12D73A;
    /* 12D714 clr.l d2 */
    r->d[2] = 0u;
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 12D716 cmp.l d1, d0 */
    (void)alu(cc, r->d[0], r->d[1], 32u, 1, 0);
    /* 12D718 bcs.w $12d72a */
    if ((*cc & CARRY))
        goto L_12D72A;
    /* 12D71C divu.l d1, d0 */
    value = r->d[1];
    if (value == 0u)
        return -1;
    operand = r->d[0];
    r->d[2] = operand % value;
    r->d[0] = operand / value;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 12D720 exg.l d0, d2 */
    value = r->d[0];
    r->d[0] = r->d[2];
    r->d[2] = value;
    /* 12D722 cmpi.b #$a, d2 */
    (void)alu(cc, r->d[2], 0xAu, 8u, 1, 0);
    /* 12D726 bcc.w $12d732 */
    if (!(*cc & CARRY))
        goto L_12D732;
L_12D72A:
    /* 12D72A addi.b #$30, d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(alu(cc, r->d[2], 0x30u, 8u, 0, 1));
    /* 12D72E bra.w $12d736 */
    goto L_12D736;
L_12D732:
    /* 12D732 addi.b #$37, d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(alu(cc, r->d[2], 0x37u, 8u, 0, 1));
L_12D736:
    /* 12D736 move.b d2, (a1)+ */
    value = r->d[2];
    wr8(m, r->a[1], value);
    r->a[1] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 12D738 bra.b $12d70e */
    goto L_12D70E;
L_12D73A:
    /* 12D73A clr.b (a1) */
    value = 0u;
    wr8(m, r->a[1], value);
    *cc = logic_cc(*cc, value, 8u);
    /* 12D73C move.w $10(a6), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 0x10u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 12D740 suba.w d0, a1 */
    r->a[1] -= (int32_t)(int16_t)(r->d[0]);
    /* 12D742 move.w $1a(a6), -(a7) */
    value = rd16(m, r->a[6] + 0x1Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12D746 move.w $18(a6), -(a7) */
    value = rd16(m, r->a[6] + 0x18u);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12D74A move.w $16(a6), -(a7) */
    value = rd16(m, r->a[6] + 0x16u);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12D74E move.w $14(a6), -(a7) */
    value = rd16(m, r->a[6] + 0x14u);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12D752 move.w $12(a6), -(a7) */
    value = rd16(m, r->a[6] + 0x12u);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12D756 move.w $e(a6), -(a7) */
    value = rd16(m, r->a[6] + 0xEu);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12D75A move.w $c(a6), -(a7) */
    value = rd16(m, r->a[6] + 0xCu);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 12D75E move.l a1, -(a7) */
    value = r->a[1];
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 12D760 bsr.w $12c348 */
    push_long(m, r, 0x12D764u);
    if (rom_12C348(m, r, cc) < 0)
        return -1;
    /* 12D764 lea.l $12(a7), a7 */
    r->a[7] = r->a[7] + 0x12u;
    /* 12D768 movem.l (a7)+, d0-d7/a0-a4 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->d[6] = rd32(m, r->a[7] + 24u);
    r->d[7] = rd32(m, r->a[7] + 28u);
    r->a[0] = rd32(m, r->a[7] + 32u);
    r->a[1] = rd32(m, r->a[7] + 36u);
    r->a[2] = rd32(m, r->a[7] + 40u);
    r->a[3] = rd32(m, r->a[7] + 44u);
    r->a[4] = rd32(m, r->a[7] + 48u);
    r->a[7] += 52u;
    /* 12D76C unlk a6 */
    r->a[7] = r->a[6];
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 12D76E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_135BFC(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 135BFC cmpi.w #$5, -$6104(a5) */
    (void)alu(cc, rd16(m, r->a[5] - 0x6104u), 0x5u, 16u, 1, 0);
    /* 135C02 bne.w $135c34 */
    if (!(*cc & ZERO))
        goto L_135C34;
    /* 135C06 tst.w $1cf0(a5) */
    *cc = logic_cc(*cc, rd16(m, r->a[5] + 0x1CF0u), 16u);
    /* 135C0A beq.b $135c32 */
    if ((*cc & ZERO))
        goto L_135C32;
    /* 135C0C movea.l $1d00(a5), a0 */
    r->a[0] = rd32(m, r->a[5] + 0x1D00u);
    /* 135C10 clr.w -(a0) */
    r->a[0] -= 2u;
    value = 0u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135C12 clr.w -(a0) */
    r->a[0] -= 2u;
    value = 0u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135C14 move.w #$d6, -(a0) */
    value = 0xD6u;
    r->a[0] -= 2u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135C18 move.w #$b0, -(a0) */
    value = 0xB0u;
    r->a[0] -= 2u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135C1C move.w #$10, -(a0) */
    value = 0x10u;
    r->a[0] -= 2u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135C20 clr.w -(a0) */
    r->a[0] -= 2u;
    value = 0u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135C22 clr.w -(a0) */
    r->a[0] -= 2u;
    value = 0u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135C24 move.l #$3ab92, -(a0) */
    value = 0x3AB92u;
    r->a[0] -= 4u;
    wr32(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 135C2A subq.w #$1, $1cf0(a5) */
    wr16(m, r->a[5] + 0x1CF0u, alu(cc, rd16(m, r->a[5] + 0x1CF0u), 0x1u, 16u, 1, 1));
    /* 135C2E move.l a0, $1d00(a5) */
    value = r->a[0];
    wr32(m, r->a[5] + 0x1D00u, value);
    *cc = logic_cc(*cc, value, 32u);
L_135C32:
    /* 135C32 rts */
    r->a[7] += 4u;
    return 0;
L_135C34:
    /* 135C34 move.w -$6104(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x6104u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 135C38 andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x7u);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 135C3C move.l $36e8(a5), d1 */
    r->d[1] = rd32(m, r->a[5] + 0x36E8u);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 135C40 move.l $36ec(a5), d2 */
    r->d[2] = rd32(m, r->a[5] + 0x36ECu);
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 135C44 move.l d1, d3 */
    r->d[3] = r->d[1];
    *cc = logic_cc(*cc, r->d[3], 32u);
    /* 135C46 move.l d2, d4 */
    r->d[4] = r->d[2];
    *cc = logic_cc(*cc, r->d[4], 32u);
    /* 135C48 swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 135C4A swap d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 135C4C rol.l #$8, d1 */
    r->d[1] = shift(cc, r->d[1], 0x8u, 32u, SHIFT_ROL);
    /* 135C4E rol.l #$8, d3 */
    r->d[3] = shift(cc, r->d[3], 0x8u, 32u, SHIFT_ROL);
    /* 135C50 eor.l d4, d3 */
    r->d[3] = r->d[3] ^ r->d[4];
    *cc = logic_cc(*cc, r->d[3], 32u);
    /* 135C52 eor.l d3, d2 */
    r->d[2] = r->d[2] ^ r->d[3];
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 135C54 eor.l d2, d1 */
    r->d[1] = r->d[1] ^ r->d[2];
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 135C56 move.w $3700(a5), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[5] + 0x3700u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 135C5A move.w d2, d3 */
    r->d[3] = set_word(r->d[3], r->d[2]);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 135C5C rol.w #$8, d3 */
    r->d[3] = set_word(r->d[3], shift(cc, r->d[3], 0x8u, 16u, SHIFT_ROL));
    /* 135C5E eor.w d3, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] ^ r->d[3]);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 135C60 move.w d2, d3 */
    r->d[3] = set_word(r->d[3], r->d[2]);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 135C62 rol.w #$4, d3 */
    r->d[3] = set_word(r->d[3], shift(cc, r->d[3], 0x4u, 16u, SHIFT_ROL));
    /* 135C64 eor.w d3, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] ^ r->d[3]);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 135C66 eor.w d2, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] ^ r->d[2]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 135C68 move.w #$3, -(a7) */
    value = 0x3u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135C6C move.w #$3, -(a7) */
    value = 0x3u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135C70 move.w #$0, -(a7) */
    value = 0x0u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135C74 move.w #$0, -(a7) */
    value = 0x0u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135C78 move.w #$0, -(a7) */
    value = 0x0u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135C7C move.w $135cd6(pc, d0.w), -(a7) */
    value = rd16(m, 0x135C7Eu + ((int16_t)r->d[0] * 2) + 0x58u);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135C84 move.w #$4, -(a7) */
    value = 0x4u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135C88 move.w #$af, -(a7) */
    value = 0xAFu;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135C8C move.w #$34, -(a7) */
    value = 0x34u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135C90 move.l d1, -(a7) */
    value = r->d[1];
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 135C92 jsr $12d6ee.l */
    push_long(m, r, 0x135C98u);
    if (rom_12D6EE(m, r, cc) < 0)
        return -1;
    /* 135C98 lea.l $16(a7), a7 */
    r->a[7] = r->a[7] + 0x16u;
    /* 135C9C move.l $36dc(a5), d1 */
    r->d[1] = rd32(m, r->a[5] + 0x36DCu);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 135CA0 move.w #$3, -(a7) */
    value = 0x3u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135CA4 move.w #$3, -(a7) */
    value = 0x3u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135CA8 move.w #$0, -(a7) */
    value = 0x0u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135CAC move.w #$0, -(a7) */
    value = 0x0u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135CB0 move.w #$0, -(a7) */
    value = 0x0u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135CB4 move.w $135cd6(pc, d0.w), -(a7) */
    value = rd16(m, 0x135CB6u + ((int16_t)r->d[0] * 2) + 0x20u);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135CBC move.w #$4, -(a7) */
    value = 0x4u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135CC0 move.w #$b7, -(a7) */
    value = 0xB7u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135CC4 move.w #$38, -(a7) */
    value = 0x38u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 135CC8 move.l d1, -(a7) */
    value = r->d[1];
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 135CCA jsr $12d6ee.l */
    push_long(m, r, 0x135CD0u);
    if (rom_12D6EE(m, r, cc) < 0)
        return -1;
    /* 135CD0 lea.l $16(a7), a7 */
    r->a[7] = r->a[7] + 0x16u;
    /* 135CD4 rts */
    r->a[7] += 4u;
    return 0;
}

int Ea_135BFC(const f3mem_t *m, f3regs_t *r)
{
    unsigned cc = r->sr & 0x1Fu;
    return rom_135BFC(m, r, &cc);
}
