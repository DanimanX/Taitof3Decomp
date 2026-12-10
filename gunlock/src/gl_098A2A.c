/* ROM 0x098A2A: Update the enemy velocity and transition its hit effects. */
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

static int sub_049E5C(const f3mem_t *m, f3regs_t *r);
static int sub_049E74(const f3mem_t *m, f3regs_t *r);

/* ROM 0x049E5C: Initialize the local effect countdown. */
static int sub_049E5C(const f3mem_t *m, f3regs_t *r)
{
    /* 0x049E5C sf.b (a3) */
    wr8(m, (r->a[3]), (0) ? 0xFFu : 0u);
    /* 0x049E5E move.b d0, $1(a3) */
    {
        uint32_t value = (uint8_t)r->d[0];
        wr8(m, (r->a[3] + 0x1u), value);
        set_nz(r, value, 0x80u);
    }
    /* 0x049E62 clr.w $2(a3) */
    wr16(m, (r->a[3] + 0x2u), 0u);
    set_nz(r, 0u, 0x8000u);
    /* 0x049E66 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x049E74: Update the local effect using mode 1. */
static int sub_049E74(const f3mem_t *m, f3regs_t *r)
{
    /* 0x049E74 moveq #$1, d7 */
    r->d[7] = 0x1u;
    set_nz(r, r->d[7], 0x80000000u);
    /* 0x049E76 bra.b $49e88 */
    return Gl_049E88(m, r);
}

int Gl_098A2A(const f3mem_t *m, f3regs_t *r)
{
    /* 0x098A2A lea.l $c0(a4), a3 */
    r->a[3] = r->a[4] + 0xC0u;
    /* 0x098A2E moveq #$0, d7 */
    r->d[7] = 0u;
    set_nz(r, r->d[7], 0x80000000u);
loc_098A30:
    /* 0x098A30 move.l $8(a4), d0 */
    {
        uint32_t value = rd32(m, r->a[4] + 0x8u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098A34 move.l $c(a4), d1 */
    {
        uint32_t value = rd32(m, r->a[4] + 0xCu);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098A38 add.l $ae6(a16, d7.w * 8), d0 */
    {
        uint32_t source = rd32(m, 0x99520u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098A3E add.l $ae4(a16, d7.w * 8), d1 */
    {
        uint32_t source = rd32(m, 0x99524u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098A44 move.l d0, $6c(a4) */
    {
        uint32_t value = r->d[0];
        wr32(m, (r->a[4] + 0x6Cu), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098A48 move.l d1, $70(a4) */
    {
        uint32_t value = r->d[1];
        wr32(m, (r->a[4] + 0x70u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098A4C tst.w (a3) */
    set_nz(r, rd16(m, (r->a[3])), 0x8000u);
    /* 0x098A4E bne.w $98b10 */
    if (!(r->sr & 4u))
        goto loc_098B10;
    /* 0x098A52 cmpi.b #$2, $4a(a3) */
    {
        uint32_t source = 0x2u;
        uint32_t destination = rd8(m, (r->a[3] + 0x4Au));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x80u, 1, 0);
    }
    /* 0x098A58 bne.w $98b10 */
    if (!(r->sr & 4u))
        goto loc_098B10;
    /* 0x098A5C tst.w $2(a3) */
    set_nz(r, rd16(m, (r->a[3] + 0x2u)), 0x8000u);
    /* 0x098A60 bne.b $98aa4 */
    if (!(r->sr & 4u))
        goto loc_098AA4;
    /* 0x098A62 clr.b $4b(a3) */
    wr8(m, (r->a[3] + 0x4Bu), 0u);
    set_nz(r, 0u, 0x80u);
    /* 0x098A66 move.w $1a(a3), d0 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x1Au);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098A6A asr.w #$4, d0 */
    {
        uint32_t value = (uint16_t)r->d[0];
        uint32_t result = (uint32_t)((int16_t)value >> 4u);
        r->d[0] = set_word(r->d[0], result);
        set_shift_flags(r, result, 0x8000u, (value >> 3u) & 1u, 1);
    }
    /* 0x098A6C cmp.w $12(a3), d0 */
    {
        uint32_t source = rd16(m, r->a[3] + 0x12u);
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x098A70 bne.b $98aa4 */
    if (!(r->sr & 4u))
        goto loc_098AA4;
    /* 0x098A72 move.w $8c(a4), d0 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x8Cu);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098A76 addq.w #$8, d0 */
    {
        uint32_t source = 0x8u;
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = set_word(r->d[0], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x098A78 cmp.w $68(a4), d0 */
    {
        uint32_t source = rd16(m, r->a[4] + 0x68u);
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x098A7C bge.w $98b10 */
    if ((((r->sr >> 2) ^ r->sr) & 2u) == 0)
        goto loc_098B10;
    /* 0x098A80 move.w d0, $2(a3) */
    {
        uint32_t value = (uint16_t)r->d[0];
        wr16(m, (r->a[3] + 0x2u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098A84 tst.b $45(a3) */
    set_nz(r, rd8(m, (r->a[3] + 0x45u)), 0x80u);
    /* 0x098A88 bne.b $98aa4 */
    if (!(r->sr & 4u))
        goto loc_098AA4;
    /* 0x098A8A movem.l d7/a3, -(a7) */
    r->a[7] -= 8u;
    wr32(m, r->a[7], r->d[7]);
    wr32(m, r->a[7] + 0x4u, r->a[3]);
    /* 0x098A8E move.w $2(a3), d0 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x2u);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098A92 asr.w #$1, d0 */
    {
        uint32_t value = (uint16_t)r->d[0];
        uint32_t result = (uint32_t)((int16_t)value >> 1u);
        r->d[0] = set_word(r->d[0], result);
        set_shift_flags(r, result, 0x8000u, (value >> 0u) & 1u, 1);
    }
    /* 0x098A94 subq.w #$3, d0 */
    {
        uint32_t source = 0x3u;
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        r->d[0] = set_word(r->d[0], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x098A96 lea.l $4c(a3), a3 */
    r->a[3] = r->a[3] + 0x4Cu;
    /* 0x098A9A jsr $49e5c.l */
    push_long(m, r, 0x98AA0u);
    if (sub_049E5C(m, r) < 0)
        return -1;
    /* 0x098AA0 movem.l (a7)+, d7/a3 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[3] = rd32(m, r->a[7] + 0x4u);
    r->a[7] = r->a[7] + 8u;
loc_098AA4:
    /* 0x098AA4 tst.w $2(a3) */
    set_nz(r, rd16(m, (r->a[3] + 0x2u)), 0x8000u);
    /* 0x098AA8 beq.b $98b10 */
    if ((r->sr & 4u))
        goto loc_098B10;
    /* 0x098AAA subq.w #$1, $2(a3) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[3] + 0x2u));
        uint32_t result = destination - source;
        wr16(m, (r->a[3] + 0x2u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x098AAE move.w $8c(a4), d0 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x8Cu);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098AB2 cmp.w $2(a3), d0 */
    {
        uint32_t source = rd16(m, r->a[3] + 0x2u);
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x098AB6 blt.b $98b10 */
    if ((((r->sr >> 2) ^ r->sr) & 2u) != 0)
        goto loc_098B10;
    /* 0x098AB8 asr.w #$1, d0 */
    {
        uint32_t value = (uint16_t)r->d[0];
        uint32_t result = (uint32_t)((int16_t)value >> 1u);
        r->d[0] = set_word(r->d[0], result);
        set_shift_flags(r, result, 0x8000u, (value >> 0u) & 1u, 1);
    }
    /* 0x098ABA cmp.w $2(a3), d0 */
    {
        uint32_t source = rd16(m, r->a[3] + 0x2u);
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x098ABE beq.b $98b0c */
    if ((r->sr & 4u))
        goto loc_098B0C;
    /* 0x098AC0 tst.b $45(a3) */
    set_nz(r, rd8(m, (r->a[3] + 0x45u)), 0x80u);
    /* 0x098AC4 bne.b $98b10 */
    if (!(r->sr & 4u))
        goto loc_098B10;
    /* 0x098AC6 move.b #$1, $4b(a3) */
    {
        uint32_t value = 0x1u;
        wr8(m, (r->a[3] + 0x4Bu), value);
        set_nz(r, value, 0x80u);
    }
    /* 0x098ACC movem.l d7/a3, -(a7) */
    r->a[7] -= 8u;
    wr32(m, r->a[7], r->d[7]);
    wr32(m, r->a[7] + 0x4u, r->a[3]);
    /* 0x098AD0 move.l $38(a3), d0 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x38u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098AD4 move.l $3c(a3), d1 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x3Cu);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098AD8 add.l $6c(a4), d0 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x6Cu);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098ADC add.l $70(a4), d1 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x70u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098AE0 move.w $1a(a3), d4 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x1Au);
        r->d[4] = set_word(r->d[4], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098AE4 lsr.w #$4, d4 */
    {
        uint32_t value = (uint16_t)r->d[4];
        uint32_t result = value >> 4u;
        r->d[4] = set_word(r->d[4], result);
        set_shift_flags(r, result, 0x8000u, (value >> 3u) & 1u, 1);
    }
    /* 0x098AE6 addi.w #$10, d4 */
    {
        uint32_t source = 0x10u;
        uint32_t destination = r->d[4];
        uint32_t result = destination + source;
        r->d[4] = set_word(r->d[4], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x098AEA lsr.w #$5, d4 */
    {
        uint32_t value = (uint16_t)r->d[4];
        uint32_t result = value >> 5u;
        r->d[4] = set_word(r->d[4], result);
        set_shift_flags(r, result, 0x8000u, (value >> 4u) & 1u, 1);
    }
    /* 0x098AEC andi.w #$1f, d4 */
    {
        uint32_t source = 0x1Fu;
        uint32_t destination = r->d[4];
        uint32_t result = destination & source;
        r->d[4] = set_word(r->d[4], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x098AF0 add.l $154c(a16, d4.w * 8), d0 */
    {
        uint32_t source = rd32(m, 0x9A03Eu + (uint32_t)(int32_t)(int16_t)r->d[4] * 8u);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098AF6 add.l $154a(a16, d4.w * 8), d1 */
    {
        uint32_t source = rd32(m, 0x9A042u + (uint32_t)(int32_t)(int16_t)r->d[4] * 8u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098AFC lea.l $4c(a3), a3 */
    r->a[3] = r->a[3] + 0x4Cu;
    /* 0x098B00 jsr $49e74.l */
    push_long(m, r, 0x98B06u);
    if (sub_049E74(m, r) < 0)
        return -1;
    /* 0x098B06 movem.l (a7)+, d7/a3 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[3] = rd32(m, r->a[7] + 0x4u);
    r->a[7] = r->a[7] + 8u;
    /* 0x098B0A bra.b $98b10 */
    goto loc_098B10;
loc_098B0C:
    /* 0x098B0C jsr $99fe0(pc) */
    push_long(m, r, 0x98B10u);
    return -1; /* 099FE0 pending translation. */
loc_098B10:
    /* 0x098B10 lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x098B14 addq.w #$1, d7 */
    {
        uint32_t source = 0x1u;
        uint32_t destination = r->d[7];
        uint32_t result = destination + source;
        r->d[7] = set_word(r->d[7], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x098B16 cmpi.w #$4, d7 */
    {
        uint32_t source = 0x4u;
        uint32_t destination = r->d[7];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x098B1A bne.w $98a30 */
    if (!(r->sr & 4u))
        goto loc_098A30;
    /* 0x098B1E rts */
    r->a[7] += 4u;
    return 0;
}
