/* ROM 0x095218: Update the projectile records and submit graphics commands for active records. */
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


int Gl_095218(const f3mem_t *m, f3regs_t *r)
{
    /* 0x095218 lea.l $a0(a4), a3 */
    r->a[3] = r->a[4] + 0xA0u;
    /* 0x09521C move.w #$b, d7 */
    {
        uint32_t value = 0xBu;
        r->d[7] = set_word(r->d[7], value);
        set_nz(r, value, 0x8000u);
    }
loc_095220:
    /* 0x095220 move.w (a3), d0 */
    {
        uint32_t value = rd16(m, r->a[3]);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x095222 ble.w $952cc */
    if ((r->sr & 4u) || (((r->sr >> 2) ^ r->sr) & 2u) != 0)
        goto loc_0952CC;
    /* 0x095226 cmpi.w #$4, d0 */
    {
        uint32_t source = 0x4u;
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x09522A beq.b $952a4 */
    if ((r->sr & 4u))
        goto loc_0952A4;
    /* 0x09522C lea.l $c46a8.l, a0 */
    r->a[0] = 0xC46A8u;
    /* 0x095232 move.l $4(a3), d0 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x4u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x095236 move.l $8(a3), d1 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x8u);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09523A move.w $18(a3), d5 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x18u);
        r->d[5] = set_word(r->d[5], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09523E move.w $8c(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x8Cu);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x095242 andi.w #$1, d3 */
    {
        uint32_t source = 0x1u;
        uint32_t destination = r->d[3];
        uint32_t result = destination & source;
        r->d[3] = set_word(r->d[3], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x095246 lsl.w #$1, d3 */
    {
        uint32_t value = (uint16_t)r->d[3];
        uint32_t result = value << 1u;
        r->d[3] = set_word(r->d[3], result);
        set_shift_flags(r, result, 0x8000u, (value >> 15u) & 1u, 1);
    }
    /* 0x095248 addi.w #$24, d3 */
    {
        uint32_t source = 0x24u;
        uint32_t destination = r->d[3];
        uint32_t result = destination + source;
        r->d[3] = set_word(r->d[3], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x09524C cmpi.w #$6b, d5 */
    {
        uint32_t source = 0x6Bu;
        uint32_t destination = r->d[5];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x095250 bge.b $95264 */
    if ((((r->sr >> 2) ^ r->sr) & 2u) == 0)
        goto loc_095264;
    /* 0x095252 addq.w #$2, d3 */
    {
        uint32_t source = 0x2u;
        uint32_t destination = r->d[3];
        uint32_t result = destination + source;
        r->d[3] = set_word(r->d[3], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x095254 cmpi.w #$47, d5 */
    {
        uint32_t source = 0x47u;
        uint32_t destination = r->d[5];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x095258 bge.b $95264 */
    if ((((r->sr >> 2) ^ r->sr) & 2u) == 0)
        goto loc_095264;
    /* 0x09525A addq.w #$2, d3 */
    {
        uint32_t source = 0x2u;
        uint32_t destination = r->d[3];
        uint32_t result = destination + source;
        r->d[3] = set_word(r->d[3], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x09525C cmpi.w #$23, d5 */
    {
        uint32_t source = 0x23u;
        uint32_t destination = r->d[5];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x095260 bge.b $95264 */
    if ((((r->sr >> 2) ^ r->sr) & 2u) == 0)
        goto loc_095264;
    /* 0x095262 addq.w #$2, d3 */
    {
        uint32_t source = 0x2u;
        uint32_t destination = r->d[3];
        uint32_t result = destination + source;
        r->d[3] = set_word(r->d[3], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
loc_095264:
    /* 0x095264 tst.w $1a(a3) */
    set_nz(r, rd16(m, (r->a[3] + 0x1Au)), 0x8000u);
    /* 0x095268 bmi.b $95274 */
    if ((r->sr & 8u))
        goto loc_095274;
    /* 0x09526A subq.w #$1, $1a(a3) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[3] + 0x1Au));
        uint32_t result = destination - source;
        wr16(m, (r->a[3] + 0x1Au), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x09526E bmi.b $95274 */
    if ((r->sr & 8u))
        goto loc_095274;
    /* 0x095270 move.w #$2e, d3 */
    {
        uint32_t value = 0x2Eu;
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
loc_095274:
    /* 0x095274 moveq #$0, d5 */
    r->d[5] = 0u;
    set_nz(r, r->d[5], 0x80000000u);
    /* 0x095276 move.b $2(a3), d5 */
    {
        uint32_t value = rd8(m, r->a[3] + 0x2u);
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(value);
        set_nz(r, value, 0x80u);
    }
    /* 0x09527A addq.b #$4, d5 */
    {
        uint32_t source = 0x4u;
        uint32_t destination = r->d[5];
        uint32_t result = destination + source;
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(result);
        set_arithmetic_flags(r, destination, source, result, 0x80u, 0, 1);
    }
    /* 0x09527C lsr.b #$3, d5 */
    {
        uint32_t value = (uint8_t)r->d[5];
        uint32_t result = value >> 3u;
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(result);
        set_shift_flags(r, result, 0x80u, (value >> 2u) & 1u, 1);
    }
    /* 0x09527E jsr $2d784.l */
    push_long(m, r, 0x95284u);
    if (Gl_02D784(m, r) < 0)
        return -1;
    /* 0x095284 tst.w $90(a4) */
    set_nz(r, rd16(m, (r->a[4] + 0x90u)), 0x8000u);
    /* 0x095288 bne.b $952cc */
    if (!(r->sr & 4u))
        goto loc_0952CC;
    /* 0x09528A addi.w #$80, d0 */
    {
        uint32_t source = 0x80u;
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = set_word(r->d[0], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x09528E cmpi.w #$100, d0 */
    {
        uint32_t source = 0x100u;
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x095292 bhi.b $9529e */
    if (!(r->sr & 5u))
        goto loc_09529E;
    /* 0x095294 addi.w #$b0, d1 */
    {
        uint32_t source = 0xB0u;
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = set_word(r->d[1], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x095298 cmpi.w #$160, d1 */
    {
        uint32_t source = 0x160u;
        uint32_t destination = r->d[1];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x09529C bls.b $952cc */
    if ((r->sr & 5u))
        goto loc_0952CC;
loc_09529E:
    /* 0x09529E move.w #$ffff, (a3) */
    {
        uint32_t value = 0xFFFFu;
        wr16(m, (r->a[3]), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0952A2 bra.b $952cc */
    goto loc_0952CC;
loc_0952A4:
    /* 0x0952A4 lea.l $c46a8.l, a0 */
    r->a[0] = 0xC46A8u;
    /* 0x0952AA movem.l $4(a3), d0-d2 */
    {
        uint32_t base = r->a[3] + 0x4u;
        r->d[0] = rd32(m, base);
        r->d[1] = rd32(m, base + 0x4u);
        r->d[2] = rd32(m, base + 0x8u);
    }
    /* 0x0952B0 move.w $18(a3), d5 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x18u);
        r->d[5] = set_word(r->d[5], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0952B4 move.w #$24, d3 */
    {
        uint32_t value = 0x24u;
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0952B8 move.w $1c(a3), d4 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x1Cu);
        r->d[4] = set_word(r->d[4], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0952BC moveq #$0, d5 */
    r->d[5] = 0u;
    set_nz(r, r->d[5], 0x80000000u);
    /* 0x0952BE move.b $2(a3), d5 */
    {
        uint32_t value = rd8(m, r->a[3] + 0x2u);
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(value);
        set_nz(r, value, 0x80u);
    }
    /* 0x0952C2 addq.b #$4, d5 */
    {
        uint32_t source = 0x4u;
        uint32_t destination = r->d[5];
        uint32_t result = destination + source;
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(result);
        set_arithmetic_flags(r, destination, source, result, 0x80u, 0, 1);
    }
    /* 0x0952C4 lsr.b #$3, d5 */
    {
        uint32_t value = (uint8_t)r->d[5];
        uint32_t result = value >> 3u;
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(result);
        set_shift_flags(r, result, 0x80u, (value >> 2u) & 1u, 1);
    }
    /* 0x0952C6 jsr $2d7c4.l */
    push_long(m, r, 0x952CCu);
    if (Gl_02D7C4(m, r) < 0)
        return -1;
loc_0952CC:
    /* 0x0952CC adda.w #$1e, a3 */
    {
        uint32_t source = (uint32_t)(int32_t)(int16_t)(0x1Eu);
        uint32_t destination = r->a[3];
        uint32_t result = destination + source;
        r->a[3] = result;
    }
    /* 0x0952D0 dbra d7, $95220 */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto loc_095220;
    /* 0x0952D4 addq.w #$1, $8c(a4) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[4] + 0x8Cu));
        uint32_t result = destination + source;
        wr16(m, (r->a[4] + 0x8Cu), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x0952D8 rts */
    r->a[7] += 4u;
    return 0;
}
