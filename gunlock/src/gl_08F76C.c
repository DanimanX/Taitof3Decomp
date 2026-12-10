#include "gl_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t value)
{
    return (reg & 0xFFFFFF00u) | value;
}

static uint32_t divide_signed(uint32_t reg, uint16_t divisor)
{
    int64_t dividend = (int32_t)reg;
    int32_t denominator = (int16_t)divisor;
    if (denominator == 0)
        return reg;
    int64_t quotient = dividend / denominator;
    if (quotient < INT16_MIN || quotient > INT16_MAX)
        return reg;
    return ((uint32_t)(uint16_t)(dividend % denominator) << 16) | (uint16_t)quotient;
}

static int local_03A606(const f3mem_t *m, f3regs_t *r);

static int local_03BBC8(const f3mem_t *m, f3regs_t *r);

static int local_03A3B8(const f3mem_t *m, f3regs_t *r);

static int local_0B562A(const f3mem_t *m, f3regs_t *r);

/* ROM 0x03A606: Allocate and initialize an $80-byte effect slot. */
static int local_03A606(const f3mem_t *m, f3regs_t *r)
{
    /* 0x03A606 move.l d7, -(a7) */
    push_long(m, r, r->d[7]);
    /* 0x03A608 not.b $620d(a5) */
    wr8(m, r->a[5] + 0x620Du, ~rd8(m, r->a[5] + 0x620Du));
    /* 0x03A60C bmi.b $3a62c */
    if ((int8_t)(rd8(m, r->a[5] + 0x620Du)) < 0)
        goto loc_03A62C;
    /* 0x03A60E lea.l $41c608.l, a1 */
    r->a[1] = 0x41C608u;
    /* 0x03A614 move.w #$2f, d7 */
    r->d[7] = set_word(r->d[7], 0x2Fu);
loc_03A618:
    /* 0x03A618 tst.w (a1) */
    /* 0x03A61A beq.b $3a64a */
    if ((uint16_t)(rd16(m, r->a[1])) == 0)
        goto loc_03A64A;
    /* 0x03A61C lea.l $80(a1), a1 */
    r->a[1] = r->a[1] + 0x80u;
    /* 0x03A620 dbra d7, $3a618 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != UINT16_MAX)
        goto loc_03A618;
    /* 0x03A624 move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A626 suba.l a1, a1 */
    r->a[1] = r->a[1] - r->a[1];
    /* 0x03A628 tst.l a1 */
    /* 0x03A62A rts */
    r->a[7] += 4u;
    return 0;
loc_03A62C:
    /* 0x03A62C lea.l $41de08.l, a1 */
    r->a[1] = 0x41DE08u;
    /* 0x03A632 move.w #$2f, d7 */
    r->d[7] = set_word(r->d[7], 0x2Fu);
loc_03A636:
    /* 0x03A636 lea.l -$80(a1), a1 */
    r->a[1] = r->a[1] - 0x80u;
    /* 0x03A63A tst.w (a1) */
    /* 0x03A63C beq.b $3a64a */
    if ((uint16_t)(rd16(m, r->a[1])) == 0)
        goto loc_03A64A;
    /* 0x03A63E dbra d7, $3a636 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != UINT16_MAX)
        goto loc_03A636;
    /* 0x03A642 move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A644 suba.l a1, a1 */
    r->a[1] = r->a[1] - r->a[1];
    /* 0x03A646 tst.l a1 */
    /* 0x03A648 rts */
    r->a[7] += 4u;
    return 0;
loc_03A64A:
    /* 0x03A64A move.w d3, (a1) */
    wr16(m, r->a[1], r->d[3]);
    /* 0x03A64C move.l $ee66(a16, d3.w * 4), $4(a1) */
    wr32(m, r->a[1] + 4u, rd32(m, 0x394B4u + (uint32_t)(int32_t)(int16_t)r->d[3] * 4u));
    /* 0x03A654 movem.l d0-d2, $8(a1) */
    wr32(m, r->a[1] + 8u, r->d[0]);
    wr32(m, r->a[1] + 8u + 4u, r->d[1]);
    wr32(m, r->a[1] + 8u + 8u, r->d[2]);
    /* 0x03A65A move.l d4, $40(a1) */
    wr32(m, r->a[1] + 0x40u, r->d[4]);
    /* 0x03A65E clr.l $3c(a1) */
    wr32(m, r->a[1] + 0x3Cu, 0u);
    /* 0x03A662 clr.w $34(a1) */
    wr16(m, r->a[1] + 0x34u, 0u);
    /* 0x03A666 clr.w $3a(a1) */
    wr16(m, r->a[1] + 0x3Au, 0u);
    /* 0x03A66A move.w #$7ff, $24(a1) */
    wr16(m, r->a[1] + 0x24u, 0x7FFu);
    /* 0x03A670 move.w #$7ff, $26(a1) */
    wr16(m, r->a[1] + 0x26u, 0x7FFu);
    /* 0x03A676 move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A678 tst.l a1 */
    /* 0x03A67A rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x03BBC8: Allocate an effect linked to a specified position. */
static int local_03BBC8(const f3mem_t *m, f3regs_t *r)
{
    /* 0x03BBC8 move.l $46(a4), d4 */
    r->d[4] = rd32(m, r->a[4] + 0x46u);
    /* 0x03BBCC move.w d0, d4 */
    r->d[4] = set_word(r->d[4], r->d[0]);
    /* 0x03BBCE moveq #$b, d3 */
    r->d[3] = 0xBu;
    /* 0x03BBD0 jsr $3a3b8.l */
    push_long(m, r, 0x3BBD6u);
    if (local_03A3B8(m, r) < 0)
        return -1;
    /* 0x03BBD6 beq.b $3bbe0 */
    if ((uint32_t)(r->a[1]) == 0)
        goto loc_03BBE0;
    /* 0x03BBD8 move.l a0, $64(a1) */
    wr32(m, r->a[1] + 0x64u, r->a[0]);
    /* 0x03BBDC move.l a2, $60(a1) */
    wr32(m, r->a[1] + 0x60u, r->a[2]);
loc_03BBE0:
    /* 0x03BBE0 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x03A3B8: Allocate and initialize a $180-byte effect slot. */
static int local_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    /* 0x03A3B8 move.l d7, -(a7) */
    push_long(m, r, r->d[7]);
    /* 0x03A3BA not.b $6209(a5) */
    wr8(m, r->a[5] + 0x6209u, ~rd8(m, r->a[5] + 0x6209u));
    /* 0x03A3BE bmi.b $3a3de */
    if ((int8_t)(rd8(m, r->a[5] + 0x6209u)) < 0)
        goto loc_03A3DE;
    /* 0x03A3C0 lea.l $414208.l, a1 */
    r->a[1] = 0x414208u;
    /* 0x03A3C6 move.w #$2f, d7 */
    r->d[7] = set_word(r->d[7], 0x2Fu);
loc_03A3CA:
    /* 0x03A3CA tst.w (a1) */
    /* 0x03A3CC beq.b $3a3fc */
    if ((uint16_t)(rd16(m, r->a[1])) == 0)
        goto loc_03A3FC;
    /* 0x03A3CE lea.l $180(a1), a1 */
    r->a[1] = r->a[1] + 0x180u;
    /* 0x03A3D2 dbra d7, $3a3ca */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != UINT16_MAX)
        goto loc_03A3CA;
    /* 0x03A3D6 move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A3D8 suba.l a1, a1 */
    r->a[1] = r->a[1] - r->a[1];
    /* 0x03A3DA tst.l a1 */
    /* 0x03A3DC rts */
    r->a[7] += 4u;
    return 0;
loc_03A3DE:
    /* 0x03A3DE lea.l $418a08.l, a1 */
    r->a[1] = 0x418A08u;
    /* 0x03A3E4 move.w #$2f, d7 */
    r->d[7] = set_word(r->d[7], 0x2Fu);
loc_03A3E8:
    /* 0x03A3E8 lea.l -$180(a1), a1 */
    r->a[1] = r->a[1] - 0x180u;
    /* 0x03A3EC tst.w (a1) */
    /* 0x03A3EE beq.b $3a3fc */
    if ((uint16_t)(rd16(m, r->a[1])) == 0)
        goto loc_03A3FC;
    /* 0x03A3F0 dbra d7, $3a3e8 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != UINT16_MAX)
        goto loc_03A3E8;
    /* 0x03A3F4 move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A3F6 suba.l a1, a1 */
    r->a[1] = r->a[1] - r->a[1];
    /* 0x03A3F8 tst.l a1 */
    /* 0x03A3FA rts */
    r->a[7] += 4u;
    return 0;
loc_03A3FC:
    /* 0x03A3FC move.w d3, (a1) */
    wr16(m, r->a[1], r->d[3]);
    /* 0x03A3FE move.l $ec4c(a16, d3.w * 4), $4(a1) */
    wr32(m, r->a[1] + 4u, rd32(m, 0x3904Cu + (uint32_t)(int32_t)(int16_t)r->d[3] * 4u));
    /* 0x03A406 movem.l d0-d2, $8(a1) */
    wr32(m, r->a[1] + 8u, r->d[0]);
    wr32(m, r->a[1] + 8u + 4u, r->d[1]);
    wr32(m, r->a[1] + 8u + 8u, r->d[2]);
    /* 0x03A40C move.l d4, $40(a1) */
    wr32(m, r->a[1] + 0x40u, r->d[4]);
    /* 0x03A410 clr.l $3c(a1) */
    wr32(m, r->a[1] + 0x3Cu, 0u);
    /* 0x03A414 clr.w $34(a1) */
    wr16(m, r->a[1] + 0x34u, 0u);
    /* 0x03A418 clr.w $3a(a1) */
    wr16(m, r->a[1] + 0x3Au, 0u);
    /* 0x03A41C move.w #$7ff, $24(a1) */
    wr16(m, r->a[1] + 0x24u, 0x7FFu);
    /* 0x03A422 move.w #$7ff, $26(a1) */
    wr16(m, r->a[1] + 0x26u, 0x7FFu);
    /* 0x03A428 move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A42A tst.l a1 */
    /* 0x03A42C rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B562A: Gate a sound command and prepare the sound command dispatch. */
static int local_0B562A(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0B562A tst.b -$5d1c(a5) */
    /* 0x0B562E bmi.b $b563e */
    if ((int8_t)(rd8(m, r->a[5] - 0x5D1Cu)) < 0)
        goto loc_0B563E;
    /* 0x0B5630 tst.b -$5d50(a5) */
    /* 0x0B5634 beq.b $b563c */
    if ((uint8_t)(rd8(m, r->a[5] - 0x5D50u)) == 0)
        goto loc_0B563C;
    /* 0x0B5636 tst.b -$5cf7(a5) */
    /* 0x0B563A bne.b $b563e */
    if ((uint8_t)(rd8(m, r->a[5] - 0x5CF7u)) != 0)
        goto loc_0B563E;
loc_0B563C:
    /* 0x0B563C rts */
    r->a[7] += 4u;
    return 0;
loc_0B563E:
    /* 0x0B563E (no capture reaches it yet, not counted): tst.b -$7f5c(a5) */
    /* 0x0B5642 bmi.b $b563c */
    if ((int8_t)(rd8(m, r->a[5] - 0x7F5Cu)) < 0)
        goto loc_0B563C;
    /* 0x0B5644 movem.l d0-d2/a0-a2, -(a7) */
    r->a[7] -= 24u;
    wr32(m, r->a[7], r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 0xCu, r->a[0]);
    wr32(m, r->a[7] + 0x10u, r->a[1]);
    wr32(m, r->a[7] + 0x14u, r->a[2]);
    /* 0x0B5648 tst.b $70a0(a5) */
    /* 0x0B564C bne.b $b5688 */
    if ((uint8_t)(rd8(m, r->a[5] + 0x70A0u)) != 0)
        goto loc_0B5688;
    /* 0x0B564E move.w $1c(a7), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 0x1Cu));
    /* 0x0B5652 bmi.b $b5688 */
    if ((int16_t)(r->d[0]) < 0)
        goto loc_0B5688;
    /* 0x0B5654 move.w $b5eb4.l, d2 */
    r->d[2] = set_word(r->d[2], rd16(m, 0xB5EB4u));
    /* 0x0B565A cmp.w d2, d0 */
    /* 0x0B565C bgt.b $b5688 */
    if ((int16_t)(r->d[0]) > (int16_t)(r->d[2]))
        goto loc_0B5688;
    /* 0x0B565E lea.l $c00000.l, a1 */
    r->a[1] = 0xC00000u;
    /* 0x0B5664 move.w $480(a1), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[1] + 0x480u));
    /* 0x0B5668 lsr.w #$1, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1]) >> 1u);
    /* 0x0B566A movea.l $709c(a5), a0 */
    r->a[0] = rd32(m, r->a[5] + 0x709Cu);
    /* 0x0B566E movea.l (a0, d0.w * 4), a0 */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u);
    /* 0x0B5672 moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x0B5674 move.b (a0)+, d0 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0]));
    r->a[0] += 1u;
    /* 0x0B5676 move.w $b568e(pc, d0.w), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0xB568Eu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u));
    /* 0x0B567A nop */
    /* 0x0B567C nop */
    /* 0x0B567E jsr $b568e(pc, d0.w): indexed sound dispatch not covered. */
    push_long(m, r, 0x0B5682u);
    return -1;
loc_0B5688:
    /* 0x0B5688 movem.l (a7)+,d0-d2/a0-a2 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 0xCu);
    r->a[1] = rd32(m, r->a[7] + 0x10u);
    r->a[2] = rd32(m, r->a[7] + 0x14u);
    r->a[7] += 24u;
    /* 0x0B568C rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x08F76C: Project and draw the boss side assemblies and spawn their break effects. */
int Gl_08F76C(const f3mem_t *m, f3regs_t *r)
{
    /* 0x08F76C move.l (a7)+, $178(a4) */
    uint32_t return_address = rd32(m, r->a[7]);
    r->a[7] += 4u;
    wr32(m, r->a[4] + 0x178u, return_address);
    /* 0x08F770 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x08F774 move.l $b4(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xB4u);
    /* 0x08F778 move.l $b8(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xB8u);
    /* 0x08F77C sub.l -$2968(a5), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x2968u);
    /* 0x08F780 divs.w d2, d0 */
    r->d[0] = divide_signed(r->d[0], r->d[2]);
    /* 0x08F782 divs.w d2, d1 */
    r->d[1] = divide_signed(r->d[1], r->d[2]);
    /* 0x08F784 move.w d0, $1ac(a4) */
    wr16(m, r->a[4] + 0x1ACu, r->d[0]);
    /* 0x08F788 move.w d1, $1ae(a4) */
    wr16(m, r->a[4] + 0x1AEu, r->d[1]);
    /* 0x08F78C move.l $c0(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xC0u);
    /* 0x08F790 move.l $c4(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xC4u);
    /* 0x08F794 sub.l -$2968(a5), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x2968u);
    /* 0x08F798 divs.w d2, d0 */
    r->d[0] = divide_signed(r->d[0], r->d[2]);
    /* 0x08F79A divs.w d2, d1 */
    r->d[1] = divide_signed(r->d[1], r->d[2]);
    /* 0x08F79C move.w d0, $1b0(a4) */
    wr16(m, r->a[4] + 0x1B0u, r->d[0]);
    /* 0x08F7A0 move.w d1, $1b2(a4) */
    wr16(m, r->a[4] + 0x1B2u, r->d[1]);
    /* 0x08F7A4 move.w $20e(a4), d7 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[4] + 0x20Eu));
    /* 0x08F7A8 tst.w $1c4(a4) */
    /* 0x08F7AC bpl.b $8f7b4 */
    if ((int16_t)(rd16(m, r->a[4] + 0x1C4u)) >= 0)
        goto loc_08F7B4;
    /* 0x08F7AE tst.w d7 */
    /* 0x08F7B0 bmi.w $8fae8 */
    if ((int16_t)(r->d[7]) < 0)
        goto loc_08FAE8;
loc_08F7B4:
    /* 0x08F7B4 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x08F7B8 lea.l $c466c.l, a0 */
    r->a[0] = 0xC466Cu;
    /* 0x08F7BE move.l $b4(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xB4u);
    /* 0x08F7C2 move.l $78(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x78u);
    /* 0x08F7C6 sub.l $6c(a4), d2 */
    r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x6Cu);
    /* 0x08F7CA asr.l #$2, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 2u;
    /* 0x08F7CC add.l $6c(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x6Cu);
    /* 0x08F7D0 add.l d2, d0 */
    r->d[0] = r->d[0] + r->d[2];
    /* 0x08F7D2 move.l $b8(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xB8u);
    /* 0x08F7D6 move.l $7c(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x7Cu);
    /* 0x08F7DA sub.l $70(a4), d2 */
    r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x70u);
    /* 0x08F7DE asr.l #$2, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 2u;
    /* 0x08F7E0 add.l $70(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x70u);
    /* 0x08F7E4 add.l d2, d1 */
    r->d[1] = r->d[1] + r->d[2];
    /* 0x08F7E6 move.l $80(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x80u);
    /* 0x08F7EA sub.l $74(a4), d2 */
    r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x74u);
    /* 0x08F7EE asr.l #$2, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 2u;
    /* 0x08F7F0 add.l $74(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x74u);
    /* 0x08F7F4 neg.l d2 */
    r->d[2] = 0u - r->d[2];
    /* 0x08F7F6 add.l $bc(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0xBCu);
    /* 0x08F7FA subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x08F800 cmpi.w #$f, d7 */
    /* 0x08F804 beq.b $8f812 */
    if ((int16_t)(r->d[7]) == (int16_t)(0xFu))
        goto loc_08F812;
    /* 0x08F806 blt.b $8f840 */
    if ((int16_t)(r->d[7]) < (int16_t)(0xFu))
        goto loc_08F840;
    /* 0x08F808 moveq #$1, d5 */
    r->d[5] = 1u;
    /* 0x08F80A jsr $29b76.l */
    push_long(m, r, 0x8F810u);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x08F810 bra.b $8f840 */
    goto loc_08F840;
loc_08F812:
    /* 0x08F812 move.w #$4c, d3 */
    r->d[3] = set_word(r->d[3], 0x4Cu);
    /* 0x08F816 move.l d2, d4 */
    r->d[4] = r->d[2];
    /* 0x08F818 asr.l #$8, d4 */
    r->d[4] = (int32_t)(r->d[4]) >> 8u;
    /* 0x08F81A andi.l #$ffff, d4 */
    r->d[4] = r->d[4] & 0xFFFFu;
    /* 0x08F820 jsr $3a606.l */
    push_long(m, r, 0x8F826u);
    if (local_03A606(m, r) < 0)
        return -1;
    /* 0x08F826 beq.b $8f840 */
    if ((uint32_t)(r->a[1]) == 0)
        goto loc_08F840;
    /* 0x08F828 clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x08F82C clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1Cu, 0u);
    /* 0x08F830 clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x08F834 move.w #$32, -(a7) */
    push_word(m, r, 0x32u);
    /* 0x08F838 jsr $b562a.l */
    push_long(m, r, 0x8F83Eu);
    if (local_0B562A(m, r) < 0)
        return -1;
    /* 0x08F83E addq.l #$2, a7 */
    r->a[7] = r->a[7] + 2u;
loc_08F840:
    /* 0x08F840 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x08F844 lea.l $c466c.l, a0 */
    r->a[0] = 0xC466Cu;
    /* 0x08F84A move.l $b4(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xB4u);
    /* 0x08F84E add.l $6c(a4), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x6Cu);
    /* 0x08F852 move.l $b8(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xB8u);
    /* 0x08F856 add.l $70(a4), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[4] + 0x70u);
    /* 0x08F85A move.l $bc(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0xBCu);
    /* 0x08F85E sub.l $74(a4), d2 */
    r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x74u);
    /* 0x08F862 subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x08F868 cmpi.w #$d, d7 */
    /* 0x08F86C beq.b $8f87a */
    if ((int16_t)(r->d[7]) == (int16_t)(0xDu))
        goto loc_08F87A;
    /* 0x08F86E blt.b $8f8a8 */
    if ((int16_t)(r->d[7]) < (int16_t)(0xDu))
        goto loc_08F8A8;
    /* 0x08F870 moveq #$1, d5 */
    r->d[5] = 1u;
    /* 0x08F872 jsr $29b76.l */
    push_long(m, r, 0x8F878u);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x08F878 bra.b $8f8a8 */
    goto loc_08F8A8;
loc_08F87A:
    /* 0x08F87A move.w #$4c, d3 */
    r->d[3] = set_word(r->d[3], 0x4Cu);
    /* 0x08F87E move.l d2, d4 */
    r->d[4] = r->d[2];
    /* 0x08F880 asr.l #$8, d4 */
    r->d[4] = (int32_t)(r->d[4]) >> 8u;
    /* 0x08F882 andi.l #$ffff, d4 */
    r->d[4] = r->d[4] & 0xFFFFu;
    /* 0x08F888 jsr $3a606.l */
    push_long(m, r, 0x8F88Eu);
    if (local_03A606(m, r) < 0)
        return -1;
    /* 0x08F88E beq.b $8f8a8 */
    if ((uint32_t)(r->a[1]) == 0)
        goto loc_08F8A8;
    /* 0x08F890 clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x08F894 clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1Cu, 0u);
    /* 0x08F898 clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x08F89C move.w #$32, -(a7) */
    push_word(m, r, 0x32u);
    /* 0x08F8A0 jsr $b562a.l */
    push_long(m, r, 0x8F8A6u);
    if (local_0B562A(m, r) < 0)
        return -1;
    /* 0x08F8A6 addq.l #$2, a7 */
    r->a[7] = r->a[7] + 2u;
loc_08F8A8:
    /* 0x08F8A8 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x08F8AC lea.l $c466c.l, a0 */
    r->a[0] = 0xC466Cu;
    /* 0x08F8B2 move.l $b4(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xB4u);
    /* 0x08F8B6 move.l $6c(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x6Cu);
    /* 0x08F8BA subi.l #$ffffe200, d2 */
    r->d[2] = r->d[2] - 0xFFFFE200u;
    /* 0x08F8C0 move.l d2, d5 */
    r->d[5] = r->d[2];
    /* 0x08F8C2 asr.l #$2, d5 */
    r->d[5] = (int32_t)(r->d[5]) >> 2u;
    /* 0x08F8C4 sub.l d5, d2 */
    r->d[2] = r->d[2] - r->d[5];
    /* 0x08F8C6 addi.l #$ffffe200, d2 */
    r->d[2] = r->d[2] + 0xFFFFE200u;
    /* 0x08F8CC add.l d2, d0 */
    r->d[0] = r->d[0] + r->d[2];
    /* 0x08F8CE move.l $b8(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xB8u);
    /* 0x08F8D2 move.l $70(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x70u);
    /* 0x08F8D6 subi.l #$2800, d2 */
    r->d[2] = r->d[2] - 0x2800u;
    /* 0x08F8DC move.l d2, d5 */
    r->d[5] = r->d[2];
    /* 0x08F8DE asr.l #$2, d5 */
    r->d[5] = (int32_t)(r->d[5]) >> 2u;
    /* 0x08F8E0 sub.l d5, d2 */
    r->d[2] = r->d[2] - r->d[5];
    /* 0x08F8E2 addi.l #$2800, d2 */
    r->d[2] = r->d[2] + 0x2800u;
    /* 0x08F8E8 add.l d2, d1 */
    r->d[1] = r->d[1] + r->d[2];
    /* 0x08F8EA move.l $74(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x74u);
    /* 0x08F8EE move.l d2, d5 */
    r->d[5] = r->d[2];
    /* 0x08F8F0 asr.l #$2, d5 */
    r->d[5] = (int32_t)(r->d[5]) >> 2u;
    /* 0x08F8F2 sub.l d5, d2 */
    r->d[2] = r->d[2] - r->d[5];
    /* 0x08F8F4 neg.l d2 */
    r->d[2] = 0u - r->d[2];
    /* 0x08F8F6 add.l $bc(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0xBCu);
    /* 0x08F8FA subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x08F900 cmpi.w #$b, d7 */
    /* 0x08F904 beq.b $8f912 */
    if ((int16_t)(r->d[7]) == (int16_t)(0xBu))
        goto loc_08F912;
    /* 0x08F906 blt.b $8f940 */
    if ((int16_t)(r->d[7]) < (int16_t)(0xBu))
        goto loc_08F940;
    /* 0x08F908 moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x08F90A jsr $29b76.l */
    push_long(m, r, 0x8F910u);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x08F910 bra.b $8f940 */
    goto loc_08F940;
loc_08F912:
    /* 0x08F912 move.w #$4c, d3 */
    r->d[3] = set_word(r->d[3], 0x4Cu);
    /* 0x08F916 move.l d2, d4 */
    r->d[4] = r->d[2];
    /* 0x08F918 asr.l #$8, d4 */
    r->d[4] = (int32_t)(r->d[4]) >> 8u;
    /* 0x08F91A andi.l #$ffff, d4 */
    r->d[4] = r->d[4] & 0xFFFFu;
    /* 0x08F920 jsr $3a606.l */
    push_long(m, r, 0x8F926u);
    if (local_03A606(m, r) < 0)
        return -1;
    /* 0x08F926 beq.b $8f940 */
    if ((uint32_t)(r->a[1]) == 0)
        goto loc_08F940;
    /* 0x08F928 clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x08F92C clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1Cu, 0u);
    /* 0x08F930 clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x08F934 move.w #$32, -(a7) */
    push_word(m, r, 0x32u);
    /* 0x08F938 jsr $b562a.l */
    push_long(m, r, 0x8F93Eu);
    if (local_0B562A(m, r) < 0)
        return -1;
    /* 0x08F93E addq.l #$2, a7 */
    r->a[7] = r->a[7] + 2u;
loc_08F940:
    /* 0x08F940 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x08F944 lea.l $c466c.l, a0 */
    r->a[0] = 0xC466Cu;
    /* 0x08F94A move.l $b4(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xB4u);
    /* 0x08F94E move.l $6c(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x6Cu);
    /* 0x08F952 subi.l #$ffffe200, d2 */
    r->d[2] = r->d[2] - 0xFFFFE200u;
    /* 0x08F958 asr.l #$1, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 1u;
    /* 0x08F95A addi.l #$ffffe200, d2 */
    r->d[2] = r->d[2] + 0xFFFFE200u;
    /* 0x08F960 add.l d2, d0 */
    r->d[0] = r->d[0] + r->d[2];
    /* 0x08F962 move.l $b8(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xB8u);
    /* 0x08F966 move.l $70(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x70u);
    /* 0x08F96A subi.l #$2800, d2 */
    r->d[2] = r->d[2] - 0x2800u;
    /* 0x08F970 asr.l #$1, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 1u;
    /* 0x08F972 addi.l #$2800, d2 */
    r->d[2] = r->d[2] + 0x2800u;
    /* 0x08F978 add.l d2, d1 */
    r->d[1] = r->d[1] + r->d[2];
    /* 0x08F97A move.l $74(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x74u);
    /* 0x08F97E asr.l #$1, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 1u;
    /* 0x08F980 neg.l d2 */
    r->d[2] = 0u - r->d[2];
    /* 0x08F982 add.l $bc(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0xBCu);
    /* 0x08F986 subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x08F98C cmpi.w #$8, d7 */
    /* 0x08F990 beq.b $8f99e */
    if ((int16_t)(r->d[7]) == (int16_t)(8u))
        goto loc_08F99E;
    /* 0x08F992 blt.b $8f9cc */
    if ((int16_t)(r->d[7]) < (int16_t)(8u))
        goto loc_08F9CC;
    /* 0x08F994 moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x08F996 jsr $29b76.l */
    push_long(m, r, 0x8F99Cu);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x08F99C bra.b $8f9cc */
    goto loc_08F9CC;
loc_08F99E:
    /* 0x08F99E move.w #$4c, d3 */
    r->d[3] = set_word(r->d[3], 0x4Cu);
    /* 0x08F9A2 move.l d2, d4 */
    r->d[4] = r->d[2];
    /* 0x08F9A4 asr.l #$8, d4 */
    r->d[4] = (int32_t)(r->d[4]) >> 8u;
    /* 0x08F9A6 andi.l #$ffff, d4 */
    r->d[4] = r->d[4] & 0xFFFFu;
    /* 0x08F9AC jsr $3a606.l */
    push_long(m, r, 0x8F9B2u);
    if (local_03A606(m, r) < 0)
        return -1;
    /* 0x08F9B2 beq.b $8f9cc */
    if ((uint32_t)(r->a[1]) == 0)
        goto loc_08F9CC;
    /* 0x08F9B4 clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x08F9B8 clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1Cu, 0u);
    /* 0x08F9BC clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x08F9C0 move.w #$32, -(a7) */
    push_word(m, r, 0x32u);
    /* 0x08F9C4 jsr $b562a.l */
    push_long(m, r, 0x8F9CAu);
    if (local_0B562A(m, r) < 0)
        return -1;
    /* 0x08F9CA addq.l #$2, a7 */
    r->a[7] = r->a[7] + 2u;
loc_08F9CC:
    /* 0x08F9CC movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x08F9D0 lea.l $c466c.l, a0 */
    r->a[0] = 0xC466Cu;
    /* 0x08F9D6 move.l $b4(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xB4u);
    /* 0x08F9DA move.l $6c(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x6Cu);
    /* 0x08F9DE subi.l #$ffffe200, d2 */
    r->d[2] = r->d[2] - 0xFFFFE200u;
    /* 0x08F9E4 asr.l #$2, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 2u;
    /* 0x08F9E6 addi.l #$ffffe200, d2 */
    r->d[2] = r->d[2] + 0xFFFFE200u;
    /* 0x08F9EC add.l d2, d0 */
    r->d[0] = r->d[0] + r->d[2];
    /* 0x08F9EE move.l $b8(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xB8u);
    /* 0x08F9F2 move.l $70(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x70u);
    /* 0x08F9F6 subi.l #$2800, d2 */
    r->d[2] = r->d[2] - 0x2800u;
    /* 0x08F9FC asr.l #$2, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 2u;
    /* 0x08F9FE addi.l #$2800, d2 */
    r->d[2] = r->d[2] + 0x2800u;
    /* 0x08FA04 add.l d2, d1 */
    r->d[1] = r->d[1] + r->d[2];
    /* 0x08FA06 move.l $74(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x74u);
    /* 0x08FA0A asr.l #$2, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 2u;
    /* 0x08FA0C neg.l d2 */
    r->d[2] = 0u - r->d[2];
    /* 0x08FA0E add.l $bc(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0xBCu);
    /* 0x08FA12 subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x08FA18 cmpi.w #$6, d7 */
    /* 0x08FA1C beq.b $8fa2a */
    if ((int16_t)(r->d[7]) == (int16_t)(6u))
        goto loc_08FA2A;
    /* 0x08FA1E blt.b $8fa58 */
    if ((int16_t)(r->d[7]) < (int16_t)(6u))
        goto loc_08FA58;
    /* 0x08FA20 moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x08FA22 jsr $29b76.l */
    push_long(m, r, 0x8FA28u);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x08FA28 bra.b $8fa58 */
    goto loc_08FA58;
loc_08FA2A:
    /* 0x08FA2A move.w #$4c, d3 */
    r->d[3] = set_word(r->d[3], 0x4Cu);
    /* 0x08FA2E move.l d2, d4 */
    r->d[4] = r->d[2];
    /* 0x08FA30 asr.l #$8, d4 */
    r->d[4] = (int32_t)(r->d[4]) >> 8u;
    /* 0x08FA32 andi.l #$ffff, d4 */
    r->d[4] = r->d[4] & 0xFFFFu;
    /* 0x08FA38 jsr $3a606.l */
    push_long(m, r, 0x8FA3Eu);
    if (local_03A606(m, r) < 0)
        return -1;
    /* 0x08FA3E beq.b $8fa58 */
    if ((uint32_t)(r->a[1]) == 0)
        goto loc_08FA58;
    /* 0x08FA40 clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x08FA44 clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1Cu, 0u);
    /* 0x08FA48 clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x08FA4C move.w #$32, -(a7) */
    push_word(m, r, 0x32u);
    /* 0x08FA50 jsr $b562a.l */
    push_long(m, r, 0x8FA56u);
    if (local_0B562A(m, r) < 0)
        return -1;
    /* 0x08FA56 addq.l #$2, a7 */
    r->a[7] = r->a[7] + 2u;
loc_08FA58:
    /* 0x08FA58 cmpi.w #$4, d7 */
    /* 0x08FA5C beq.b $8faa2 */
    if ((int16_t)(r->d[7]) == (int16_t)(4u))
        goto loc_08FAA2;
    /* 0x08FA5E blt.w $8fae8 */
    if ((int16_t)(r->d[7]) < (int16_t)(4u))
        goto loc_08FAE8;
    /* 0x08FA62 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x08FA66 move.w $1ac(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x1ACu));
    /* 0x08FA6A move.w $1ae(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x1AEu));
    /* 0x08FA6E move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x08FA72 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x08FA74 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x08FA76 sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - r->d[6]);
    /* 0x08FA78 move.w #$20, d6 */
    r->d[6] = set_word(r->d[6], 0x20u);
    /* 0x08FA7C muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x08FA7E asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x08FA80 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + r->d[6]);
    /* 0x08FA82 lea.l $2ee74.l, a0 */
    r->a[0] = 0x2EE74u;
    /* 0x08FA88 move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x08FA8C move.b (a0, d4.w), d4 */
    r->d[4] = set_byte(r->d[4], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[4]));
    /* 0x08FA90 subq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] - 1u);
    /* 0x08FA92 moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x08FA94 lea.l $c466c.l, a0 */
    r->a[0] = 0xC466Cu;
    /* 0x08FA9A jsr $2edcc.l */
    push_long(m, r, 0x8FAA0u);
    if (Gl_02EDCC(m, r) < 0)
        return -1;
    /* 0x08FAA0 bra.b $8fae8 */
    goto loc_08FAE8;
loc_08FAA2:
    /* 0x08FAA2 movem.l $b4(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 0xB4u);
    r->d[1] = rd32(m, r->a[4] + 0xB4u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0xB4u + 8u);
    /* 0x08FAA8 subi.l #$1e00, d0 */
    r->d[0] = r->d[0] - 0x1E00u;
    /* 0x08FAAE addi.l #$2800, d1 */
    r->d[1] = r->d[1] + 0x2800u;
    /* 0x08FAB4 subi.l #$200, d2 */
    r->d[2] = r->d[2] - 0x200u;
    /* 0x08FABA move.w #$4c, d3 */
    r->d[3] = set_word(r->d[3], 0x4Cu);
    /* 0x08FABE move.l d2, d4 */
    r->d[4] = r->d[2];
    /* 0x08FAC0 asr.l #$8, d4 */
    r->d[4] = (int32_t)(r->d[4]) >> 8u;
    /* 0x08FAC2 andi.l #$ffff, d4 */
    r->d[4] = r->d[4] & 0xFFFFu;
    /* 0x08FAC8 jsr $3a606.l */
    push_long(m, r, 0x8FACEu);
    if (local_03A606(m, r) < 0)
        return -1;
    /* 0x08FACE beq.b $8fae8 */
    if ((uint32_t)(r->a[1]) == 0)
        goto loc_08FAE8;
    /* 0x08FAD0 clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x08FAD4 clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1Cu, 0u);
    /* 0x08FAD8 clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x08FADC move.w #$32, -(a7) */
    push_word(m, r, 0x32u);
    /* 0x08FAE0 jsr $b562a.l */
    push_long(m, r, 0x8FAE6u);
    if (local_0B562A(m, r) < 0)
        return -1;
    /* 0x08FAE6 addq.l #$2, a7 */
    r->a[7] = r->a[7] + 2u;
loc_08FAE8:
    /* 0x08FAE8 move.w $210(a4), d7 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[4] + 0x210u));
    /* 0x08FAEC tst.w $1c6(a4) */
    /* 0x08FAF0 bpl.b $8faf8 */
    if ((int16_t)(rd16(m, r->a[4] + 0x1C6u)) >= 0)
        goto loc_08FAF8;
    /* 0x08FAF2 tst.w d7 */
    /* 0x08FAF4 bmi.w $8fe2c */
    if ((int16_t)(r->d[7]) < 0)
        goto loc_08FE2C;
loc_08FAF8:
    /* 0x08FAF8 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x08FAFC lea.l $c466c.l, a0 */
    r->a[0] = 0xC466Cu;
    /* 0x08FB02 move.l $c0(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xC0u);
    /* 0x08FB06 move.l $78(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x78u);
    /* 0x08FB0A sub.l $6c(a4), d2 */
    r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x6Cu);
    /* 0x08FB0E asr.l #$2, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 2u;
    /* 0x08FB10 add.l $6c(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x6Cu);
    /* 0x08FB14 sub.l d2, d0 */
    r->d[0] = r->d[0] - r->d[2];
    /* 0x08FB16 move.l $c4(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xC4u);
    /* 0x08FB1A move.l $7c(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x7Cu);
    /* 0x08FB1E sub.l $70(a4), d2 */
    r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x70u);
    /* 0x08FB22 asr.l #$2, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 2u;
    /* 0x08FB24 add.l $70(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x70u);
    /* 0x08FB28 add.l d2, d1 */
    r->d[1] = r->d[1] + r->d[2];
    /* 0x08FB2A move.l $80(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x80u);
    /* 0x08FB2E sub.l $74(a4), d2 */
    r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x74u);
    /* 0x08FB32 asr.l #$2, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 2u;
    /* 0x08FB34 add.l $74(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x74u);
    /* 0x08FB38 neg.l d2 */
    r->d[2] = 0u - r->d[2];
    /* 0x08FB3A add.l $c8(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0xC8u);
    /* 0x08FB3E subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x08FB44 cmpi.w #$f, d7 */
    /* 0x08FB48 beq.b $8fb56 */
    if ((int16_t)(r->d[7]) == (int16_t)(0xFu))
        goto loc_08FB56;
    /* 0x08FB4A blt.b $8fb84 */
    if ((int16_t)(r->d[7]) < (int16_t)(0xFu))
        goto loc_08FB84;
    /* 0x08FB4C moveq #$1, d5 */
    r->d[5] = 1u;
    /* 0x08FB4E jsr $29b76.l */
    push_long(m, r, 0x8FB54u);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x08FB54 bra.b $8fb84 */
    goto loc_08FB84;
loc_08FB56:
    /* 0x08FB56 move.w #$4c, d3 */
    r->d[3] = set_word(r->d[3], 0x4Cu);
    /* 0x08FB5A move.l d2, d4 */
    r->d[4] = r->d[2];
    /* 0x08FB5C asr.l #$8, d4 */
    r->d[4] = (int32_t)(r->d[4]) >> 8u;
    /* 0x08FB5E andi.l #$ffff, d4 */
    r->d[4] = r->d[4] & 0xFFFFu;
    /* 0x08FB64 jsr $3a606.l */
    push_long(m, r, 0x8FB6Au);
    if (local_03A606(m, r) < 0)
        return -1;
    /* 0x08FB6A beq.b $8fb84 */
    if ((uint32_t)(r->a[1]) == 0)
        goto loc_08FB84;
    /* 0x08FB6C clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x08FB70 clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1Cu, 0u);
    /* 0x08FB74 clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x08FB78 move.w #$32, -(a7) */
    push_word(m, r, 0x32u);
    /* 0x08FB7C jsr $b562a.l */
    push_long(m, r, 0x8FB82u);
    if (local_0B562A(m, r) < 0)
        return -1;
    /* 0x08FB82 addq.l #$2, a7 */
    r->a[7] = r->a[7] + 2u;
loc_08FB84:
    /* 0x08FB84 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x08FB88 lea.l $c466c.l, a0 */
    r->a[0] = 0xC466Cu;
    /* 0x08FB8E move.l $c0(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xC0u);
    /* 0x08FB92 sub.l $6c(a4), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x6Cu);
    /* 0x08FB96 move.l $c4(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xC4u);
    /* 0x08FB9A add.l $70(a4), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[4] + 0x70u);
    /* 0x08FB9E move.l $c8(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0xC8u);
    /* 0x08FBA2 sub.l $74(a4), d2 */
    r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x74u);
    /* 0x08FBA6 subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x08FBAC cmpi.w #$d, d7 */
    /* 0x08FBB0 beq.b $8fbbe */
    if ((int16_t)(r->d[7]) == (int16_t)(0xDu))
        goto loc_08FBBE;
    /* 0x08FBB2 blt.b $8fbec */
    if ((int16_t)(r->d[7]) < (int16_t)(0xDu))
        goto loc_08FBEC;
    /* 0x08FBB4 moveq #$1, d5 */
    r->d[5] = 1u;
    /* 0x08FBB6 jsr $29b76.l */
    push_long(m, r, 0x8FBBCu);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x08FBBC bra.b $8fbec */
    goto loc_08FBEC;
loc_08FBBE:
    /* 0x08FBBE move.w #$4c, d3 */
    r->d[3] = set_word(r->d[3], 0x4Cu);
    /* 0x08FBC2 move.l d2, d4 */
    r->d[4] = r->d[2];
    /* 0x08FBC4 asr.l #$8, d4 */
    r->d[4] = (int32_t)(r->d[4]) >> 8u;
    /* 0x08FBC6 andi.l #$ffff, d4 */
    r->d[4] = r->d[4] & 0xFFFFu;
    /* 0x08FBCC jsr $3a606.l */
    push_long(m, r, 0x8FBD2u);
    if (local_03A606(m, r) < 0)
        return -1;
    /* 0x08FBD2 beq.b $8fbec */
    if ((uint32_t)(r->a[1]) == 0)
        goto loc_08FBEC;
    /* 0x08FBD4 clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x08FBD8 clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1Cu, 0u);
    /* 0x08FBDC clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x08FBE0 move.w #$32, -(a7) */
    push_word(m, r, 0x32u);
    /* 0x08FBE4 jsr $b562a.l */
    push_long(m, r, 0x8FBEAu);
    if (local_0B562A(m, r) < 0)
        return -1;
    /* 0x08FBEA addq.l #$2, a7 */
    r->a[7] = r->a[7] + 2u;
loc_08FBEC:
    /* 0x08FBEC movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x08FBF0 lea.l $c466c.l, a0 */
    r->a[0] = 0xC466Cu;
    /* 0x08FBF6 move.l $c0(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xC0u);
    /* 0x08FBFA move.l $6c(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x6Cu);
    /* 0x08FBFE subi.l #$ffffe200, d2 */
    r->d[2] = r->d[2] - 0xFFFFE200u;
    /* 0x08FC04 move.l d2, d5 */
    r->d[5] = r->d[2];
    /* 0x08FC06 asr.l #$2, d5 */
    r->d[5] = (int32_t)(r->d[5]) >> 2u;
    /* 0x08FC08 sub.l d5, d2 */
    r->d[2] = r->d[2] - r->d[5];
    /* 0x08FC0A addi.l #$ffffe200, d2 */
    r->d[2] = r->d[2] + 0xFFFFE200u;
    /* 0x08FC10 sub.l d2, d0 */
    r->d[0] = r->d[0] - r->d[2];
    /* 0x08FC12 move.l $c4(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xC4u);
    /* 0x08FC16 move.l $70(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x70u);
    /* 0x08FC1A subi.l #$2800, d2 */
    r->d[2] = r->d[2] - 0x2800u;
    /* 0x08FC20 move.l d2, d5 */
    r->d[5] = r->d[2];
    /* 0x08FC22 asr.l #$2, d5 */
    r->d[5] = (int32_t)(r->d[5]) >> 2u;
    /* 0x08FC24 sub.l d5, d2 */
    r->d[2] = r->d[2] - r->d[5];
    /* 0x08FC26 addi.l #$2800, d2 */
    r->d[2] = r->d[2] + 0x2800u;
    /* 0x08FC2C add.l d2, d1 */
    r->d[1] = r->d[1] + r->d[2];
    /* 0x08FC2E move.l $74(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x74u);
    /* 0x08FC32 move.l d2, d5 */
    r->d[5] = r->d[2];
    /* 0x08FC34 asr.l #$2, d5 */
    r->d[5] = (int32_t)(r->d[5]) >> 2u;
    /* 0x08FC36 sub.l d5, d2 */
    r->d[2] = r->d[2] - r->d[5];
    /* 0x08FC38 neg.l d2 */
    r->d[2] = 0u - r->d[2];
    /* 0x08FC3A add.l $c8(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0xC8u);
    /* 0x08FC3E subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x08FC44 cmpi.w #$b, d7 */
    /* 0x08FC48 beq.b $8fc56 */
    if ((int16_t)(r->d[7]) == (int16_t)(0xBu))
        goto loc_08FC56;
    /* 0x08FC4A blt.b $8fc84 */
    if ((int16_t)(r->d[7]) < (int16_t)(0xBu))
        goto loc_08FC84;
    /* 0x08FC4C moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x08FC4E jsr $29b76.l */
    push_long(m, r, 0x8FC54u);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x08FC54 bra.b $8fc84 */
    goto loc_08FC84;
loc_08FC56:
    /* 0x08FC56 move.w #$4c, d3 */
    r->d[3] = set_word(r->d[3], 0x4Cu);
    /* 0x08FC5A move.l d2, d4 */
    r->d[4] = r->d[2];
    /* 0x08FC5C asr.l #$8, d4 */
    r->d[4] = (int32_t)(r->d[4]) >> 8u;
    /* 0x08FC5E andi.l #$ffff, d4 */
    r->d[4] = r->d[4] & 0xFFFFu;
    /* 0x08FC64 jsr $3a606.l */
    push_long(m, r, 0x8FC6Au);
    if (local_03A606(m, r) < 0)
        return -1;
    /* 0x08FC6A beq.b $8fc84 */
    if ((uint32_t)(r->a[1]) == 0)
        goto loc_08FC84;
    /* 0x08FC6C clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x08FC70 clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1Cu, 0u);
    /* 0x08FC74 clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x08FC78 move.w #$32, -(a7) */
    push_word(m, r, 0x32u);
    /* 0x08FC7C jsr $b562a.l */
    push_long(m, r, 0x8FC82u);
    if (local_0B562A(m, r) < 0)
        return -1;
    /* 0x08FC82 addq.l #$2, a7 */
    r->a[7] = r->a[7] + 2u;
loc_08FC84:
    /* 0x08FC84 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x08FC88 lea.l $c466c.l, a0 */
    r->a[0] = 0xC466Cu;
    /* 0x08FC8E move.l $c0(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xC0u);
    /* 0x08FC92 move.l $6c(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x6Cu);
    /* 0x08FC96 subi.l #$ffffe200, d2 */
    r->d[2] = r->d[2] - 0xFFFFE200u;
    /* 0x08FC9C asr.l #$1, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 1u;
    /* 0x08FC9E addi.l #$ffffe200, d2 */
    r->d[2] = r->d[2] + 0xFFFFE200u;
    /* 0x08FCA4 sub.l d2, d0 */
    r->d[0] = r->d[0] - r->d[2];
    /* 0x08FCA6 move.l $c4(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xC4u);
    /* 0x08FCAA move.l $70(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x70u);
    /* 0x08FCAE subi.l #$2800, d2 */
    r->d[2] = r->d[2] - 0x2800u;
    /* 0x08FCB4 asr.l #$1, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 1u;
    /* 0x08FCB6 addi.l #$2800, d2 */
    r->d[2] = r->d[2] + 0x2800u;
    /* 0x08FCBC add.l d2, d1 */
    r->d[1] = r->d[1] + r->d[2];
    /* 0x08FCBE move.l $74(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x74u);
    /* 0x08FCC2 asr.l #$1, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 1u;
    /* 0x08FCC4 neg.l d2 */
    r->d[2] = 0u - r->d[2];
    /* 0x08FCC6 add.l $c8(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0xC8u);
    /* 0x08FCCA subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x08FCD0 cmpi.w #$8, d7 */
    /* 0x08FCD4 beq.b $8fce2 */
    if ((int16_t)(r->d[7]) == (int16_t)(8u))
        goto loc_08FCE2;
    /* 0x08FCD6 blt.b $8fd10 */
    if ((int16_t)(r->d[7]) < (int16_t)(8u))
        goto loc_08FD10;
    /* 0x08FCD8 moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x08FCDA jsr $29b76.l */
    push_long(m, r, 0x8FCE0u);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x08FCE0 bra.b $8fd10 */
    goto loc_08FD10;
loc_08FCE2:
    /* 0x08FCE2 move.w #$4c, d3 */
    r->d[3] = set_word(r->d[3], 0x4Cu);
    /* 0x08FCE6 move.l d2, d4 */
    r->d[4] = r->d[2];
    /* 0x08FCE8 asr.l #$8, d4 */
    r->d[4] = (int32_t)(r->d[4]) >> 8u;
    /* 0x08FCEA andi.l #$ffff, d4 */
    r->d[4] = r->d[4] & 0xFFFFu;
    /* 0x08FCF0 jsr $3a606.l */
    push_long(m, r, 0x8FCF6u);
    if (local_03A606(m, r) < 0)
        return -1;
    /* 0x08FCF6 beq.b $8fd10 */
    if ((uint32_t)(r->a[1]) == 0)
        goto loc_08FD10;
    /* 0x08FCF8 clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x08FCFC clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1Cu, 0u);
    /* 0x08FD00 clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x08FD04 move.w #$32, -(a7) */
    push_word(m, r, 0x32u);
    /* 0x08FD08 jsr $b562a.l */
    push_long(m, r, 0x8FD0Eu);
    if (local_0B562A(m, r) < 0)
        return -1;
    /* 0x08FD0E addq.l #$2, a7 */
    r->a[7] = r->a[7] + 2u;
loc_08FD10:
    /* 0x08FD10 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x08FD14 lea.l $c466c.l, a0 */
    r->a[0] = 0xC466Cu;
    /* 0x08FD1A move.l $c0(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xC0u);
    /* 0x08FD1E move.l $6c(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x6Cu);
    /* 0x08FD22 subi.l #$ffffe200, d2 */
    r->d[2] = r->d[2] - 0xFFFFE200u;
    /* 0x08FD28 asr.l #$2, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 2u;
    /* 0x08FD2A addi.l #$ffffe200, d2 */
    r->d[2] = r->d[2] + 0xFFFFE200u;
    /* 0x08FD30 sub.l d2, d0 */
    r->d[0] = r->d[0] - r->d[2];
    /* 0x08FD32 move.l $c4(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xC4u);
    /* 0x08FD36 move.l $70(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x70u);
    /* 0x08FD3A subi.l #$2800, d2 */
    r->d[2] = r->d[2] - 0x2800u;
    /* 0x08FD40 asr.l #$2, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 2u;
    /* 0x08FD42 addi.l #$2800, d2 */
    r->d[2] = r->d[2] + 0x2800u;
    /* 0x08FD48 add.l d2, d1 */
    r->d[1] = r->d[1] + r->d[2];
    /* 0x08FD4A move.l $74(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x74u);
    /* 0x08FD4E asr.l #$2, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 2u;
    /* 0x08FD50 neg.l d2 */
    r->d[2] = 0u - r->d[2];
    /* 0x08FD52 add.l $c8(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0xC8u);
    /* 0x08FD56 subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x08FD5C cmpi.w #$6, d7 */
    /* 0x08FD60 beq.b $8fd6e */
    if ((int16_t)(r->d[7]) == (int16_t)(6u))
        goto loc_08FD6E;
    /* 0x08FD62 blt.b $8fd9c */
    if ((int16_t)(r->d[7]) < (int16_t)(6u))
        goto loc_08FD9C;
    /* 0x08FD64 moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x08FD66 jsr $29b76.l */
    push_long(m, r, 0x8FD6Cu);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x08FD6C bra.b $8fd9c */
    goto loc_08FD9C;
loc_08FD6E:
    /* 0x08FD6E move.w #$4c, d3 */
    r->d[3] = set_word(r->d[3], 0x4Cu);
    /* 0x08FD72 move.l d2, d4 */
    r->d[4] = r->d[2];
    /* 0x08FD74 asr.l #$8, d4 */
    r->d[4] = (int32_t)(r->d[4]) >> 8u;
    /* 0x08FD76 andi.l #$ffff, d4 */
    r->d[4] = r->d[4] & 0xFFFFu;
    /* 0x08FD7C jsr $3a606.l */
    push_long(m, r, 0x8FD82u);
    if (local_03A606(m, r) < 0)
        return -1;
    /* 0x08FD82 beq.b $8fd9c */
    if ((uint32_t)(r->a[1]) == 0)
        goto loc_08FD9C;
    /* 0x08FD84 clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x08FD88 clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1Cu, 0u);
    /* 0x08FD8C clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x08FD90 move.w #$32, -(a7) */
    push_word(m, r, 0x32u);
    /* 0x08FD94 jsr $b562a.l */
    push_long(m, r, 0x8FD9Au);
    if (local_0B562A(m, r) < 0)
        return -1;
    /* 0x08FD9A addq.l #$2, a7 */
    r->a[7] = r->a[7] + 2u;
loc_08FD9C:
    /* 0x08FD9C cmpi.w #$4, d7 */
    /* 0x08FDA0 beq.b $8fde6 */
    if ((int16_t)(r->d[7]) == (int16_t)(4u))
        goto loc_08FDE6;
    /* 0x08FDA2 blt.w $8fe2c */
    if ((int16_t)(r->d[7]) < (int16_t)(4u))
        goto loc_08FE2C;
    /* 0x08FDA6 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x08FDAA move.w $1b0(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x1B0u));
    /* 0x08FDAE move.w $1b2(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x1B2u));
    /* 0x08FDB2 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x08FDB6 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x08FDB8 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x08FDBA add.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + r->d[6]);
    /* 0x08FDBC move.w #$20, d6 */
    r->d[6] = set_word(r->d[6], 0x20u);
    /* 0x08FDC0 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x08FDC2 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x08FDC4 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + r->d[6]);
    /* 0x08FDC6 lea.l $2ee74.l, a0 */
    r->a[0] = 0x2EE74u;
    /* 0x08FDCC move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x08FDD0 move.b (a0, d4.w), d4 */
    r->d[4] = set_byte(r->d[4], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[4]));
    /* 0x08FDD4 subq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] - 1u);
    /* 0x08FDD6 moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x08FDD8 lea.l $c466c.l, a0 */
    r->a[0] = 0xC466Cu;
    /* 0x08FDDE jsr $2edcc.l */
    push_long(m, r, 0x8FDE4u);
    if (Gl_02EDCC(m, r) < 0)
        return -1;
    /* 0x08FDE4 bra.b $8fe2c */
    goto loc_08FE2C;
loc_08FDE6:
    /* 0x08FDE6 movem.l $c0(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 0xC0u);
    r->d[1] = rd32(m, r->a[4] + 0xC0u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0xC0u + 8u);
    /* 0x08FDEC addi.l #$1e00, d0 */
    r->d[0] = r->d[0] + 0x1E00u;
    /* 0x08FDF2 addi.l #$2800, d1 */
    r->d[1] = r->d[1] + 0x2800u;
    /* 0x08FDF8 subi.l #$200, d2 */
    r->d[2] = r->d[2] - 0x200u;
    /* 0x08FDFE move.w #$4c, d3 */
    r->d[3] = set_word(r->d[3], 0x4Cu);
    /* 0x08FE02 move.l d2, d4 */
    r->d[4] = r->d[2];
    /* 0x08FE04 asr.l #$8, d4 */
    r->d[4] = (int32_t)(r->d[4]) >> 8u;
    /* 0x08FE06 andi.l #$ffff, d4 */
    r->d[4] = r->d[4] & 0xFFFFu;
    /* 0x08FE0C jsr $3a606.l */
    push_long(m, r, 0x8FE12u);
    if (local_03A606(m, r) < 0)
        return -1;
    /* 0x08FE12 beq.b $8fe2c */
    if ((uint32_t)(r->a[1]) == 0)
        goto loc_08FE2C;
    /* 0x08FE14 clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x08FE18 clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1Cu, 0u);
    /* 0x08FE1C clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x08FE20 move.w #$32, -(a7) */
    push_word(m, r, 0x32u);
    /* 0x08FE24 jsr $b562a.l */
    push_long(m, r, 0x8FE2Au);
    if (local_0B562A(m, r) < 0)
        return -1;
    /* 0x08FE2A addq.l #$2, a7 */
    r->a[7] = r->a[7] + 2u;
loc_08FE2C:
    /* 0x08FE2C tst.w $218(a4) */
    /* 0x08FE30 beq.w $8fefc */
    if ((uint16_t)(rd16(m, r->a[4] + 0x218u)) == 0)
        goto loc_08FEFC;
loc_08FE34:
    /* 0x08FE34 tst.w $1c4(a4) */
    /* 0x08FE38 bpl.b $8fe44 */
    if ((int16_t)(rd16(m, r->a[4] + 0x1C4u)) >= 0)
        goto loc_08FE44;
    /* 0x08FE3A tst.w $20e(a4) */
    /* 0x08FE3E bmi.b $8fe94 */
    if ((int16_t)(rd16(m, r->a[4] + 0x20Eu)) < 0)
        goto loc_08FE94;
    /* 0x08FE40 subq.w #$1, $20e(a4) */
    wr16(m, r->a[4] + 0x20Eu, rd16(m, r->a[4] + 0x20Eu) - 1u);
loc_08FE44:
    /* 0x08FE44 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x08FE48 lea.l $c463c.l, a0 */
    r->a[0] = 0xC463Cu;
    /* 0x08FE4E movem.l $b4(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 0xB4u);
    r->d[1] = rd32(m, r->a[4] + 0xB4u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0xB4u + 8u);
    /* 0x08FE54 add.l $78(a4), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x78u);
    /* 0x08FE58 addi.l #$fffffb00, d0 */
    r->d[0] = r->d[0] + 0xFFFFFB00u;
    /* 0x08FE5E add.l $7c(a4), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[4] + 0x7Cu);
    /* 0x08FE62 subi.l #$200, d2 */
    r->d[2] = r->d[2] - 0x200u;
    /* 0x08FE68 sub.l $80(a4), d2 */
    r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x80u);
    /* 0x08FE6C bpl.b $8fe70 */
    if ((int32_t)(r->d[2]) >= 0)
        goto loc_08FE70;
    /* 0x08FE6E moveq #$0, d2 */
    r->d[2] = 0u;
loc_08FE70:
    /* 0x08FE70 cmpi.w #$2, d3 */
    /* 0x08FE74 beq.b $8fe8a */
    if ((int16_t)(r->d[3]) == (int16_t)(2u))
        goto loc_08FE8A;
    /* 0x08FE76 move.w #$8c, d3 */
    r->d[3] = set_word(r->d[3], 0x8Cu);
    /* 0x08FE7A tst.w $1d6(a4) */
    /* 0x08FE7E bmi.b $8fe8a */
    if ((int16_t)(rd16(m, r->a[4] + 0x1D6u)) < 0)
        goto loc_08FE8A;
    /* 0x08FE80 subq.w #$1, $1d6(a4) */
    wr16(m, r->a[4] + 0x1D6u, rd16(m, r->a[4] + 0x1D6u) - 1u);
    /* 0x08FE84 bmi.b $8fe8a */
    if ((int16_t)(rd16(m, r->a[4] + 0x1D6u)) < 0)
        goto loc_08FE8A;
    /* 0x08FE86 move.w #$2, d3 */
    r->d[3] = set_word(r->d[3], 2u);
loc_08FE8A:
    /* 0x08FE8A move.w $184(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x184u));
    /* 0x08FE8E jsr $29bd8.l */
    push_long(m, r, 0x8FE94u);
    if (Gl_029BD8(m, r) < 0)
        return -1;
loc_08FE94:
    /* 0x08FE94 tst.w $1c6(a4) */
    /* 0x08FE98 bpl.b $8fea4 */
    if ((int16_t)(rd16(m, r->a[4] + 0x1C6u)) >= 0)
        goto loc_08FEA4;
    /* 0x08FE9A tst.w $210(a4) */
    /* 0x08FE9E bmi.b $8fef6 */
    if ((int16_t)(rd16(m, r->a[4] + 0x210u)) < 0)
        goto loc_08FEF6;
    /* 0x08FEA0 subq.w #$1, $210(a4) */
    wr16(m, r->a[4] + 0x210u, rd16(m, r->a[4] + 0x210u) - 1u);
loc_08FEA4:
    /* 0x08FEA4 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x08FEA8 lea.l $c463c.l, a0 */
    r->a[0] = 0xC463Cu;
    /* 0x08FEAE movem.l $c0(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 0xC0u);
    r->d[1] = rd32(m, r->a[4] + 0xC0u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0xC0u + 8u);
    /* 0x08FEB4 sub.l $78(a4), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x78u);
    /* 0x08FEB8 subi.l #$fffffb00, d0 */
    r->d[0] = r->d[0] - 0xFFFFFB00u;
    /* 0x08FEBE add.l $7c(a4), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[4] + 0x7Cu);
    /* 0x08FEC2 subi.l #$200, d2 */
    r->d[2] = r->d[2] - 0x200u;
    /* 0x08FEC8 sub.l $80(a4), d2 */
    r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x80u);
    /* 0x08FECC bpl.b $8fed0 */
    if ((int32_t)(r->d[2]) >= 0)
        goto loc_08FED0;
    /* 0x08FECE moveq #$0, d2 */
    r->d[2] = 0u;
loc_08FED0:
    /* 0x08FED0 cmpi.w #$2, d3 */
    /* 0x08FED4 beq.b $8feea */
    if ((int16_t)(r->d[3]) == (int16_t)(2u))
        goto loc_08FEEA;
    /* 0x08FED6 move.w #$8c, d3 */
    r->d[3] = set_word(r->d[3], 0x8Cu);
    /* 0x08FEDA tst.w $1d8(a4) */
    /* 0x08FEDE bmi.b $8feea */
    if ((int16_t)(rd16(m, r->a[4] + 0x1D8u)) < 0)
        goto loc_08FEEA;
    /* 0x08FEE0 subq.w #$1, $1d8(a4) */
    wr16(m, r->a[4] + 0x1D8u, rd16(m, r->a[4] + 0x1D8u) - 1u);
    /* 0x08FEE4 bmi.b $8feea */
    if ((int16_t)(rd16(m, r->a[4] + 0x1D8u)) < 0)
        goto loc_08FEEA;
    /* 0x08FEE6 move.w #$2, d3 */
    r->d[3] = set_word(r->d[3], 2u);
loc_08FEEA:
    /* 0x08FEEA moveq #$4, d5 */
    r->d[5] = 4u;
    /* 0x08FEEC add.w $184(a4), d5 */
    r->d[5] = set_word(r->d[5], r->d[5] + rd16(m, r->a[4] + 0x184u));
    /* 0x08FEF0 jsr $29bd8.l */
    push_long(m, r, 0x8FEF6u);
    if (Gl_029BD8(m, r) < 0)
        return -1;
loc_08FEF6:
    /* 0x08FEF6 movea.l $178(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x178u);
    /* 0x08FEFA jmp (a0) */
    return 0;  /* The entry return address was popped into the object. */
loc_08FEFC:
    /* 0x08FEFC tst.w $1c4(a4) */
    /* 0x08FF00 bmi.b $8ff20 */
    if ((int16_t)(rd16(m, r->a[4] + 0x1C4u)) < 0)
        goto loc_08FF20;
    /* 0x08FF02 bclr.b #$0, $23f(a4) */
    wr8(m, r->a[4] + 0x23Fu, rd8(m, r->a[4] + 0x23Fu) & ~(1u << 0u));
    /* 0x08FF08 move.w #$1, d0 */
    r->d[0] = set_word(r->d[0], 1u);
    /* 0x08FF0C lea.l $910c6(pc), a0 */
    r->a[0] = 0x910C6u;
    /* 0x08FF10 lea.l $b4(a4), a2 */
    r->a[2] = r->a[4] + 0xB4u;
    /* 0x08FF14 jsr $3bbc8.l */
    push_long(m, r, 0x8FF1Au);
    if (local_03BBC8(m, r) < 0)
        return -1;
    /* 0x08FF1A move.w #$ffff, $1c4(a4) */
    wr16(m, r->a[4] + 0x1C4u, 0xFFFFu);
loc_08FF20:
    /* 0x08FF20 tst.w $1c6(a4) */
    /* 0x08FF24 bmi.w $8fe34 */
    if ((int16_t)(rd16(m, r->a[4] + 0x1C6u)) < 0)
        goto loc_08FE34;
    /* 0x08FF28 bclr.b #$1, $23f(a4) */
    wr8(m, r->a[4] + 0x23Fu, rd8(m, r->a[4] + 0x23Fu) & ~(1u << 1u));
    /* 0x08FF2E move.w #$0, d0 */
    r->d[0] = set_word(r->d[0], 0u);
    /* 0x08FF32 lea.l $910c6(pc), a0 */
    r->a[0] = 0x910C6u;
    /* 0x08FF36 lea.l $c0(a4), a2 */
    r->a[2] = r->a[4] + 0xC0u;
    /* 0x08FF3A jsr $3bbc8.l */
    push_long(m, r, 0x8FF40u);
    if (local_03BBC8(m, r) < 0)
        return -1;
    /* 0x08FF40 move.w #$ffff, $1c6(a4) */
    wr16(m, r->a[4] + 0x1C6u, 0xFFFFu);
    /* 0x08FF46 bra.w $8fe34 */
    goto loc_08FE34;
}
