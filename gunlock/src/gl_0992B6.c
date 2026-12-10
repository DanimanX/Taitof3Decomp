/* ROM 0x0992B6: Update collision and state, then advance the associated effects. */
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

static int sub_0307F4(const f3mem_t *m, f3regs_t *r);
static int sub_09947E(const f3mem_t *m, f3regs_t *r);

/* ROM 0x0307F4: Read the hit masks stored in the object. */
static int sub_0307F4(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0307F4 lea.l $3c(a4), a0 */
    r->a[0] = r->a[4] + 0x3Cu;
    /* 0x0307F8 tail into translated routine */
    return Gl_0307F8(m, r);
}

/* ROM 0x09947E: Advance the attached effect and dispatch its drawing stages. */
static int sub_09947E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x09947E tst.w $64(a4) */
    set_nz(r, rd16(m, (r->a[4] + 0x64u)), 0x8000u);
    /* 0x099482 beq.w $9951c */
    if ((r->sr & 4u))
        goto loc_09951C;
    /* 0x099486 lea.l $c0(a4), a3 */
    r->a[3] = r->a[4] + 0xC0u;
    /* 0x09948A moveq #$0, d7 */
    r->d[7] = 0u;
    set_nz(r, r->d[7], 0x80000000u);
loc_09948C:
    /* 0x09948C move.l $8(a4), d0 */
    {
        uint32_t value = rd32(m, r->a[4] + 0x8u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099490 move.l $c(a4), d1 */
    {
        uint32_t value = rd32(m, r->a[4] + 0xCu);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099494 add.l $8a(a16, d7.w * 8), d0 */
    {
        uint32_t source = rd32(m, 0x99520u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x09949A add.l $88(a16, d7.w * 8), d1 */
    {
        uint32_t source = rd32(m, 0x99524u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0994A0 move.l d0, $6c(a4) */
    {
        uint32_t value = r->d[0];
        wr32(m, (r->a[4] + 0x6Cu), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0994A4 move.l d1, $70(a4) */
    {
        uint32_t value = r->d[1];
        wr32(m, (r->a[4] + 0x70u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0994A8 cmpi.w #$1, (a3) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[3]));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x0994AC bne.b $994b4 */
    if (!(r->sr & 4u))
        goto loc_0994B4;
    /* 0x0994AE jsr $99874(pc) */
    push_long(m, r, 0x994B2u);
    return -1; /* 099874 pending translation. */
    /* 0x0994B2 bra.b $994bc */
    goto loc_0994BC;
loc_0994B4:
    /* 0x0994B4 tst.w (a3) */
    set_nz(r, rd16(m, (r->a[3])), 0x8000u);
    /* 0x0994B6 bne.b $994bc */
    if (!(r->sr & 4u))
        goto loc_0994BC;
    /* 0x0994B8 jsr $99568(pc) */
    push_long(m, r, 0x994BCu);
    return -1; /* 099568 pending translation. */
loc_0994BC:
    /* 0x0994BC lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x0994C0 addq.w #$1, d7 */
    {
        uint32_t source = 0x1u;
        uint32_t destination = r->d[7];
        uint32_t result = destination + source;
        r->d[7] = set_word(r->d[7], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x0994C2 cmpi.w #$4, d7 */
    {
        uint32_t source = 0x4u;
        uint32_t destination = r->d[7];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x0994C6 bne.w $9948c */
    if (!(r->sr & 4u))
        goto loc_09948C;
    /* 0x0994CA lea.l $200(a4), a3 */
    r->a[3] = r->a[4] + 0x200u;
    /* 0x0994CE moveq #$0, d7 */
    r->d[7] = 0u;
    set_nz(r, r->d[7], 0x80000000u);
loc_0994D0:
    /* 0x0994D0 move.l $8(a4), d0 */
    {
        uint32_t value = rd32(m, r->a[4] + 0x8u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0994D4 move.l $c(a4), d1 */
    {
        uint32_t value = rd32(m, r->a[4] + 0xCu);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0994D8 add.l $99520(pc, d7.w), d0 */
    {
        uint32_t source = rd32(m, 0x99520u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u);
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0994DC nop */
    (void)0;
    /* 0x0994DE add.l $99524(pc, d7.w), d1 */
    {
        uint32_t source = rd32(m, 0x99524u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u);
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0994E2 nop */
    (void)0;
    /* 0x0994E4 move.l d0, $6c(a4) */
    {
        uint32_t value = r->d[0];
        wr32(m, (r->a[4] + 0x6Cu), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0994E8 move.l d1, $70(a4) */
    {
        uint32_t value = r->d[1];
        wr32(m, (r->a[4] + 0x70u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0994EC cmpi.b #$1, (a3) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd8(m, (r->a[3]));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x80u, 1, 0);
    }
    /* 0x0994F0 bne.b $994f8 */
    if (!(r->sr & 4u))
        goto loc_0994F8;
    /* 0x0994F2 jsr $99ad6(pc) */
    push_long(m, r, 0x994F6u);
    return -1; /* 099AD6 pending translation. */
    /* 0x0994F6 bra.b $9950e */
    goto loc_09950E;
loc_0994F8:
    /* 0x0994F8 cmpi.b #$2, (a3) */
    {
        uint32_t source = 0x2u;
        uint32_t destination = rd8(m, (r->a[3]));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x80u, 1, 0);
    }
    /* 0x0994FC bne.b $99504 */
    if (!(r->sr & 4u))
        goto loc_099504;
    /* 0x0994FE jsr $99dba(pc) */
    push_long(m, r, 0x99502u);
    return -1; /* 099DBA pending translation. */
    /* 0x099502 bra.b $9950e */
    goto loc_09950E;
loc_099504:
    /* 0x099504 cmpi.b #$3, (a3) */
    {
        uint32_t source = 0x3u;
        uint32_t destination = rd8(m, (r->a[3]));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x80u, 1, 0);
    }
    /* 0x099508 bne.b $9950e */
    if (!(r->sr & 4u))
        goto loc_09950E;
    /* 0x09950A jsr $99f3e(pc) */
    push_long(m, r, 0x9950Eu);
    return -1; /* 099F3E pending translation. */
loc_09950E:
    /* 0x09950E lea.l $40(a3), a3 */
    r->a[3] = r->a[3] + 0x40u;
    /* 0x099512 addq.w #$1, d7 */
    {
        uint32_t source = 0x1u;
        uint32_t destination = r->d[7];
        uint32_t result = destination + source;
        r->d[7] = set_word(r->d[7], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x099514 cmpi.w #$4, d7 */
    {
        uint32_t source = 0x4u;
        uint32_t destination = r->d[7];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x099518 bne.w $994d0 */
    if (!(r->sr & 4u))
        goto loc_0994D0;
loc_09951C:
    /* 0x09951C rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_0992B6(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0992B6 move.w #$2c, d0 */
    {
        uint32_t value = 0x2Cu;
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0992BA cmpi.l #$fffff000, $10(a4) */
    {
        uint32_t source = 0xFFFFF000u;
        uint32_t destination = rd32(m, (r->a[4] + 0x10u));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 0);
    }
    /* 0x0992C2 blt.b $992d6 */
    if ((((r->sr >> 2) ^ r->sr) & 2u) != 0)
        goto loc_0992D6;
    /* 0x0992C4 move.w #$1e, d0 */
    {
        uint32_t value = 0x1Eu;
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0992C8 cmpi.l #$1000, $10(a4) */
    {
        uint32_t source = 0x1000u;
        uint32_t destination = rd32(m, (r->a[4] + 0x10u));
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 1, 0);
    }
    /* 0x0992D0 blt.b $992d6 */
    if ((((r->sr >> 2) ^ r->sr) & 2u) != 0)
        goto loc_0992D6;
    /* 0x0992D2 move.w #$2e, d0 */
    {
        uint32_t value = 0x2Eu;
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
loc_0992D6:
    /* 0x0992D6 move.w d0, $46(a4) */
    {
        uint32_t value = (uint16_t)r->d[0];
        wr16(m, (r->a[4] + 0x46u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0992DA tst.w $94(a4) */
    set_nz(r, rd16(m, (r->a[4] + 0x94u)), 0x8000u);
    /* 0x0992DE bne.w $99380 */
    if (!(r->sr & 4u))
        goto loc_099380;
    /* 0x0992E2 move.l $10(a4), d0 */
    {
        uint32_t value = rd32(m, r->a[4] + 0x10u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0992E6 cmp2.l $99440(pc), d0 */
    {
        uint32_t bounds = 0x99442u;
        int32_t lower = (int32_t)rd32(m, bounds);
        int32_t upper = (int32_t)rd32(m, bounds + 4u);
        int32_t value = (int32_t)r->d[0];
        int outside = lower <= upper ? value < lower || value > upper
                                     : value < lower && value > upper;
        r->sr = (r->sr & ~5u) | (outside ? 1u : 0u) |
                (value == lower || value == upper ? 4u : 0u);
    }
    /* 0x0992EC bcs.b $9934a */
    if ((r->sr & 1u))
        goto loc_09934A;
    /* 0x0992EE move.l $8(a4), d2 */
    {
        uint32_t value = rd32(m, r->a[4] + 0x8u);
        r->d[2] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0992F2 move.l $c(a4), d4 */
    {
        uint32_t value = rd32(m, r->a[4] + 0xCu);
        r->d[4] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0992F6 move.l d2, d3 */
    {
        uint32_t value = r->d[2];
        r->d[3] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0992F8 move.l d4, d5 */
    {
        uint32_t value = r->d[4];
        r->d[5] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0992FA addi.l #$fffff600, d2 */
    {
        uint32_t source = 0xFFFFF600u;
        uint32_t destination = r->d[2];
        uint32_t result = destination + source;
        r->d[2] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x099300 addi.l #$800, d3 */
    {
        uint32_t source = 0x800u;
        uint32_t destination = r->d[3];
        uint32_t result = destination + source;
        r->d[3] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x099306 addi.l #$ffffd700, d4 */
    {
        uint32_t source = 0xFFFFD700u;
        uint32_t destination = r->d[4];
        uint32_t result = destination + source;
        r->d[4] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x09930C addi.l #$600, d5 */
    {
        uint32_t source = 0x600u;
        uint32_t destination = r->d[5];
        uint32_t result = destination + source;
        r->d[5] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x099312 jsr $25676.l */
    push_long(m, r, 0x99318u);
    return -1; /* 025676 pending translation. */
    /* 0x099318 tst.w d1 */
    set_nz(r, r->d[1], 0x8000u);
    /* 0x09931A bne.b $99352 */
    if (!(r->sr & 4u))
        goto loc_099352;
    /* 0x09931C move.l $8(a4), d2 */
    {
        uint32_t value = rd32(m, r->a[4] + 0x8u);
        r->d[2] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099320 move.l $c(a4), d4 */
    {
        uint32_t value = rd32(m, r->a[4] + 0xCu);
        r->d[4] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099324 move.l d2, d3 */
    {
        uint32_t value = r->d[2];
        r->d[3] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099326 move.l d4, d5 */
    {
        uint32_t value = r->d[4];
        r->d[5] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099328 addi.l #$ffffda00, d2 */
    {
        uint32_t source = 0xFFFFDA00u;
        uint32_t destination = r->d[2];
        uint32_t result = destination + source;
        r->d[2] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x09932E addi.l #$2500, d3 */
    {
        uint32_t source = 0x2500u;
        uint32_t destination = r->d[3];
        uint32_t result = destination + source;
        r->d[3] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x099334 addi.l #$fffffa00, d4 */
    {
        uint32_t source = 0xFFFFFA00u;
        uint32_t destination = r->d[4];
        uint32_t result = destination + source;
        r->d[4] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x09933A addi.l #$2500, d5 */
    {
        uint32_t source = 0x2500u;
        uint32_t destination = r->d[5];
        uint32_t result = destination + source;
        r->d[5] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x099340 jsr $25676.l */
    push_long(m, r, 0x99346u);
    return -1; /* 025676 pending translation. */
    /* 0x099346 tst.w d1 */
    set_nz(r, r->d[1], 0x8000u);
    /* 0x099348 bne.b $99352 */
    if (!(r->sr & 4u))
        goto loc_099352;
loc_09934A:
    /* 0x09934A jsr $307f4.l */
    push_long(m, r, 0x99350u);
    if (sub_0307F4(m, r) < 0)
        return -1;
    set_nz(r, r->d[1], 0x8000u);  /* 0x03087C tst.w d1 before return */
    /* 0x099350 beq.b $99380 */
    if ((r->sr & 4u))
        goto loc_099380;
loc_099352:
    /* 0x099352 move.w d1, d0 */
    {
        uint32_t value = (uint16_t)r->d[1];
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x099354 andi.w #$3fff, d0 */
    {
        uint32_t source = 0x3FFFu;
        uint32_t destination = r->d[0];
        uint32_t result = destination & source;
        r->d[0] = set_word(r->d[0], result);
        set_nz(r, result, 0x8000u);
    }
    /* 0x099358 sub.w d0, $36(a4) */
    {
        uint32_t source = (uint16_t)r->d[0];
        uint32_t destination = rd16(m, (r->a[4] + 0x36u));
        uint32_t result = destination - source;
        wr16(m, (r->a[4] + 0x36u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x09935C bpl.w $99374 */
    if (!(r->sr & 8u))
        goto loc_099374;
    /* 0x099360 jsr $9a2e6(pc) */
    push_long(m, r, 0x99364u);
    if (Gl_09A2E6(m, r) < 0)
        return -1;
    /* 0x099364 beq.w $9944a */
    if ((r->sr & 4u))
        goto loc_09944A;
    /* 0x099368 move.w #$10, $36(a4) */
    {
        uint32_t value = 0x10u;
        wr16(m, (r->a[4] + 0x36u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09936E jsr $30880.l */
    push_long(m, r, 0x99374u);
    return -1; /* 030880 pending translation. */
loc_099374:
    /* 0x099374 tst.w $3a(a4) */
    set_nz(r, rd16(m, (r->a[4] + 0x3Au)), 0x8000u);
    /* 0x099378 bpl.b $99380 */
    if (!(r->sr & 8u))
        goto loc_099380;
    /* 0x09937A move.w #$1, $3a(a4) */
    {
        uint32_t value = 0x1u;
        wr16(m, (r->a[4] + 0x3Au), value);
        set_nz(r, value, 0x8000u);
    }
loc_099380:
    /* 0x099380 move.l $8(a4), d0 */
    {
        uint32_t value = rd32(m, r->a[4] + 0x8u);
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099384 move.l $c(a4), d1 */
    {
        uint32_t value = rd32(m, r->a[4] + 0xCu);
        r->d[1] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099388 move.l #$ffffc000, d2 */
    {
        uint32_t value = 0xFFFFC000u;
        r->d[2] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x09938E move.w $46(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x46u);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x099392 move.b #$2b, d4 */
    {
        uint32_t value = 0x2Bu;
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(value);
        set_nz(r, value, 0x80u);
    }
    /* 0x099396 lea.l $c30b4.l, a0 */
    r->a[0] = 0xC30B4u;
    /* 0x09939C jsr $2b97c.l */
    push_long(m, r, 0x993A2u);
    if (Gl_02B97C(m, r) < 0)
        return -1;
    /* 0x0993A2 move.w $46(a4), d3 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x46u);
        r->d[3] = set_word(r->d[3], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0993A6 tst.w $3a(a4) */
    set_nz(r, rd16(m, (r->a[4] + 0x3Au)), 0x8000u);
    /* 0x0993AA bmi.b $993b4 */
    if ((r->sr & 8u))
        goto loc_0993B4;
    /* 0x0993AC subq.w #$1, $3a(a4) */
    {
        uint32_t source = 0x1u;
        uint32_t destination = rd16(m, (r->a[4] + 0x3Au));
        uint32_t result = destination - source;
        wr16(m, (r->a[4] + 0x3Au), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x0993B0 bmi.b $993b4 */
    if ((r->sr & 8u))
        goto loc_0993B4;
    /* 0x0993B2 moveq #$2, d3 */
    r->d[3] = 0x2u;
    set_nz(r, r->d[3], 0x80000000u);
loc_0993B4:
    /* 0x0993B4 tst.w $66(a4) */
    set_nz(r, rd16(m, (r->a[4] + 0x66u)), 0x8000u);
    /* 0x0993B8 beq.b $993dc */
    if ((r->sr & 4u))
        goto loc_0993DC;
    /* 0x0993BA move.l #$a000, d5 */
    {
        uint32_t value = 0xA000u;
        r->d[5] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0993C0 move.l $10(a4), d4 */
    {
        uint32_t value = rd32(m, r->a[4] + 0x10u);
        r->d[4] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x0993C4 asr.l #$8, d4 */
    {
        uint32_t value = (uint32_t)r->d[4];
        uint32_t result = (uint32_t)((int32_t)value >> 8u);
        r->d[4] = result;
        set_shift_flags(r, result, 0x80000000u, (value >> 7u) & 1u, 1);
    }
    /* 0x0993C6 addi.l #$100, d4 */
    {
        uint32_t source = 0x100u;
        uint32_t destination = r->d[4];
        uint32_t result = destination + source;
        r->d[4] = result;
        set_arithmetic_flags(r, destination, source, result, 0x80000000u, 0, 1);
    }
    /* 0x0993CC divs.w d4, d5 */
    {
        uint32_t divisor = (uint16_t)r->d[4];
        if ((uint16_t)divisor == 0u)
            return -1;
        divide_signed_word(r, &r->d[5], divisor);
    }
    /* 0x0993CE move.w #$100, d4 */
    {
        uint32_t value = 0x100u;
        r->d[4] = set_word(r->d[4], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0993D2 sub.w d5, d4 */
    {
        uint32_t source = (uint16_t)r->d[5];
        uint32_t destination = r->d[4];
        uint32_t result = destination - source;
        r->d[4] = set_word(r->d[4], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 1);
    }
    /* 0x0993D4 lea.l $c3304.l, a0 */
    r->a[0] = 0xC3304u;
    /* 0x0993DA bra.b $993e4 */
    goto loc_0993E4;
loc_0993DC:
    /* 0x0993DC lea.l $c30b4.l, a0 */
    r->a[0] = 0xC30B4u;
    /* 0x0993E2 moveq #$0, d4 */
    r->d[4] = 0u;
    set_nz(r, r->d[4], 0x80000000u);
loc_0993E4:
    /* 0x0993E4 movem.l $8(a4), d0-d2 */
    {
        uint32_t base = r->a[4] + 0x8u;
        r->d[0] = rd32(m, base);
        r->d[1] = rd32(m, base + 0x4u);
        r->d[2] = rd32(m, base + 0x8u);
    }
    /* 0x0993EA jsr $29f3a.l */
    push_long(m, r, 0x993F0u);
    if (Gl_029F3A(m, r) < 0)
        return -1;
    /* 0x0993F0 move.w d0, $24(a4) */
    {
        uint32_t value = (uint16_t)r->d[0];
        wr16(m, (r->a[4] + 0x24u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0993F4 move.w d1, $26(a4) */
    {
        uint32_t value = (uint16_t)r->d[1];
        wr16(m, (r->a[4] + 0x26u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0993F8 move.w d4, $44(a4) */
    {
        uint32_t value = (uint16_t)r->d[4];
        wr16(m, (r->a[4] + 0x44u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x0993FC tst.w $66(a4) */
    set_nz(r, rd16(m, (r->a[4] + 0x66u)), 0x8000u);
    /* 0x099400 bne.b $9941a */
    if (!(r->sr & 4u))
        goto loc_09941A;
    /* 0x099402 addi.w #$bc, d0 */
    {
        uint32_t source = 0xBCu;
        uint32_t destination = r->d[0];
        uint32_t result = destination + source;
        r->d[0] = set_word(r->d[0], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x099406 cmpi.w #$178, d0 */
    {
        uint32_t source = 0x178u;
        uint32_t destination = r->d[0];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x09940A bhi.w $99474 */
    if (!(r->sr & 5u))
        goto loc_099474;
    /* 0x09940E addi.w #$f8, d1 */
    {
        uint32_t source = 0xF8u;
        uint32_t destination = r->d[1];
        uint32_t result = destination + source;
        r->d[1] = set_word(r->d[1], result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x099412 cmpi.w #$1f0, d1 */
    {
        uint32_t source = 0x1F0u;
        uint32_t destination = r->d[1];
        uint32_t result = destination - source;
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 1, 0);
    }
    /* 0x099416 bhi.w $99474 */
    if (!(r->sr & 5u))
        goto loc_099474;
loc_09941A:
    /* 0x09941A tst.w $94(a4) */
    set_nz(r, rd16(m, (r->a[4] + 0x94u)), 0x8000u);
    /* 0x09941E bne.b $9943c */
    if (!(r->sr & 4u))
        goto loc_09943C;
    /* 0x099420 tst.w $66(a4) */
    set_nz(r, rd16(m, (r->a[4] + 0x66u)), 0x8000u);
    /* 0x099424 bne.b $9943c */
    if (!(r->sr & 4u))
        goto loc_09943C;
    /* 0x099426 move.w $24(a4), d0 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x24u);
        r->d[0] = set_word(r->d[0], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09942A move.w $26(a4), d1 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x26u);
        r->d[1] = set_word(r->d[1], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09942E move.w #$3, d2 */
    {
        uint32_t value = 0x3u;
        r->d[2] = set_word(r->d[2], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x099432 move.w $44(a4), d4 */
    {
        uint32_t value = rd16(m, r->a[4] + 0x44u);
        r->d[4] = set_word(r->d[4], value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x099436 jsr $3058a.l */
    push_long(m, r, 0x9943Cu);
    if (Gl_03058A(m, r) < 0)
        return -1;
loc_09943C:
    /* 0x09943C jsr $9947e(pc) */
    push_long(m, r, 0x99440u);
    if (sub_09947E(m, r) < 0)
        return -1;
    /* 0x099440 rts */
    r->a[7] += 4u;
    return 0;
loc_09944A:
    /* 0x09944A move.l #$20000, d0 */
    {
        uint32_t value = 0x20000u;
        r->d[0] = value;
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099450 jsr $1f24.l */
    push_long(m, r, 0x99456u);
    if (Gl_001F24(m, r) < 0)
        return -1;
    /* 0x099456 addi.w #$f, -$4732(a5) */
    {
        uint32_t source = 0xFu;
        uint32_t destination = rd16(m, (r->a[5] - 0x4732u));
        uint32_t result = destination + source;
        wr16(m, (r->a[5] - 0x4732u), result);
        set_arithmetic_flags(r, destination, source, result, 0x8000u, 0, 1);
    }
    /* 0x09945C jsr $30880.l */
    push_long(m, r, 0x99462u);
    return -1; /* 030880 pending translation. */
    /* 0x099462 move.w #$1, $94(a4) */
    {
        uint32_t value = 0x1u;
        wr16(m, (r->a[4] + 0x94u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x099468 move.l #$98172, $4(a4) */
    {
        uint32_t value = 0x98172u;
        wr32(m, (r->a[4] + 0x4u), value);
        set_nz(r, value, 0x80000000u);
    }
    /* 0x099470 bra.w $99380 */
    goto loc_099380;
loc_099474:
    /* 0x099474 move.w #$ffff, -$5ce2(a5) */
    {
        uint32_t value = 0xFFFFu;
        wr16(m, (r->a[5] - 0x5CE2u), value);
        set_nz(r, value, 0x8000u);
    }
    /* 0x09947A clr.w (a4) */
    wr16(m, (r->a[4]), 0u);
    set_nz(r, 0u, 0x8000u);
    /* 0x09947C rts */
    r->a[7] += 4u;
    return 0;
}
