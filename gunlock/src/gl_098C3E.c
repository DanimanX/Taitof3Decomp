/* ROM 0x098C3E: Advance the auxiliary enemy records and their motion. */
#include "gl_auto.h"

static void set_nz(f3regs_t *r, uint32_t value, uint32_t sign_bit)
{
    value &= sign_bit | (sign_bit - 1u);
    r->sr = (r->sr & ~15u) | (value == 0u ? 4u : 0u) |
            (value & sign_bit ? 8u : 0u);
}

static void set_arithmetic_flags(f3regs_t *r, uint32_t left, uint32_t right,
                                 uint32_t result, uint32_t sign_bit,
                                 int subtract, int update_extend)
{
    uint32_t mask = sign_bit | (sign_bit - 1u);
    left &= mask;
    right &= mask;
    result &= mask;
    int carry = subtract ? right > left : result < left;
    uint32_t overflow = (left ^ result) &
                        (subtract ? (left ^ right) : ~(left ^ right));
    set_nz(r, result, sign_bit);
    if (overflow & sign_bit)
        r->sr |= 2u;
    if (carry)
        r->sr |= 1u;
    if (update_extend)
        r->sr = (r->sr & ~16u) | (carry ? 16u : 0u);
}

static void set_shift_flags(f3regs_t *r, uint32_t value, uint32_t sign_bit,
                            uint32_t carry, int update_extend)
{
    set_nz(r, value, sign_bit);
    r->sr |= carry;
    if (update_extend)
        r->sr = (r->sr & ~16u) | (carry << 4);
}

static void divide_signed_word(f3regs_t *r, uint32_t *dest, uint32_t value)
{
    int64_t dividend = (int32_t)*dest;
    int32_t divisor = (int16_t)value;
    int64_t quotient = dividend / divisor;
    if (quotient < -32768 || quotient > 32767) {
        r->sr = (r->sr & ~3u) | 2u;
        return;
    }
    *dest = ((uint32_t)(uint16_t)(dividend % divisor) << 16) | (uint16_t)quotient;
    set_nz(r, (uint32_t)quotient, 0x8000u);
}

static int sub_09A5D2(const f3mem_t *m, f3regs_t *r);
static int sub_09A626(const f3mem_t *m, f3regs_t *r);

/* 0x09A5D2: Register-level helper for the object update. */
static int sub_09A5D2(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    /* 0x09A5D2 lsl.w #$4, d2 */
    {
        uint32_t value = (uint16_t)r->d[2];
        uint32_t result = value << 4u;
        r->d[2] = set_word(r->d[2], result);
        set_shift_flags(r, result, 0x8000u, (value >> 12u) & 1u, 1);
    }
    /* 0x09A5D4 move.w d2, d3 */
    {
        uint32_t value = (uint16_t)r->d[2];
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A5D6 sub.w d0, d3 */
    {
        uint32_t source = (uint16_t)r->d[0];
        uint32_t destination = r->d[3];
        uint32_t result = destination - source;
        r->d[3] = set_word(r->d[3], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x09A5D8 andi.w #$3fff, d3 */
    {
        uint32_t source = 0x3FFFu;
        uint32_t destination = r->d[3];
        uint32_t result = destination & source;
        r->d[3] = set_word(r->d[3], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x09A5DC cmpi.w #$2000, d3 */
    {
        uint32_t source = 0x2000u;
        uint32_t destination = r->d[3];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x09A5E0 blt.b $9a606 */
    if ((((r->sr >> 2) ^ r->sr) & 2u) != 0)
        goto loc_09A606;
    /* 0x09A5E2 move.w d0, d3 */
    {
        uint32_t value = (uint16_t)r->d[0];
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A5E4 sub.w d2, d3 */
    {
        uint32_t source = (uint16_t)r->d[2];
        uint32_t destination = r->d[3];
        uint32_t result = destination - source;
        r->d[3] = set_word(r->d[3], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x09A5E6 andi.w #$3fff, d3 */
    {
        uint32_t source = 0x3FFFu;
        uint32_t destination = r->d[3];
        uint32_t result = destination & source;
        r->d[3] = set_word(r->d[3], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x09A5EA cmpi.w #$1, d3 */
    {
        uint32_t source = 0x1u;
        uint32_t destination = r->d[3];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x09A5EE ble.b $9a622 */
    if ((r->sr & 4u) || (((r->sr >> 2) ^ r->sr) & 2u) != 0)
        goto loc_09A622;
    /* 0x09A5F0 lsr.w #$1, d3 */
    {
        uint32_t value = (uint16_t)r->d[3];
        uint32_t result = value >> 1u;
        r->d[3] = set_word(r->d[3], result);
        set_shift_flags(r, result, 0x8000u, (value >> 0u) & 1u, 1);
    }
    /* 0x09A5F2 cmp.w d1, d3 */
    {
        uint32_t source = (uint16_t)r->d[1];
        uint32_t destination = r->d[3];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x09A5F4 bls.b $9a5fe */
    if ((r->sr & 5u))
        goto loc_09A5FE;
    /* 0x09A5F6 sub.w d1, d0 */
    {
        uint32_t source = (uint16_t)r->d[1];
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        r->d[0] = set_word(r->d[0], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x09A5F8 andi.w #$3fff, d0 */
    {
        uint32_t source = 0x3FFFu;
        uint32_t destination = r->d[0];
        uint32_t result = destination & source;
        r->d[0] = set_word(r->d[0], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x09A5FC rts */
    r->a[7] += 4u;
    return 0;
loc_09A5FE:
    /* 0x09A5FE sub.w d3, d0 */
    {
        uint32_t source = (uint16_t)r->d[3];
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        r->d[0] = set_word(r->d[0], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x09A600 andi.w #$3fff, d0 */
    {
        uint32_t source = 0x3FFFu;
        uint32_t destination = r->d[0];
        uint32_t result = destination & source;
        r->d[0] = set_word(r->d[0], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x09A604 rts */
    r->a[7] += 4u;
    return 0;
loc_09A606:
    /* 0x09A606 cmpi.w #$1, d3 */
    {
        uint32_t source = 0x1u;
        uint32_t destination = r->d[3];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x09A60A ble.b $9a622 */
    if ((r->sr & 4u) || (((r->sr >> 2) ^ r->sr) & 2u) != 0)
        goto loc_09A622;
    /* 0x09A60C lsr.w #$1, d3 */
    {
        uint32_t value = (uint16_t)r->d[3];
        uint32_t result = value >> 1u;
        r->d[3] = set_word(r->d[3], result);
        set_shift_flags(r, result, 0x8000u, (value >> 0u) & 1u, 1);
    }
    /* 0x09A60E cmp.w d1, d3 */
    {
        uint32_t source = (uint16_t)r->d[1];
        uint32_t destination = r->d[3];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x09A610 bls.b $9a61a */
    if ((r->sr & 5u))
        goto loc_09A61A;
    /* 0x09A612 add.w d1, d0 */
    {
        uint32_t source = (uint16_t)r->d[1];
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = set_word(r->d[0], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x09A614 andi.w #$3fff, d0 */
    {
        uint32_t source = 0x3FFFu;
        uint32_t destination = r->d[0];
        uint32_t result = destination & source;
        r->d[0] = set_word(r->d[0], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x09A618 rts */
    r->a[7] += 4u;
    return 0;
loc_09A61A:
    /* 0x09A61A add.w d3, d0 */
    {
        uint32_t source = (uint16_t)r->d[3];
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = set_word(r->d[0], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x09A61C andi.w #$3fff, d0 */
    {
        uint32_t source = 0x3FFFu;
        uint32_t destination = r->d[0];
        uint32_t result = destination & source;
        r->d[0] = set_word(r->d[0], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x09A620 rts */
    r->a[7] += 4u;
    return 0;
loc_09A622:
    /* 0x09A622 move.w d2, d0 */
    {
        uint32_t value = (uint16_t)r->d[2];
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A624 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x09A626: Move a signed coordinate toward its target. */
static int sub_09A626(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    /* 0x09A626 lsl.w #$8, d2 */
    {
        uint32_t value = (uint16_t)r->d[2];
        uint32_t result = value << 8u;
        r->d[2] = set_word(r->d[2], result);
        set_shift_flags(r, result, 0x8000u, (value >> 8u) & 1u, 1);
    }
    /* 0x09A628 move.w d2, d3 */
    {
        uint32_t value = (uint16_t)r->d[2];
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A62A sub.w d0, d3 */
    {
        uint32_t source = (uint16_t)r->d[0];
        uint32_t destination = r->d[3];
        uint32_t result = destination - source;
        r->d[3] = set_word(r->d[3], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x09A62C bpl.b $9a646 */
    if (!(r->sr & 8u))
        goto loc_09A646;
    /* 0x09A62E move.w d0, d3 */
    {
        uint32_t value = (uint16_t)r->d[0];
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A630 sub.w d2, d3 */
    {
        uint32_t source = (uint16_t)r->d[2];
        uint32_t destination = r->d[3];
        uint32_t result = destination - source;
        r->d[3] = set_word(r->d[3], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x09A632 cmpi.w #$1, d3 */
    {
        uint32_t source = 0x1u;
        uint32_t destination = r->d[3];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x09A636 ble.b $9a65a */
    if ((r->sr & 4u) || (((r->sr >> 2) ^ r->sr) & 2u) != 0)
        goto loc_09A65A;
    /* 0x09A638 asr.w #$1, d3 */
    {
        uint32_t value = (uint16_t)r->d[3];
        uint32_t result = (uint32_t)((int16_t)value >> 1u);
        r->d[3] = set_word(r->d[3], result);
        set_shift_flags(r, result, 0x8000u, (value >> 0u) & 1u, 1);
    }
    /* 0x09A63A cmp.w d1, d3 */
    {
        uint32_t source = (uint16_t)r->d[1];
        uint32_t destination = r->d[3];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x09A63C bls.b $9a642 */
    if ((r->sr & 5u))
        goto loc_09A642;
    /* 0x09A63E sub.w d1, d0 */
    {
        uint32_t source = (uint16_t)r->d[1];
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        r->d[0] = set_word(r->d[0], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x09A640 rts */
    r->a[7] += 4u;
    return 0;
loc_09A642:
    /* 0x09A642 sub.w d3, d0 */
    {
        uint32_t source = (uint16_t)r->d[3];
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        r->d[0] = set_word(r->d[0], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x09A644 rts */
    r->a[7] += 4u;
    return 0;
loc_09A646:
    /* 0x09A646 cmpi.w #$1, d3 */
    {
        uint32_t source = 0x1u;
        uint32_t destination = r->d[3];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x09A64A ble.b $9a65a */
    if ((r->sr & 4u) || (((r->sr >> 2) ^ r->sr) & 2u) != 0)
        goto loc_09A65A;
    /* 0x09A64C asr.w #$1, d3 */
    {
        uint32_t value = (uint16_t)r->d[3];
        uint32_t result = (uint32_t)((int16_t)value >> 1u);
        r->d[3] = set_word(r->d[3], result);
        set_shift_flags(r, result, 0x8000u, (value >> 0u) & 1u, 1);
    }
    /* 0x09A64E cmp.w d1, d3 */
    {
        uint32_t source = (uint16_t)r->d[1];
        uint32_t destination = r->d[3];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x09A650 bls.b $9a656 */
    if ((r->sr & 5u))
        goto loc_09A656;
    /* 0x09A652 add.w d1, d0 */
    {
        uint32_t source = (uint16_t)r->d[1];
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = set_word(r->d[0], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x09A654 rts */
    r->a[7] += 4u;
    return 0;
loc_09A656:
    /* 0x09A656 add.w d3, d0 */
    {
        uint32_t source = (uint16_t)r->d[3];
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = set_word(r->d[0], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x09A658 rts */
    r->a[7] += 4u;
    return 0;
loc_09A65A:
    /* 0x09A65A move.w d2, d0 */
    {
        uint32_t value = (uint16_t)r->d[2];
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A65C rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_098C3E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x098C3E lea.l $c0(a4), a3 */
    r->a[3] = r->a[4] + 0xC0u;
    /* 0x098C42 moveq #$0, d7 */
    r->d[7] = 0u;
    set_nz(r, r->d[7], 0x80000000u);
loc_098C44:
    /* 0x098C44 cmpi.w #$1, (a3) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[3]));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x098C48 beq.b $98c50 */
    if ((r->sr & 4u))
        goto loc_098C50;
    /* 0x098C4A tst.w (a3) */
    set_nz(r, rd16(m, (r->a[3])), 0x8000u);
    /* 0x098C4C bne.w $98e3c */
    if (!(r->sr & 4u))
        goto loc_098E3C;
loc_098C50:
    /* 0x098C50 move.w $14(a3), d0 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x14u);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098C54 move.w $7c(a4), d1 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x7Cu);
        r->d[1] = set_word(r->d[1], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098C58 move.w $c(a3), d2 */
    {
        uint32_t value = rd16(m, r->a[3] + 0xCu);
        r->d[2] = set_word(r->d[2], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098C5C jsr $9a626(pc) */
    push_long(m, r, 0x98C60u);
    if (sub_09A626(m, r) < 0)
        return -1;
    /* 0x098C60 move.w d0, $14(a3) */
    {
        uint32_t value = (uint16_t)r->d[0];
        wr16(m, (r->a[3] + 0x14u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098C64 move.w $16(a3), d0 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x16u);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098C68 move.w $7e(a4), d1 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x7Eu);
        r->d[1] = set_word(r->d[1], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098C6C move.w $e(a3), d2 */
    {
        uint32_t value = rd16(m, r->a[3] + 0xEu);
        r->d[2] = set_word(r->d[2], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098C70 jsr $9a5d2(pc) */
    push_long(m, r, 0x98C74u);
    if (sub_09A5D2(m, r) < 0)
        return -1;
    /* 0x098C74 move.w d0, $16(a3) */
    {
        uint32_t value = (uint16_t)r->d[0];
        wr16(m, (r->a[3] + 0x16u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098C78 move.w $18(a3), d0 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x18u);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098C7C move.w $80(a4), d1 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x80u);
        r->d[1] = set_word(r->d[1], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098C80 move.w $10(a3), d2 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x10u);
        r->d[2] = set_word(r->d[2], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098C84 jsr $9a5d2(pc) */
    push_long(m, r, 0x98C88u);
    if (sub_09A5D2(m, r) < 0)
        return -1;
    /* 0x098C88 move.w d0, $18(a3) */
    {
        uint32_t value = (uint16_t)r->d[0];
        wr16(m, (r->a[3] + 0x18u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098C8C move.w $16(a3), d1 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x16u);
        r->d[1] = set_word(r->d[1], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098C90 lsr.w #$4, d1 */
    {
        uint32_t value = (uint16_t)r->d[1];
        uint32_t result = value >> 4u;
        r->d[1] = set_word(r->d[1], result);
        set_shift_flags(r, result, 0x8000u, (value >> 3u) & 1u, 1);
    }
    /* 0x098C92 move.b $14(a3), d2 */
    {
        uint32_t value = rd8(m, r->a[3] + 0x14u);
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(value);
        set_nz(r, value, 0x80u);
    }
    /* 0x098C96 ext.w d2 */
    {
        uint32_t result = (uint32_t)(int32_t)(int8_t)r->d[2];
        r->d[2] = set_word(r->d[2], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x098C98 move.w d1, d0 */
    {
        uint32_t value = (uint16_t)r->d[1];
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098C9A jsr $a454.l */
    push_long(m, r, 0x98CA0u);
    if (Gl_00A454(m, r) < 0)
        return -1;
    /* 0x098CA0 asr.l #$6, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 6u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 5u) & 1u, 1);
    }
    /* 0x098CA2 muls.w d2, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)((uint16_t)r->d[2]) * (int32_t)(int16_t)r->d[0]);
    set_nz(r, r->d[0], 0x80000000u);
    /* 0x098CA4 move.l d0, d3 */
    {
        uint32_t value = r->d[0];
        r->d[3] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098CA6 clr.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u);
    set_nz(r, 0u, 0x80u);
    /* 0x098CA8 move.l d0, $28(a3) */
    {
        uint32_t value = r->d[0];
        wr32(m, (r->a[3] + 0x28u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098CAC move.w d1, d0 */
    {
        uint32_t value = (uint16_t)r->d[1];
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098CAE jsr $a3f6.l */
    push_long(m, r, 0x98CB4u);
    if (Gl_00A3F6(m, r) < 0)
        return -1;
    /* 0x098CB4 asr.l #$6, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 6u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 5u) & 1u, 1);
    }
    /* 0x098CB6 muls.w d2, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)((uint16_t)r->d[2]) * (int32_t)(int16_t)r->d[0]);
    set_nz(r, r->d[0], 0x80000000u);
    /* 0x098CB8 move.l d0, d4 */
    {
        uint32_t value = r->d[0];
        r->d[4] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098CBA clr.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u);
    set_nz(r, 0u, 0x80u);
    /* 0x098CBC move.l d0, $2c(a3) */
    {
        uint32_t value = r->d[0];
        wr32(m, (r->a[3] + 0x2Cu), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098CC0 move.w $18(a3), d1 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x18u);
        r->d[1] = set_word(r->d[1], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098CC4 lsr.w #$4, d1 */
    {
        uint32_t value = (uint16_t)r->d[1];
        uint32_t result = value >> 4u;
        r->d[1] = set_word(r->d[1], result);
        set_shift_flags(r, result, 0x8000u, (value >> 3u) & 1u, 1);
    }
    /* 0x098CC6 move.w d1, d0 */
    {
        uint32_t value = (uint16_t)r->d[1];
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098CC8 jsr $a454.l */
    push_long(m, r, 0x98CCEu);
    if (Gl_00A454(m, r) < 0)
        return -1;
    /* 0x098CCE asr.l #$3, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 3u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 2u) & 1u, 1);
    }
    /* 0x098CD0 clr.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u);
    set_nz(r, 0u, 0x80u);
    /* 0x098CD2 add.l d0, $28(a3) */
    {
        uint32_t source = r->d[0];
        uint32_t destination = rd32(m, (r->a[3] + 0x28u));
        uint32_t result = destination + source;
        wr32(m, (r->a[3] + 0x28u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098CD6 move.w d1, d0 */
    {
        uint32_t value = (uint16_t)r->d[1];
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098CD8 jsr $a3f6.l */
    push_long(m, r, 0x98CDEu);
    if (Gl_00A3F6(m, r) < 0)
        return -1;
    /* 0x098CDE asr.l #$3, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 3u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 2u) & 1u, 1);
    }
    /* 0x098CE0 clr.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u);
    set_nz(r, 0u, 0x80u);
    /* 0x098CE2 add.l d0, $2c(a3) */
    {
        uint32_t source = r->d[0];
        uint32_t destination = rd32(m, (r->a[3] + 0x2Cu));
        uint32_t result = destination + source;
        wr32(m, (r->a[3] + 0x2Cu), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098CE6 move.l d4, d1 */
    {
        uint32_t value = r->d[4];
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098CE8 move.l d3, d0 */
    {
        uint32_t value = r->d[3];
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098CEA asr.l #$2, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 2u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 1u) & 1u, 1);
    }
    /* 0x098CEC asr.l #$2, d1 */
    {
        uint32_t value = (uint32_t)r->d[1];
        uint32_t result = (uint32_t)((int32_t)value >> 2u);
        r->d[1] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 1u) & 1u, 1);
    }
    /* 0x098CEE clr.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u);
    set_nz(r, 0u, 0x80u);
    /* 0x098CF0 clr.b d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(0u);
    set_nz(r, 0u, 0x80u);
    /* 0x098CF2 move.l d0, $20(a3) */
    {
        uint32_t value = r->d[0];
        wr32(m, (r->a[3] + 0x20u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098CF6 move.l d1, $24(a3) */
    {
        uint32_t value = r->d[1];
        wr32(m, (r->a[3] + 0x24u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098CFA move.w $16(a3), d0 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x16u);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098CFE andi.w #$3fff, d0 */
    {
        uint32_t source = 0x3FFFu;
        uint32_t destination = r->d[0];
        uint32_t result = destination & source;
        r->d[0] = set_word(r->d[0], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x098D02 lsr.w #$6, d0 */
    {
        uint32_t value = (uint16_t)r->d[0];
        uint32_t result = value >> 6u;
        r->d[0] = set_word(r->d[0], result);
        set_shift_flags(r, result, 0x8000u, (value >> 5u) & 1u, 1);
    }
    /* 0x098D04 move.w d0, $1e(a3) */
    {
        uint32_t value = (uint16_t)r->d[0];
        wr16(m, (r->a[3] + 0x1Eu), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098D08 movem.l $8(a4), d0-d1 */
    {
        uint32_t base = r->a[4] + 0x8u;
        r->d[0] = rd32(m, base);
        r->d[1] = rd32(m, base + 0x4u);
    }
    /* 0x098D0E add.l $810(a16, d7.w * 8), d0 */
    {
        uint32_t source = rd32(m, 0x99520u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098D14 add.l $80e(a16, d7.w * 8), d1 */
    {
        uint32_t source = rd32(m, 0x99524u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098D1A move.l d0, d2 */
    {
        uint32_t value = r->d[0];
        r->d[2] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098D1C move.l d1, d3 */
    {
        uint32_t value = r->d[1];
        r->d[3] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098D1E add.l $28(a3), d2 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x28u);
        uint32_t destination = r->d[2];
        uint32_t result = destination + source;
        r->d[2] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098D22 add.l $2c(a3), d3 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x2Cu);
        uint32_t destination = r->d[3];
        uint32_t result = destination + source;
        r->d[3] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098D26 move.l $10(a4), d4 */
    {
        uint32_t value = rd32(m, r->a[4] + 0x10u);
        r->d[4] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098D2A asr.l #$8, d4 */
    {
        uint32_t value = (uint32_t)r->d[4];
        uint32_t result = (uint32_t)((int32_t)value >> 8u);
        r->d[4] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 7u) & 1u, 1);
    }
    /* 0x098D2C addi.w #$40, d4 */
    {
        uint32_t source = 0x40u;
        uint32_t destination = r->d[4];
        uint32_t result = destination + source;
        r->d[4] = set_word(r->d[4], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x098D30 sub.l -$2968(a5), d0 */
    {
        uint32_t source = rd32(m, r->a[5] - 0x2968u);
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 1);
    }
    /* 0x098D34 sub.l -$2968(a5), d2 */
    {
        uint32_t source = rd32(m, r->a[5] - 0x2968u);
        uint32_t destination = r->d[2];
        uint32_t result = destination - source;
        r->d[2] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 1);
    }
    /* 0x098D38 divs.w d4, d0 */
    {
        uint32_t divisor = (uint16_t)r->d[4];
        if ((uint16_t)divisor == 0u)
            return -1;
        divide_signed_word(r, &r->d[0], divisor);
    }
    /* 0x098D3A divs.w d4, d1 */
    {
        uint32_t divisor = (uint16_t)r->d[4];
        if ((uint16_t)divisor == 0u)
            return -1;
        divide_signed_word(r, &r->d[1], divisor);
    }
    /* 0x098D3C ext.l d0 */
    {
        uint32_t result = (uint32_t)(int32_t)(int16_t)r->d[0];
        r->d[0] = result;
        set_nz(r, result, 0x80000000u);
    }
    /* 0x098D3E ext.l d1 */
    {
        uint32_t result = (uint32_t)(int32_t)(int16_t)r->d[1];
        r->d[1] = result;
        set_nz(r, result, 0x80000000u);
    }
    /* 0x098D40 asr.l #$3, d2 */
    {
        uint32_t value = (uint32_t)r->d[2];
        uint32_t result = (uint32_t)((int32_t)value >> 3u);
        r->d[2] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 2u) & 1u, 1);
    }
    /* 0x098D42 asr.l #$3, d3 */
    {
        uint32_t value = (uint32_t)r->d[3];
        uint32_t result = (uint32_t)((int32_t)value >> 3u);
        r->d[3] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 2u) & 1u, 1);
    }
    /* 0x098D44 jsr $afa4.l */
    push_long(m, r, 0x98D4Au);
    if (Gl_00AFA4(m, r) < 0)
        return -1;
    /* 0x098D4A andi.w #$ff, d0 */
    {
        uint32_t source = 0xFFu;
        uint32_t destination = r->d[0];
        uint32_t result = destination & source;
        r->d[0] = set_word(r->d[0], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x098D4E move.w d0, $1e(a3) */
    {
        uint32_t value = (uint16_t)r->d[0];
        wr16(m, (r->a[3] + 0x1Eu), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098D52 move.l $28(a3), $30(a3) */
    {
        uint32_t value = rd32(m, r->a[3] + 0x28u);
        wr32(m, (r->a[3] + 0x30u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098D58 move.l $2c(a3), $34(a3) */
    {
        uint32_t value = rd32(m, r->a[3] + 0x2Cu);
        wr32(m, (r->a[3] + 0x34u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098D5E move.w $18(a3), d1 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x18u);
        r->d[1] = set_word(r->d[1], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098D62 lsr.w #$4, d1 */
    {
        uint32_t value = (uint16_t)r->d[1];
        uint32_t result = value >> 4u;
        r->d[1] = set_word(r->d[1], result);
        set_shift_flags(r, result, 0x8000u, (value >> 3u) & 1u, 1);
    }
    /* 0x098D64 move.w d1, d0 */
    {
        uint32_t value = (uint16_t)r->d[1];
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098D66 jsr $a454.l */
    push_long(m, r, 0x98D6Cu);
    if (Gl_00A454(m, r) < 0)
        return -1;
    /* 0x098D6C asr.l #$1, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 1u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 0u) & 1u, 1);
    }
    /* 0x098D6E move.l d0, d2 */
    {
        uint32_t value = r->d[0];
        r->d[2] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098D70 asr.l #$2, d2 */
    {
        uint32_t value = (uint32_t)r->d[2];
        uint32_t result = (uint32_t)((int32_t)value >> 2u);
        r->d[2] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 1u) & 1u, 1);
    }
    /* 0x098D72 sub.l d2, d0 */
    {
        uint32_t source = r->d[2];
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 1);
    }
    /* 0x098D74 asr.l #$3, d2 */
    {
        uint32_t value = (uint32_t)r->d[2];
        uint32_t result = (uint32_t)((int32_t)value >> 3u);
        r->d[2] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 2u) & 1u, 1);
    }
    /* 0x098D76 add.l d2, d0 */
    {
        uint32_t source = r->d[2];
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098D78 clr.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u);
    set_nz(r, 0u, 0x80u);
    /* 0x098D7A add.l d0, $30(a3) */
    {
        uint32_t source = r->d[0];
        uint32_t destination = rd32(m, (r->a[3] + 0x30u));
        uint32_t result = destination + source;
        wr32(m, (r->a[3] + 0x30u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098D7E move.w d1, d0 */
    {
        uint32_t value = (uint16_t)r->d[1];
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098D80 jsr $a3f6.l */
    push_long(m, r, 0x98D86u);
    if (Gl_00A3F6(m, r) < 0)
        return -1;
    /* 0x098D86 asr.l #$1, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 1u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 0u) & 1u, 1);
    }
    /* 0x098D88 move.l d0, d2 */
    {
        uint32_t value = r->d[0];
        r->d[2] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098D8A asr.l #$2, d2 */
    {
        uint32_t value = (uint32_t)r->d[2];
        uint32_t result = (uint32_t)((int32_t)value >> 2u);
        r->d[2] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 1u) & 1u, 1);
    }
    /* 0x098D8C sub.l d2, d0 */
    {
        uint32_t source = r->d[2];
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 1);
    }
    /* 0x098D8E asr.l #$3, d2 */
    {
        uint32_t value = (uint32_t)r->d[2];
        uint32_t result = (uint32_t)((int32_t)value >> 3u);
        r->d[2] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 2u) & 1u, 1);
    }
    /* 0x098D90 add.l d2, d0 */
    {
        uint32_t source = r->d[2];
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098D92 clr.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u);
    set_nz(r, 0u, 0x80u);
    /* 0x098D94 add.l d0, $34(a3) */
    {
        uint32_t source = r->d[0];
        uint32_t destination = rd32(m, (r->a[3] + 0x34u));
        uint32_t result = destination + source;
        wr32(m, (r->a[3] + 0x34u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098D98 tst.b $45(a3) */
    set_nz(r, rd8(m, (r->a[3] + 0x45u)), 0x80u);
    /* 0x098D9C bne.w $98e3c */
    if (!(r->sr & 4u))
        goto loc_098E3C;
    /* 0x098DA0 tst.b $4b(a3) */
    set_nz(r, rd8(m, (r->a[3] + 0x4Bu)), 0x80u);
    /* 0x098DA4 bne.w $98e3c */
    if (!(r->sr & 4u))
        goto loc_098E3C;
    /* 0x098DA8 move.l $28(a3), $38(a3) */
    {
        uint32_t value = rd32(m, r->a[3] + 0x28u);
        wr32(m, (r->a[3] + 0x38u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098DAE move.l $2c(a3), $3c(a3) */
    {
        uint32_t value = rd32(m, r->a[3] + 0x2Cu);
        wr32(m, (r->a[3] + 0x3Cu), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098DB4 move.w $18(a3), d1 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x18u);
        r->d[1] = set_word(r->d[1], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098DB8 lsr.w #$4, d1 */
    {
        uint32_t value = (uint16_t)r->d[1];
        uint32_t result = value >> 4u;
        r->d[1] = set_word(r->d[1], result);
        set_shift_flags(r, result, 0x8000u, (value >> 3u) & 1u, 1);
    }
    /* 0x098DBA move.w d1, d0 */
    {
        uint32_t value = (uint16_t)r->d[1];
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098DBC jsr $a454.l */
    push_long(m, r, 0x98DC2u);
    if (Gl_00A454(m, r) < 0)
        return -1;
    /* 0x098DC2 asr.l #$1, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 1u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 0u) & 1u, 1);
    }
    /* 0x098DC4 move.l d0, d2 */
    {
        uint32_t value = r->d[0];
        r->d[2] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098DC6 asr.l #$2, d2 */
    {
        uint32_t value = (uint32_t)r->d[2];
        uint32_t result = (uint32_t)((int32_t)value >> 2u);
        r->d[2] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 1u) & 1u, 1);
    }
    /* 0x098DC8 add.l d2, d0 */
    {
        uint32_t source = r->d[2];
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098DCA clr.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u);
    set_nz(r, 0u, 0x80u);
    /* 0x098DCC add.l d0, $38(a3) */
    {
        uint32_t source = r->d[0];
        uint32_t destination = rd32(m, (r->a[3] + 0x38u));
        uint32_t result = destination + source;
        wr32(m, (r->a[3] + 0x38u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098DD0 move.w d1, d0 */
    {
        uint32_t value = (uint16_t)r->d[1];
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098DD2 jsr $a3f6.l */
    push_long(m, r, 0x98DD8u);
    if (Gl_00A3F6(m, r) < 0)
        return -1;
    /* 0x098DD8 asr.l #$1, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 1u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 0u) & 1u, 1);
    }
    /* 0x098DDA move.l d0, d2 */
    {
        uint32_t value = r->d[0];
        r->d[2] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098DDC asr.l #$2, d2 */
    {
        uint32_t value = (uint32_t)r->d[2];
        uint32_t result = (uint32_t)((int32_t)value >> 2u);
        r->d[2] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 1u) & 1u, 1);
    }
    /* 0x098DDE add.l d2, d0 */
    {
        uint32_t source = r->d[2];
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098DE0 clr.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u);
    set_nz(r, 0u, 0x80u);
    /* 0x098DE2 add.l d0, $3c(a3) */
    {
        uint32_t source = r->d[0];
        uint32_t destination = rd32(m, (r->a[3] + 0x3Cu));
        uint32_t result = destination + source;
        wr32(m, (r->a[3] + 0x3Cu), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098DE6 move.w $46(a3), d2 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x46u);
        r->d[2] = set_word(r->d[2], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098DEA beq.b $98e28 */
    if ((r->sr & 4u))
        goto loc_098E28;
    /* 0x098DEC move.w $21e(a16, d2.w * 2), d2 */
    {
        uint32_t value = rd16(m, 0x9900Cu + (uint32_t)(int32_t)(int16_t)r->d[2] * 2u);
        r->d[2] = set_word(r->d[2], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098DF2 subq.w #$1, $46(a3) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[3] + 0x46u));
        uint32_t result = destination - source;
        wr16(m, (r->a[3] + 0x46u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x098DF6 move.w $1a(a3), d1 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x1Au);
        r->d[1] = set_word(r->d[1], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098DFA lsr.w #$4, d1 */
    {
        uint32_t value = (uint16_t)r->d[1];
        uint32_t result = value >> 4u;
        r->d[1] = set_word(r->d[1], result);
        set_shift_flags(r, result, 0x8000u, (value >> 3u) & 1u, 1);
    }
    /* 0x098DFC addi.w #$200, d1 */
    {
        uint32_t source = 0x200u;
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = set_word(r->d[1], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x098E00 andi.w #$3ff, d1 */
    {
        uint32_t source = 0x3FFu;
        uint32_t destination = r->d[1];
        uint32_t result = destination & source;
        r->d[1] = set_word(r->d[1], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x098E04 move.w d1, d0 */
    {
        uint32_t value = (uint16_t)r->d[1];
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098E06 jsr $a454.l */
    push_long(m, r, 0x98E0Cu);
    if (Gl_00A454(m, r) < 0)
        return -1;
    /* 0x098E0C asr.l #$6, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 6u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 5u) & 1u, 1);
    }
    /* 0x098E0E muls.w d2, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)((uint16_t)r->d[2]) * (int32_t)(int16_t)r->d[0]);
    set_nz(r, r->d[0], 0x80000000u);
    /* 0x098E10 clr.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u);
    set_nz(r, 0u, 0x80u);
    /* 0x098E12 add.l d0, $38(a3) */
    {
        uint32_t source = r->d[0];
        uint32_t destination = rd32(m, (r->a[3] + 0x38u));
        uint32_t result = destination + source;
        wr32(m, (r->a[3] + 0x38u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098E16 move.w d1, d0 */
    {
        uint32_t value = (uint16_t)r->d[1];
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098E18 jsr $a3f6.l */
    push_long(m, r, 0x98E1Eu);
    if (Gl_00A3F6(m, r) < 0)
        return -1;
    /* 0x098E1E asr.l #$6, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 6u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 5u) & 1u, 1);
    }
    /* 0x098E20 muls.w d2, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)((uint16_t)r->d[2]) * (int32_t)(int16_t)r->d[0]);
    set_nz(r, r->d[0], 0x80000000u);
    /* 0x098E22 clr.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u);
    set_nz(r, 0u, 0x80u);
    /* 0x098E24 add.l d0, $3c(a3) */
    {
        uint32_t source = r->d[0];
        uint32_t destination = rd32(m, (r->a[3] + 0x3Cu));
        uint32_t result = destination + source;
        wr32(m, (r->a[3] + 0x3Cu), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
loc_098E28:
    /* 0x098E28 move.w $1a(a3), d0 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x1Au);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098E2C move.w $82(a4), d1 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x82u);
        r->d[1] = set_word(r->d[1], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098E30 move.w $12(a3), d2 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x12u);
        r->d[2] = set_word(r->d[2], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098E34 jsr $9a5d2(pc) */
    push_long(m, r, 0x98E38u);
    if (sub_09A5D2(m, r) < 0)
        return -1;
    /* 0x098E38 move.w d0, $1a(a3) */
    {
        uint32_t value = (uint16_t)r->d[0];
        wr16(m, (r->a[3] + 0x1Au), value);
        set_nz(r, value, 0x8000u);
    }
loc_098E3C:
    /* 0x098E3C lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x098E40 addq.w #$1, d7 */
    {
        uint32_t source = 0x1u;
        uint32_t destination = r->d[7];
        uint32_t result = destination + source;
        r->d[7] = set_word(r->d[7], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x098E42 cmpi.w #$4, d7 */
    {
        uint32_t source = 0x4u;
        uint32_t destination = r->d[7];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x098E46 bne.w $98c44 */
    if (!(r->sr & 4u))
        goto loc_098C44;
    /* 0x098E4A tst.w $94(a4) */
    set_nz(r, rd16(m, (r->a[4] + 0x94u)), 0x8000u);
    /* 0x098E4E bne.w $98f00 */
    if (!(r->sr & 4u))
        goto loc_098F00;
    /* 0x098E52 lea.l $200(a4), a3 */
    r->a[3] = r->a[4] + 0x200u;
    /* 0x098E56 moveq #$0, d7 */
    r->d[7] = 0u;
    set_nz(r, r->d[7], 0x80000000u);
loc_098E58:
    /* 0x098E58 cmpi.b #$1, (a3) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd8(m, (r->a[3]));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x80u, 1, 0);
    }
    /* 0x098E5C bne.w $98eee */
    if (!(r->sr & 4u))
        goto loc_098EEE;
    /* 0x098E60 cmpi.b #$1c, $1(a3) */
    {
        uint32_t source = 0x1Cu;
        uint32_t destination = rd8(m, (r->a[3] + 0x1u));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x80u, 1, 0);
    }
    /* 0x098E66 bcs.b $98e9a */
    if ((r->sr & 1u))
        goto loc_098E9A;
    /* 0x098E68 move.b $a(a3), d1 */
    {
        uint32_t value = rd8(m, r->a[3] + 0xAu);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(value);
        set_nz(r, value, 0x80u);
    }
    /* 0x098E6C move.b d1, d0 */
    {
        uint32_t value = (uint8_t)r->d[1];
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
        set_nz(r, value, 0x80u);
    }
    /* 0x098E6E jsr $9e5e.l */
    push_long(m, r, 0x98E74u);
    return -1; /* 009E5E pending translation. */
    /* 0x098E74 asr.l #$5, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 5u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 4u) & 1u, 1);
    }
    /* 0x098E76 sub.l $10(a3), d0 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x10u);
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 1);
    }
    /* 0x098E7A asr.l #$4, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 4u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 3u) & 1u, 1);
    }
    /* 0x098E7C add.l d0, $10(a3) */
    {
        uint32_t source = r->d[0];
        uint32_t destination = rd32(m, (r->a[3] + 0x10u));
        uint32_t result = destination + source;
        wr32(m, (r->a[3] + 0x10u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098E80 move.b d1, d0 */
    {
        uint32_t value = (uint8_t)r->d[1];
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
        set_nz(r, value, 0x80u);
    }
    /* 0x098E82 jsr $9e4e.l */
    push_long(m, r, 0x98E88u);
    return -1; /* 009E4E pending translation. */
    /* 0x098E88 asr.l #$5, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 5u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 4u) & 1u, 1);
    }
    /* 0x098E8A sub.l $14(a3), d0 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x14u);
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 1);
    }
    /* 0x098E8E asr.l #$4, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 4u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 3u) & 1u, 1);
    }
    /* 0x098E90 add.l d0, $14(a3) */
    {
        uint32_t source = r->d[0];
        uint32_t destination = rd32(m, (r->a[3] + 0x14u));
        uint32_t result = destination + source;
        wr32(m, (r->a[3] + 0x14u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098E94 subq.b #$1, $1(a3) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd8(m, (r->a[3] + 0x1u));
        uint32_t result = destination - source;
        wr8(m, (r->a[3] + 0x1u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80u, 1, 1);
    }
    /* 0x098E98 bra.b $98ede */
    goto loc_098EDE;
loc_098E9A:
    /* 0x098E9A move.l $10(a3), d0 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x10u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098E9E asr.l #$4, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 4u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 3u) & 1u, 1);
    }
    /* 0x098EA0 sub.l d0, $10(a3) */
    {
        uint32_t source = r->d[0];
        uint32_t destination = rd32(m, (r->a[3] + 0x10u));
        uint32_t result = destination - source;
        wr32(m, (r->a[3] + 0x10u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 1);
    }
    /* 0x098EA4 move.l $14(a3), d1 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x14u);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098EA8 asr.l #$4, d1 */
    {
        uint32_t value = (uint32_t)r->d[1];
        uint32_t result = (uint32_t)((int32_t)value >> 4u);
        r->d[1] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 3u) & 1u, 1);
    }
    /* 0x098EAA sub.l d0, $14(a3) */
    {
        uint32_t source = r->d[0];
        uint32_t destination = rd32(m, (r->a[3] + 0x14u));
        uint32_t result = destination - source;
        wr32(m, (r->a[3] + 0x14u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 1);
    }
    /* 0x098EAE subq.b #$1, $1(a3) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd8(m, (r->a[3] + 0x1u));
        uint32_t result = destination - source;
        wr8(m, (r->a[3] + 0x1u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80u, 1, 1);
    }
    /* 0x098EB2 bne.b $98ede */
    if (!(r->sr & 4u))
        goto loc_098EDE;
    /* 0x098EB4 move.b #$2, (a3) */
    {
        uint32_t value = 0x2u;
        wr8(m, (r->a[3]), value);
        set_nz(r, value, 0x80u);
    }
    /* 0x098EB8 move.l -$7f0a(a5), d0 */
    {
        uint32_t value = rd32(m, r->a[5] - 0x7F0Au);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098EBC ror.l d7, d0 */
    {
        uint32_t count = r->d[7] & 63u;
        uint32_t shift = count & 31u;
        uint32_t value = r->d[0];
        r->d[0] = (value >> shift) | (value << ((0u - shift) & 31u));
        set_shift_flags(r, r->d[0], 0x80000000u,
                        count ? r->d[0] >> 31 : 0u, 0);
    }
    /* 0x098EBE andi.b #$1f, d0 */
    {
        uint32_t source = 0x1Fu;
        uint32_t destination = r->d[0];
        uint32_t result = destination & source;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(result);
        set_nz(r, result, 0x80u);
    }
    /* 0x098EC2 addi.b #$32, d0 */
    {
        uint32_t source = 0x32u;
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(result);
        set_arithmetic_flags(r, destination, source, result, 0x80u, 0, 1);
    }
    /* 0x098EC6 move.b d0, $1(a3) */
    {
        uint32_t value = (uint8_t)r->d[0];
        wr8(m, (r->a[3] + 0x1u), value);
        set_nz(r, value, 0x80u);
    }
    /* 0x098ECA move.w #$40, d0 */
    {
        uint32_t value = 0x40u;
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098ECE btst.b #$0, d7 */
    {
        uint32_t bit = 1u << (0u & 31u);
        uint32_t value = r->d[7];
        r->sr = (r->sr & ~4u) | ((value & bit) == 0u ? 4u : 0u);
    }
    /* 0x098ED2 beq.b $98ed6 */
    if ((r->sr & 4u))
        goto loc_098ED6;
    /* 0x098ED4 neg.w d0 */
    {
        uint32_t original = r->d[0];
        uint32_t result = 0u - original;
        r->d[0] = set_word(r->d[0], result);
        set_arithmetic_flags(r, 0u, original, result, 0x8000u, 1, 1);
    }
loc_098ED6:
    /* 0x098ED6 move.w d0, $2(a3) */
    {
        uint32_t value = (uint16_t)r->d[0];
        wr16(m, (r->a[3] + 0x2u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098EDA clr.w $30(a3) */
    wr16(m, (r->a[3] + 0x30u), 0u);
    set_nz(r, 0u, 0x8000u);
loc_098EDE:
    /* 0x098EDE move.l $10(a3), d0 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x10u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098EE2 move.l $14(a3), d1 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x14u);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098EE6 add.l d0, $18(a3) */
    {
        uint32_t source = r->d[0];
        uint32_t destination = rd32(m, (r->a[3] + 0x18u));
        uint32_t result = destination + source;
        wr32(m, (r->a[3] + 0x18u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098EEA add.l d1, $1c(a3) */
    {
        uint32_t source = r->d[1];
        uint32_t destination = rd32(m, (r->a[3] + 0x1Cu));
        uint32_t result = destination + source;
        wr32(m, (r->a[3] + 0x1Cu), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
loc_098EEE:
    /* 0x098EEE lea.l $40(a3), a3 */
    r->a[3] = r->a[3] + 0x40u;
    /* 0x098EF2 addq.w #$1, d7 */
    {
        uint32_t source = 0x1u;
        uint32_t destination = r->d[7];
        uint32_t result = destination + source;
        r->d[7] = set_word(r->d[7], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x098EF4 cmpi.w #$4, d7 */
    {
        uint32_t source = 0x4u;
        uint32_t destination = r->d[7];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x098EF8 bne.w $98e58 */
    if (!(r->sr & 4u))
        goto loc_098E58;
    /* 0x098EFC bra.w $98f7c */
    goto loc_098F7C;
loc_098F00:
    /* 0x098F00 lea.l $200(a4), a3 */
    r->a[3] = r->a[4] + 0x200u;
    /* 0x098F04 moveq #$0, d7 */
    r->d[7] = 0u;
    set_nz(r, r->d[7], 0x80000000u);
loc_098F06:
    /* 0x098F06 cmpi.b #$1, (a3) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd8(m, (r->a[3]));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x80u, 1, 0);
    }
    /* 0x098F0A bne.w $98f6e */
    if (!(r->sr & 4u))
        goto loc_098F6E;
    /* 0x098F0E move.b $a(a3), d1 */
    {
        uint32_t value = rd8(m, r->a[3] + 0xAu);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(value);
        set_nz(r, value, 0x80u);
    }
    /* 0x098F12 move.b d1, d0 */
    {
        uint32_t value = (uint8_t)r->d[1];
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
        set_nz(r, value, 0x80u);
    }
    /* 0x098F14 jsr $9e5e.l */
    push_long(m, r, 0x98F1Au);
    return -1; /* 009E5E pending translation. */
    /* 0x098F1A asr.l #$4, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 4u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 3u) & 1u, 1);
    }
    /* 0x098F1C move.l d0, d2 */
    {
        uint32_t value = r->d[0];
        r->d[2] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098F1E asr.l #$2, d2 */
    {
        uint32_t value = (uint32_t)r->d[2];
        uint32_t result = (uint32_t)((int32_t)value >> 2u);
        r->d[2] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 1u) & 1u, 1);
    }
    /* 0x098F20 sub.l d2, d0 */
    {
        uint32_t source = r->d[2];
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 1);
    }
    /* 0x098F22 sub.l $10(a3), d0 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x10u);
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 1);
    }
    /* 0x098F26 asr.l #$2, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 2u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 1u) & 1u, 1);
    }
    /* 0x098F28 add.l d0, $10(a3) */
    {
        uint32_t source = r->d[0];
        uint32_t destination = rd32(m, (r->a[3] + 0x10u));
        uint32_t result = destination + source;
        wr32(m, (r->a[3] + 0x10u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098F2C move.l $1c(a4), $14(a3) */
    {
        uint32_t value = rd32(m, r->a[4] + 0x1Cu);
        wr32(m, (r->a[3] + 0x14u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098F32 move.l $10(a3), d0 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x10u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098F36 move.l $14(a3), d1 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x14u);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098F3A add.l d0, $18(a3) */
    {
        uint32_t source = r->d[0];
        uint32_t destination = rd32(m, (r->a[3] + 0x18u));
        uint32_t result = destination + source;
        wr32(m, (r->a[3] + 0x18u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098F3E add.l d1, $1c(a3) */
    {
        uint32_t source = r->d[1];
        uint32_t destination = rd32(m, (r->a[3] + 0x1Cu));
        uint32_t result = destination + source;
        wr32(m, (r->a[3] + 0x1Cu), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098F42 subq.b #$1, $1(a3) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd8(m, (r->a[3] + 0x1u));
        uint32_t result = destination - source;
        wr8(m, (r->a[3] + 0x1u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80u, 1, 1);
    }
    /* 0x098F46 bne.b $98f6e */
    if (!(r->sr & 4u))
        goto loc_098F6E;
    /* 0x098F48 move.b #$2, (a3) */
    {
        uint32_t value = 0x2u;
        wr8(m, (r->a[3]), value);
        set_nz(r, value, 0x80u);
    }
    /* 0x098F4C move.l -$7f0a(a5), d0 */
    {
        uint32_t value = rd32(m, r->a[5] - 0x7F0Au);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098F50 ror.l d7, d0 */
    {
        uint32_t count = r->d[7] & 63u;
        uint32_t shift = count & 31u;
        uint32_t value = r->d[0];
        r->d[0] = (value >> shift) | (value << ((0u - shift) & 31u));
        set_shift_flags(r, r->d[0], 0x80000000u,
                        count ? r->d[0] >> 31 : 0u, 0);
    }
    /* 0x098F52 andi.b #$3f, d0 */
    {
        uint32_t source = 0x3Fu;
        uint32_t destination = r->d[0];
        uint32_t result = destination & source;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(result);
        set_nz(r, result, 0x80u);
    }
    /* 0x098F56 addi.b #$a, d0 */
    {
        uint32_t source = 0xAu;
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(result);
        set_arithmetic_flags(r, destination, source, result, 0x80u, 0, 1);
    }
    /* 0x098F5A move.b d0, $1(a3) */
    {
        uint32_t value = (uint8_t)r->d[0];
        wr8(m, (r->a[3] + 0x1u), value);
        set_nz(r, value, 0x80u);
    }
    /* 0x098F5E move.w #$40, d0 */
    {
        uint32_t value = 0x40u;
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098F62 btst.b #$0, d7 */
    {
        uint32_t bit = 1u << (0u & 31u);
        uint32_t value = r->d[7];
        r->sr = (r->sr & ~4u) | ((value & bit) == 0u ? 4u : 0u);
    }
    /* 0x098F66 beq.b $98f6a */
    if ((r->sr & 4u))
        goto loc_098F6A;
    /* 0x098F68 neg.w d0 */
    {
        uint32_t original = r->d[0];
        uint32_t result = 0u - original;
        r->d[0] = set_word(r->d[0], result);
        set_arithmetic_flags(r, 0u, original, result, 0x8000u, 1, 1);
    }
loc_098F6A:
    /* 0x098F6A move.w d0, $2(a3) */
    {
        uint32_t value = (uint16_t)r->d[0];
        wr16(m, (r->a[3] + 0x2u), value);
        set_nz(r, value, 0x8000u);
    }
loc_098F6E:
    /* 0x098F6E lea.l $40(a3), a3 */
    r->a[3] = r->a[3] + 0x40u;
    /* 0x098F72 addq.w #$1, d7 */
    {
        uint32_t source = 0x1u;
        uint32_t destination = r->d[7];
        uint32_t result = destination + source;
        r->d[7] = set_word(r->d[7], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x098F74 cmpi.w #$4, d7 */
    {
        uint32_t source = 0x4u;
        uint32_t destination = r->d[7];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x098F78 bne.w $98f06 */
    if (!(r->sr & 4u))
        goto loc_098F06;
loc_098F7C:
    /* 0x098F7C lea.l $200(a4), a3 */
    r->a[3] = r->a[4] + 0x200u;
    /* 0x098F80 moveq #$0, d7 */
    r->d[7] = 0u;
    set_nz(r, r->d[7], 0x80000000u);
loc_098F82:
    /* 0x098F82 cmpi.b #$2, (a3) */
    {
        uint32_t source = 0x2u;
        uint32_t destination = rd8(m, (r->a[3]));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x80u, 1, 0);
    }
    /* 0x098F86 bne.b $98fd2 */
    if (!(r->sr & 4u))
        goto loc_098FD2;
    /* 0x098F88 move.l $10(a3), d0 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x10u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098F8C asr.l #$6, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (uint32_t)((int32_t)value >> 6u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 5u) & 1u, 1);
    }
    /* 0x098F8E sub.l d0, $10(a3) */
    {
        uint32_t source = r->d[0];
        uint32_t destination = rd32(m, (r->a[3] + 0x10u));
        uint32_t result = destination - source;
        wr32(m, (r->a[3] + 0x10u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 1);
    }
    /* 0x098F92 move.l -$294c(a5), d1 */
    {
        uint32_t value = rd32(m, r->a[5] - 0x294Cu);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098F96 sub.l $14(a3), d1 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x14u);
        uint32_t destination = r->d[1];
        uint32_t result = destination - source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 1);
    }
    /* 0x098F9A asr.l #$6, d1 */
    {
        uint32_t value = (uint32_t)r->d[1];
        uint32_t result = (uint32_t)((int32_t)value >> 6u);
        r->d[1] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 5u) & 1u, 1);
    }
    /* 0x098F9C add.l d1, $14(a3) */
    {
        uint32_t source = r->d[1];
        uint32_t destination = rd32(m, (r->a[3] + 0x14u));
        uint32_t result = destination + source;
        wr32(m, (r->a[3] + 0x14u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098FA0 move.w $2(a3), d0 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x2u);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098FA4 add.w d0, $6(a3) */
    {
        uint32_t source = (uint16_t)r->d[0];
        uint32_t destination = rd16(m, (r->a[3] + 0x6u));
        uint32_t result = destination + source;
        wr16(m, (r->a[3] + 0x6u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x098FA8 add.w d0, $8(a3) */
    {
        uint32_t source = (uint16_t)r->d[0];
        uint32_t destination = rd16(m, (r->a[3] + 0x8u));
        uint32_t result = destination + source;
        wr16(m, (r->a[3] + 0x8u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x098FAC move.l $10(a3), d0 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x10u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098FB0 move.l $14(a3), d1 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x14u);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098FB4 add.l d0, $18(a3) */
    {
        uint32_t source = r->d[0];
        uint32_t destination = rd32(m, (r->a[3] + 0x18u));
        uint32_t result = destination + source;
        wr32(m, (r->a[3] + 0x18u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098FB8 add.l d1, $1c(a3) */
    {
        uint32_t source = r->d[1];
        uint32_t destination = rd32(m, (r->a[3] + 0x1Cu));
        uint32_t result = destination + source;
        wr32(m, (r->a[3] + 0x1Cu), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098FBC addq.l #$8, $30(a3) */
    {
        uint32_t source = 0x8u;
        uint32_t destination = rd32(m, (r->a[3] + 0x30u));
        uint32_t result = destination + source;
        wr32(m, (r->a[3] + 0x30u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098FC0 move.l $30(a3), d0 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x30u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098FC4 add.l d0, $20(a3) */
    {
        uint32_t source = r->d[0];
        uint32_t destination = rd32(m, (r->a[3] + 0x20u));
        uint32_t result = destination + source;
        wr32(m, (r->a[3] + 0x20u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098FC8 subq.b #$1, $1(a3) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd8(m, (r->a[3] + 0x1u));
        uint32_t result = destination - source;
        wr8(m, (r->a[3] + 0x1u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80u, 1, 1);
    }
    /* 0x098FCC bne.b $98fd2 */
    if (!(r->sr & 4u))
        goto loc_098FD2;
    /* 0x098FCE move.b #$3, (a3) */
    {
        uint32_t value = 0x3u;
        wr8(m, (r->a[3]), value);
        set_nz(r, value, 0x80u);
    }
loc_098FD2:
    /* 0x098FD2 lea.l $40(a3), a3 */
    r->a[3] = r->a[3] + 0x40u;
    /* 0x098FD6 addq.w #$1, d7 */
    {
        uint32_t source = 0x1u;
        uint32_t destination = r->d[7];
        uint32_t result = destination + source;
        r->d[7] = set_word(r->d[7], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x098FD8 cmpi.w #$4, d7 */
    {
        uint32_t source = 0x4u;
        uint32_t destination = r->d[7];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x098FDC bne.w $98f82 */
    if (!(r->sr & 4u))
        goto loc_098F82;
    /* 0x098FE0 lea.l $c0(a4), a3 */
    r->a[3] = r->a[4] + 0xC0u;
    /* 0x098FE4 moveq #$0, d7 */
    r->d[7] = 0u;
    set_nz(r, r->d[7], 0x80000000u);
loc_098FE6:
    /* 0x098FE6 cmpi.w #$1, (a3) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[3]));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x098FEA bne.b $98ffc */
    if (!(r->sr & 4u))
        goto loc_098FFC;
    /* 0x098FEC tst.w $1c(a3) */
    set_nz(r, rd16(m, (r->a[3] + 0x1Cu)), 0x8000u);
    /* 0x098FF0 bne.b $98ff8 */
    if (!(r->sr & 4u))
        goto loc_098FF8;
    /* 0x098FF2 move.w #$0, (a3) */
    {
        uint32_t value = 0u;
        wr16(m, (r->a[3]), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098FF6 bra.b $98ffc */
    goto loc_098FFC;
loc_098FF8:
    /* 0x098FF8 subq.w #$1, $1c(a3) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[3] + 0x1Cu));
        uint32_t result = destination - source;
        wr16(m, (r->a[3] + 0x1Cu), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
loc_098FFC:
    /* 0x098FFC lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x099000 addq.w #$1, d7 */
    {
        uint32_t source = 0x1u;
        uint32_t destination = r->d[7];
        uint32_t result = destination + source;
        r->d[7] = set_word(r->d[7], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x099002 cmpi.w #$4, d7 */
    {
        uint32_t source = 0x4u;
        uint32_t destination = r->d[7];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x099006 bne.w $98fe6 */
    if (!(r->sr & 4u))
        goto loc_098FE6;
    /* 0x09900A rts */
    r->a[7] += 4u;
    return 0;
}
