/* ROM 0x099874: Project and draw the shrinking effect at its current age. */
/* ROM 0x0998BE: Ghidra entry inside the btst.b #0,$1d(a3) at 0x0998BA (its operand word 001D); the code it spans (0x0998C2-0x099AD5) is translated inline here. */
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


int Gl_099874(const f3mem_t *m, f3regs_t *r)
{
    /* 0x099874 cmpi.w #$35, $1c(a3) */
    {
        uint32_t source = 0x35u;
        uint32_t destination = rd16(m, (r->a[3] + 0x1Cu));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x09987A bhi.w $999b4 */
    if (!(r->sr & 5u))
        goto loc_0999B4;
    /* 0x09987E move.l $6c(a4), d0 */
    {
        uint32_t value = rd32(m, r->a[4] + 0x6Cu);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099882 move.l $70(a4), d1 */
    {
        uint32_t value = rd32(m, r->a[4] + 0x70u);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099886 add.l $20(a3), d0 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x20u);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x09988A add.l $24(a3), d1 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x24u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x09988E move.l #$3f00, d2 */
    {
        uint32_t value = 0x3F00u;
        r->d[2] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099894 move.w $1e(a3), d5 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x1Eu);
        r->d[5] = set_word(r->d[5], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x099898 addq.b #$8, d5 */
    {
        uint32_t source = 0x8u;
        uint32_t destination = r->d[5];
        uint32_t result = destination + source;
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(result);
        set_arithmetic_flags(r, destination, source, result, 0x80u, 0, 1);
    }
    /* 0x09989A lsr.b #$4, d5 */
    {
        uint32_t value = (uint8_t)r->d[5];
        uint32_t result = value >> 4u;
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(result);
        set_shift_flags(r, result, 0x80u, (value >> 3u) & 1u, 1);
    }
    /* 0x09989C lea.l $c30c0.l, a0 */
    r->a[0] = 0xC30C0u;
    /* 0x0998A2 movem.l d0-d2, -(a7) */
    r->a[7] -= 12u;
    wr32(m, r->a[7], r->d[0]);
    wr32(m, r->a[7] + 0x4u, r->d[1]);
    wr32(m, r->a[7] + 0x8u, r->d[2]);
    /* 0x0998A6 move.w $46(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x46u);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0998AA jsr $2b28c.l */
    push_long(m, r, 0x998B0u);
    if (Gl_02B28C(m, r) < 0)
        return -1;
    /* 0x0998B0 move.w $46(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x46u);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0998B4 cmpi.w #$23, $1c(a3) */
    {
        uint32_t source = 0x23u;
        uint32_t destination = rd16(m, (r->a[3] + 0x1Cu));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x0998BA ble.b $998c8 */
    if ((r->sr & 4u) || (((r->sr >> 2) ^ r->sr) & 2u) != 0)
        goto loc_0998C8;
    /* 0x0998BC btst.b #$0, $1d(a3) */
    {
        uint32_t bit = 1u << (0u & 7u);
        uint32_t value = rd8(m, (r->a[3] + 0x1Du));
        r->sr = (r->sr & ~4u) | ((value & bit) == 0u ? 4u : 0u);
    }
    /* 0x0998C2 beq.b $998c8 */
    if ((r->sr & 4u))
        goto loc_0998C8;
    /* 0x0998C4 move.w #$2, d3 */
    {
        uint32_t value = 0x2u;
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
loc_0998C8:
    /* 0x0998C8 movem.l (a7), d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 0x4u);
    r->d[2] = rd32(m, r->a[7] + 0x8u);
    /* 0x0998CC jsr $29b76.l */
    push_long(m, r, 0x998D2u);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x0998D2 movem.l (a7)+, d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 0x4u);
    r->d[2] = rd32(m, r->a[7] + 0x8u);
    r->a[7] = r->a[7] + 12u;
    /* 0x0998D6 cmpi.w #$32, $1c(a3) */
    {
        uint32_t source = 0x32u;
        uint32_t destination = rd16(m, (r->a[3] + 0x1Cu));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x0998DC bhi.w $999b4 */
    if (!(r->sr & 5u))
        goto loc_0999B4;
    /* 0x0998E0 add.l $20(a3), d0 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x20u);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0998E4 add.l $24(a3), d1 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x24u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0998E8 move.l #$3000, d2 */
    {
        uint32_t value = 0x3000u;
        r->d[2] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0998EE movem.l d0-d2, -(a7) */
    r->a[7] -= 12u;
    wr32(m, r->a[7], r->d[0]);
    wr32(m, r->a[7] + 0x4u, r->d[1]);
    wr32(m, r->a[7] + 0x8u, r->d[2]);
    /* 0x0998F2 move.w $46(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x46u);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0998F6 jsr $2b28c.l */
    push_long(m, r, 0x998FCu);
    if (Gl_02B28C(m, r) < 0)
        return -1;
    /* 0x0998FC move.w $46(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x46u);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x099900 cmpi.w #$20, $1c(a3) */
    {
        uint32_t source = 0x20u;
        uint32_t destination = rd16(m, (r->a[3] + 0x1Cu));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x099906 ble.b $99914 */
    if ((r->sr & 4u) || (((r->sr >> 2) ^ r->sr) & 2u) != 0)
        goto loc_099914;
    /* 0x099908 btst.b #$0, $1d(a3) */
    {
        uint32_t bit = 1u << (0u & 7u);
        uint32_t value = rd8(m, (r->a[3] + 0x1Du));
        r->sr = (r->sr & ~4u) | ((value & bit) == 0u ? 4u : 0u);
    }
    /* 0x09990E beq.b $99914 */
    if ((r->sr & 4u))
        goto loc_099914;
    /* 0x099910 move.w #$2, d3 */
    {
        uint32_t value = 0x2u;
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
loc_099914:
    /* 0x099914 movem.l (a7), d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 0x4u);
    r->d[2] = rd32(m, r->a[7] + 0x8u);
    /* 0x099918 jsr $29b76.l */
    push_long(m, r, 0x9991Eu);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x09991E movem.l (a7)+, d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 0x4u);
    r->d[2] = rd32(m, r->a[7] + 0x8u);
    r->a[7] = r->a[7] + 12u;
    /* 0x099922 cmpi.w #$2f, $1c(a3) */
    {
        uint32_t source = 0x2Fu;
        uint32_t destination = rd16(m, (r->a[3] + 0x1Cu));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x099928 bhi.w $999b4 */
    if (!(r->sr & 5u))
        goto loc_0999B4;
    /* 0x09992C add.l $20(a3), d0 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x20u);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x099930 add.l $24(a3), d1 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x24u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x099934 move.l #$2000, d2 */
    {
        uint32_t value = 0x2000u;
        r->d[2] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09993A movem.l d0-d2, -(a7) */
    r->a[7] -= 12u;
    wr32(m, r->a[7], r->d[0]);
    wr32(m, r->a[7] + 0x4u, r->d[1]);
    wr32(m, r->a[7] + 0x8u, r->d[2]);
    /* 0x09993E move.w $46(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x46u);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x099942 jsr $2b28c.l */
    push_long(m, r, 0x99948u);
    if (Gl_02B28C(m, r) < 0)
        return -1;
    /* 0x099948 move.w $46(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x46u);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09994C cmpi.w #$1d, $1c(a3) */
    {
        uint32_t source = 0x1Du;
        uint32_t destination = rd16(m, (r->a[3] + 0x1Cu));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x099952 ble.b $99960 */
    if ((r->sr & 4u) || (((r->sr >> 2) ^ r->sr) & 2u) != 0)
        goto loc_099960;
    /* 0x099954 btst.b #$0, $1d(a3) */
    {
        uint32_t bit = 1u << (0u & 7u);
        uint32_t value = rd8(m, (r->a[3] + 0x1Du));
        r->sr = (r->sr & ~4u) | ((value & bit) == 0u ? 4u : 0u);
    }
    /* 0x09995A beq.b $99960 */
    if ((r->sr & 4u))
        goto loc_099960;
    /* 0x09995C move.w #$2, d3 */
    {
        uint32_t value = 0x2u;
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
loc_099960:
    /* 0x099960 movem.l (a7), d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 0x4u);
    r->d[2] = rd32(m, r->a[7] + 0x8u);
    /* 0x099964 jsr $29b76.l */
    push_long(m, r, 0x9996Au);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x09996A movem.l (a7)+, d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 0x4u);
    r->d[2] = rd32(m, r->a[7] + 0x8u);
    r->a[7] = r->a[7] + 12u;
    /* 0x09996E cmpi.w #$2c, $1c(a3) */
    {
        uint32_t source = 0x2Cu;
        uint32_t destination = rd16(m, (r->a[3] + 0x1Cu));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x099974 bhi.b $999b4 */
    if (!(r->sr & 5u))
        goto loc_0999B4;
    /* 0x099976 add.l $20(a3), d0 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x20u);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x09997A add.l $24(a3), d1 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x24u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x09997E move.l #$1000, d2 */
    {
        uint32_t value = 0x1000u;
        r->d[2] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099984 movem.l d0-d2, -(a7) */
    r->a[7] -= 12u;
    wr32(m, r->a[7], r->d[0]);
    wr32(m, r->a[7] + 0x4u, r->d[1]);
    wr32(m, r->a[7] + 0x8u, r->d[2]);
    /* 0x099988 move.w $46(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x46u);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09998C jsr $2b28c.l */
    push_long(m, r, 0x99992u);
    if (Gl_02B28C(m, r) < 0)
        return -1;
    /* 0x099992 move.w $46(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x46u);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x099996 movem.l (a7)+, d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 0x4u);
    r->d[2] = rd32(m, r->a[7] + 0x8u);
    r->a[7] = r->a[7] + 12u;
    /* 0x09999A cmpi.w #$1a, $1c(a3) */
    {
        uint32_t source = 0x1Au;
        uint32_t destination = rd16(m, (r->a[3] + 0x1Cu));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x0999A0 ble.b $999ae */
    if ((r->sr & 4u) || (((r->sr >> 2) ^ r->sr) & 2u) != 0)
        goto loc_0999AE;
    /* 0x0999A2 btst.b #$0, $1d(a3) */
    {
        uint32_t bit = 1u << (0u & 7u);
        uint32_t value = rd8(m, (r->a[3] + 0x1Du));
        r->sr = (r->sr & ~4u) | ((value & bit) == 0u ? 4u : 0u);
    }
    /* 0x0999A8 beq.b $999ae */
    if ((r->sr & 4u))
        goto loc_0999AE;
    /* 0x0999AA move.w #$2, d3 */
    {
        uint32_t value = 0x2u;
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
loc_0999AE:
    /* 0x0999AE jsr $29b76.l */
    push_long(m, r, 0x999B4u);
    if (Gl_029B76(m, r) < 0)
        return -1;
loc_0999B4:
    /* 0x0999B4 cmpi.w #$29, $1c(a3) */
    {
        uint32_t source = 0x29u;
        uint32_t destination = rd16(m, (r->a[3] + 0x1Cu));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x0999BA bhi.w $99a14 */
    if (!(r->sr & 5u))
        goto loc_099A14;
    /* 0x0999BE move.l $28(a3), d0 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x28u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0999C2 move.l $2c(a3), d1 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x2Cu);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0999C6 add.l $6c(a4), d0 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x6Cu);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0999CA add.l $70(a4), d1 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x70u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0999CE moveq #$0, d2 */
    r->d[2] = 0u;
    set_nz(r, r->d[2], 0x80000000u);
    /* 0x0999D0 move.w $6a(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x6Au);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0999D4 move.w $18(a3), d5 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x18u);
        r->d[5] = set_word(r->d[5], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0999D8 lsr.w #$4, d5 */
    {
        uint32_t value = (uint16_t)r->d[5];
        uint32_t result = value >> 4u;
        r->d[5] = set_word(r->d[5], result);
        set_shift_flags(r, result, 0x8000u, (value >> 3u) & 1u, 1);
    }
    /* 0x0999DA addi.w #$10, d5 */
    {
        uint32_t source = 0x10u;
        uint32_t destination = r->d[5];
        uint32_t result = destination + source;
        r->d[5] = set_word(r->d[5], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x0999DE andi.w #$3ff, d5 */
    {
        uint32_t source = 0x3FFu;
        uint32_t destination = r->d[5];
        uint32_t result = destination & source;
        r->d[5] = set_word(r->d[5], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x0999E2 lsr.w #$5, d5 */
    {
        uint32_t value = (uint16_t)r->d[5];
        uint32_t result = value >> 5u;
        r->d[5] = set_word(r->d[5], result);
        set_shift_flags(r, result, 0x8000u, (value >> 4u) & 1u, 1);
    }
    /* 0x0999E4 lea.l $c3102.l, a0 */
    r->a[0] = 0xC3102u;
    /* 0x0999EA movem.l d0-d2, -(a7) */
    r->a[7] -= 12u;
    wr32(m, r->a[7], r->d[0]);
    wr32(m, r->a[7] + 0x4u, r->d[1]);
    wr32(m, r->a[7] + 0x8u, r->d[2]);
    /* 0x0999EE jsr $2b28c.l */
    push_long(m, r, 0x999F4u);
    if (Gl_02B28C(m, r) < 0)
        return -1;
    /* 0x0999F4 move.w $6a(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x6Au);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0999F8 cmpi.w #$17, $1c(a3) */
    {
        uint32_t source = 0x17u;
        uint32_t destination = rd16(m, (r->a[3] + 0x1Cu));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x0999FE ble.b $99a0a */
    if ((r->sr & 4u) || (((r->sr >> 2) ^ r->sr) & 2u) != 0)
        goto loc_099A0A;
    /* 0x099A00 btst.b #$0, $1d(a3) */
    {
        uint32_t bit = 1u << (0u & 7u);
        uint32_t value = rd8(m, (r->a[3] + 0x1Du));
        r->sr = (r->sr & ~4u) | ((value & bit) == 0u ? 4u : 0u);
    }
    /* 0x099A06 beq.b $99a0a */
    if ((r->sr & 4u))
        goto loc_099A0A;
    /* 0x099A08 moveq #$2, d3 */
    r->d[3] = 0x2u;
    set_nz(r, r->d[3], 0x80000000u);
loc_099A0A:
    /* 0x099A0A movem.l (a7)+, d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 0x4u);
    r->d[2] = rd32(m, r->a[7] + 0x8u);
    r->a[7] = r->a[7] + 12u;
    /* 0x099A0E jsr $2da84.l */
    push_long(m, r, 0x99A14u);
    if (Gl_02DA84(m, r) < 0)
        return -1;
loc_099A14:
    /* 0x099A14 cmpi.w #$26, $1c(a3) */
    {
        uint32_t source = 0x26u;
        uint32_t destination = rd16(m, (r->a[3] + 0x1Cu));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x099A1A bhi.b $99a74 */
    if (!(r->sr & 5u))
        goto loc_099A74;
    /* 0x099A1C move.l $30(a3), d0 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x30u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099A20 move.l $34(a3), d1 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x34u);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099A24 add.l $6c(a4), d0 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x6Cu);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x099A28 add.l $70(a4), d1 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x70u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x099A2C moveq #$0, d2 */
    r->d[2] = 0u;
    set_nz(r, r->d[2], 0x80000000u);
    /* 0x099A2E move.w $18(a3), d5 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x18u);
        r->d[5] = set_word(r->d[5], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x099A32 lsr.w #$4, d5 */
    {
        uint32_t value = (uint16_t)r->d[5];
        uint32_t result = value >> 4u;
        r->d[5] = set_word(r->d[5], result);
        set_shift_flags(r, result, 0x8000u, (value >> 3u) & 1u, 1);
    }
    /* 0x099A34 addi.w #$10, d5 */
    {
        uint32_t source = 0x10u;
        uint32_t destination = r->d[5];
        uint32_t result = destination + source;
        r->d[5] = set_word(r->d[5], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x099A38 andi.w #$3ff, d5 */
    {
        uint32_t source = 0x3FFu;
        uint32_t destination = r->d[5];
        uint32_t result = destination & source;
        r->d[5] = set_word(r->d[5], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x099A3C lsr.w #$5, d5 */
    {
        uint32_t value = (uint16_t)r->d[5];
        uint32_t result = value >> 5u;
        r->d[5] = set_word(r->d[5], result);
        set_shift_flags(r, result, 0x8000u, (value >> 4u) & 1u, 1);
    }
    /* 0x099A3E lea.l $c3184.l, a0 */
    r->a[0] = 0xC3184u;
    /* 0x099A44 movem.l d0-d2, -(a7) */
    r->a[7] -= 12u;
    wr32(m, r->a[7], r->d[0]);
    wr32(m, r->a[7] + 0x4u, r->d[1]);
    wr32(m, r->a[7] + 0x8u, r->d[2]);
    /* 0x099A48 move.w $6a(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x6Au);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x099A4C jsr $2b310.l */
    push_long(m, r, 0x99A52u);
    if (Gl_02B310(m, r) < 0)
        return -1;
    /* 0x099A52 move.w $6a(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x6Au);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x099A56 cmpi.w #$14, $1c(a3) */
    {
        uint32_t source = 0x14u;
        uint32_t destination = rd16(m, (r->a[3] + 0x1Cu));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x099A5C ble.b $99a6a */
    if ((r->sr & 4u) || (((r->sr >> 2) ^ r->sr) & 2u) != 0)
        goto loc_099A6A;
    /* 0x099A5E btst.b #$0, $1d(a3) */
    {
        uint32_t bit = 1u << (0u & 7u);
        uint32_t value = rd8(m, (r->a[3] + 0x1Du));
        r->sr = (r->sr & ~4u) | ((value & bit) == 0u ? 4u : 0u);
    }
    /* 0x099A64 beq.b $99a6a */
    if ((r->sr & 4u))
        goto loc_099A6A;
    /* 0x099A66 move.w #$2, d3 */
    {
        uint32_t value = 0x2u;
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
loc_099A6A:
    /* 0x099A6A movem.l (a7)+, d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 0x4u);
    r->d[2] = rd32(m, r->a[7] + 0x8u);
    r->a[7] = r->a[7] + 12u;
    /* 0x099A6E jsr $2de44.l */
    push_long(m, r, 0x99A74u);
    if (Gl_02DE44(m, r) < 0)
        return -1;
loc_099A74:
    /* 0x099A74 cmpi.w #$23, $1c(a3) */
    {
        uint32_t source = 0x23u;
        uint32_t destination = rd16(m, (r->a[3] + 0x1Cu));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x099A7A bhi.w $99ad4 */
    if (!(r->sr & 5u))
        goto loc_099AD4;
    /* 0x099A7E move.l $38(a3), d0 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x38u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099A82 move.l $3c(a3), d1 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x3Cu);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099A86 add.l $6c(a4), d0 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x6Cu);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x099A8A add.l $70(a4), d1 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x70u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x099A8E moveq #$0, d2 */
    r->d[2] = 0u;
    set_nz(r, r->d[2], 0x80000000u);
    /* 0x099A90 move.w $1a(a3), d5 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x1Au);
        r->d[5] = set_word(r->d[5], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x099A94 lsr.w #$4, d5 */
    {
        uint32_t value = (uint16_t)r->d[5];
        uint32_t result = value >> 4u;
        r->d[5] = set_word(r->d[5], result);
        set_shift_flags(r, result, 0x8000u, (value >> 3u) & 1u, 1);
    }
    /* 0x099A96 addi.w #$10, d5 */
    {
        uint32_t source = 0x10u;
        uint32_t destination = r->d[5];
        uint32_t result = destination + source;
        r->d[5] = set_word(r->d[5], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x099A9A andi.w #$3ff, d5 */
    {
        uint32_t source = 0x3FFu;
        uint32_t destination = r->d[5];
        uint32_t result = destination & source;
        r->d[5] = set_word(r->d[5], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x099A9E lsr.w #$5, d5 */
    {
        uint32_t value = (uint16_t)r->d[5];
        uint32_t result = value >> 5u;
        r->d[5] = set_word(r->d[5], result);
        set_shift_flags(r, result, 0x8000u, (value >> 4u) & 1u, 1);
    }
    /* 0x099AA0 lea.l $c3244.l, a0 */
    r->a[0] = 0xC3244u;
    /* 0x099AA6 movem.l d0-d2, -(a7) */
    r->a[7] -= 12u;
    wr32(m, r->a[7], r->d[0]);
    wr32(m, r->a[7] + 0x4u, r->d[1]);
    wr32(m, r->a[7] + 0x8u, r->d[2]);
    /* 0x099AAA move.w $6a(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x6Au);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x099AAE jsr $2b310.l */
    push_long(m, r, 0x99AB4u);
    if (Gl_02B310(m, r) < 0)
        return -1;
    /* 0x099AB4 move.w $6a(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x6Au);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x099AB8 cmpi.w #$11, $1c(a3) */
    {
        uint32_t source = 0x11u;
        uint32_t destination = rd16(m, (r->a[3] + 0x1Cu));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x099ABE ble.b $99aca */
    if ((r->sr & 4u) || (((r->sr >> 2) ^ r->sr) & 2u) != 0)
        goto loc_099ACA;
    /* 0x099AC0 btst.b #$0, $1d(a3) */
    {
        uint32_t bit = 1u << (0u & 7u);
        uint32_t value = rd8(m, (r->a[3] + 0x1Du));
        r->sr = (r->sr & ~4u) | ((value & bit) == 0u ? 4u : 0u);
    }
    /* 0x099AC6 beq.b $99aca */
    if ((r->sr & 4u))
        goto loc_099ACA;
    /* 0x099AC8 moveq #$2, d3 */
    r->d[3] = 0x2u;
    set_nz(r, r->d[3], 0x80000000u);
loc_099ACA:
    /* 0x099ACA movem.l (a7)+, d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 0x4u);
    r->d[2] = rd32(m, r->a[7] + 0x8u);
    r->a[7] = r->a[7] + 12u;
    /* 0x099ACE jsr $2db44.l */
    push_long(m, r, 0x99AD4u);
    if (Gl_02DB44(m, r) < 0)
        return -1;
loc_099AD4:
    /* 0x099AD4 rts */
    r->a[7] += 4u;
    return 0;
}
