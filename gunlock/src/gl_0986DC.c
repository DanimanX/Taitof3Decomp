/* ROM 0x0986DC: Advance the enemy countdown and run its movement and rendering steps. */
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

static int sub_03A8F0(const f3mem_t *m, f3regs_t *r);
static int sub_049E74(const f3mem_t *m, f3regs_t *r);
static int sub_0986F0(const f3mem_t *m, f3regs_t *r);
static int sub_098890(const f3mem_t *m, f3regs_t *r);
static int sub_09890A(const f3mem_t *m, f3regs_t *r);
static int sub_098A2A(const f3mem_t *m, f3regs_t *r);
static int sub_09A368(const f3mem_t *m, f3regs_t *r);
static int sub_09A45C(const f3mem_t *m, f3regs_t *r);

/* ROM 0x03A8F0: Select the active player nearest the supplied position. */
static int sub_03A8F0(const f3mem_t *m, f3regs_t *r)
{
    /* 0x03A8F0 move.b -$34ee(a5), d4 */
    {
        uint32_t value = rd8(m, r->a[5] - 0x34EEu);
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(value);
        set_nz(r, value, 0x80u);
    }
    /* 0x03A8F4 beq.b $3a92a */
    if ((r->sr & 4u))
        goto loc_03A92A;
    /* 0x03A8F6 btst.b #$1, d4 */
    {
        uint32_t bit = 1u << (0x1u & 31u);
        uint32_t value = r->d[4];
        r->sr = (r->sr & ~4u) | ((value & bit) == 0u ? 4u : 0u);
    }
    /* 0x03A8FA beq.b $3a92a */
    if ((r->sr & 4u))
        goto loc_03A92A;
    /* 0x03A8FC btst.b #$0, d4 */
    {
        uint32_t bit = 1u << (0u & 31u);
        uint32_t value = r->d[4];
        r->sr = (r->sr & ~4u) | ((value & bit) == 0u ? 4u : 0u);
    }
    /* 0x03A900 beq.b $3a930 */
    if ((r->sr & 4u))
        goto loc_03A930;
    /* 0x03A902 movem.l d0-d1, -(a7) */
    r->a[7] -= 8u;
    wr32(m, r->a[7], r->d[0]);
    wr32(m, r->a[7] + 0x4u, r->d[1]);
    /* 0x03A906 movem.l -$34e4(a5), d2-d3 */
    {
        uint32_t base = r->a[5] - 0x34E4u;
        r->d[2] = rd32(m, base);
        r->d[3] = rd32(m, base + 0x4u);
    }
    /* 0x03A90C jsr $b7b6.l */
    push_long(m, r, 0x3A912u);
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    /* 0x03A912 move.w d1, d4 */
    {
        uint32_t value = (uint16_t)r->d[1];
        r->d[4] = set_word(r->d[4], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x03A914 movem.l (a7)+, d0-d1 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 0x4u);
    r->a[7] = r->a[7] + 8u;
    /* 0x03A918 movem.l -$33e4(a5), d2-d3 */
    {
        uint32_t base = r->a[5] - 0x33E4u;
        r->d[2] = rd32(m, base);
        r->d[3] = rd32(m, base + 0x4u);
    }
    /* 0x03A91E jsr $b7b6.l */
    push_long(m, r, 0x3A924u);
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    /* 0x03A924 cmp.w d4, d1 */
    {
        uint32_t source = (uint16_t)r->d[4];
        uint32_t destination = r->d[1];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x03A926 bls.b $3a930 */
    if ((r->sr & 5u))
        goto loc_03A930;
    /* 0x03A928 move.w d4, d1 */
    {
        uint32_t value = (uint16_t)r->d[4];
        r->d[1] = set_word(r->d[1], value);
        set_nz(r, value, 0x8000u);
    }
loc_03A92A:
    /* 0x03A92A lea.l -$34ec(a5), a1 */
    r->a[1] = r->a[5] - 0x34ECu;
    /* 0x03A92E rts */
    r->a[7] += 4u;
    return 0;
loc_03A930:
    /* 0x03A930 lea.l -$33ec(a5), a1 */
    r->a[1] = r->a[5] - 0x33ECu;
    /* 0x03A934 rts */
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

/* ROM 0x0986F0: Update the phase-specific motion and refresh the target information. */
static int sub_0986F0(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0986F0 jsr $98a2a(pc) */
    push_long(m, r, 0x986F4u);
    if (sub_098A2A(m, r) < 0)
        return -1;
    /* 0x0986F4 jsr $98890(pc) */
    push_long(m, r, 0x986F8u);
    if (sub_098890(m, r) < 0)
        return -1;
    /* 0x0986F8 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x098890: Select and update the enemy graphics records. */
static int sub_098890(const f3mem_t *m, f3regs_t *r)
{
    /* 0x098890 lea.l $c0(a4), a3 */
    r->a[3] = r->a[4] + 0xC0u;
    /* 0x098894 moveq #$0, d7 */
    r->d[7] = 0u;
    set_nz(r, r->d[7], 0x80000000u);
loc_098896:
    /* 0x098896 tst.w (a3) */
    set_nz(r, rd16(m, (r->a[3])), 0x8000u);
    /* 0x098898 bne.b $988fa */
    if (!(r->sr & 4u))
        goto loc_0988FA;
    /* 0x09889A cmpi.b #$1, $4a(a3) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd8(m, (r->a[3] + 0x4Au));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x80u, 1, 0);
    }
    /* 0x0988A0 beq.b $988fa */
    if ((r->sr & 4u))
        goto loc_0988FA;
    /* 0x0988A2 tst.b $44(a3) */
    set_nz(r, rd8(m, (r->a[3] + 0x44u)), 0x80u);
    /* 0x0988A6 bne.b $988f6 */
    if (!(r->sr & 4u))
        goto loc_0988F6;
    /* 0x0988A8 move.b #$8, $44(a3) */
    {
        uint32_t value = 0x8u;
        wr8(m, (r->a[3] + 0x44u), value);
        set_nz(r, value, 0x80u);
    }
    /* 0x0988AE move.l $38(a3), d0 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x38u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0988B2 move.l $3c(a3), d1 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x3Cu);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0988B6 add.l $8(a4), d0 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x8u);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0988BA add.l $c(a4), d1 */
    {
        uint32_t source = rd32(m, r->a[4] + 0xCu);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0988BE add.l $c60(a16, d7.w * 8), d0 */
    {
        uint32_t source = rd32(m, 0x99520u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0988C4 add.l $c5e(a16, d7.w * 8), d1 */
    {
        uint32_t source = rd32(m, 0x99524u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0988CA move.l d1, -(a7) */
    {
        uint32_t value = r->d[1];
        r->a[7] -= 4u;
        wr32(m, (r->a[7]), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0988CC move.l d0, -(a7) */
    {
        uint32_t value = r->d[0];
        r->a[7] -= 4u;
        wr32(m, (r->a[7]), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0988CE jsr $3a8f0.l */
    push_long(m, r, 0x988D4u);
    if (sub_03A8F0(m, r) < 0)
        return -1;
    /* 0x0988D4 move.l a1, $40(a3) */
    {
        uint32_t value = r->a[1];
        wr32(m, (r->a[3] + 0x40u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0988D8 move.l (a7)+, d0 */
    {
        uint32_t address_0 = r->a[7];
        r->a[7] += 4u;
        uint32_t value = rd32(m, address_0);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0988DA move.l (a7)+, d1 */
    {
        uint32_t address_0 = r->a[7];
        r->a[7] += 4u;
        uint32_t value = rd32(m, address_0);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0988DC move.l $8(a1), d2 */
    {
        uint32_t value = rd32(m, r->a[1] + 0x8u);
        r->d[2] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0988E0 move.l $c(a1), d3 */
    {
        uint32_t value = rd32(m, r->a[1] + 0xCu);
        r->d[3] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0988E4 jsr $afa4.l */
    push_long(m, r, 0x988EAu);
    if (Gl_00AFA4(m, r) < 0)
        return -1;
    /* 0x0988EA add.w d0, d0 */
    {
        uint32_t source = (uint16_t)r->d[0];
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = set_word(r->d[0], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x0988EC add.w d0, d0 */
    {
        uint32_t source = (uint16_t)r->d[0];
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = set_word(r->d[0], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x0988EE andi.w #$3ff, d0 */
    {
        uint32_t source = 0x3FFu;
        uint32_t destination = r->d[0];
        uint32_t result = destination & source;
        r->d[0] = set_word(r->d[0], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x0988F2 move.w d0, $12(a3) */
    {
        uint32_t value = (uint16_t)r->d[0];
        wr16(m, (r->a[3] + 0x12u), value);
        set_nz(r, value, 0x8000u);
    }
loc_0988F6:
    /* 0x0988F6 subq.b #$1, $44(a3) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd8(m, (r->a[3] + 0x44u));
        uint32_t result = destination - source;
        wr8(m, (r->a[3] + 0x44u), result);
        set_arithmetic_flags(r, destination, source, result, 0x80u, 1, 1);
    }
loc_0988FA:
    /* 0x0988FA lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x0988FE addq.w #$1, d7 */
    {
        uint32_t source = 0x1u;
        uint32_t destination = r->d[7];
        uint32_t result = destination + source;
        r->d[7] = set_word(r->d[7], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x098900 cmpi.w #$4, d7 */
    {
        uint32_t source = 0x4u;
        uint32_t destination = r->d[7];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x098904 bne.w $98896 */
    if (!(r->sr & 4u))
        goto loc_098896;
    /* 0x098908 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x09890A: Advance the enemy hit response and update its movement and effects. */
static int sub_09890A(const f3mem_t *m, f3regs_t *r)
{
    /* 0x09890A move.l -$7f0a(a5), $74(a4) */
    {
        uint32_t value = rd32(m, r->a[5] - 0x7F0Au);
        wr32(m, (r->a[4] + 0x74u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098910 lea.l $c0(a4), a3 */
    r->a[3] = r->a[4] + 0xC0u;
    /* 0x098914 moveq #$0, d7 */
    r->d[7] = 0u;
    set_nz(r, r->d[7], 0x80000000u);
loc_098916:
    /* 0x098916 move.l $8(a4), d0 */
    {
        uint32_t value = rd32(m, r->a[4] + 0x8u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09891A move.l $c(a4), d1 */
    {
        uint32_t value = rd32(m, r->a[4] + 0xCu);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09891E add.l $c00(a16, d7.w * 8), d0 */
    {
        uint32_t source = rd32(m, 0x99520u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x098924 add.l $bfe(a16, d7.w * 8), d1 */
    {
        uint32_t source = rd32(m, 0x99524u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x09892A move.l d0, $6c(a4) */
    {
        uint32_t value = r->d[0];
        wr32(m, (r->a[4] + 0x6Cu), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09892E move.l d1, $70(a4) */
    {
        uint32_t value = r->d[1];
        wr32(m, (r->a[4] + 0x70u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098932 tst.w (a3) */
    set_nz(r, rd16(m, (r->a[3])), 0x8000u);
    /* 0x098934 bne.w $989fa */
    if (!(r->sr & 4u))
        goto loc_0989FA;
    /* 0x098938 tst.b $4a(a3) */
    set_nz(r, rd8(m, (r->a[3] + 0x4Au)), 0x80u);
    /* 0x09893C bne.w $989fa */
    if (!(r->sr & 4u))
        goto loc_0989FA;
    /* 0x098940 tst.w $2(a3) */
    set_nz(r, rd16(m, (r->a[3] + 0x2u)), 0x8000u);
    /* 0x098944 bne.b $9898a */
    if (!(r->sr & 4u))
        goto loc_09898A;
    /* 0x098946 move.w d7, d0 */
    {
        uint32_t value = (uint16_t)r->d[7];
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098948 jsr $98b46(pc) */
    push_long(m, r, 0x9894Cu);
    if (Gl_098B46(m, r) < 0)
        return -1;
    set_nz(r, r->d[0], 0x80000000u);
    /* 0x09894C bne.w $989fa */
    if (!(r->sr & 4u))
        goto loc_0989FA;
    /* 0x098950 move.w $8c(a4), d0 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x8Cu);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098954 cmp.w $68(a4), d0 */
    {
        uint32_t source = rd16(m, r->a[4] + 0x68u);
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x098958 bge.w $989fa */
    if ((((r->sr >> 2) ^ r->sr) & 2u) == 0)
        goto loc_0989FA;
    /* 0x09895C move.w d0, $2(a3) */
    {
        uint32_t value = (uint16_t)r->d[0];
        wr16(m, (r->a[3] + 0x2u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098960 move.b #$1, $4b(a3) */
    {
        uint32_t value = 0x1u;
        wr8(m, (r->a[3] + 0x4Bu), value);
        set_nz(r, value, 0x80u);
    }
    /* 0x098966 tst.b $45(a3) */
    set_nz(r, rd8(m, (r->a[3] + 0x45u)), 0x80u);
    /* 0x09896A bne.w $989fa */
    if (!(r->sr & 4u))
        goto loc_0989FA;
    /* 0x09896E movem.l d7/a3, -(a7) */
    r->a[7] -= 8u;
    wr32(m, r->a[7], r->d[7]);
    wr32(m, r->a[7] + 0x4u, r->a[3]);
    /* 0x098972 move.w $2(a3), d0 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x2u);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098976 asr.w #$1, d0 */
    {
        uint32_t value = (uint16_t)r->d[0];
        uint32_t result = (uint32_t)((int16_t)value >> 1u);
        r->d[0] = set_word(r->d[0], result);
        set_shift_flags(r, result, 0x8000u, (value >> 0u) & 1u, 1);
    }
    /* 0x098978 subq.w #$1, d0 */
    {
        uint32_t source = 0x1u;
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        r->d[0] = set_word(r->d[0], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x09897A lea.l $4c(a3), a3 */
    r->a[3] = r->a[3] + 0x4Cu;
    /* 0x09897E jsr $49e5c.l */
    push_long(m, r, 0x98984u);
    return -1; /* 049E5C pending translation. */
    /* 0x098984 movem.l (a7)+, d7/a3 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[3] = rd32(m, r->a[7] + 0x4u);
    r->a[7] = r->a[7] + 8u;
    /* 0x098988 bra.b $989fa */
    goto loc_0989FA;
loc_09898A:
    /* 0x09898A subq.w #$1, $2(a3) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[3] + 0x2u));
        uint32_t result = destination - source;
        wr16(m, (r->a[3] + 0x2u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x09898E bne.b $989a4 */
    if (!(r->sr & 4u))
        goto loc_0989A4;
    /* 0x098990 move.l $74(a4), d0 */
    {
        uint32_t value = rd32(m, r->a[4] + 0x74u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098994 ror.l #$3, d0 */
    {
        uint32_t value = (uint32_t)r->d[0];
        uint32_t result = (value >> 3u) | (value << 29u);
        r->d[0] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 2u) & 1u, 0);
    }
    /* 0x098996 move.l d0, $74(a4) */
    {
        uint32_t value = r->d[0];
        wr32(m, (r->a[4] + 0x74u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09899A jsr $98bc2(pc) */
    push_long(m, r, 0x9899Eu);
    return -1; /* 098BC2 pending translation. */
    /* 0x09899E clr.b $4b(a3) */
    wr8(m, (r->a[3] + 0x4Bu), 0u);
    set_nz(r, 0u, 0x80u);
    /* 0x0989A2 bra.b $989fa */
    goto loc_0989FA;
loc_0989A4:
    /* 0x0989A4 move.w $8c(a4), d0 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x8Cu);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0989A8 asr.w #$1, d0 */
    {
        uint32_t value = (uint16_t)r->d[0];
        uint32_t result = (uint32_t)((int16_t)value >> 1u);
        r->d[0] = set_word(r->d[0], result);
        set_shift_flags(r, result, 0x8000u, (value >> 0u) & 1u, 1);
    }
    /* 0x0989AA cmp.w $2(a3), d0 */
    {
        uint32_t source = rd16(m, r->a[3] + 0x2u);
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x0989AE beq.b $989f6 */
    if ((r->sr & 4u))
        goto loc_0989F6;
    /* 0x0989B0 tst.b $45(a3) */
    set_nz(r, rd8(m, (r->a[3] + 0x45u)), 0x80u);
    /* 0x0989B4 bne.b $989fa */
    if (!(r->sr & 4u))
        goto loc_0989FA;
    /* 0x0989B6 movem.l d7/a3, -(a7) */
    r->a[7] -= 8u;
    wr32(m, r->a[7], r->d[7]);
    wr32(m, r->a[7] + 0x4u, r->a[3]);
    /* 0x0989BA move.l $38(a3), d0 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x38u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0989BE move.l $3c(a3), d1 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x3Cu);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0989C2 add.l $6c(a4), d0 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x6Cu);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0989C6 add.l $70(a4), d1 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x70u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0989CA move.w $1a(a3), d4 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x1Au);
        r->d[4] = set_word(r->d[4], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0989CE lsr.w #$4, d4 */
    {
        uint32_t value = (uint16_t)r->d[4];
        uint32_t result = value >> 4u;
        r->d[4] = set_word(r->d[4], result);
        set_shift_flags(r, result, 0x8000u, (value >> 3u) & 1u, 1);
    }
    /* 0x0989D0 addi.w #$10, d4 */
    {
        uint32_t source = 0x10u;
        uint32_t destination = r->d[4];
        uint32_t result = destination + source;
        r->d[4] = set_word(r->d[4], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x0989D4 lsr.w #$5, d4 */
    {
        uint32_t value = (uint16_t)r->d[4];
        uint32_t result = value >> 5u;
        r->d[4] = set_word(r->d[4], result);
        set_shift_flags(r, result, 0x8000u, (value >> 4u) & 1u, 1);
    }
    /* 0x0989D6 andi.w #$1f, d4 */
    {
        uint32_t source = 0x1Fu;
        uint32_t destination = r->d[4];
        uint32_t result = destination & source;
        r->d[4] = set_word(r->d[4], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x0989DA add.l $1662(a16, d4.w * 8), d0 */
    {
        uint32_t source = rd32(m, 0x9A03Eu + (uint32_t)(int32_t)(int16_t)r->d[4] * 8u);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0989E0 add.l $1660(a16, d4.w * 8), d1 */
    {
        uint32_t source = rd32(m, 0x9A042u + (uint32_t)(int32_t)(int16_t)r->d[4] * 8u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0989E6 lea.l $4c(a3), a3 */
    r->a[3] = r->a[3] + 0x4Cu;
    /* 0x0989EA jsr $49e74.l */
    push_long(m, r, 0x989F0u);
    if (sub_049E74(m, r) < 0)
        return -1;
    /* 0x0989F0 movem.l (a7)+, d7/a3 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[3] = rd32(m, r->a[7] + 0x4u);
    r->a[7] = r->a[7] + 8u;
    /* 0x0989F4 bra.b $989fa */
    goto loc_0989FA;
loc_0989F6:
    /* 0x0989F6 jsr $99fe0(pc) */
    push_long(m, r, 0x989FAu);
    return -1; /* 099FE0 pending translation. */
loc_0989FA:
    /* 0x0989FA lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x0989FE addq.w #$1, d7 */
    {
        uint32_t source = 0x1u;
        uint32_t destination = r->d[7];
        uint32_t result = destination + source;
        r->d[7] = set_word(r->d[7], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x098A00 cmpi.w #$4, d7 */
    {
        uint32_t source = 0x4u;
        uint32_t destination = r->d[7];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x098A04 bne.w $98916 */
    if (!(r->sr & 4u))
        goto loc_098916;
    /* 0x098A08 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x098A2A: Update the enemy velocity and transition its hit effects. */
static int sub_098A2A(const f3mem_t *m, f3regs_t *r)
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
    return -1; /* 049E5C pending translation. */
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

/* ROM 0x09A368: Transfer hit records to the next effect state. */
static int sub_09A368(const f3mem_t *m, f3regs_t *r)
{
    /* 0x09A368 move.w #$0, -(a7) */
    {
        uint32_t value = 0u;
        r->a[7] -= 2u;
        wr16(m, (r->a[7]), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A36C lea.l $c0(a4), a3 */
    r->a[3] = r->a[4] + 0xC0u;
    /* 0x09A370 moveq #$0, d7 */
    r->d[7] = 0u;
    set_nz(r, r->d[7], 0x80000000u);
loc_09A372:
    /* 0x09A372 tst.w (a3) */
    set_nz(r, rd16(m, (r->a[3])), 0x8000u);
    /* 0x09A374 bne.w $9a442 */
    if (!(r->sr & 4u))
        goto loc_09A442;
    /* 0x09A378 tst.w $94(a4) */
    set_nz(r, rd16(m, (r->a[4] + 0x94u)), 0x8000u);
    /* 0x09A37C bne.b $9a386 */
    if (!(r->sr & 4u))
        goto loc_09A386;
    /* 0x09A37E tst.b $45(a3) */
    set_nz(r, rd8(m, (r->a[3] + 0x45u)), 0x80u);
    /* 0x09A382 beq.w $9a442 */
    if ((r->sr & 4u))
        goto loc_09A442;
loc_09A386:
    /* 0x09A386 addq.w #$1, (a7) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[7]));
        uint32_t result = destination + source;
        wr16(m, (r->a[7]), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x09A388 move.w #$ffff, (a3) */
    {
        uint32_t value = 0xFFFFu;
        wr16(m, (r->a[3]), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A38C lea.l $200(a4), a2 */
    r->a[2] = r->a[4] + 0x200u;
    /* 0x09A390 move.w #$40, d6 */
    {
        uint32_t value = 0x40u;
        r->d[6] = set_word(r->d[6], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A394 mulu.w d7, d6 */
    r->d[6] = (uint32_t)((uint32_t)(uint16_t)((uint16_t)r->d[7]) * (uint32_t)(uint16_t)r->d[6]);
    set_nz(r, r->d[6], 0x80000000u);
    /* 0x09A396 adda.l d6, a2 */
    {
        uint32_t source = r->d[6];
        uint32_t destination = r->a[2];
        uint32_t result = destination + source;
        r->a[2] = result;
    }
    /* 0x09A398 move.b #$1, (a2) */
    {
        uint32_t value = 0x1u;
        wr8(m, (r->a[2]), value);
        set_nz(r, value, 0x80u);
    }
    /* 0x09A39C move.l -$7f0a(a5), d0 */
    {
        uint32_t value = rd32(m, r->a[5] - 0x7F0Au);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09A3A0 ror.l d7, d0 */
    {
        uint32_t count = r->d[7] & 63u;
        uint32_t shift = count & 31u;
        uint32_t value = r->d[0];
        r->d[0] = (value >> shift) | (value << ((0u - shift) & 31u));
        set_shift_flags(r, r->d[0], 0x80000000u,
                        count ? r->d[0] >> 31 : 0u, 0);
    }
    /* 0x09A3A2 andi.b #$7, d0 */
    {
        uint32_t source = 0x7u;
        uint32_t destination = r->d[0];
        uint32_t result = destination & source;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(result);
        set_nz(r, result, 0x80u);
    }
    /* 0x09A3A6 addi.b #$20, d0 */
    {
        uint32_t source = 0x20u;
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(result);
        set_arithmetic_flags(r, destination, source, result, 0x80u, 0, 1);
    }
    /* 0x09A3AA move.b d0, $1(a2) */
    {
        uint32_t value = (uint8_t)r->d[0];
        wr8(m, (r->a[2] + 0x1u), value);
        set_nz(r, value, 0x80u);
    }
    /* 0x09A3AE move.w $1e(a3), $2(a2) */
    {
        uint32_t value = rd16(m, r->a[3] + 0x1Eu);
        wr16(m, (r->a[2] + 0x2u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A3B4 move.w $18(a3), $6(a2) */
    {
        uint32_t value = rd16(m, r->a[3] + 0x18u);
        wr16(m, (r->a[2] + 0x6u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A3BA move.w $16(a3), d0 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x16u);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A3BE addi.w #$2000, d0 */
    {
        uint32_t source = 0x2000u;
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = set_word(r->d[0], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x09A3C2 sub.w $6(a2), d0 */
    {
        uint32_t source = rd16(m, r->a[2] + 0x6u);
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        r->d[0] = set_word(r->d[0], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x09A3C6 andi.w #$3fff, d0 */
    {
        uint32_t source = 0x3FFFu;
        uint32_t destination = r->d[0];
        uint32_t result = destination & source;
        r->d[0] = set_word(r->d[0], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x09A3CA move.w d0, $4(a2) */
    {
        uint32_t value = (uint16_t)r->d[0];
        wr16(m, (r->a[2] + 0x4u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A3CE move.b $45(a3), $e(a2) */
    {
        uint32_t value = rd8(m, r->a[3] + 0x45u);
        wr8(m, (r->a[2] + 0xEu), value);
        set_nz(r, value, 0x80u);
    }
    /* 0x09A3D4 move.w $1a(a3), d0 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x1Au);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A3D8 move.w d0, $8(a2) */
    {
        uint32_t value = (uint16_t)r->d[0];
        wr16(m, (r->a[2] + 0x8u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A3DC move.w $9a454(pc, d7.w), $a(a2) */
    {
        uint32_t value = rd16(m, 0x9A454u + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u);
        wr16(m, (r->a[2] + 0xAu), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A3E2 nop */
    (void)0;
    /* 0x09A3E4 move.l $18(a4), $10(a2) */
    {
        uint32_t value = rd32(m, r->a[4] + 0x18u);
        wr32(m, (r->a[2] + 0x10u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09A3EA move.l $1c(a4), $14(a2) */
    {
        uint32_t value = rd32(m, r->a[4] + 0x1Cu);
        wr32(m, (r->a[2] + 0x14u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09A3F0 move.l $30(a3), d0 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x30u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09A3F4 move.l $34(a3), d1 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x34u);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09A3F8 add.l $8(a4), d0 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x8u);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x09A3FC add.l $c(a4), d1 */
    {
        uint32_t source = rd32(m, r->a[4] + 0xCu);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x09A400 add.l $f11e(a16, d7.w * 8), d0 */
    {
        uint32_t source = rd32(m, 0x99520u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x09A406 add.l $f11c(a16, d7.w * 8), d1 */
    {
        uint32_t source = rd32(m, 0x99524u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x09A40C move.l d0, $18(a2) */
    {
        uint32_t value = r->d[0];
        wr32(m, (r->a[2] + 0x18u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09A410 move.l d1, $1c(a2) */
    {
        uint32_t value = r->d[1];
        wr32(m, (r->a[2] + 0x1Cu), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09A414 clr.l $20(a2) */
    wr32(m, (r->a[2] + 0x20u), 0u);
    set_nz(r, 0u, 0x80000000u);
    /* 0x09A418 move.w $14(a3), $c(a2) */
    {
        uint32_t value = rd16(m, r->a[3] + 0x14u);
        wr16(m, (r->a[2] + 0xCu), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A41E tst.w $94(a4) */
    set_nz(r, rd16(m, (r->a[4] + 0x94u)), 0x8000u);
    /* 0x09A422 bne.b $9a43c */
    if (!(r->sr & 4u))
        goto loc_09A43C;
    /* 0x09A424 move.w #$0, d0 */
    {
        uint32_t value = 0u;
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A428 move.w #$6, d1 */
    {
        uint32_t value = 0x6u;
        r->d[1] = set_word(r->d[1], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A42C move.l a3, -(a7) */
    {
        uint32_t value = r->a[3];
        r->a[7] -= 4u;
        wr32(m, (r->a[7]), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09A42E lea.l $30(a2), a3 */
    r->a[3] = r->a[2] + 0x30u;
    /* 0x09A432 jsr $47dea.l */
    push_long(m, r, 0x9A438u);
    return -1; /* 047DEA pending translation. */
    /* 0x09A438 movea.l (a7)+, a3 */
    {
        uint32_t address_0 = r->a[7];
        r->a[7] += 4u;
        uint32_t value = rd32(m, address_0);
        r->a[3] = value;
    }
    /* 0x09A43A bra.b $9a442 */
    goto loc_09A442;
loc_09A43C:
    /* 0x09A43C move.b #$5, $1(a2) */
    {
        uint32_t value = 0x5u;
        wr8(m, (r->a[2] + 0x1u), value);
        set_nz(r, value, 0x80u);
    }
loc_09A442:
    /* 0x09A442 lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x09A446 addq.w #$1, d7 */
    {
        uint32_t source = 0x1u;
        uint32_t destination = r->d[7];
        uint32_t result = destination + source;
        r->d[7] = set_word(r->d[7], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x09A448 cmpi.w #$4, d7 */
    {
        uint32_t source = 0x4u;
        uint32_t destination = r->d[7];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x09A44C bne.w $9a372 */
    if (!(r->sr & 4u))
        goto loc_09A372;
    /* 0x09A450 move.w (a7)+, d0 */
    {
        uint32_t address_0 = r->a[7];
        r->a[7] += 2u;
        uint32_t value = rd16(m, address_0);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A452 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x09A45C: Reset inactive records for the next animation phase. */
static int sub_09A45C(const f3mem_t *m, f3regs_t *r)
{
    /* 0x09A45C lea.l $c0(a4), a3 */
    r->a[3] = r->a[4] + 0xC0u;
    /* 0x09A460 moveq #$0, d7 */
    r->d[7] = 0u;
    set_nz(r, r->d[7], 0x80000000u);
    /* 0x09A462 move.w d7, -(a7) */
    {
        uint32_t value = (uint16_t)r->d[7];
        r->a[7] -= 2u;
        wr16(m, (r->a[7]), value);
        set_nz(r, value, 0x8000u);
    }
loc_09A464:
    /* 0x09A464 tst.w (a3) */
    set_nz(r, rd16(m, (r->a[3])), 0x8000u);
    /* 0x09A466 bpl.w $9a494 */
    if (!(r->sr & 8u))
        goto loc_09A494;
    /* 0x09A46A addq.w #$1, (a7) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[7]));
        uint32_t result = destination + source;
        wr16(m, (r->a[7]), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x09A46C move.w #$1, (a3) */
    {
        uint32_t value = 0x1u;
        wr16(m, (r->a[3]), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A470 move.w #$12b, $4(a3) */
    {
        uint32_t value = 0x12Bu;
        wr16(m, (r->a[3] + 0x4u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A476 move.w #$ef, $6(a3) */
    {
        uint32_t value = 0xEFu;
        wr16(m, (r->a[3] + 0x6u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A47C clr.b $45(a3) */
    wr8(m, (r->a[3] + 0x45u), 0u);
    set_nz(r, 0u, 0x80u);
    /* 0x09A480 clr.b $44(a3) */
    wr8(m, (r->a[3] + 0x44u), 0u);
    set_nz(r, 0u, 0x80u);
    /* 0x09A484 move.w d7, d1 */
    {
        uint32_t value = (uint16_t)r->d[7];
        r->d[1] = set_word(r->d[1], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A486 move.w $78(a4), d0 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x78u);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A48A jsr $990d6(pc) */
    push_long(m, r, 0x9A48Eu);
    return -1; /* 0990D6 pending translation. */
    /* 0x09A48E move.w #$3c, $1c(a3) */
    {
        uint32_t value = 0x3Cu;
        wr16(m, (r->a[3] + 0x1Cu), value);
        set_nz(r, value, 0x8000u);
    }
loc_09A494:
    /* 0x09A494 lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x09A498 addq.w #$1, d7 */
    {
        uint32_t source = 0x1u;
        uint32_t destination = r->d[7];
        uint32_t result = destination + source;
        r->d[7] = set_word(r->d[7], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x09A49A cmpi.w #$4, d7 */
    {
        uint32_t source = 0x4u;
        uint32_t destination = r->d[7];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x09A49E bne.w $9a464 */
    if (!(r->sr & 4u))
        goto loc_09A464;
    /* 0x09A4A2 move.w (a7)+, d0 */
    {
        uint32_t address_0 = r->a[7];
        r->a[7] += 2u;
        uint32_t value = rd16(m, address_0);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09A4A4 rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_0986DC(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0986DC subq.w #$1, $68(a4) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[4] + 0x68u));
        uint32_t result = destination - source;
        wr16(m, (r->a[4] + 0x68u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x0986E0 bne.b $986f0 */
    if (!(r->sr & 4u))
        return sub_0986F0(m, r);
    /* 0x0986E2 bra.w $984a8 */
    goto loc_0984A8;
loc_0984A8:
    /* 0x0984A8 clr.w $88(a4) */
    wr16(m, (r->a[4] + 0x88u), 0u);
    set_nz(r, 0u, 0x8000u);
    /* 0x0984AC lea.l $c0(a4), a3 */
    r->a[3] = r->a[4] + 0xC0u;
    /* 0x0984B0 clr.b $4a(a3) */
    wr8(m, (r->a[3] + 0x4Au), 0u);
    set_nz(r, 0u, 0x80u);
    /* 0x0984B4 lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x0984B8 clr.b $4a(a3) */
    wr8(m, (r->a[3] + 0x4Au), 0u);
    set_nz(r, 0u, 0x80u);
    /* 0x0984BC lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x0984C0 clr.b $4a(a3) */
    wr8(m, (r->a[3] + 0x4Au), 0u);
    set_nz(r, 0u, 0x80u);
    /* 0x0984C4 lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x0984C8 clr.b $4a(a3) */
    wr8(m, (r->a[3] + 0x4Au), 0u);
    set_nz(r, 0u, 0x80u);
    /* 0x0984CC jsr $98b20(pc) */
    push_long(m, r, 0x984D0u);
    if (Gl_098B20(m, r) < 0)
        return -1;
    /* 0x0984D0 moveq #$0, d0 */
    r->d[0] = 0u;
    set_nz(r, r->d[0], 0x80000000u);
    /* 0x0984D2 jsr $99102(pc) */
    push_long(m, r, 0x984D6u);
    if (Gl_099102(m, r) < 0)
        return -1;
    /* 0x0984D6 move.w #$0, $78(a4) */
    {
        uint32_t value = 0u;
        wr16(m, (r->a[4] + 0x78u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0984DC move.l #$984ea, $60(a4) */
    {
        uint32_t value = 0x984EAu;
        wr32(m, (r->a[4] + 0x60u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0984E4 jsr $9a368(pc) */
    push_long(m, r, 0x984E8u);
    if (sub_09A368(m, r) < 0)
        return -1;
    /* 0x0984E8 beq.b $984f2 */
    if ((r->sr & 4u))
        goto loc_0984F2;
    /* 0x0984EA jsr $9a304(pc) */
    push_long(m, r, 0x984EEu);
    if (Gl_09A304(m, r) < 0)
        return -1;
    /* 0x0984EE bne.w $98562 */
    if (!(r->sr & 4u))
        goto loc_098562;
loc_0984F2:
    /* 0x0984F2 move.l #$98500, $60(a4) */
    {
        uint32_t value = 0x98500u;
        wr32(m, (r->a[4] + 0x60u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0984FA jsr $9a45c(pc) */
    push_long(m, r, 0x984FEu);
    if (sub_09A45C(m, r) < 0)
        return -1;
    /* 0x0984FE beq.b $98508 */
    if ((r->sr & 4u))
        goto loc_098508;
    /* 0x098500 jsr $9a2e6(pc) */
    push_long(m, r, 0x98504u);
    if (Gl_09A2E6(m, r) < 0)
        return -1;
    /* 0x098504 bne.w $98562 */
    if (!(r->sr & 4u))
        goto loc_098562;
loc_098508:
    /* 0x098508 lea.l $c0(a4), a3 */
    r->a[3] = r->a[4] + 0xC0u;
    /* 0x09850C move.w #$5, $2(a3) */
    {
        uint32_t value = 0x5u;
        wr16(m, (r->a[3] + 0x2u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098512 lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x098516 move.w #$a, $2(a3) */
    {
        uint32_t value = 0xAu;
        wr16(m, (r->a[3] + 0x2u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09851C lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x098520 move.w #$f, $2(a3) */
    {
        uint32_t value = 0xFu;
        wr16(m, (r->a[3] + 0x2u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098526 lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x09852A move.w #$14, $2(a3) */
    {
        uint32_t value = 0x14u;
        wr16(m, (r->a[3] + 0x2u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098530 move.w $7a(a4), $68(a4) */
    {
        uint32_t value = rd16(m, r->a[4] + 0x7Au);
        wr16(m, (r->a[4] + 0x68u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098536 addi.w #$f0, $68(a4) */
    {
        uint32_t source = 0xF0u;
        uint32_t destination = rd16(m, (r->a[4] + 0x68u));
        uint32_t result = destination + source;
        wr16(m, (r->a[4] + 0x68u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x09853C move.w -$5cf0(a5), d0 */
    {
        uint32_t value = rd16(m, r->a[5] - 0x5CF0u);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098540 move.w $4c8(a16, d0.w * 2), $8c(a4) */
    {
        uint32_t value = rd16(m, 0x98A0Au + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u);
        wr16(m, (r->a[4] + 0x8Cu), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098548 move.l #$98550, $60(a4) */
    {
        uint32_t value = 0x98550u;
        wr32(m, (r->a[4] + 0x60u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098550 tst.w $68(a4) */
    set_nz(r, rd16(m, (r->a[4] + 0x68u)), 0x8000u);
    /* 0x098554 beq.b $9856c */
    if ((r->sr & 4u))
        goto loc_09856C;
    /* 0x098556 cmpi.w #$5, $8e(a4) */
    {
        uint32_t source = 0x5u;
        uint32_t destination = rd16(m, (r->a[4] + 0x8Eu));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x09855C bge.b $98562 */
    if ((((r->sr >> 2) ^ r->sr) & 2u) == 0)
        goto loc_098562;
    /* 0x09855E subq.w #$1, $68(a4) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[4] + 0x68u));
        uint32_t result = destination - source;
        wr16(m, (r->a[4] + 0x68u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
loc_098562:
    /* 0x098562 jsr $9890a(pc) */
    push_long(m, r, 0x98566u);
    if (sub_09890A(m, r) < 0)
        return -1;
    /* 0x098566 jsr $98890(pc) */
    push_long(m, r, 0x9856Au);
    if (sub_098890(m, r) < 0)
        return -1;
    /* 0x09856A rts */
    r->a[7] += 4u;
    return 0;
loc_09856C:
    /* 0x09856C move.w #$0, $78(a4) */
    {
        uint32_t value = 0u;
        wr16(m, (r->a[4] + 0x78u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098572 move.w #$2, $88(a4) */
    {
        uint32_t value = 0x2u;
        wr16(m, (r->a[4] + 0x88u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098578 lea.l $c0(a4), a3 */
    r->a[3] = r->a[4] + 0xC0u;
    /* 0x09857C move.b #$1, $4a(a3) */
    {
        uint32_t value = 0x1u;
        wr8(m, (r->a[3] + 0x4Au), value);
        set_nz(r, value, 0x80u);
    }
    /* 0x098582 lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x098586 move.b #$1, $4a(a3) */
    {
        uint32_t value = 0x1u;
        wr8(m, (r->a[3] + 0x4Au), value);
        set_nz(r, value, 0x80u);
    }
    /* 0x09858C lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x098590 move.b #$2, $4a(a3) */
    {
        uint32_t value = 0x2u;
        wr8(m, (r->a[3] + 0x4Au), value);
        set_nz(r, value, 0x80u);
    }
    /* 0x098596 move.w #$0, $2(a3) */
    {
        uint32_t value = 0u;
        wr16(m, (r->a[3] + 0x2u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09859C lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x0985A0 move.b #$2, $4a(a3) */
    {
        uint32_t value = 0x2u;
        wr8(m, (r->a[3] + 0x4Au), value);
        set_nz(r, value, 0x80u);
    }
    /* 0x0985A6 move.w #$0, $2(a3) */
    {
        uint32_t value = 0u;
        wr16(m, (r->a[3] + 0x2u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0985AC jsr $98b20(pc) */
    push_long(m, r, 0x985B0u);
    if (Gl_098B20(m, r) < 0)
        return -1;
    /* 0x0985B0 clr.w $7a(a4) */
    wr16(m, (r->a[4] + 0x7Au), 0u);
    set_nz(r, 0u, 0x8000u);
    /* 0x0985B4 move.l #$985c2, $60(a4) */
    {
        uint32_t value = 0x985C2u;
        wr32(m, (r->a[4] + 0x60u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0985BC jsr $9a368(pc) */
    push_long(m, r, 0x985C0u);
    if (sub_09A368(m, r) < 0)
        return -1;
    /* 0x0985C0 beq.b $985ca */
    if ((r->sr & 4u))
        goto loc_0985CA;
    /* 0x0985C2 jsr $9a304(pc) */
    push_long(m, r, 0x985C6u);
    if (Gl_09A304(m, r) < 0)
        return -1;
    /* 0x0985C6 bne.w $986e6 */
    if (!(r->sr & 4u))
        goto loc_0986E6;
loc_0985CA:
    /* 0x0985CA move.l #$985d8, $60(a4) */
    {
        uint32_t value = 0x985D8u;
        wr32(m, (r->a[4] + 0x60u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0985D2 jsr $9a45c(pc) */
    push_long(m, r, 0x985D6u);
    if (sub_09A45C(m, r) < 0)
        return -1;
    /* 0x0985D6 beq.b $985e0 */
    if ((r->sr & 4u))
        goto loc_0985E0;
    /* 0x0985D8 jsr $9a2e6(pc) */
    push_long(m, r, 0x985DCu);
    if (Gl_09A2E6(m, r) < 0)
        return -1;
    /* 0x0985DC bne.w $986f8 */
    if (!(r->sr & 4u))
        goto loc_0986F8;
loc_0985E0:
    /* 0x0985E0 move.l #$985f4, $60(a4) */
    {
        uint32_t value = 0x985F4u;
        wr32(m, (r->a[4] + 0x60u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0985E8 moveq #$1, d0 */
    r->d[0] = 0x1u;
    set_nz(r, r->d[0], 0x80000000u);
    /* 0x0985EA jsr $9901c(pc) */
    push_long(m, r, 0x985EEu);
    return -1; /* 09901C pending translation. */
    /* 0x0985EE moveq #$1, d0 */
    r->d[0] = 0x1u;
    set_nz(r, r->d[0], 0x80000000u);
    /* 0x0985F0 jsr $99102(pc) */
    push_long(m, r, 0x985F4u);
    if (Gl_099102(m, r) < 0)
        return -1;
    /* 0x0985F4 jsr $98b72(pc) */
    push_long(m, r, 0x985F8u);
    if (Gl_098B72(m, r) < 0)
        return -1;
    /* 0x0985F8 bne.w $986f8 */
    if (!(r->sr & 4u))
        goto loc_0986F8;
    /* 0x0985FC move.l #$9860a, $60(a4) */
    {
        uint32_t value = 0x9860Au;
        wr32(m, (r->a[4] + 0x60u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098604 move.w #$14, $68(a4) */
    {
        uint32_t value = 0x14u;
        wr16(m, (r->a[4] + 0x68u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09860A subq.w #$1, $68(a4) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[4] + 0x68u));
        uint32_t result = destination - source;
        wr16(m, (r->a[4] + 0x68u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x09860E bne.w $986f8 */
    if (!(r->sr & 4u))
        goto loc_0986F8;
    /* 0x098612 move.l #$9862c, $60(a4) */
    {
        uint32_t value = 0x9862Cu;
        wr32(m, (r->a[4] + 0x60u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09861A move.w #$1, $78(a4) */
    {
        uint32_t value = 0x1u;
        wr16(m, (r->a[4] + 0x78u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098620 moveq #$2, d0 */
    r->d[0] = 0x2u;
    set_nz(r, r->d[0], 0x80000000u);
    /* 0x098622 jsr $9901c(pc) */
    push_long(m, r, 0x98626u);
    return -1; /* 09901C pending translation. */
    /* 0x098626 moveq #$2, d0 */
    r->d[0] = 0x2u;
    set_nz(r, r->d[0], 0x80000000u);
    /* 0x098628 jsr $99102(pc) */
    push_long(m, r, 0x9862Cu);
    if (Gl_099102(m, r) < 0)
        return -1;
    /* 0x09862C jsr $98b72(pc) */
    push_long(m, r, 0x98630u);
    if (Gl_098B72(m, r) < 0)
        return -1;
    /* 0x098630 bne.w $986f8 */
    if (!(r->sr & 4u))
        goto loc_0986F8;
    /* 0x098634 moveq #$0, d0 */
    r->d[0] = 0u;
    set_nz(r, r->d[0], 0x80000000u);
    /* 0x098636 jsr $99102(pc) */
    push_long(m, r, 0x9863Au);
    if (Gl_099102(m, r) < 0)
        return -1;
    /* 0x09863A move.l #$98648, $60(a4) */
    {
        uint32_t value = 0x98648u;
        wr32(m, (r->a[4] + 0x60u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098642 move.w #$a, $68(a4) */
    {
        uint32_t value = 0xAu;
        wr16(m, (r->a[4] + 0x68u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x098648 subq.w #$1, $68(a4) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[4] + 0x68u));
        uint32_t result = destination - source;
        wr16(m, (r->a[4] + 0x68u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x09864C bne.w $986f8 */
    if (!(r->sr & 4u))
        goto loc_0986F8;
    /* 0x098650 move.l #$9866a, $60(a4) */
    {
        uint32_t value = 0x9866Au;
        wr32(m, (r->a[4] + 0x60u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x098658 move.w #$b4, $68(a4) */
    {
        uint32_t value = 0xB4u;
        wr16(m, (r->a[4] + 0x68u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09865E jsr $9a13e(pc) */
    push_long(m, r, 0x98662u);
    return -1; /* 09A13E pending translation. */
    /* 0x098662 jsr $9a21a(pc) */
    push_long(m, r, 0x98666u);
    return -1; /* 09A21A pending translation. */
    /* 0x098666 bra.w $986f0 */
    return sub_0986F0(m, r);
loc_0986E6:
    /* 0x0986E6 jsr $9890a(pc) */
    push_long(m, r, 0x986EAu);
    if (sub_09890A(m, r) < 0)
        return -1;
    /* 0x0986EA jsr $98890(pc) */
    push_long(m, r, 0x986EEu);
    if (sub_098890(m, r) < 0)
        return -1;
    /* 0x0986EE rts */
    r->a[7] += 4u;
    return 0;
loc_0986F8:
    /* 0x0986F8 rts */
    r->a[7] += 4u;
    return 0;
}
