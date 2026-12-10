/* ROM 0x099568: Project and draw the effect records and handle their collisions. */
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

static int sub_025676(const f3mem_t *m, f3regs_t *r);

/* ROM 0x025676: Test the rectangle against collision records and player bounds. */
static int sub_025676(const f3mem_t *m, f3regs_t *r)
{
    /* 0x025676 jsr $256aa(pc) */
    push_long(m, r, 0x2567Au);
    if (Gl_0256AA(m, r) < 0)
        return -1;
    /* 0x02567A bra.w $25930 */
    return Gl_025930(m, r);
}

int Gl_099568(const f3mem_t *m, f3regs_t *r)
{
    /* 0x099568 move.l $6c(a4), d0 */
    {
        uint32_t value = rd32(m, r->a[4] + 0x6Cu);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09956C move.l $70(a4), d1 */
    {
        uint32_t value = rd32(m, r->a[4] + 0x70u);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099570 add.l $20(a3), d0 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x20u);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x099574 add.l $24(a3), d1 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x24u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x099578 move.l #$3f00, d2 */
    {
        uint32_t value = 0x3F00u;
        r->d[2] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09957E move.w $1e(a3), d5 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x1Eu);
        r->d[5] = set_word(r->d[5], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x099582 addq.b #$8, d5 */
    {
        uint32_t source = 0x8u;
        uint32_t destination = r->d[5];
        uint32_t result = destination + source;
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(result);
        set_arithmetic_flags(r, destination, source, result, 0x80u, 0, 1);
    }
    /* 0x099584 lsr.b #$4, d5 */
    {
        uint32_t value = (uint8_t)r->d[5];
        uint32_t result = value >> 4u;
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(result);
        set_shift_flags(r, result, 0x80u, (value >> 3u) & 1u, 1);
    }
    /* 0x099586 lea.l $c30c0.l, a0 */
    r->a[0] = 0xC30C0u;
    /* 0x09958C movem.l d0-d2, -(a7) */
    r->a[7] -= 12u;
    wr32(m, r->a[7], r->d[0]);
    wr32(m, r->a[7] + 0x4u, r->d[1]);
    wr32(m, r->a[7] + 0x8u, r->d[2]);
    /* 0x099590 move.w $46(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x46u);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x099594 jsr $2b28c.l */
    push_long(m, r, 0x9959Au);
    if (Gl_02B28C(m, r) < 0)
        return -1;
    /* 0x09959A movem.l (a7), d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 0x4u);
    r->d[2] = rd32(m, r->a[7] + 0x8u);
    /* 0x09959E move.w $46(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x46u);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0995A2 jsr $29b76.l */
    push_long(m, r, 0x995A8u);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x0995A8 movem.l (a7)+, d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 0x4u);
    r->d[2] = rd32(m, r->a[7] + 0x8u);
    r->a[7] = r->a[7] + 12u;
    /* 0x0995AC add.l $20(a3), d0 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x20u);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0995B0 add.l $24(a3), d1 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x24u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0995B4 move.l #$3000, d2 */
    {
        uint32_t value = 0x3000u;
        r->d[2] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0995BA movem.l d0-d2, -(a7) */
    r->a[7] -= 12u;
    wr32(m, r->a[7], r->d[0]);
    wr32(m, r->a[7] + 0x4u, r->d[1]);
    wr32(m, r->a[7] + 0x8u, r->d[2]);
    /* 0x0995BE jsr $2b28c.l */
    push_long(m, r, 0x995C4u);
    if (Gl_02B28C(m, r) < 0)
        return -1;
    /* 0x0995C4 movem.l (a7), d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 0x4u);
    r->d[2] = rd32(m, r->a[7] + 0x8u);
    /* 0x0995C8 move.w $46(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x46u);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0995CC jsr $29b76.l */
    push_long(m, r, 0x995D2u);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x0995D2 movem.l (a7)+, d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 0x4u);
    r->d[2] = rd32(m, r->a[7] + 0x8u);
    r->a[7] = r->a[7] + 12u;
    /* 0x0995D6 add.l $20(a3), d0 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x20u);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0995DA add.l $24(a3), d1 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x24u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0995DE move.l #$2000, d2 */
    {
        uint32_t value = 0x2000u;
        r->d[2] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0995E4 movem.l d0-d2, -(a7) */
    r->a[7] -= 12u;
    wr32(m, r->a[7], r->d[0]);
    wr32(m, r->a[7] + 0x4u, r->d[1]);
    wr32(m, r->a[7] + 0x8u, r->d[2]);
    /* 0x0995E8 jsr $2b28c.l */
    push_long(m, r, 0x995EEu);
    if (Gl_02B28C(m, r) < 0)
        return -1;
    /* 0x0995EE movem.l (a7), d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 0x4u);
    r->d[2] = rd32(m, r->a[7] + 0x8u);
    /* 0x0995F2 move.w $46(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x46u);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0995F6 jsr $29b76.l */
    push_long(m, r, 0x995FCu);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x0995FC movem.l (a7)+, d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 0x4u);
    r->d[2] = rd32(m, r->a[7] + 0x8u);
    r->a[7] = r->a[7] + 12u;
    /* 0x099600 add.l $20(a3), d0 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x20u);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x099604 add.l $24(a3), d1 */
    {
        uint32_t source = rd32(m, r->a[3] + 0x24u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x099608 move.l #$1000, d2 */
    {
        uint32_t value = 0x1000u;
        r->d[2] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09960E movem.l d0-d2, -(a7) */
    r->a[7] -= 12u;
    wr32(m, r->a[7], r->d[0]);
    wr32(m, r->a[7] + 0x4u, r->d[1]);
    wr32(m, r->a[7] + 0x8u, r->d[2]);
    /* 0x099612 jsr $2b28c.l */
    push_long(m, r, 0x99618u);
    if (Gl_02B28C(m, r) < 0)
        return -1;
    /* 0x099618 movem.l (a7)+, d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 0x4u);
    r->d[2] = rd32(m, r->a[7] + 0x8u);
    r->a[7] = r->a[7] + 12u;
    /* 0x09961C move.w $46(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x46u);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x099620 jsr $29b76.l */
    push_long(m, r, 0x99626u);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x099626 tst.b $45(a3) */
    set_nz(r, rd8(m, (r->a[3] + 0x45u)), 0x80u);
    /* 0x09962A bne.w $99716 */
    if (!(r->sr & 4u))
        goto loc_099716;
    /* 0x09962E move.l $38(a3), d0 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x38u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099632 move.l $3c(a3), d1 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x3Cu);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099636 add.l $6c(a4), d0 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x6Cu);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x09963A add.l $70(a4), d1 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x70u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x09963E move.l d0, -(a7) */
    {
        uint32_t value = r->d[0];
        r->a[7] -= 4u;
        wr32(m, (r->a[7]), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099640 move.l d1, -(a7) */
    {
        uint32_t value = r->d[1];
        r->a[7] -= 4u;
        wr32(m, (r->a[7]), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099642 tst.w $94(a4) */
    set_nz(r, rd16(m, (r->a[4] + 0x94u)), 0x8000u);
    /* 0x099646 bne.w $996d0 */
    if (!(r->sr & 4u))
        goto loc_0996D0;
    /* 0x09964A move.l #$fffffa00, d2 */
    {
        uint32_t value = 0xFFFFFA00u;
        r->d[2] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099650 move.l #$500, d3 */
    {
        uint32_t value = 0x500u;
        r->d[3] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099656 move.l #$fffff800, d4 */
    {
        uint32_t value = 0xFFFFF800u;
        r->d[4] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09965C move.l #$700, d5 */
    {
        uint32_t value = 0x700u;
        r->d[5] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099662 add.l d0, d2 */
    {
        uint32_t source = r->d[0];
        uint32_t destination = r->d[2];
        uint32_t result = destination + source;
        r->d[2] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x099664 add.l d0, d3 */
    {
        uint32_t source = r->d[0];
        uint32_t destination = r->d[3];
        uint32_t result = destination + source;
        r->d[3] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x099666 add.l d1, d4 */
    {
        uint32_t source = r->d[1];
        uint32_t destination = r->d[4];
        uint32_t result = destination + source;
        r->d[4] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x099668 add.l d1, d5 */
    {
        uint32_t source = r->d[1];
        uint32_t destination = r->d[5];
        uint32_t result = destination + source;
        r->d[5] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x09966A jsr $25676.l */
    push_long(m, r, 0x99670u);
    if (sub_025676(m, r) < 0)
        return -1;
    /* 0x099670 move.w d1, d0 */
    {
        uint32_t value = (uint16_t)r->d[1];
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x099672 beq.b $996d0 */
    if ((r->sr & 4u))
        goto loc_0996D0;
    /* 0x099674 andi.w #$3fff, d0 */
    {
        uint32_t source = 0x3FFFu;
        uint32_t destination = r->d[0];
        uint32_t result = destination & source;
        r->d[0] = set_word(r->d[0], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x099678 sub.w d0, $6(a3) */
    {
        uint32_t source = (uint16_t)r->d[0];
        uint32_t destination = rd16(m, (r->a[3] + 0x6u));
        uint32_t result = destination - source;
        wr16(m, (r->a[3] + 0x6u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x09967C bpl.w $996c4 */
    if (!(r->sr & 8u))
        goto loc_0996C4;
    /* 0x099680 move.l #$1000, d0 */
    {
        uint32_t value = 0x1000u;
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099686 jsr $1f24.l */
    push_long(m, r, 0x9968Cu);
    if (Gl_001F24(m, r) < 0)
        return -1;
    /* 0x09968C addq.w #$3, -$4732(a5) */
    {
        uint32_t source = 0x3u;
        uint32_t destination = rd16(m, (r->a[5] - 0x4732u));
        uint32_t result = destination + source;
        wr16(m, (r->a[5] - 0x4732u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x099690 move.l (a7)+, d1 */
    {
        uint32_t address_0 = r->a[7];
        r->a[7] += 4u;
        uint32_t value = rd32(m, address_0);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099692 move.l (a7)+, d0 */
    {
        uint32_t address_0 = r->a[7];
        r->a[7] += 4u;
        uint32_t value = rd32(m, address_0);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099694 move.w #$31, d3 */
    {
        uint32_t value = 0x31u;
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x099698 moveq #$0, d4 */
    r->d[4] = 0u;
    set_nz(r, r->d[4], 0x80000000u);
    /* 0x09969A jsr $3a606.l */
    push_long(m, r, 0x996A0u);
    return -1; /* 03A606 pending translation. */
    /* 0x0996A0 beq.b $996ba */
    if ((r->sr & 4u))
        goto loc_0996BA;
    /* 0x0996A2 clr.l $18(a1) */
    wr32(m, (r->a[1] + 0x18u), 0u);
    set_nz(r, 0u, 0x80000000u);
    /* 0x0996A6 clr.l $1c(a1) */
    wr32(m, (r->a[1] + 0x1Cu), 0u);
    set_nz(r, 0u, 0x80000000u);
    /* 0x0996AA clr.l $20(a1) */
    wr32(m, (r->a[1] + 0x20u), 0u);
    set_nz(r, 0u, 0x80000000u);
    /* 0x0996AE move.w #$31, -(a7) */
    {
        uint32_t value = 0x31u;
        r->a[7] -= 2u;
        wr16(m, (r->a[7]), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0996B2 jsr $b562a.l */
    push_long(m, r, 0x996B8u);
    return -1; /* 0B562A pending translation. */
    /* 0x0996B8 addq.l #$2, a7 */
    {
        uint32_t source = 0x2u;
        uint32_t destination = r->a[7];
        uint32_t result = destination + source;
        r->a[7] = result;
    }
loc_0996BA:
    /* 0x0996BA move.b #$1, $45(a3) */
    {
        uint32_t value = 0x1u;
        wr8(m, (r->a[3] + 0x45u), value);
        set_nz(r, value, 0x80u);
    }
    /* 0x0996C0 bra.w $99716 */
    goto loc_099716;
loc_0996C4:
    /* 0x0996C4 tst.w $a(a3) */
    set_nz(r, rd16(m, (r->a[3] + 0xAu)), 0x8000u);
    /* 0x0996C8 bpl.b $996d0 */
    if (!(r->sr & 8u))
        goto loc_0996D0;
    /* 0x0996CA move.w #$1, $a(a3) */
    {
        uint32_t value = 0x1u;
        wr16(m, (r->a[3] + 0xAu), value);
        set_nz(r, value, 0x8000u);
    }
loc_0996D0:
    /* 0x0996D0 move.l (a7)+, d1 */
    {
        uint32_t address_0 = r->a[7];
        r->a[7] += 4u;
        uint32_t value = rd32(m, address_0);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0996D2 move.l (a7)+, d0 */
    {
        uint32_t address_0 = r->a[7];
        r->a[7] += 4u;
        uint32_t value = rd32(m, address_0);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0996D4 moveq #$0, d2 */
    r->d[2] = 0u;
    set_nz(r, r->d[2], 0x80000000u);
    /* 0x0996D6 move.w $1a(a3), d5 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x1Au);
        r->d[5] = set_word(r->d[5], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0996DA lsr.w #$4, d5 */
    {
        uint32_t value = (uint16_t)r->d[5];
        uint32_t result = value >> 4u;
        r->d[5] = set_word(r->d[5], result);
        set_shift_flags(r, result, 0x8000u, (value >> 3u) & 1u, 1);
    }
    /* 0x0996DC addi.w #$10, d5 */
    {
        uint32_t source = 0x10u;
        uint32_t destination = r->d[5];
        uint32_t result = destination + source;
        r->d[5] = set_word(r->d[5], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x0996E0 andi.w #$3ff, d5 */
    {
        uint32_t source = 0x3FFu;
        uint32_t destination = r->d[5];
        uint32_t result = destination & source;
        r->d[5] = set_word(r->d[5], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x0996E4 lsr.w #$5, d5 */
    {
        uint32_t value = (uint16_t)r->d[5];
        uint32_t result = value >> 5u;
        r->d[5] = set_word(r->d[5], result);
        set_shift_flags(r, result, 0x8000u, (value >> 4u) & 1u, 1);
    }
    /* 0x0996E6 lea.l $c3244.l, a0 */
    r->a[0] = 0xC3244u;
    /* 0x0996EC movem.l d0-d2, -(a7) */
    r->a[7] -= 12u;
    wr32(m, r->a[7], r->d[0]);
    wr32(m, r->a[7] + 0x4u, r->d[1]);
    wr32(m, r->a[7] + 0x8u, r->d[2]);
    /* 0x0996F0 move.w $6a(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x6Au);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0996F4 jsr $2b310.l */
    push_long(m, r, 0x996FAu);
    if (Gl_02B310(m, r) < 0)
        return -1;
    /* 0x0996FA movem.l (a7)+, d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 0x4u);
    r->d[2] = rd32(m, r->a[7] + 0x8u);
    r->a[7] = r->a[7] + 12u;
    /* 0x0996FE move.w $6a(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x6Au);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x099702 tst.w $a(a3) */
    set_nz(r, rd16(m, (r->a[3] + 0xAu)), 0x8000u);
    /* 0x099706 bmi.b $99710 */
    if ((r->sr & 8u))
        goto loc_099710;
    /* 0x099708 subq.w #$1, $a(a3) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[3] + 0xAu));
        uint32_t result = destination - source;
        wr16(m, (r->a[3] + 0xAu), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x09970C bmi.b $99710 */
    if ((r->sr & 8u))
        goto loc_099710;
    /* 0x09970E moveq #$2, d3 */
    r->d[3] = 0x2u;
    set_nz(r, r->d[3], 0x80000000u);
loc_099710:
    /* 0x099710 jsr $2db44.l */
    push_long(m, r, 0x99716u);
    if (Gl_02DB44(m, r) < 0)
        return -1;
loc_099716:
    /* 0x099716 move.l $28(a3), d0 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x28u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09971A move.l $2c(a3), d1 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x2Cu);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09971E add.l $6c(a4), d0 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x6Cu);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x099722 add.l $70(a4), d1 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x70u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x099726 move.l d0, -(a7) */
    {
        uint32_t value = r->d[0];
        r->a[7] -= 4u;
        wr32(m, (r->a[7]), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099728 move.l d1, -(a7) */
    {
        uint32_t value = r->d[1];
        r->a[7] -= 4u;
        wr32(m, (r->a[7]), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09972A tst.w $94(a4) */
    set_nz(r, rd16(m, (r->a[4] + 0x94u)), 0x8000u);
    /* 0x09972E bne.w $997e8 */
    if (!(r->sr & 4u))
        goto loc_0997E8;
    /* 0x099732 move.l #$fffffa00, d2 */
    {
        uint32_t value = 0xFFFFFA00u;
        r->d[2] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099738 move.l #$500, d3 */
    {
        uint32_t value = 0x500u;
        r->d[3] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09973E move.l #$fffff800, d4 */
    {
        uint32_t value = 0xFFFFF800u;
        r->d[4] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099744 move.l #$700, d5 */
    {
        uint32_t value = 0x700u;
        r->d[5] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09974A add.l d0, d2 */
    {
        uint32_t source = r->d[0];
        uint32_t destination = r->d[2];
        uint32_t result = destination + source;
        r->d[2] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x09974C add.l d0, d3 */
    {
        uint32_t source = r->d[0];
        uint32_t destination = r->d[3];
        uint32_t result = destination + source;
        r->d[3] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x09974E add.l d1, d4 */
    {
        uint32_t source = r->d[1];
        uint32_t destination = r->d[4];
        uint32_t result = destination + source;
        r->d[4] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x099750 add.l d1, d5 */
    {
        uint32_t source = r->d[1];
        uint32_t destination = r->d[5];
        uint32_t result = destination + source;
        r->d[5] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x099752 jsr $25676.l */
    push_long(m, r, 0x99758u);
    if (sub_025676(m, r) < 0)
        return -1;
    /* 0x099758 move.w d1, d0 */
    {
        uint32_t value = (uint16_t)r->d[1];
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09975A beq.w $997e8 */
    if ((r->sr & 4u))
        goto loc_0997E8;
    /* 0x09975E andi.w #$3fff, d0 */
    {
        uint32_t source = 0x3FFFu;
        uint32_t destination = r->d[0];
        uint32_t result = destination & source;
        r->d[0] = set_word(r->d[0], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x099762 sub.w d0, $4(a3) */
    {
        uint32_t source = (uint16_t)r->d[0];
        uint32_t destination = rd16(m, (r->a[3] + 0x4u));
        uint32_t result = destination - source;
        wr16(m, (r->a[3] + 0x4u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x099766 bpl.w $997dc */
    if (!(r->sr & 8u))
        goto loc_0997DC;
    /* 0x09976A move.l #$1000, d0 */
    {
        uint32_t value = 0x1000u;
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099770 jsr $1f24.l */
    push_long(m, r, 0x99776u);
    if (Gl_001F24(m, r) < 0)
        return -1;
    /* 0x099776 addq.w #$5, -$4732(a5) */
    {
        uint32_t source = 0x5u;
        uint32_t destination = rd16(m, (r->a[5] - 0x4732u));
        uint32_t result = destination + source;
        wr16(m, (r->a[5] - 0x4732u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x09977A move.l (a7)+, d1 */
    {
        uint32_t address_0 = r->a[7];
        r->a[7] += 4u;
        uint32_t value = rd32(m, address_0);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09977C move.l (a7)+, d0 */
    {
        uint32_t address_0 = r->a[7];
        r->a[7] += 4u;
        uint32_t value = rd32(m, address_0);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09977E move.w #$31, d3 */
    {
        uint32_t value = 0x31u;
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x099782 moveq #$0, d4 */
    r->d[4] = 0u;
    set_nz(r, r->d[4], 0x80000000u);
    /* 0x099784 jsr $3a606.l */
    push_long(m, r, 0x9978Au);
    return -1; /* 03A606 pending translation. */
    /* 0x09978A beq.b $997a4 */
    if ((r->sr & 4u))
        goto loc_0997A4;
    /* 0x09978C clr.l $18(a1) */
    wr32(m, (r->a[1] + 0x18u), 0u);
    set_nz(r, 0u, 0x80000000u);
    /* 0x099790 clr.l $1c(a1) */
    wr32(m, (r->a[1] + 0x1Cu), 0u);
    set_nz(r, 0u, 0x80000000u);
    /* 0x099794 clr.l $20(a1) */
    wr32(m, (r->a[1] + 0x20u), 0u);
    set_nz(r, 0u, 0x80000000u);
    /* 0x099798 move.w #$31, -(a7) */
    {
        uint32_t value = 0x31u;
        r->a[7] -= 2u;
        wr16(m, (r->a[7]), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09979C jsr $b562a.l */
    push_long(m, r, 0x997A2u);
    return -1; /* 0B562A pending translation. */
    /* 0x0997A2 addq.l #$2, a7 */
    {
        uint32_t source = 0x2u;
        uint32_t destination = r->a[7];
        uint32_t result = destination + source;
        r->a[7] = result;
    }
loc_0997A4:
    /* 0x0997A4 tst.b $45(a3) */
    set_nz(r, rd8(m, (r->a[3] + 0x45u)), 0x80u);
    /* 0x0997A8 bne.b $997d4 */
    if (!(r->sr & 4u))
        goto loc_0997D4;
    /* 0x0997AA move.l $38(a3), d0 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x38u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0997AE move.l $3c(a3), d1 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x3Cu);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0997B2 add.l $6c(a4), d0 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x6Cu);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0997B6 add.l $70(a4), d1 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x70u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0997BA move.w #$31, d3 */
    {
        uint32_t value = 0x31u;
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0997BE moveq #$0, d4 */
    r->d[4] = 0u;
    set_nz(r, r->d[4], 0x80000000u);
    /* 0x0997C0 jsr $3a606.l */
    push_long(m, r, 0x997C6u);
    return -1; /* 03A606 pending translation. */
    /* 0x0997C6 beq.b $997d4 */
    if ((r->sr & 4u))
        goto loc_0997D4;
    /* 0x0997C8 clr.l $18(a1) */
    wr32(m, (r->a[1] + 0x18u), 0u);
    set_nz(r, 0u, 0x80000000u);
    /* 0x0997CC clr.l $1c(a1) */
    wr32(m, (r->a[1] + 0x1Cu), 0u);
    set_nz(r, 0u, 0x80000000u);
    /* 0x0997D0 clr.l $20(a1) */
    wr32(m, (r->a[1] + 0x20u), 0u);
    set_nz(r, 0u, 0x80000000u);
loc_0997D4:
    /* 0x0997D4 move.w #$ffff, (a3) */
    {
        uint32_t value = 0xFFFFu;
        wr16(m, (r->a[3]), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0997D8 bra.w $9982e */
    goto loc_09982E;
loc_0997DC:
    /* 0x0997DC tst.w $8(a3) */
    set_nz(r, rd16(m, (r->a[3] + 0x8u)), 0x8000u);
    /* 0x0997E0 bpl.b $997e8 */
    if (!(r->sr & 8u))
        goto loc_0997E8;
    /* 0x0997E2 move.w #$1, $8(a3) */
    {
        uint32_t value = 0x1u;
        wr16(m, (r->a[3] + 0x8u), value);
        set_nz(r, value, 0x8000u);
    }
loc_0997E8:
    /* 0x0997E8 move.l (a7)+, d1 */
    {
        uint32_t address_0 = r->a[7];
        r->a[7] += 4u;
        uint32_t value = rd32(m, address_0);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0997EA move.l (a7)+, d0 */
    {
        uint32_t address_0 = r->a[7];
        r->a[7] += 4u;
        uint32_t value = rd32(m, address_0);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0997EC moveq #$0, d2 */
    r->d[2] = 0u;
    set_nz(r, r->d[2], 0x80000000u);
    /* 0x0997EE move.w $18(a3), d5 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x18u);
        r->d[5] = set_word(r->d[5], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0997F2 lsr.w #$4, d5 */
    {
        uint32_t value = (uint16_t)r->d[5];
        uint32_t result = value >> 4u;
        r->d[5] = set_word(r->d[5], result);
        set_shift_flags(r, result, 0x8000u, (value >> 3u) & 1u, 1);
    }
    /* 0x0997F4 addi.w #$10, d5 */
    {
        uint32_t source = 0x10u;
        uint32_t destination = r->d[5];
        uint32_t result = destination + source;
        r->d[5] = set_word(r->d[5], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x0997F8 andi.w #$3ff, d5 */
    {
        uint32_t source = 0x3FFu;
        uint32_t destination = r->d[5];
        uint32_t result = destination & source;
        r->d[5] = set_word(r->d[5], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x0997FC lsr.w #$5, d5 */
    {
        uint32_t value = (uint16_t)r->d[5];
        uint32_t result = value >> 5u;
        r->d[5] = set_word(r->d[5], result);
        set_shift_flags(r, result, 0x8000u, (value >> 4u) & 1u, 1);
    }
    /* 0x0997FE lea.l $c3102.l, a0 */
    r->a[0] = 0xC3102u;
    /* 0x099804 movem.l d0-d2, -(a7) */
    r->a[7] -= 12u;
    wr32(m, r->a[7], r->d[0]);
    wr32(m, r->a[7] + 0x4u, r->d[1]);
    wr32(m, r->a[7] + 0x8u, r->d[2]);
    /* 0x099808 move.w $6a(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x6Au);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09980C jsr $2b28c.l */
    push_long(m, r, 0x99812u);
    if (Gl_02B28C(m, r) < 0)
        return -1;
    /* 0x099812 movem.l (a7)+, d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 0x4u);
    r->d[2] = rd32(m, r->a[7] + 0x8u);
    r->a[7] = r->a[7] + 12u;
    /* 0x099816 move.w $6a(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x6Au);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09981A tst.w $8(a3) */
    set_nz(r, rd16(m, (r->a[3] + 0x8u)), 0x8000u);
    /* 0x09981E bmi.b $99828 */
    if ((r->sr & 8u))
        goto loc_099828;
    /* 0x099820 subq.w #$1, $8(a3) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[3] + 0x8u));
        uint32_t result = destination - source;
        wr16(m, (r->a[3] + 0x8u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x099824 bmi.b $99828 */
    if ((r->sr & 8u))
        goto loc_099828;
    /* 0x099826 moveq #$2, d3 */
    r->d[3] = 0x2u;
    set_nz(r, r->d[3], 0x80000000u);
loc_099828:
    /* 0x099828 jsr $2da84.l */
    push_long(m, r, 0x9982Eu);
    if (Gl_02DA84(m, r) < 0)
        return -1;
loc_09982E:
    /* 0x09982E move.l $30(a3), d0 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x30u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099832 move.l $34(a3), d1 */
    {
        uint32_t value = rd32(m, r->a[3] + 0x34u);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099836 add.l $6c(a4), d0 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x6Cu);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x09983A add.l $70(a4), d1 */
    {
        uint32_t source = rd32(m, r->a[4] + 0x70u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x09983E moveq #$0, d2 */
    r->d[2] = 0u;
    set_nz(r, r->d[2], 0x80000000u);
    /* 0x099840 move.w $18(a3), d5 */
    {
        uint32_t value = rd16(m, r->a[3] + 0x18u);
        r->d[5] = set_word(r->d[5], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x099844 lsr.w #$4, d5 */
    {
        uint32_t value = (uint16_t)r->d[5];
        uint32_t result = value >> 4u;
        r->d[5] = set_word(r->d[5], result);
        set_shift_flags(r, result, 0x8000u, (value >> 3u) & 1u, 1);
    }
    /* 0x099846 addi.w #$10, d5 */
    {
        uint32_t source = 0x10u;
        uint32_t destination = r->d[5];
        uint32_t result = destination + source;
        r->d[5] = set_word(r->d[5], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x09984A andi.w #$3ff, d5 */
    {
        uint32_t source = 0x3FFu;
        uint32_t destination = r->d[5];
        uint32_t result = destination & source;
        r->d[5] = set_word(r->d[5], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x09984E lsr.w #$5, d5 */
    {
        uint32_t value = (uint16_t)r->d[5];
        uint32_t result = value >> 5u;
        r->d[5] = set_word(r->d[5], result);
        set_shift_flags(r, result, 0x8000u, (value >> 4u) & 1u, 1);
    }
    /* 0x099850 lea.l $c3184.l, a0 */
    r->a[0] = 0xC3184u;
    /* 0x099856 movem.l d0-d2, -(a7) */
    r->a[7] -= 12u;
    wr32(m, r->a[7], r->d[0]);
    wr32(m, r->a[7] + 0x4u, r->d[1]);
    wr32(m, r->a[7] + 0x8u, r->d[2]);
    /* 0x09985A move.w $6a(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x6Au);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09985E jsr $2b310.l */
    push_long(m, r, 0x99864u);
    if (Gl_02B310(m, r) < 0)
        return -1;
    /* 0x099864 movem.l (a7)+, d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 0x4u);
    r->d[2] = rd32(m, r->a[7] + 0x8u);
    r->a[7] = r->a[7] + 12u;
    /* 0x099868 move.w $6a(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x6Au);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09986C jsr $2db44.l */
    push_long(m, r, 0x99872u);
    if (Gl_02DB44(m, r) < 0)
        return -1;
    /* 0x099872 rts */
    r->a[7] += 4u;
    return 0;
}
