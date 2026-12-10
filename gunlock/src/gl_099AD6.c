/* ROM 0x099AD6: Project the animated segments and enqueue their sprites. */
#include "gl_auto.h"

enum { FLAG_C = 1u, FLAG_V = 2u, FLAG_Z = 4u, FLAG_N = 8u };

static unsigned value_flags(uint32_t value, unsigned bits)
{
    const uint32_t mask = UINT32_MAX >> (32u - bits);
    const uint32_t sign = 1u << (bits - 1u);
    return ((value & mask) == 0u ? FLAG_Z : 0u) |
           ((value & sign) != 0u ? FLAG_N : 0u);
}

static unsigned sub_flags(uint32_t result, unsigned bits, uint32_t left, uint32_t right)
{
    const uint32_t mask = UINT32_MAX >> (32u - bits);
    const uint32_t sign = 1u << (bits - 1u);
    return value_flags(result, bits) |
           ((left & mask) < (right & mask) ? FLAG_C : 0u) |
           (((left ^ right) & (left ^ result) & sign) != 0u ? FLAG_V : 0u);
}

/* ROM 0x03A606: Allocate and initialize a compact effect object. */
static int rom_03A606(const f3mem_t *m, f3regs_t *r)
{
    unsigned flags = 0u;

    /* 0x03A606 move.l d7, -(a7) */
    r->a[7] -= 4u;
    wr32(m, r->a[7], r->d[7]);
    /* 0x03A608 not.b $620d(a5) */
    {
        uint8_t old_value = (uint8_t)rd8(m, r->a[5] + 0x620Du);
        uint8_t result = (uint8_t)(~old_value);
        wr8(m, r->a[5] + 0x620Du, result);
        flags = value_flags(result, 8u);
    }
    /* 0x03A60C bmi.b $3a62c */
    if (flags & FLAG_N) {
        goto L_03A62C;
    }
    /* 0x03A60E lea.l $41c608.l, a1 */
    r->a[1] = 0x41C608u;
    /* 0x03A614 move.w #$2f, d7 */
    r->d[7] = set_word(r->d[7], 0x2Fu);
L_03A618:
    /* 0x03A618 tst.w (a1) */
    flags = value_flags(rd16(m, r->a[1]), 16u);
    /* 0x03A61A beq.b $3a64a */
    if (flags & FLAG_Z) {
        goto L_03A64A;
    }
    /* 0x03A61C lea.l $80(a1), a1 */
    r->a[1] = r->a[1] + 0x80u;
    /* 0x03A620 dbra d7, $3a618 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) {
        goto L_03A618;
    }
    /* 0x03A624 move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A626 suba.l a1, a1 */
    r->a[1] -= r->a[1];
    /* 0x03A628 tst.l a1 */
    (void)0;
    /* 0x03A62A rts */
    r->a[7] += 4u;
    return 0;
L_03A62C:
    /* 0x03A62C lea.l $41de08.l, a1 */
    r->a[1] = 0x41DE08u;
    /* 0x03A632 move.w #$2f, d7 */
    r->d[7] = set_word(r->d[7], 0x2Fu);
L_03A636:
    /* 0x03A636 lea.l -$80(a1), a1 */
    r->a[1] = r->a[1] - 0x80u;
    /* 0x03A63A tst.w (a1) */
    flags = value_flags(rd16(m, r->a[1]), 16u);
    /* 0x03A63C beq.b $3a64a */
    if (flags & FLAG_Z) {
        goto L_03A64A;
    }
    /* 0x03A63E dbra d7, $3a636 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) {
        goto L_03A636;
    }
    /* 0x03A642 move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A644 suba.l a1, a1 */
    r->a[1] -= r->a[1];
    /* 0x03A646 tst.l a1 */
    (void)0;
    /* 0x03A648 rts */
    r->a[7] += 4u;
    return 0;
L_03A64A:
    /* 0x03A64A move.w d3, (a1) */
    wr16(m, r->a[1], r->d[3]);
    /* 0x03A64C move.l $ee66(a16, d3.w * 4), $4(a1) */
    wr32(m, r->a[1] + 0x4u, rd32(m, 0x394B4u + (uint32_t)(int32_t)(int16_t)r->d[3] * 4u));
    /* 0x03A654 movem.l d0-d2, $8(a1) */
    wr32(m, r->a[1] + 0x8u, r->d[0]);
    wr32(m, r->a[1] + 0x8u + 4u, r->d[1]);
    wr32(m, r->a[1] + 0x8u + 8u, r->d[2]);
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
    (void)0;
    /* 0x03A67A rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x047E32: Handle renderer targets outside the shared dispatcher's supported set. */
static int rom_047E32(const f3mem_t *m, f3regs_t *r)
{
    unsigned flags = 0u;

    /* 0x047E32 addi.l #$100, d2 */
    r->d[2] = r->d[2] + 0x100u;
    /* 0x047E38 movea.l $4(a3), a0 */
    r->a[0] = rd32(m, r->a[3] + 0x4u);
    /* 0x047E3C addq.w #$1, (a3) */
    wr16(m, r->a[3], rd16(m, r->a[3]) + 0x1u);
    /* 0x047E3E move.w (a3), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[3]));
    /* 0x047E40 move.w (a0, d6.w * 2), d6 */
    {
        uint16_t value = (uint16_t)(rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[6] * 2u));
        r->d[6] = set_word(r->d[6], value);
        flags = value_flags(value, 16u);
    }
    /* 0x047E44 bpl.b $47e4a */
    if (!(flags & FLAG_N)) {
        goto L_047E4A;
    }
    /* 0x047E46 moveq #$0, d6 */
    r->d[6] = 0x0u;
    /* 0x047E48 clr.w (a3) */
    wr16(m, r->a[3], 0u);
L_047E4A:
    /* 0x047E4A swap d3 */
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    /* 0x047E4C move.w $2(a3), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[3] + 0x2u));
    /* 0x047E50 jmp ([$47e56, pc, d3.w * 4]) */
    switch ((uint16_t)r->d[3]) {
    case 0u: goto L_047E6A;
    case 1u: goto L_047E76;
    case 2u: goto L_047E82;
    case 3u: goto L_047E8A;
    case 4u: goto L_047EAA;
    default: return -1;
    }
L_047E6A:
    /* 0x047E6A lsl.w #$5, d6 */
    r->d[6] = set_word(r->d[6], (uint32_t)r->d[6] << 0x5u);
    /* 0x047E6C addq.w #$4, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] + 0x4u);
    /* 0x047E6E andi.w #$ff, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] & 0xFFu);
    /* 0x047E72 lsr.w #$3, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] >> 0x3u);
    /* 0x047E74 bra.b $47eae */
    goto L_047EAE;
L_047E76:
    /* 0x047E76 lsl.w #$4, d6 */
    r->d[6] = set_word(r->d[6], (uint32_t)r->d[6] << 0x4u);
    /* 0x047E78 addq.w #$8, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] + 0x8u);
    /* 0x047E7A andi.w #$ff, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] & 0xFFu);
    /* 0x047E7E lsr.w #$4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] >> 0x4u);
    /* 0x047E80 bra.b $47eae */
    goto L_047EAE;
L_047E82:
    /* 0x047E82 move.w d6, d3 */
    r->d[3] = set_word(r->d[3], r->d[6]);
    /* 0x047E84 lsl.w #$3, d6 */
    r->d[6] = set_word(r->d[6], (uint32_t)r->d[6] << 0x3u);
    /* 0x047E86 sub.w d3, d6 */
    r->d[6] = set_word(r->d[6], r->d[6] - r->d[3]);
    /* 0x047E88 bra.b $47eae */
    goto L_047EAE;
L_047E8A:
    /* 0x047E8A move.w d6, d3 */
    r->d[3] = set_word(r->d[3], r->d[6]);
    /* 0x047E8C lsl.w #$3, d6 */
    r->d[6] = set_word(r->d[6], (uint32_t)r->d[6] << 0x3u);
    /* 0x047E8E sub.w d3, d6 */
    r->d[6] = set_word(r->d[6], r->d[6] - r->d[3]);
    /* 0x047E90 move.w d5, d3 */
    r->d[3] = set_word(r->d[3], r->d[5]);
    /* 0x047E92 lsr.w #$8, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[3] >> 0x8u);
    /* 0x047E94 andi.w #$f0, d3 */
    r->d[3] = set_word(r->d[3], r->d[3] & 0xF0u);
    /* 0x047E98 andi.w #$f, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] & 0xFu);
    /* 0x047E9C swap d5 */
    r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);
    /* 0x047E9E move.w d3, d5 */
    r->d[5] = set_word(r->d[5], r->d[3]);
    /* 0x047EA0 lsr.w #$3, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[3] >> 0x3u);
    /* 0x047EA2 sub.w d3, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] - r->d[3]);
    /* 0x047EA4 add.w d5, d6 */
    r->d[6] = set_word(r->d[6], r->d[6] + r->d[5]);
    /* 0x047EA6 swap d5 */
    r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);
    /* 0x047EA8 bra.b $47eae */
    goto L_047EAE;
L_047EAA:
    /* 0x047EAA exg.l d5, d6 */
    {
        uint32_t saved = r->d[5];
        r->d[5] = r->d[6];
        r->d[6] = saved;
    }
    /* 0x047EAC add.w d6, d6 */
    r->d[6] = set_word(r->d[6], r->d[6] + r->d[6]);
L_047EAE:
    /* 0x047EAE move.w d6, d3 */
    r->d[3] = set_word(r->d[3], r->d[6]);
    /* 0x047EB0 lsl.w #$2, d6 */
    r->d[6] = set_word(r->d[6], (uint32_t)r->d[6] << 0x2u);
    /* 0x047EB2 add.w d3, d3 */
    r->d[3] = set_word(r->d[3], r->d[3] + r->d[3]);
    /* 0x047EB4 add.w d3, d6 */
    r->d[6] = set_word(r->d[6], r->d[6] + r->d[3]);
    /* 0x047EB6 swap d3 */
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    /* 0x047EB8 andi.w #$c0, d3 */
    r->d[3] = set_word(r->d[3], r->d[3] & 0xC0u);
    /* 0x047EBC addi.w #$12, d3 */
    r->d[3] = set_word(r->d[3], r->d[3] + 0x12u);
    /* 0x047EC0 movea.l $8(a3), a0 */
    r->a[0] = rd32(m, r->a[3] + 0x8u);
    /* 0x047EC4 adda.w d6, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)r->d[6];
    /* 0x047EC6 movea.l $c(a3), a3 */
    r->a[3] = rd32(m, r->a[3] + 0xCu);
    /* 0x047ECA jmp (a3) */
    switch (r->a[3]) {
    case 0x2D244u: return Gl_02D244(m, r);
    case 0x2DB44u: return Gl_02DB44(m, r);
    case 0x2DE44u: return Gl_02DE44(m, r);
    case 0x2D284u: return Gl_02D284(m, r);
    case 0x2DE84u: return Gl_02DE84(m, r);
    case 0x29BD8u: return Gl_029BD8(m, r);
    case 0x2A04Eu: return Gl_02A04E(m, r);
    default: return -1; /* Includes 0x02DB84 (no capture reaches it yet, not counted). */
    }
}

/* ROM 0x0B562A: Check the sound-effect gates. */
static int rom_0B562A(const f3mem_t *m, f3regs_t *r)
{
    unsigned flags = 0u;

    /* 0x0B562A tst.b -$5d1c(a5) */
    flags = value_flags(rd8(m, r->a[5] - 0x5D1Cu), 8u);
    /* 0x0B562E bmi.b $b563e */
    if (flags & FLAG_N) {
        goto L_0B563E;
    }
    /* 0x0B5630 tst.b -$5d50(a5) */
    flags = value_flags(rd8(m, r->a[5] - 0x5D50u), 8u);
    /* 0x0B5634 beq.b $b563c */
    if (flags & FLAG_Z) {
        goto L_0B563C;
    }
    /* 0x0B5636 tst.b -$5cf7(a5) */
    flags = value_flags(rd8(m, r->a[5] - 0x5CF7u), 8u);
    /* 0x0B563A bne.b $b563e */
    if (!(flags & FLAG_Z)) {
        goto L_0B563E;
    }
L_0B563C:
    /* 0x0B563C rts */
    r->a[7] += 4u;
    return 0;
L_0B563E:
    return -1; /* 0x0B563E (no capture reaches it yet, not counted) */
}

/* ROM 0x099540: Spawn a segment effect. */
static int rom_099540(const f3mem_t *m, f3regs_t *r)
{
    /* 0x099540 move.w #$4b, d3 */
    r->d[3] = set_word(r->d[3], 0x4Bu);
    /* 0x099544 moveq #$0, d4 */
    r->d[4] = 0x0u;
    /* 0x099546 jsr $3a606.l */
    push_long(m, r, 0x9954Cu);
    if (rom_03A606(m, r) < 0) {
        return -1;
    }
    /* 0x09954C beq.b $99566 */
    if (r->a[1] == 0u) {
        goto L_099566;
    }
    /* 0x09954E clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x099552 clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1Cu, 0u);
    /* 0x099556 clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x09955A move.w #$31, -(a7) */
    r->a[7] -= 2u;
    wr16(m, r->a[7], 0x31u);
    /* 0x09955E jsr $b562a.l */
    push_long(m, r, 0x99564u);
    if (rom_0B562A(m, r) < 0) {
        return -1;
    }
    /* 0x099564 addq.l #$2, a7 */
    r->a[7] += 0x2u;
L_099566:
    /* 0x099566 rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_099AD6(const f3mem_t *m, f3regs_t *r)
{
    unsigned flags = 0u;

    /* 0x099AD6 move.w $6(a3), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[3] + 0x6u));
    /* 0x099ADA lsr.w #$4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] >> 0x4u);
    /* 0x099ADC andi.w #$3ff, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] & 0x3FFu);
    /* 0x099AE0 move.w d1, d0 */
    r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x099AE2 jsr $a454.l */
    push_long(m, r, 0x99AE8u);
    if (Gl_00A454(m, r) < 0) {
        return -1;
    }
    /* 0x099AE8 asr.l #$1, d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x1u;
    /* 0x099AEA move.l d0, d2 */
    r->d[2] = r->d[0];
    /* 0x099AEC asr.l #$5, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x5u;
    /* 0x099AEE add.l d0, d2 */
    r->d[2] = r->d[2] + r->d[0];
    /* 0x099AF0 neg.l d2 */
    r->d[2] = 0u - r->d[2];
    /* 0x099AF2 move.w d1, d0 */
    r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x099AF4 jsr $a3f6.l */
    push_long(m, r, 0x99AFAu);
    if (Gl_00A3F6(m, r) < 0) {
        return -1;
    }
    /* 0x099AFA asr.l #$1, d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x1u;
    /* 0x099AFC move.l d0, d3 */
    r->d[3] = r->d[0];
    /* 0x099AFE asr.l #$5, d3 */
    r->d[3] = (int32_t)r->d[3] >> 0x5u;
    /* 0x099B00 add.l d0, d3 */
    r->d[3] = r->d[3] + r->d[0];
    /* 0x099B02 neg.l d3 */
    r->d[3] = 0u - r->d[3];
    /* 0x099B04 add.l $18(a3), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[3] + 0x18u);
    /* 0x099B08 add.l $1c(a3), d3 */
    r->d[3] = r->d[3] + rd32(m, r->a[3] + 0x1Cu);
    /* 0x099B0C move.l $20(a3), d4 */
    r->d[4] = rd32(m, r->a[3] + 0x20u);
    /* 0x099B10 movem.l d2-d4, -(a7) */
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    /* 0x099B14 move.w $4(a3), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[3] + 0x4u));
    /* 0x099B18 add.w $6(a3), d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + rd16(m, r->a[3] + 0x6u));
    /* 0x099B1C lsr.w #$4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] >> 0x4u);
    /* 0x099B1E andi.w #$3ff, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] & 0x3FFu);
    /* 0x099B22 move.w d1, d0 */
    r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x099B24 jsr $a454.l */
    push_long(m, r, 0x99B2Au);
    if (Gl_00A454(m, r) < 0) {
        return -1;
    }
    /* 0x099B2A asr.l #$6, d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x6u;
    /* 0x099B2C muls.w $c(a3), d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)rd16(m, r->a[3] + 0xCu));
    /* 0x099B30 ext.l d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];
    /* 0x099B32 asr.l #$8, d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x8u;
    /* 0x099B34 move.l d0, d3 */
    r->d[3] = r->d[0];
    /* 0x099B36 move.w d1, d0 */
    r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x099B38 jsr $a3f6.l */
    push_long(m, r, 0x99B3Eu);
    if (Gl_00A3F6(m, r) < 0) {
        return -1;
    }
    /* 0x099B3E asr.l #$6, d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x6u;
    /* 0x099B40 muls.w $c(a3), d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)rd16(m, r->a[3] + 0xCu));
    /* 0x099B44 ext.l d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];
    /* 0x099B46 asr.l #$8, d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x8u;
    /* 0x099B48 move.l d0, d4 */
    r->d[4] = r->d[0];
    /* 0x099B4A movem.l (a7)+, d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x099B4E sub.l d3, d0 */
    r->d[0] = r->d[0] - r->d[3];
    /* 0x099B50 sub.l d4, d1 */
    r->d[1] = r->d[1] - r->d[4];
    /* 0x099B52 addi.l #$1000, d2 */
    r->d[2] = r->d[2] + 0x1000u;
    /* 0x099B58 move.w $2(a3), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[3] + 0x2u));
    /* 0x099B5C addq.b #$8, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] + 0x8u);
    /* 0x099B5E lsr.b #$4, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] >> 0x4u);
    /* 0x099B60 cmpi.b #$4, $1(a3) */
    flags = sub_flags(rd8(m, r->a[3] + 0x1u) - 0x4u, 8u, rd8(m, r->a[3] + 0x1u), 0x4u);
    /* 0x099B66 bhi.b $99b74 */
    if (!(flags & (FLAG_C | FLAG_Z))) {
        goto L_099B74;
    }
    /* 0x099B68 bcs.w $99c50 */
    if (flags & FLAG_C) {
        goto L_099C50;
    }
    /* 0x099B6C jsr $99540(pc) */
    push_long(m, r, 0x99B70u);
    if (rom_099540(m, r) < 0) {
        return -1;
    }
    /* 0x099B70 bra.w $99c50 */
    goto L_099C50;
L_099B74:
    /* 0x099B74 lea.l $c30c0.l, a0 */
    r->a[0] = 0xC30C0u;
    /* 0x099B7A movem.l d0-d4, -(a7) */
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x099B7E move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x099B82 jsr $2b28c.l */
    push_long(m, r, 0x99B88u);
    if (Gl_02B28C(m, r) < 0) {
        return -1;
    }
    /* 0x099B88 movem.l (a7), d0-d4 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    /* 0x099B8C move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x099B90 jsr $29b76.l */
    push_long(m, r, 0x99B96u);
    if (Gl_029B76(m, r) < 0) {
        return -1;
    }
    /* 0x099B96 movem.l (a7)+, d0-d4 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x099B9A cmpi.b #$8, $1(a3) */
    flags = sub_flags(rd8(m, r->a[3] + 0x1u) - 0x8u, 8u, rd8(m, r->a[3] + 0x1u), 0x8u);
    /* 0x099BA0 bhi.b $99bae */
    if (!(flags & (FLAG_C | FLAG_Z))) {
        goto L_099BAE;
    }
    /* 0x099BA2 bcs.w $99c50 */
    if (flags & FLAG_C) {
        goto L_099C50;
    }
    /* 0x099BA6 jsr $99540(pc) */
    push_long(m, r, 0x99BAAu);
    if (rom_099540(m, r) < 0) {
        return -1;
    }
    /* 0x099BAA bra.w $99c50 */
    goto L_099C50;
L_099BAE:
    /* 0x099BAE sub.l d3, d0 */
    r->d[0] = r->d[0] - r->d[3];
    /* 0x099BB0 sub.l d4, d1 */
    r->d[1] = r->d[1] - r->d[4];
    /* 0x099BB2 addi.l #$1000, d2 */
    r->d[2] = r->d[2] + 0x1000u;
    /* 0x099BB8 movem.l d0-d4, -(a7) */
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x099BBC move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x099BC0 jsr $29b76.l */
    push_long(m, r, 0x99BC6u);
    if (Gl_029B76(m, r) < 0) {
        return -1;
    }
    /* 0x099BC6 movem.l (a7), d0-d4 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    /* 0x099BCA move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x099BCE jsr $29b76.l */
    push_long(m, r, 0x99BD4u);
    if (Gl_029B76(m, r) < 0) {
        return -1;
    }
    /* 0x099BD4 movem.l (a7)+, d0-d4 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x099BD8 cmpi.b #$c, $1(a3) */
    flags = sub_flags(rd8(m, r->a[3] + 0x1u) - 0xCu, 8u, rd8(m, r->a[3] + 0x1u), 0xCu);
    /* 0x099BDE bhi.b $99bec */
    if (!(flags & (FLAG_C | FLAG_Z))) {
        goto L_099BEC;
    }
    /* 0x099BE0 bcs.w $99c50 */
    if (flags & FLAG_C) {
        goto L_099C50;
    }
    /* 0x099BE4 jsr $99540(pc) */
    push_long(m, r, 0x99BE8u);
    if (rom_099540(m, r) < 0) {
        return -1;
    }
    /* 0x099BE8 bra.w $99c50 */
    goto L_099C50;
L_099BEC:
    /* 0x099BEC sub.l d3, d0 */
    r->d[0] = r->d[0] - r->d[3];
    /* 0x099BEE sub.l d4, d1 */
    r->d[1] = r->d[1] - r->d[4];
    /* 0x099BF0 addi.l #$1000, d2 */
    r->d[2] = r->d[2] + 0x1000u;
    /* 0x099BF6 movem.l d0-d4, -(a7) */
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x099BFA move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x099BFE jsr $29b76.l */
    push_long(m, r, 0x99C04u);
    if (Gl_029B76(m, r) < 0) {
        return -1;
    }
    /* 0x099C04 movem.l (a7), d0-d4 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    /* 0x099C08 move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x099C0C jsr $29b76.l */
    push_long(m, r, 0x99C12u);
    if (Gl_029B76(m, r) < 0) {
        return -1;
    }
    /* 0x099C12 movem.l (a7)+, d0-d4 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x099C16 cmpi.b #$10, $1(a3) */
    flags = sub_flags(rd8(m, r->a[3] + 0x1u) - 0x10u, 8u, rd8(m, r->a[3] + 0x1u), 0x10u);
    /* 0x099C1C bhi.b $99c2a */
    if (!(flags & (FLAG_C | FLAG_Z))) {
        goto L_099C2A;
    }
    /* 0x099C1E bcs.w $99c50 */
    if (flags & FLAG_C) {
        goto L_099C50;
    }
    /* 0x099C22 jsr $99540(pc) */
    push_long(m, r, 0x99C26u);
    if (rom_099540(m, r) < 0) {
        return -1;
    }
    /* 0x099C26 bra.w $99c50 */
    goto L_099C50;
L_099C2A:
    /* 0x099C2A sub.l d3, d0 */
    r->d[0] = r->d[0] - r->d[3];
    /* 0x099C2C sub.l d4, d1 */
    r->d[1] = r->d[1] - r->d[4];
    /* 0x099C2E addi.l #$1000, d2 */
    r->d[2] = r->d[2] + 0x1000u;
    /* 0x099C34 movem.l d0-d2, -(a7) */
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x099C38 move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x099C3C jsr $29b76.l */
    push_long(m, r, 0x99C42u);
    if (Gl_029B76(m, r) < 0) {
        return -1;
    }
    /* 0x099C42 movem.l (a7)+, d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x099C46 move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x099C4A jsr $29b76.l */
    push_long(m, r, 0x99C50u);
    if (Gl_029B76(m, r) < 0) {
        return -1;
    }
L_099C50:
    /* 0x099C50 tst.w $94(a4) */
    flags = value_flags(rd16(m, r->a[4] + 0x94u), 16u);
    /* 0x099C54 bne.b $99c88 */
    if (!(flags & FLAG_Z)) {
        goto L_099C88;
    }
    /* 0x099C56 cmpi.b #$10, $1(a3) */
    flags = sub_flags(rd8(m, r->a[3] + 0x1u) - 0x10u, 8u, rd8(m, r->a[3] + 0x1u), 0x10u);
    /* 0x099C5C blt.b $99c88 */
    if (((flags & FLAG_N) != 0u) != ((flags & FLAG_V) != 0u)) {
        goto L_099C88;
    }
    /* 0x099C5E move.l $6c(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x6Cu);
    /* 0x099C62 move.l $70(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0x70u);
    /* 0x099C66 move.l $10(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x099C6A subi.l #$200, d2 */
    r->d[2] = r->d[2] - 0x200u;
    /* 0x099C70 moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x099C72 move.b $a(a3), d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[3] + 0xAu));
    /* 0x099C76 addi.b #$80, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] + 0x80u);
    /* 0x099C7A move.l a3, -(a7) */
    r->a[7] -= 4u;
    wr32(m, r->a[7], r->a[3]);
    /* 0x099C7C lea.l $30(a3), a3 */
    r->a[3] = r->a[3] + 0x30u;
    /* 0x099C80 jsr $47e32.l */
    push_long(m, r, 0x99C86u);
    int animation_result;
    if (rd32(m, r->a[3] + 0xCu) == 0x029BD8u) {
        animation_result = Gl_047E32(m, r);
    } else {
        animation_result = rom_047E32(m, r);
    }
    if (animation_result < 0) {
        return -1;
    }
    /* 0x099C86 movea.l (a7)+, a3 */
    r->a[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
L_099C88:
    /* 0x099C88 move.w $6(a3), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[3] + 0x6u));
    /* 0x099C8C lsr.w #$4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] >> 0x4u);
    /* 0x099C8E andi.w #$3ff, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] & 0x3FFu);
    /* 0x099C92 move.w d1, d0 */
    r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x099C94 jsr $a454.l */
    push_long(m, r, 0x99C9Au);
    if (Gl_00A454(m, r) < 0) {
        return -1;
    }
    /* 0x099C9A asr.l #$2, d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x2u;
    /* 0x099C9C move.l d0, d2 */
    r->d[2] = r->d[0];
    /* 0x099C9E asr.l #$1, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x1u;
    /* 0x099CA0 add.l d2, d0 */
    r->d[0] = r->d[0] + r->d[2];
    /* 0x099CA2 asr.l #$3, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x3u;
    /* 0x099CA4 add.l d0, d2 */
    r->d[2] = r->d[2] + r->d[0];
    /* 0x099CA6 neg.l d2 */
    r->d[2] = 0u - r->d[2];
    /* 0x099CA8 clr.b d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(0u);
    /* 0x099CAA move.w d1, d0 */
    r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x099CAC jsr $a3f6.l */
    push_long(m, r, 0x99CB2u);
    if (Gl_00A3F6(m, r) < 0) {
        return -1;
    }
    /* 0x099CB2 asr.l #$2, d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x2u;
    /* 0x099CB4 move.l d0, d3 */
    r->d[3] = r->d[0];
    /* 0x099CB6 asr.l #$1, d3 */
    r->d[3] = (int32_t)r->d[3] >> 0x1u;
    /* 0x099CB8 add.l d3, d0 */
    r->d[0] = r->d[0] + r->d[3];
    /* 0x099CBA asr.l #$3, d3 */
    r->d[3] = (int32_t)r->d[3] >> 0x3u;
    /* 0x099CBC add.l d0, d3 */
    r->d[3] = r->d[3] + r->d[0];
    /* 0x099CBE neg.l d3 */
    r->d[3] = 0u - r->d[3];
    /* 0x099CC0 clr.b d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)(0u);
    /* 0x099CC2 add.l $18(a3), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[3] + 0x18u);
    /* 0x099CC6 add.l $1c(a3), d3 */
    r->d[3] = r->d[3] + rd32(m, r->a[3] + 0x1Cu);
    /* 0x099CCA move.l d2, d0 */
    r->d[0] = r->d[2];
    /* 0x099CCC move.l d3, d1 */
    r->d[1] = r->d[3];
    /* 0x099CCE move.w $6(a3), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[3] + 0x6u));
    /* 0x099CD2 lsr.w #$4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] >> 0x4u);
    /* 0x099CD4 addi.w #$10, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] + 0x10u);
    /* 0x099CD8 andi.w #$3ff, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] & 0x3FFu);
    /* 0x099CDC lsr.w #$5, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] >> 0x5u);
    /* 0x099CDE lea.l $c3102.l, a0 */
    r->a[0] = 0xC3102u;
    /* 0x099CE4 movem.l d0-d2, -(a7) */
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x099CE8 move.w $6a(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x6Au));
    /* 0x099CEC jsr $2b28c.l */
    push_long(m, r, 0x99CF2u);
    if (Gl_02B28C(m, r) < 0) {
        return -1;
    }
    /* 0x099CF2 movem.l (a7)+, d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x099CF6 move.w $6a(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x6Au));
    /* 0x099CFA jsr $2da84.l */
    push_long(m, r, 0x99D00u);
    if (Gl_02DA84(m, r) < 0) {
        return -1;
    }
    /* 0x099D00 tst.b $e(a3) */
    flags = value_flags(rd8(m, r->a[3] + 0xEu), 8u);
    /* 0x099D04 bne.w $99d7c */
    if (!(flags & FLAG_Z)) {
        goto L_099D7C;
    }
    /* 0x099D08 move.w $6(a3), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[3] + 0x6u));
    /* 0x099D0C lsr.w #$4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] >> 0x4u);
    /* 0x099D0E andi.w #$3ff, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] & 0x3FFu);
    /* 0x099D12 move.w d1, d0 */
    r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x099D14 jsr $a454.l */
    push_long(m, r, 0x99D1Au);
    if (Gl_00A454(m, r) < 0) {
        return -1;
    }
    /* 0x099D1A asr.l #$2, d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x2u;
    /* 0x099D1C move.l d0, d2 */
    r->d[2] = r->d[0];
    /* 0x099D1E asr.l #$3, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x3u;
    /* 0x099D20 add.l d2, d0 */
    r->d[0] = r->d[0] + r->d[2];
    /* 0x099D22 asr.l #$1, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x1u;
    /* 0x099D24 add.l d0, d2 */
    r->d[2] = r->d[2] + r->d[0];
    /* 0x099D26 clr.b d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(0u);
    /* 0x099D28 move.w d1, d0 */
    r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x099D2A jsr $a3f6.l */
    push_long(m, r, 0x99D30u);
    if (Gl_00A3F6(m, r) < 0) {
        return -1;
    }
    /* 0x099D30 asr.l #$2, d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x2u;
    /* 0x099D32 move.l d0, d3 */
    r->d[3] = r->d[0];
    /* 0x099D34 asr.l #$3, d3 */
    r->d[3] = (int32_t)r->d[3] >> 0x3u;
    /* 0x099D36 add.l d3, d0 */
    r->d[0] = r->d[0] + r->d[3];
    /* 0x099D38 asr.l #$1, d3 */
    r->d[3] = (int32_t)r->d[3] >> 0x1u;
    /* 0x099D3A add.l d0, d3 */
    r->d[3] = r->d[3] + r->d[0];
    /* 0x099D3C clr.b d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)(0u);
    /* 0x099D3E add.l $18(a3), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[3] + 0x18u);
    /* 0x099D42 add.l $1c(a3), d3 */
    r->d[3] = r->d[3] + rd32(m, r->a[3] + 0x1Cu);
    /* 0x099D46 move.l d2, d0 */
    r->d[0] = r->d[2];
    /* 0x099D48 move.l d3, d1 */
    r->d[1] = r->d[3];
    /* 0x099D4A move.w $8(a3), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[3] + 0x8u));
    /* 0x099D4E lsr.w #$4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] >> 0x4u);
    /* 0x099D50 addi.w #$10, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] + 0x10u);
    /* 0x099D54 andi.w #$3ff, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] & 0x3FFu);
    /* 0x099D58 lsr.w #$5, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] >> 0x5u);
    /* 0x099D5A lea.l $c3244.l, a0 */
    r->a[0] = 0xC3244u;
    /* 0x099D60 movem.l d0-d2, -(a7) */
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x099D64 move.w $6a(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x6Au));
    /* 0x099D68 jsr $2b310.l */
    push_long(m, r, 0x99D6Eu);
    if (Gl_02B310(m, r) < 0) {
        return -1;
    }
    /* 0x099D6E movem.l (a7)+, d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x099D72 move.w $6a(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x6Au));
    /* 0x099D76 jsr $2db44.l */
    push_long(m, r, 0x99D7Cu);
    if (Gl_02DB44(m, r) < 0) {
        return -1;
    }
L_099D7C:
    /* 0x099D7C move.l $18(a3), d0 */
    r->d[0] = rd32(m, r->a[3] + 0x18u);
    /* 0x099D80 move.l $1c(a3), d1 */
    r->d[1] = rd32(m, r->a[3] + 0x1Cu);
    /* 0x099D84 moveq #$0, d2 */
    r->d[2] = 0x0u;
    /* 0x099D86 move.w $6(a3), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[3] + 0x6u));
    /* 0x099D8A lsr.w #$4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] >> 0x4u);
    /* 0x099D8C addi.w #$10, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] + 0x10u);
    /* 0x099D90 andi.w #$3ff, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] & 0x3FFu);
    /* 0x099D94 lsr.w #$5, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] >> 0x5u);
    /* 0x099D96 lea.l $c3184.l, a0 */
    r->a[0] = 0xC3184u;
    /* 0x099D9C movem.l d0-d2, -(a7) */
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x099DA0 move.w $6a(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x6Au));
    /* 0x099DA4 jsr $2b310.l */
    push_long(m, r, 0x99DAAu);
    if (Gl_02B310(m, r) < 0) {
        return -1;
    }
    /* 0x099DAA movem.l (a7)+, d0-d2 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x099DAE move.w $6a(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x6Au));
    /* 0x099DB2 jsr $2de44.l */
    push_long(m, r, 0x99DB8u);
    if (Gl_02DE44(m, r) < 0) {
        return -1;
    }
    /* 0x099DB8 rts */
    r->a[7] += 4u;
    return 0;
}
