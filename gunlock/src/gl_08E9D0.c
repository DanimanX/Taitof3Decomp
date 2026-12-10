/* ROM 0x08E9D0: Test boss components against shots and update their visual effects */
#include "gl_auto.h"


static int rom_025676(const f3mem_t *m, f3regs_t *r);
static int rom_03A606(const f3mem_t *m, f3regs_t *r);
static int rom_0B562A(const f3mem_t *m, f3regs_t *r);

int Gl_08E9D0(const f3mem_t *m, f3regs_t *r)
{
    int negative = 0;
    int less = 0;
    int equal = 0;

    /* 0x08E9D0 move.l (a7)+, $178(a4) */
    wr32(m, r->a[4] + 0x178u, rd32(m, r->a[7]));
    r->a[7] += 4u;
    /* 0x08E9D4 move.l $10(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x10u);
    /* 0x08E9D8 sub.l $80(a4), d0 */
    equal = (uint32_t)(r->d[0] - rd32(m, r->a[4] + 0x80u)) == 0;
    negative = (int32_t)(r->d[0] - rd32(m, r->a[4] + 0x80u)) < 0;
    less = (int32_t)(r->d[0]) < (int32_t)(rd32(m, r->a[4] + 0x80u));
    r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x80u);
    /* 0x08E9DC bgt.w $8eb4c */
    if (!less && !equal) goto L_08EB4C;
    /* 0x08E9E0 tst.w $1c4(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c4u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c4u)) < 0;
    less = negative;
    /* 0x08E9E4 bmi.w $8ea96 */
    if (negative) goto L_08EA96;
    /* 0x08E9E8 move.l $8(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x8u);
    /* 0x08E9EC move.l $c(a4), d4 */
    r->d[4] = rd32(m, r->a[4] + 0xcu);
    /* 0x08E9F0 add.l $78(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x78u);
    /* 0x08E9F4 addi.l #$fffffb00, d2 */
    r->d[2] = r->d[2] + 0xfffffb00u;
    /* 0x08E9FA add.l $7c(a4), d4 */
    r->d[4] = r->d[4] + rd32(m, r->a[4] + 0x7cu);
    /* 0x08E9FE move.l d2, d3 */
    r->d[3] = r->d[2];
    /* 0x08EA00 move.l d4, d5 */
    r->d[5] = r->d[4];
    /* 0x08EA02 addi.l #$1900, d3 */
    r->d[3] = r->d[3] + 0x1900u;
    /* 0x08EA08 subi.l #$1900, d4 */
    r->d[4] = r->d[4] - 0x1900u;
    /* 0x08EA0E addi.l #$1f00, d5 */
    r->d[5] = r->d[5] + 0x1f00u;
    /* 0x08EA14 jsr $25676.l */
    push_long(m, r, 0x08EA1Au);
    if (rom_025676(m, r) < 0)
        return -1;
    /* 0x08EA1A move.w d1, d0 */
    equal = (uint16_t)((uint16_t)r->d[1]) == 0;
    negative = (int16_t)((uint16_t)r->d[1]) < 0;
    less = negative;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    /* 0x08EA1C beq.b $8ea3c */
    if (equal) goto L_08EA3C;
    /* 0x08EA1E (no capture reaches it yet, not counted) andi.w #$3fff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] & 0x3fffu);
    /* 0x08EA22 (no capture reaches it yet, not counted) sub.w d0, $1c4(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c4u) - (uint16_t)r->d[0]) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c4u) - (uint16_t)r->d[0]) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1c4u)) < (int16_t)((uint16_t)r->d[0]);
    wr16(m, r->a[4] + 0x1c4u, rd16(m, r->a[4] + 0x1c4u) - (uint16_t)r->d[0]);
    /* 0x08EA26 (no capture reaches it yet, not counted) bmi.w $8f2ee */
    if (negative) goto L_08F2EE;
    /* 0x08EA2A (no capture reaches it yet, not counted) tst.w $3a(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x3au)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x3au)) < 0;
    less = negative;
    /* 0x08EA2E (no capture reaches it yet, not counted) bpl.b $8ea3c */
    if (!negative) goto L_08EA3C;
    /* 0x08EA30 (no capture reaches it yet, not counted) tst.w $1d6(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d6u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d6u)) < 0;
    less = negative;
    /* 0x08EA34 (no capture reaches it yet, not counted) bpl.b $8ea3c */
    if (!negative) goto L_08EA3C;
    /* 0x08EA36 (no capture reaches it yet, not counted) move.w #$1, $1d6(a4) */
    wr16(m, r->a[4] + 0x1d6u, 0x1u);
L_08EA3C:
    /* 0x08EA3C move.l $8(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x8u);
    /* 0x08EA40 move.l $c(a4), d4 */
    r->d[4] = rd32(m, r->a[4] + 0xcu);
    /* 0x08EA44 add.l $78(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x78u);
    /* 0x08EA48 addi.l #$fffffb00, d2 */
    r->d[2] = r->d[2] + 0xfffffb00u;
    /* 0x08EA4E add.l $7c(a4), d4 */
    r->d[4] = r->d[4] + rd32(m, r->a[4] + 0x7cu);
    /* 0x08EA52 move.l d2, d3 */
    r->d[3] = r->d[2];
    /* 0x08EA54 move.l d4, d5 */
    r->d[5] = r->d[4];
    /* 0x08EA56 subi.l #$1900, d2 */
    r->d[2] = r->d[2] - 0x1900u;
    /* 0x08EA5C subi.l #$100, d3 */
    r->d[3] = r->d[3] - 0x100u;
    /* 0x08EA62 subi.l #$b00, d4 */
    r->d[4] = r->d[4] - 0xb00u;
    /* 0x08EA68 addi.l #$1900, d5 */
    r->d[5] = r->d[5] + 0x1900u;
    /* 0x08EA6E jsr $25676.l */
    push_long(m, r, 0x08EA74u);
    if (rom_025676(m, r) < 0)
        return -1;
    /* 0x08EA74 move.w d1, d0 */
    equal = (uint16_t)((uint16_t)r->d[1]) == 0;
    negative = (int16_t)((uint16_t)r->d[1]) < 0;
    less = negative;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    /* 0x08EA76 beq.b $8ea96 */
    if (equal) goto L_08EA96;
    /* 0x08EA78 (no capture reaches it yet, not counted) andi.w #$3fff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] & 0x3fffu);
    /* 0x08EA7C (no capture reaches it yet, not counted) sub.w d0, $1c4(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c4u) - (uint16_t)r->d[0]) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c4u) - (uint16_t)r->d[0]) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1c4u)) < (int16_t)((uint16_t)r->d[0]);
    wr16(m, r->a[4] + 0x1c4u, rd16(m, r->a[4] + 0x1c4u) - (uint16_t)r->d[0]);
    /* 0x08EA80 (no capture reaches it yet, not counted) bmi.w $8f2ee */
    if (negative) goto L_08F2EE;
    /* 0x08EA84 (no capture reaches it yet, not counted) tst.w $3a(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x3au)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x3au)) < 0;
    less = negative;
    /* 0x08EA88 (no capture reaches it yet, not counted) bpl.b $8ea96 */
    if (!negative) goto L_08EA96;
    /* 0x08EA8A (no capture reaches it yet, not counted) tst.w $1d6(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d6u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d6u)) < 0;
    less = negative;
    /* 0x08EA8E (no capture reaches it yet, not counted) bpl.b $8ea96 */
    if (!negative) goto L_08EA96;
    /* 0x08EA90 (no capture reaches it yet, not counted) move.w #$1, $1d6(a4) */
    wr16(m, r->a[4] + 0x1d6u, 0x1u);
L_08EA96:
    /* 0x08EA96 tst.w $1c6(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c6u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c6u)) < 0;
    less = negative;
    /* 0x08EA9A bmi.w $8eb4c */
    if (negative) goto L_08EB4C;
    /* 0x08EA9E move.l $8(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x8u);
    /* 0x08EAA2 move.l $c(a4), d4 */
    r->d[4] = rd32(m, r->a[4] + 0xcu);
    /* 0x08EAA6 sub.l $78(a4), d2 */
    r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x78u);
    /* 0x08EAAA subi.l #$fffffb00, d2 */
    r->d[2] = r->d[2] - 0xfffffb00u;
    /* 0x08EAB0 add.l $7c(a4), d4 */
    r->d[4] = r->d[4] + rd32(m, r->a[4] + 0x7cu);
    /* 0x08EAB4 move.l d2, d3 */
    r->d[3] = r->d[2];
    /* 0x08EAB6 move.l d4, d5 */
    r->d[5] = r->d[4];
    /* 0x08EAB8 subi.l #$1900, d2 */
    r->d[2] = r->d[2] - 0x1900u;
    /* 0x08EABE subi.l #$1900, d4 */
    r->d[4] = r->d[4] - 0x1900u;
    /* 0x08EAC4 addi.l #$1f00, d5 */
    r->d[5] = r->d[5] + 0x1f00u;
    /* 0x08EACA jsr $25676.l */
    push_long(m, r, 0x08EAD0u);
    if (rom_025676(m, r) < 0)
        return -1;
    /* 0x08EAD0 move.w d1, d0 */
    equal = (uint16_t)((uint16_t)r->d[1]) == 0;
    negative = (int16_t)((uint16_t)r->d[1]) < 0;
    less = negative;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    /* 0x08EAD2 beq.b $8eaf2 */
    if (equal) goto L_08EAF2;
    /* 0x08EAD4 (no capture reaches it yet, not counted) andi.w #$3fff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] & 0x3fffu);
    /* 0x08EAD8 (no capture reaches it yet, not counted) sub.w d0, $1c6(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c6u) - (uint16_t)r->d[0]) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c6u) - (uint16_t)r->d[0]) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1c6u)) < (int16_t)((uint16_t)r->d[0]);
    wr16(m, r->a[4] + 0x1c6u, rd16(m, r->a[4] + 0x1c6u) - (uint16_t)r->d[0]);
    /* 0x08EADC (no capture reaches it yet, not counted) bmi.w $8f312 */
    if (negative) goto L_08F312;
    /* 0x08EAE0 (no capture reaches it yet, not counted) tst.w $3a(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x3au)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x3au)) < 0;
    less = negative;
    /* 0x08EAE4 (no capture reaches it yet, not counted) bpl.b $8eaf2 */
    if (!negative) goto L_08EAF2;
    /* 0x08EAE6 (no capture reaches it yet, not counted) tst.w $1d8(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d8u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d8u)) < 0;
    less = negative;
    /* 0x08EAEA (no capture reaches it yet, not counted) bpl.b $8eaf2 */
    if (!negative) goto L_08EAF2;
    /* 0x08EAEC (no capture reaches it yet, not counted) move.w #$1, $1d8(a4) */
    wr16(m, r->a[4] + 0x1d8u, 0x1u);
L_08EAF2:
    /* 0x08EAF2 move.l $8(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x8u);
    /* 0x08EAF6 move.l $c(a4), d4 */
    r->d[4] = rd32(m, r->a[4] + 0xcu);
    /* 0x08EAFA sub.l $78(a4), d2 */
    r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x78u);
    /* 0x08EAFE subi.l #$fffffb00, d2 */
    r->d[2] = r->d[2] - 0xfffffb00u;
    /* 0x08EB04 add.l $7c(a4), d4 */
    r->d[4] = r->d[4] + rd32(m, r->a[4] + 0x7cu);
    /* 0x08EB08 move.l d2, d3 */
    r->d[3] = r->d[2];
    /* 0x08EB0A move.l d4, d5 */
    r->d[5] = r->d[4];
    /* 0x08EB0C addi.l #$100, d2 */
    r->d[2] = r->d[2] + 0x100u;
    /* 0x08EB12 addi.l #$1900, d3 */
    r->d[3] = r->d[3] + 0x1900u;
    /* 0x08EB18 subi.l #$b00, d4 */
    r->d[4] = r->d[4] - 0xb00u;
    /* 0x08EB1E addi.l #$1900, d5 */
    r->d[5] = r->d[5] + 0x1900u;
    /* 0x08EB24 jsr $25676.l */
    push_long(m, r, 0x08EB2Au);
    if (rom_025676(m, r) < 0)
        return -1;
    /* 0x08EB2A move.w d1, d0 */
    equal = (uint16_t)((uint16_t)r->d[1]) == 0;
    negative = (int16_t)((uint16_t)r->d[1]) < 0;
    less = negative;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    /* 0x08EB2C beq.b $8eb4c */
    if (equal) goto L_08EB4C;
    /* 0x08EB2E (no capture reaches it yet, not counted) andi.w #$3fff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] & 0x3fffu);
    /* 0x08EB32 (no capture reaches it yet, not counted) sub.w d0, $1c6(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c6u) - (uint16_t)r->d[0]) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c6u) - (uint16_t)r->d[0]) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1c6u)) < (int16_t)((uint16_t)r->d[0]);
    wr16(m, r->a[4] + 0x1c6u, rd16(m, r->a[4] + 0x1c6u) - (uint16_t)r->d[0]);
    /* 0x08EB36 (no capture reaches it yet, not counted) bmi.w $8f312 */
    if (negative) goto L_08F312;
    /* 0x08EB3A (no capture reaches it yet, not counted) tst.w $3a(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x3au)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x3au)) < 0;
    less = negative;
    /* 0x08EB3E (no capture reaches it yet, not counted) bpl.b $8eb4c */
    if (!negative) goto L_08EB4C;
    /* 0x08EB40 (no capture reaches it yet, not counted) tst.w $1d8(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d8u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d8u)) < 0;
    less = negative;
    /* 0x08EB44 (no capture reaches it yet, not counted) bpl.b $8eb4c */
    if (!negative) goto L_08EB4C;
    /* 0x08EB46 (no capture reaches it yet, not counted) move.w #$1, $1d8(a4) */
    wr16(m, r->a[4] + 0x1d8u, 0x1u);
L_08EB4C:
    /* 0x08EB4C move.w $20e(a4), d7 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[4] + 0x20eu));
    /* 0x08EB50 tst.w $1c4(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c4u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c4u)) < 0;
    less = negative;
    /* 0x08EB54 bpl.b $8eb5c */
    if (!negative) goto L_08EB5C;
    /* 0x08EB56 tst.w d7 */
    equal = (uint16_t)((uint16_t)r->d[7]) == 0;
    negative = (int16_t)((uint16_t)r->d[7]) < 0;
    less = negative;
    /* 0x08EB58 bmi.w $8ee86 */
    if (negative) goto L_08EE86;
L_08EB5C:
    /* 0x08EB5C movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08EB60 lea.l $c466c.l, a0 */
    r->a[0] = 0x0C466Cu;
    /* 0x08EB66 move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x08EB6A move.l $78(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x78u);
    /* 0x08EB6E sub.l $6c(a4), d2 */
    r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x6cu);
    /* 0x08EB72 asr.l #$2, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x2u;
    /* 0x08EB74 add.l $6c(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x6cu);
    /* 0x08EB78 add.l d2, d0 */
    r->d[0] = r->d[0] + r->d[2];
    /* 0x08EB7A move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xcu);
    /* 0x08EB7E move.l $7c(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x7cu);
    /* 0x08EB82 sub.l $70(a4), d2 */
    r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x70u);
    /* 0x08EB86 asr.l #$2, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x2u;
    /* 0x08EB88 add.l $70(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x70u);
    /* 0x08EB8C add.l d2, d1 */
    r->d[1] = r->d[1] + r->d[2];
    /* 0x08EB8E move.l $80(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x80u);
    /* 0x08EB92 sub.l $74(a4), d2 */
    r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x74u);
    /* 0x08EB96 asr.l #$2, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x2u;
    /* 0x08EB98 add.l $74(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x74u);
    /* 0x08EB9C neg.l d2 */
    r->d[2] = 0u - r->d[2];
    /* 0x08EB9E add.l $10(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x10u);
    /* 0x08EBA2 subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x08EBA8 cmpi.w #$f, d7 */
    equal = (uint16_t)((uint16_t)r->d[7] - 0xfu) == 0;
    negative = (int16_t)((uint16_t)r->d[7] - 0xfu) < 0;
    less = (int16_t)((uint16_t)r->d[7]) < (int16_t)(0xfu);
    /* 0x08EBAC beq.b $8ebba */
    if (equal) goto L_08EBBA;
    /* 0x08EBAE blt.b $8ebe8 */
    if (less) goto L_08EBE8;
    /* 0x08EBB0 (no capture reaches it yet, not counted) moveq #$1, d5 */
    r->d[5] = 0x1u;
    /* 0x08EBB2 (no capture reaches it yet, not counted) jsr $29b76.l */
    push_long(m, r, 0x08EBB8u);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x08EBB8 (no capture reaches it yet, not counted) bra.b $8ebe8 */
    goto L_08EBE8;
L_08EBBA:
    /* 0x08EBBA (no capture reaches it yet, not counted) move.w #$4c, d3 */
    r->d[3] = set_word(r->d[3], 0x4cu);
    /* 0x08EBBE (no capture reaches it yet, not counted) move.l d2, d4 */
    r->d[4] = r->d[2];
    /* 0x08EBC0 (no capture reaches it yet, not counted) asr.l #$8, d4 */
    r->d[4] = (int32_t)r->d[4] >> 0x8u;
    /* 0x08EBC2 (no capture reaches it yet, not counted) andi.l #$ffff, d4 */
    r->d[4] = r->d[4] & 0xffffu;
    /* 0x08EBC8 (no capture reaches it yet, not counted) jsr $3a606.l */
    push_long(m, r, 0x08EBCEu);
    if (rom_03A606(m, r) < 0)
        return -1;
    equal = r->a[1] == 0u;
    /* 0x08EBCE (no capture reaches it yet, not counted) beq.b $8ebe8 */
    if (equal) goto L_08EBE8;
    /* 0x08EBD0 (no capture reaches it yet, not counted) clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x08EBD4 (no capture reaches it yet, not counted) clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1cu, 0u);
    /* 0x08EBD8 (no capture reaches it yet, not counted) clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x08EBDC (no capture reaches it yet, not counted) move.w #$32, -(a7) */
    push_word(m, r, 0x32u);
    /* 0x08EBE0 (no capture reaches it yet, not counted) jsr $b562a.l */
    push_long(m, r, 0x08EBE6u);
    if (rom_0B562A(m, r) < 0)
        return -1;
    /* 0x08EBE6 (no capture reaches it yet, not counted) addq.l #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
L_08EBE8:
    /* 0x08EBE8 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08EBEC lea.l $c466c.l, a0 */
    r->a[0] = 0x0C466Cu;
    /* 0x08EBF2 move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x08EBF6 add.l $6c(a4), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x6cu);
    /* 0x08EBFA move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xcu);
    /* 0x08EBFE add.l $70(a4), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[4] + 0x70u);
    /* 0x08EC02 move.l $10(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x08EC06 sub.l $74(a4), d2 */
    r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x74u);
    /* 0x08EC0A subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x08EC10 cmpi.w #$d, d7 */
    equal = (uint16_t)((uint16_t)r->d[7] - 0xdu) == 0;
    negative = (int16_t)((uint16_t)r->d[7] - 0xdu) < 0;
    less = (int16_t)((uint16_t)r->d[7]) < (int16_t)(0xdu);
    /* 0x08EC14 beq.b $8ec22 */
    if (equal) goto L_08EC22;
    /* 0x08EC16 blt.b $8ec50 */
    if (less) goto L_08EC50;
    /* 0x08EC18 (no capture reaches it yet, not counted) moveq #$1, d5 */
    r->d[5] = 0x1u;
    /* 0x08EC1A (no capture reaches it yet, not counted) jsr $29b76.l */
    push_long(m, r, 0x08EC20u);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x08EC20 (no capture reaches it yet, not counted) bra.b $8ec50 */
    goto L_08EC50;
L_08EC22:
    /* 0x08EC22 (no capture reaches it yet, not counted) move.w #$4c, d3 */
    r->d[3] = set_word(r->d[3], 0x4cu);
    /* 0x08EC26 (no capture reaches it yet, not counted) move.l d2, d4 */
    r->d[4] = r->d[2];
    /* 0x08EC28 (no capture reaches it yet, not counted) asr.l #$8, d4 */
    r->d[4] = (int32_t)r->d[4] >> 0x8u;
    /* 0x08EC2A (no capture reaches it yet, not counted) andi.l #$ffff, d4 */
    r->d[4] = r->d[4] & 0xffffu;
    /* 0x08EC30 (no capture reaches it yet, not counted) jsr $3a606.l */
    push_long(m, r, 0x08EC36u);
    if (rom_03A606(m, r) < 0)
        return -1;
    equal = r->a[1] == 0u;
    /* 0x08EC36 (no capture reaches it yet, not counted) beq.b $8ec50 */
    if (equal) goto L_08EC50;
    /* 0x08EC38 (no capture reaches it yet, not counted) clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x08EC3C (no capture reaches it yet, not counted) clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1cu, 0u);
    /* 0x08EC40 (no capture reaches it yet, not counted) clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x08EC44 (no capture reaches it yet, not counted) move.w #$32, -(a7) */
    push_word(m, r, 0x32u);
    /* 0x08EC48 (no capture reaches it yet, not counted) jsr $b562a.l */
    push_long(m, r, 0x08EC4Eu);
    if (rom_0B562A(m, r) < 0)
        return -1;
    /* 0x08EC4E (no capture reaches it yet, not counted) addq.l #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
L_08EC50:
    /* 0x08EC50 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08EC54 lea.l $c466c.l, a0 */
    r->a[0] = 0x0C466Cu;
    /* 0x08EC5A move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x08EC5E move.l $6c(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x6cu);
    /* 0x08EC62 subi.l #$ffffe200, d2 */
    r->d[2] = r->d[2] - 0xffffe200u;
    /* 0x08EC68 move.l d2, d5 */
    r->d[5] = r->d[2];
    /* 0x08EC6A asr.l #$2, d5 */
    r->d[5] = (int32_t)r->d[5] >> 0x2u;
    /* 0x08EC6C sub.l d5, d2 */
    r->d[2] = r->d[2] - r->d[5];
    /* 0x08EC6E addi.l #$ffffe200, d2 */
    r->d[2] = r->d[2] + 0xffffe200u;
    /* 0x08EC74 add.l d2, d0 */
    r->d[0] = r->d[0] + r->d[2];
    /* 0x08EC76 move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xcu);
    /* 0x08EC7A move.l $70(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x70u);
    /* 0x08EC7E subi.l #$2800, d2 */
    r->d[2] = r->d[2] - 0x2800u;
    /* 0x08EC84 move.l d2, d5 */
    r->d[5] = r->d[2];
    /* 0x08EC86 asr.l #$2, d5 */
    r->d[5] = (int32_t)r->d[5] >> 0x2u;
    /* 0x08EC88 sub.l d5, d2 */
    r->d[2] = r->d[2] - r->d[5];
    /* 0x08EC8A addi.l #$2800, d2 */
    r->d[2] = r->d[2] + 0x2800u;
    /* 0x08EC90 add.l d2, d1 */
    r->d[1] = r->d[1] + r->d[2];
    /* 0x08EC92 move.l $74(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x74u);
    /* 0x08EC96 move.l d2, d5 */
    r->d[5] = r->d[2];
    /* 0x08EC98 asr.l #$2, d5 */
    r->d[5] = (int32_t)r->d[5] >> 0x2u;
    /* 0x08EC9A sub.l d5, d2 */
    r->d[2] = r->d[2] - r->d[5];
    /* 0x08EC9C neg.l d2 */
    r->d[2] = 0u - r->d[2];
    /* 0x08EC9E add.l $10(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x10u);
    /* 0x08ECA2 subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x08ECA8 cmpi.w #$b, d7 */
    equal = (uint16_t)((uint16_t)r->d[7] - 0xbu) == 0;
    negative = (int16_t)((uint16_t)r->d[7] - 0xbu) < 0;
    less = (int16_t)((uint16_t)r->d[7]) < (int16_t)(0xbu);
    /* 0x08ECAC beq.b $8ecba */
    if (equal) goto L_08ECBA;
    /* 0x08ECAE blt.b $8ece8 */
    if (less) goto L_08ECE8;
    /* 0x08ECB0 (no capture reaches it yet, not counted) moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x08ECB2 (no capture reaches it yet, not counted) jsr $29b76.l */
    push_long(m, r, 0x08ECB8u);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x08ECB8 (no capture reaches it yet, not counted) bra.b $8ece8 */
    goto L_08ECE8;
L_08ECBA:
    /* 0x08ECBA (no capture reaches it yet, not counted) move.w #$4c, d3 */
    r->d[3] = set_word(r->d[3], 0x4cu);
    /* 0x08ECBE (no capture reaches it yet, not counted) move.l d2, d4 */
    r->d[4] = r->d[2];
    /* 0x08ECC0 (no capture reaches it yet, not counted) asr.l #$8, d4 */
    r->d[4] = (int32_t)r->d[4] >> 0x8u;
    /* 0x08ECC2 (no capture reaches it yet, not counted) andi.l #$ffff, d4 */
    r->d[4] = r->d[4] & 0xffffu;
    /* 0x08ECC8 (no capture reaches it yet, not counted) jsr $3a606.l */
    push_long(m, r, 0x08ECCEu);
    if (rom_03A606(m, r) < 0)
        return -1;
    equal = r->a[1] == 0u;
    /* 0x08ECCE (no capture reaches it yet, not counted) beq.b $8ece8 */
    if (equal) goto L_08ECE8;
    /* 0x08ECD0 (no capture reaches it yet, not counted) clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x08ECD4 (no capture reaches it yet, not counted) clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1cu, 0u);
    /* 0x08ECD8 (no capture reaches it yet, not counted) clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x08ECDC (no capture reaches it yet, not counted) move.w #$32, -(a7) */
    push_word(m, r, 0x32u);
    /* 0x08ECE0 (no capture reaches it yet, not counted) jsr $b562a.l */
    push_long(m, r, 0x08ECE6u);
    if (rom_0B562A(m, r) < 0)
        return -1;
    /* 0x08ECE6 (no capture reaches it yet, not counted) addq.l #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
L_08ECE8:
    /* 0x08ECE8 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08ECEC lea.l $c466c.l, a0 */
    r->a[0] = 0x0C466Cu;
    /* 0x08ECF2 move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x08ECF6 move.l $6c(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x6cu);
    /* 0x08ECFA subi.l #$ffffe200, d2 */
    r->d[2] = r->d[2] - 0xffffe200u;
    /* 0x08ED00 asr.l #$1, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x1u;
    /* 0x08ED02 addi.l #$ffffe200, d2 */
    r->d[2] = r->d[2] + 0xffffe200u;
    /* 0x08ED08 add.l d2, d0 */
    r->d[0] = r->d[0] + r->d[2];
    /* 0x08ED0A move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xcu);
    /* 0x08ED0E move.l $70(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x70u);
    /* 0x08ED12 subi.l #$2800, d2 */
    r->d[2] = r->d[2] - 0x2800u;
    /* 0x08ED18 asr.l #$1, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x1u;
    /* 0x08ED1A addi.l #$2800, d2 */
    r->d[2] = r->d[2] + 0x2800u;
    /* 0x08ED20 add.l d2, d1 */
    r->d[1] = r->d[1] + r->d[2];
    /* 0x08ED22 move.l $74(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x74u);
    /* 0x08ED26 asr.l #$1, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x1u;
    /* 0x08ED28 neg.l d2 */
    r->d[2] = 0u - r->d[2];
    /* 0x08ED2A add.l $10(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x10u);
    /* 0x08ED2E subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x08ED34 cmpi.w #$8, d7 */
    equal = (uint16_t)((uint16_t)r->d[7] - 0x8u) == 0;
    negative = (int16_t)((uint16_t)r->d[7] - 0x8u) < 0;
    less = (int16_t)((uint16_t)r->d[7]) < (int16_t)(0x8u);
    /* 0x08ED38 beq.b $8ed46 */
    if (equal) goto L_08ED46;
    /* 0x08ED3A blt.b $8ed74 */
    if (less) goto L_08ED74;
    /* 0x08ED3C (no capture reaches it yet, not counted) moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x08ED3E (no capture reaches it yet, not counted) jsr $29b76.l */
    push_long(m, r, 0x08ED44u);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x08ED44 (no capture reaches it yet, not counted) bra.b $8ed74 */
    goto L_08ED74;
L_08ED46:
    /* 0x08ED46 (no capture reaches it yet, not counted) move.w #$4c, d3 */
    r->d[3] = set_word(r->d[3], 0x4cu);
    /* 0x08ED4A (no capture reaches it yet, not counted) move.l d2, d4 */
    r->d[4] = r->d[2];
    /* 0x08ED4C (no capture reaches it yet, not counted) asr.l #$8, d4 */
    r->d[4] = (int32_t)r->d[4] >> 0x8u;
    /* 0x08ED4E (no capture reaches it yet, not counted) andi.l #$ffff, d4 */
    r->d[4] = r->d[4] & 0xffffu;
    /* 0x08ED54 (no capture reaches it yet, not counted) jsr $3a606.l */
    push_long(m, r, 0x08ED5Au);
    if (rom_03A606(m, r) < 0)
        return -1;
    equal = r->a[1] == 0u;
    /* 0x08ED5A (no capture reaches it yet, not counted) beq.b $8ed74 */
    if (equal) goto L_08ED74;
    /* 0x08ED5C (no capture reaches it yet, not counted) clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x08ED60 (no capture reaches it yet, not counted) clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1cu, 0u);
    /* 0x08ED64 (no capture reaches it yet, not counted) clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x08ED68 (no capture reaches it yet, not counted) move.w #$32, -(a7) */
    push_word(m, r, 0x32u);
    /* 0x08ED6C (no capture reaches it yet, not counted) jsr $b562a.l */
    push_long(m, r, 0x08ED72u);
    if (rom_0B562A(m, r) < 0)
        return -1;
    /* 0x08ED72 (no capture reaches it yet, not counted) addq.l #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
L_08ED74:
    /* 0x08ED74 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08ED78 lea.l $c466c.l, a0 */
    r->a[0] = 0x0C466Cu;
    /* 0x08ED7E move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x08ED82 move.l $6c(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x6cu);
    /* 0x08ED86 subi.l #$ffffe200, d2 */
    r->d[2] = r->d[2] - 0xffffe200u;
    /* 0x08ED8C asr.l #$2, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x2u;
    /* 0x08ED8E addi.l #$ffffe200, d2 */
    r->d[2] = r->d[2] + 0xffffe200u;
    /* 0x08ED94 add.l d2, d0 */
    r->d[0] = r->d[0] + r->d[2];
    /* 0x08ED96 move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xcu);
    /* 0x08ED9A move.l $70(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x70u);
    /* 0x08ED9E subi.l #$2800, d2 */
    r->d[2] = r->d[2] - 0x2800u;
    /* 0x08EDA4 asr.l #$2, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x2u;
    /* 0x08EDA6 addi.l #$2800, d2 */
    r->d[2] = r->d[2] + 0x2800u;
    /* 0x08EDAC add.l d2, d1 */
    r->d[1] = r->d[1] + r->d[2];
    /* 0x08EDAE move.l $74(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x74u);
    /* 0x08EDB2 asr.l #$2, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x2u;
    /* 0x08EDB4 neg.l d2 */
    r->d[2] = 0u - r->d[2];
    /* 0x08EDB6 add.l $10(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x10u);
    /* 0x08EDBA subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x08EDC0 cmpi.w #$6, d7 */
    equal = (uint16_t)((uint16_t)r->d[7] - 0x6u) == 0;
    negative = (int16_t)((uint16_t)r->d[7] - 0x6u) < 0;
    less = (int16_t)((uint16_t)r->d[7]) < (int16_t)(0x6u);
    /* 0x08EDC4 beq.b $8edd2 */
    if (equal) goto L_08EDD2;
    /* 0x08EDC6 blt.b $8ee00 */
    if (less) goto L_08EE00;
    /* 0x08EDC8 (no capture reaches it yet, not counted) moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x08EDCA (no capture reaches it yet, not counted) jsr $29b76.l */
    push_long(m, r, 0x08EDD0u);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x08EDD0 (no capture reaches it yet, not counted) bra.b $8ee00 */
    goto L_08EE00;
L_08EDD2:
    /* 0x08EDD2 (no capture reaches it yet, not counted) move.w #$4c, d3 */
    r->d[3] = set_word(r->d[3], 0x4cu);
    /* 0x08EDD6 (no capture reaches it yet, not counted) move.l d2, d4 */
    r->d[4] = r->d[2];
    /* 0x08EDD8 (no capture reaches it yet, not counted) asr.l #$8, d4 */
    r->d[4] = (int32_t)r->d[4] >> 0x8u;
    /* 0x08EDDA (no capture reaches it yet, not counted) andi.l #$ffff, d4 */
    r->d[4] = r->d[4] & 0xffffu;
    /* 0x08EDE0 (no capture reaches it yet, not counted) jsr $3a606.l */
    push_long(m, r, 0x08EDE6u);
    if (rom_03A606(m, r) < 0)
        return -1;
    equal = r->a[1] == 0u;
    /* 0x08EDE6 (no capture reaches it yet, not counted) beq.b $8ee00 */
    if (equal) goto L_08EE00;
    /* 0x08EDE8 (no capture reaches it yet, not counted) clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x08EDEC (no capture reaches it yet, not counted) clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1cu, 0u);
    /* 0x08EDF0 (no capture reaches it yet, not counted) clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x08EDF4 (no capture reaches it yet, not counted) move.w #$32, -(a7) */
    push_word(m, r, 0x32u);
    /* 0x08EDF8 (no capture reaches it yet, not counted) jsr $b562a.l */
    push_long(m, r, 0x08EDFEu);
    if (rom_0B562A(m, r) < 0)
        return -1;
    /* 0x08EDFE (no capture reaches it yet, not counted) addq.l #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
L_08EE00:
    /* 0x08EE00 cmpi.w #$4, d7 */
    equal = (uint16_t)((uint16_t)r->d[7] - 0x4u) == 0;
    negative = (int16_t)((uint16_t)r->d[7] - 0x4u) < 0;
    less = (int16_t)((uint16_t)r->d[7]) < (int16_t)(0x4u);
    /* 0x08EE04 beq.b $8ee40 */
    if (equal) goto L_08EE40;
    /* 0x08EE06 blt.b $8ee86 */
    if (less) goto L_08EE86;
    /* 0x08EE08 (no capture reaches it yet, not counted) movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08EE0C (no capture reaches it yet, not counted) move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x08EE10 (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08EE12 (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08EE14 (no capture reaches it yet, not counted) sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - (uint16_t)r->d[6]);
    /* 0x08EE16 (no capture reaches it yet, not counted) move.w #$20, d6 */
    r->d[6] = set_word(r->d[6], 0x20u);
    /* 0x08EE1A (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08EE1C (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08EE1E (no capture reaches it yet, not counted) add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08EE20 (no capture reaches it yet, not counted) lea.l $2ee74.l, a0 */
    r->a[0] = 0x02EE74u;
    /* 0x08EE26 (no capture reaches it yet, not counted) move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x08EE2A (no capture reaches it yet, not counted) move.b (a0, d4.w), d4 */
    r->d[4] = (r->d[4] & 0xffffff00u) | (uint8_t)(rd8(m, r->a[0] + (uint32_t)((int16_t)r->d[4])));
    /* 0x08EE2E (no capture reaches it yet, not counted) subq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x1u);
    /* 0x08EE30 (no capture reaches it yet, not counted) moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x08EE32 (no capture reaches it yet, not counted) lea.l $c466c.l, a0 */
    r->a[0] = 0x0C466Cu;
    /* 0x08EE38 (no capture reaches it yet, not counted) jsr $2edcc.l */
    push_long(m, r, 0x08EE3Eu);
    if (Gl_02EDCC(m, r) < 0)
        return -1;
    /* 0x08EE3E (no capture reaches it yet, not counted) bra.b $8ee86 */
    goto L_08EE86;
L_08EE40:
    /* 0x08EE40 movem.l $8(a4), d0-d2 */
    for (unsigned i = 0; i < 3u; ++i)
        r->d[i] = rd32(m, r->a[4] + 0x8u + 4u * i);
    /* 0x08EE46 subi.l #$1e00, d0 */
    r->d[0] = r->d[0] - 0x1e00u;
    /* 0x08EE4C addi.l #$2800, d1 */
    r->d[1] = r->d[1] + 0x2800u;
    /* 0x08EE52 subi.l #$200, d2 */
    r->d[2] = r->d[2] - 0x200u;
    /* 0x08EE58 move.w #$4c, d3 */
    r->d[3] = set_word(r->d[3], 0x4cu);
    /* 0x08EE5C move.l d2, d4 */
    r->d[4] = r->d[2];
    /* 0x08EE5E asr.l #$8, d4 */
    r->d[4] = (int32_t)r->d[4] >> 0x8u;
    /* 0x08EE60 andi.l #$ffff, d4 */
    r->d[4] = r->d[4] & 0xffffu;
    /* 0x08EE66 jsr $3a606.l */
    push_long(m, r, 0x08EE6Cu);
    if (rom_03A606(m, r) < 0)
        return -1;
    equal = r->a[1] == 0u;
    /* 0x08EE6C beq.b $8ee86 */
    if (equal) goto L_08EE86;
    /* 0x08EE6E clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x08EE72 clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1cu, 0u);
    /* 0x08EE76 clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x08EE7A move.w #$32, -(a7) */
    push_word(m, r, 0x32u);
    /* 0x08EE7E jsr $b562a.l */
    push_long(m, r, 0x08EE84u);
    if (rom_0B562A(m, r) < 0)
        return -1;
    /* 0x08EE84 addq.l #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
L_08EE86:
    /* 0x08EE86 move.w $210(a4), d7 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[4] + 0x210u));
    /* 0x08EE8A tst.w $1c6(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c6u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c6u)) < 0;
    less = negative;
    /* 0x08EE8E bpl.b $8ee96 */
    if (!negative) goto L_08EE96;
    /* 0x08EE90 tst.w d7 */
    equal = (uint16_t)((uint16_t)r->d[7]) == 0;
    negative = (int16_t)((uint16_t)r->d[7]) < 0;
    less = negative;
    /* 0x08EE92 bmi.w $8f1c0 */
    if (negative) goto L_08F1C0;
L_08EE96:
    /* 0x08EE96 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08EE9A lea.l $c466c.l, a0 */
    r->a[0] = 0x0C466Cu;
    /* 0x08EEA0 move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x08EEA4 move.l $78(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x78u);
    /* 0x08EEA8 sub.l $6c(a4), d2 */
    r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x6cu);
    /* 0x08EEAC asr.l #$2, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x2u;
    /* 0x08EEAE add.l $6c(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x6cu);
    /* 0x08EEB2 sub.l d2, d0 */
    r->d[0] = r->d[0] - r->d[2];
    /* 0x08EEB4 move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xcu);
    /* 0x08EEB8 move.l $7c(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x7cu);
    /* 0x08EEBC sub.l $70(a4), d2 */
    r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x70u);
    /* 0x08EEC0 asr.l #$2, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x2u;
    /* 0x08EEC2 add.l $70(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x70u);
    /* 0x08EEC6 add.l d2, d1 */
    r->d[1] = r->d[1] + r->d[2];
    /* 0x08EEC8 move.l $80(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x80u);
    /* 0x08EECC sub.l $74(a4), d2 */
    r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x74u);
    /* 0x08EED0 asr.l #$2, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x2u;
    /* 0x08EED2 add.l $74(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x74u);
    /* 0x08EED6 neg.l d2 */
    r->d[2] = 0u - r->d[2];
    /* 0x08EED8 add.l $10(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x10u);
    /* 0x08EEDC subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x08EEE2 cmpi.w #$f, d7 */
    equal = (uint16_t)((uint16_t)r->d[7] - 0xfu) == 0;
    negative = (int16_t)((uint16_t)r->d[7] - 0xfu) < 0;
    less = (int16_t)((uint16_t)r->d[7]) < (int16_t)(0xfu);
    /* 0x08EEE6 beq.b $8eef4 */
    if (equal) goto L_08EEF4;
    /* 0x08EEE8 blt.b $8ef22 */
    if (less) goto L_08EF22;
    /* 0x08EEEA (no capture reaches it yet, not counted) moveq #$1, d5 */
    r->d[5] = 0x1u;
    /* 0x08EEEC (no capture reaches it yet, not counted) jsr $29b76.l */
    push_long(m, r, 0x08EEF2u);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x08EEF2 (no capture reaches it yet, not counted) bra.b $8ef22 */
    goto L_08EF22;
L_08EEF4:
    /* 0x08EEF4 (no capture reaches it yet, not counted) move.w #$4c, d3 */
    r->d[3] = set_word(r->d[3], 0x4cu);
    /* 0x08EEF8 (no capture reaches it yet, not counted) move.l d2, d4 */
    r->d[4] = r->d[2];
    /* 0x08EEFA (no capture reaches it yet, not counted) asr.l #$8, d4 */
    r->d[4] = (int32_t)r->d[4] >> 0x8u;
    /* 0x08EEFC (no capture reaches it yet, not counted) andi.l #$ffff, d4 */
    r->d[4] = r->d[4] & 0xffffu;
    /* 0x08EF02 (no capture reaches it yet, not counted) jsr $3a606.l */
    push_long(m, r, 0x08EF08u);
    if (rom_03A606(m, r) < 0)
        return -1;
    equal = r->a[1] == 0u;
    /* 0x08EF08 (no capture reaches it yet, not counted) beq.b $8ef22 */
    if (equal) goto L_08EF22;
    /* 0x08EF0A (no capture reaches it yet, not counted) clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x08EF0E (no capture reaches it yet, not counted) clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1cu, 0u);
    /* 0x08EF12 (no capture reaches it yet, not counted) clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x08EF16 (no capture reaches it yet, not counted) move.w #$32, -(a7) */
    push_word(m, r, 0x32u);
    /* 0x08EF1A (no capture reaches it yet, not counted) jsr $b562a.l */
    push_long(m, r, 0x08EF20u);
    if (rom_0B562A(m, r) < 0)
        return -1;
    /* 0x08EF20 (no capture reaches it yet, not counted) addq.l #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
L_08EF22:
    /* 0x08EF22 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08EF26 lea.l $c466c.l, a0 */
    r->a[0] = 0x0C466Cu;
    /* 0x08EF2C move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x08EF30 sub.l $6c(a4), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x6cu);
    /* 0x08EF34 move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xcu);
    /* 0x08EF38 add.l $70(a4), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[4] + 0x70u);
    /* 0x08EF3C move.l $10(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x08EF40 sub.l $74(a4), d2 */
    r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x74u);
    /* 0x08EF44 subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x08EF4A cmpi.w #$d, d7 */
    equal = (uint16_t)((uint16_t)r->d[7] - 0xdu) == 0;
    negative = (int16_t)((uint16_t)r->d[7] - 0xdu) < 0;
    less = (int16_t)((uint16_t)r->d[7]) < (int16_t)(0xdu);
    /* 0x08EF4E beq.b $8ef5c */
    if (equal) goto L_08EF5C;
    /* 0x08EF50 blt.b $8ef8a */
    if (less) goto L_08EF8A;
    /* 0x08EF52 (no capture reaches it yet, not counted) moveq #$1, d5 */
    r->d[5] = 0x1u;
    /* 0x08EF54 (no capture reaches it yet, not counted) jsr $29b76.l */
    push_long(m, r, 0x08EF5Au);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x08EF5A (no capture reaches it yet, not counted) bra.b $8ef8a */
    goto L_08EF8A;
L_08EF5C:
    /* 0x08EF5C (no capture reaches it yet, not counted) move.w #$4c, d3 */
    r->d[3] = set_word(r->d[3], 0x4cu);
    /* 0x08EF60 (no capture reaches it yet, not counted) move.l d2, d4 */
    r->d[4] = r->d[2];
    /* 0x08EF62 (no capture reaches it yet, not counted) asr.l #$8, d4 */
    r->d[4] = (int32_t)r->d[4] >> 0x8u;
    /* 0x08EF64 (no capture reaches it yet, not counted) andi.l #$ffff, d4 */
    r->d[4] = r->d[4] & 0xffffu;
    /* 0x08EF6A (no capture reaches it yet, not counted) jsr $3a606.l */
    push_long(m, r, 0x08EF70u);
    if (rom_03A606(m, r) < 0)
        return -1;
    equal = r->a[1] == 0u;
    /* 0x08EF70 (no capture reaches it yet, not counted) beq.b $8ef8a */
    if (equal) goto L_08EF8A;
    /* 0x08EF72 (no capture reaches it yet, not counted) clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x08EF76 (no capture reaches it yet, not counted) clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1cu, 0u);
    /* 0x08EF7A (no capture reaches it yet, not counted) clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x08EF7E (no capture reaches it yet, not counted) move.w #$32, -(a7) */
    push_word(m, r, 0x32u);
    /* 0x08EF82 (no capture reaches it yet, not counted) jsr $b562a.l */
    push_long(m, r, 0x08EF88u);
    if (rom_0B562A(m, r) < 0)
        return -1;
    /* 0x08EF88 (no capture reaches it yet, not counted) addq.l #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
L_08EF8A:
    /* 0x08EF8A movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08EF8E lea.l $c466c.l, a0 */
    r->a[0] = 0x0C466Cu;
    /* 0x08EF94 move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x08EF98 move.l $6c(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x6cu);
    /* 0x08EF9C subi.l #$ffffe200, d2 */
    r->d[2] = r->d[2] - 0xffffe200u;
    /* 0x08EFA2 move.l d2, d5 */
    r->d[5] = r->d[2];
    /* 0x08EFA4 asr.l #$2, d5 */
    r->d[5] = (int32_t)r->d[5] >> 0x2u;
    /* 0x08EFA6 sub.l d5, d2 */
    r->d[2] = r->d[2] - r->d[5];
    /* 0x08EFA8 addi.l #$ffffe200, d2 */
    r->d[2] = r->d[2] + 0xffffe200u;
    /* 0x08EFAE sub.l d2, d0 */
    r->d[0] = r->d[0] - r->d[2];
    /* 0x08EFB0 move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xcu);
    /* 0x08EFB4 move.l $70(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x70u);
    /* 0x08EFB8 subi.l #$2800, d2 */
    r->d[2] = r->d[2] - 0x2800u;
    /* 0x08EFBE move.l d2, d5 */
    r->d[5] = r->d[2];
    /* 0x08EFC0 asr.l #$2, d5 */
    r->d[5] = (int32_t)r->d[5] >> 0x2u;
    /* 0x08EFC2 sub.l d5, d2 */
    r->d[2] = r->d[2] - r->d[5];
    /* 0x08EFC4 addi.l #$2800, d2 */
    r->d[2] = r->d[2] + 0x2800u;
    /* 0x08EFCA add.l d2, d1 */
    r->d[1] = r->d[1] + r->d[2];
    /* 0x08EFCC move.l $74(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x74u);
    /* 0x08EFD0 move.l d2, d5 */
    r->d[5] = r->d[2];
    /* 0x08EFD2 asr.l #$2, d5 */
    r->d[5] = (int32_t)r->d[5] >> 0x2u;
    /* 0x08EFD4 sub.l d5, d2 */
    r->d[2] = r->d[2] - r->d[5];
    /* 0x08EFD6 neg.l d2 */
    r->d[2] = 0u - r->d[2];
    /* 0x08EFD8 add.l $10(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x10u);
    /* 0x08EFDC subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x08EFE2 cmpi.w #$b, d7 */
    equal = (uint16_t)((uint16_t)r->d[7] - 0xbu) == 0;
    negative = (int16_t)((uint16_t)r->d[7] - 0xbu) < 0;
    less = (int16_t)((uint16_t)r->d[7]) < (int16_t)(0xbu);
    /* 0x08EFE6 beq.b $8eff4 */
    if (equal) goto L_08EFF4;
    /* 0x08EFE8 blt.b $8f022 */
    if (less) goto L_08F022;
    /* 0x08EFEA (no capture reaches it yet, not counted) moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x08EFEC (no capture reaches it yet, not counted) jsr $29b76.l */
    push_long(m, r, 0x08EFF2u);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x08EFF2 (no capture reaches it yet, not counted) bra.b $8f022 */
    goto L_08F022;
L_08EFF4:
    /* 0x08EFF4 (no capture reaches it yet, not counted) move.w #$4c, d3 */
    r->d[3] = set_word(r->d[3], 0x4cu);
    /* 0x08EFF8 (no capture reaches it yet, not counted) move.l d2, d4 */
    r->d[4] = r->d[2];
    /* 0x08EFFA (no capture reaches it yet, not counted) asr.l #$8, d4 */
    r->d[4] = (int32_t)r->d[4] >> 0x8u;
    /* 0x08EFFC (no capture reaches it yet, not counted) andi.l #$ffff, d4 */
    r->d[4] = r->d[4] & 0xffffu;
    /* 0x08F002 (no capture reaches it yet, not counted) jsr $3a606.l */
    push_long(m, r, 0x08F008u);
    if (rom_03A606(m, r) < 0)
        return -1;
    equal = r->a[1] == 0u;
    /* 0x08F008 (no capture reaches it yet, not counted) beq.b $8f022 */
    if (equal) goto L_08F022;
    /* 0x08F00A (no capture reaches it yet, not counted) clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x08F00E (no capture reaches it yet, not counted) clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1cu, 0u);
    /* 0x08F012 (no capture reaches it yet, not counted) clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x08F016 (no capture reaches it yet, not counted) move.w #$32, -(a7) */
    push_word(m, r, 0x32u);
    /* 0x08F01A (no capture reaches it yet, not counted) jsr $b562a.l */
    push_long(m, r, 0x08F020u);
    if (rom_0B562A(m, r) < 0)
        return -1;
    /* 0x08F020 (no capture reaches it yet, not counted) addq.l #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
L_08F022:
    /* 0x08F022 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08F026 lea.l $c466c.l, a0 */
    r->a[0] = 0x0C466Cu;
    /* 0x08F02C move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x08F030 move.l $6c(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x6cu);
    /* 0x08F034 subi.l #$ffffe200, d2 */
    r->d[2] = r->d[2] - 0xffffe200u;
    /* 0x08F03A asr.l #$1, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x1u;
    /* 0x08F03C addi.l #$ffffe200, d2 */
    r->d[2] = r->d[2] + 0xffffe200u;
    /* 0x08F042 sub.l d2, d0 */
    r->d[0] = r->d[0] - r->d[2];
    /* 0x08F044 move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xcu);
    /* 0x08F048 move.l $70(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x70u);
    /* 0x08F04C subi.l #$2800, d2 */
    r->d[2] = r->d[2] - 0x2800u;
    /* 0x08F052 asr.l #$1, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x1u;
    /* 0x08F054 addi.l #$2800, d2 */
    r->d[2] = r->d[2] + 0x2800u;
    /* 0x08F05A add.l d2, d1 */
    r->d[1] = r->d[1] + r->d[2];
    /* 0x08F05C move.l $74(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x74u);
    /* 0x08F060 asr.l #$1, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x1u;
    /* 0x08F062 neg.l d2 */
    r->d[2] = 0u - r->d[2];
    /* 0x08F064 add.l $10(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x10u);
    /* 0x08F068 subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x08F06E cmpi.w #$8, d7 */
    equal = (uint16_t)((uint16_t)r->d[7] - 0x8u) == 0;
    negative = (int16_t)((uint16_t)r->d[7] - 0x8u) < 0;
    less = (int16_t)((uint16_t)r->d[7]) < (int16_t)(0x8u);
    /* 0x08F072 beq.b $8f080 */
    if (equal) goto L_08F080;
    /* 0x08F074 blt.b $8f0ae */
    if (less) goto L_08F0AE;
    /* 0x08F076 (no capture reaches it yet, not counted) moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x08F078 (no capture reaches it yet, not counted) jsr $29b76.l */
    push_long(m, r, 0x08F07Eu);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x08F07E (no capture reaches it yet, not counted) bra.b $8f0ae */
    goto L_08F0AE;
L_08F080:
    /* 0x08F080 (no capture reaches it yet, not counted) move.w #$4c, d3 */
    r->d[3] = set_word(r->d[3], 0x4cu);
    /* 0x08F084 (no capture reaches it yet, not counted) move.l d2, d4 */
    r->d[4] = r->d[2];
    /* 0x08F086 (no capture reaches it yet, not counted) asr.l #$8, d4 */
    r->d[4] = (int32_t)r->d[4] >> 0x8u;
    /* 0x08F088 (no capture reaches it yet, not counted) andi.l #$ffff, d4 */
    r->d[4] = r->d[4] & 0xffffu;
    /* 0x08F08E (no capture reaches it yet, not counted) jsr $3a606.l */
    push_long(m, r, 0x08F094u);
    if (rom_03A606(m, r) < 0)
        return -1;
    equal = r->a[1] == 0u;
    /* 0x08F094 (no capture reaches it yet, not counted) beq.b $8f0ae */
    if (equal) goto L_08F0AE;
    /* 0x08F096 (no capture reaches it yet, not counted) clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x08F09A (no capture reaches it yet, not counted) clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1cu, 0u);
    /* 0x08F09E (no capture reaches it yet, not counted) clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x08F0A2 (no capture reaches it yet, not counted) move.w #$32, -(a7) */
    push_word(m, r, 0x32u);
    /* 0x08F0A6 (no capture reaches it yet, not counted) jsr $b562a.l */
    push_long(m, r, 0x08F0ACu);
    if (rom_0B562A(m, r) < 0)
        return -1;
    /* 0x08F0AC (no capture reaches it yet, not counted) addq.l #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
L_08F0AE:
    /* 0x08F0AE movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08F0B2 lea.l $c466c.l, a0 */
    r->a[0] = 0x0C466Cu;
    /* 0x08F0B8 move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x08F0BC move.l $6c(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x6cu);
    /* 0x08F0C0 subi.l #$ffffe200, d2 */
    r->d[2] = r->d[2] - 0xffffe200u;
    /* 0x08F0C6 asr.l #$2, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x2u;
    /* 0x08F0C8 addi.l #$ffffe200, d2 */
    r->d[2] = r->d[2] + 0xffffe200u;
    /* 0x08F0CE sub.l d2, d0 */
    r->d[0] = r->d[0] - r->d[2];
    /* 0x08F0D0 move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xcu);
    /* 0x08F0D4 move.l $70(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x70u);
    /* 0x08F0D8 subi.l #$2800, d2 */
    r->d[2] = r->d[2] - 0x2800u;
    /* 0x08F0DE asr.l #$2, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x2u;
    /* 0x08F0E0 addi.l #$2800, d2 */
    r->d[2] = r->d[2] + 0x2800u;
    /* 0x08F0E6 add.l d2, d1 */
    r->d[1] = r->d[1] + r->d[2];
    /* 0x08F0E8 move.l $74(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x74u);
    /* 0x08F0EC asr.l #$2, d2 */
    r->d[2] = (int32_t)r->d[2] >> 0x2u;
    /* 0x08F0EE neg.l d2 */
    r->d[2] = 0u - r->d[2];
    /* 0x08F0F0 add.l $10(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x10u);
    /* 0x08F0F4 subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x08F0FA cmpi.w #$6, d7 */
    equal = (uint16_t)((uint16_t)r->d[7] - 0x6u) == 0;
    negative = (int16_t)((uint16_t)r->d[7] - 0x6u) < 0;
    less = (int16_t)((uint16_t)r->d[7]) < (int16_t)(0x6u);
    /* 0x08F0FE beq.b $8f10c */
    if (equal) goto L_08F10C;
    /* 0x08F100 blt.b $8f13a */
    if (less) goto L_08F13A;
    /* 0x08F102 (no capture reaches it yet, not counted) moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x08F104 (no capture reaches it yet, not counted) jsr $29b76.l */
    push_long(m, r, 0x08F10Au);
    if (Gl_029B76(m, r) < 0)
        return -1;
    /* 0x08F10A (no capture reaches it yet, not counted) bra.b $8f13a */
    goto L_08F13A;
L_08F10C:
    /* 0x08F10C (no capture reaches it yet, not counted) move.w #$4c, d3 */
    r->d[3] = set_word(r->d[3], 0x4cu);
    /* 0x08F110 (no capture reaches it yet, not counted) move.l d2, d4 */
    r->d[4] = r->d[2];
    /* 0x08F112 (no capture reaches it yet, not counted) asr.l #$8, d4 */
    r->d[4] = (int32_t)r->d[4] >> 0x8u;
    /* 0x08F114 (no capture reaches it yet, not counted) andi.l #$ffff, d4 */
    r->d[4] = r->d[4] & 0xffffu;
    /* 0x08F11A (no capture reaches it yet, not counted) jsr $3a606.l */
    push_long(m, r, 0x08F120u);
    if (rom_03A606(m, r) < 0)
        return -1;
    equal = r->a[1] == 0u;
    /* 0x08F120 (no capture reaches it yet, not counted) beq.b $8f13a */
    if (equal) goto L_08F13A;
    /* 0x08F122 (no capture reaches it yet, not counted) clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x08F126 (no capture reaches it yet, not counted) clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1cu, 0u);
    /* 0x08F12A (no capture reaches it yet, not counted) clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x08F12E (no capture reaches it yet, not counted) move.w #$32, -(a7) */
    push_word(m, r, 0x32u);
    /* 0x08F132 (no capture reaches it yet, not counted) jsr $b562a.l */
    push_long(m, r, 0x08F138u);
    if (rom_0B562A(m, r) < 0)
        return -1;
    /* 0x08F138 (no capture reaches it yet, not counted) addq.l #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
L_08F13A:
    /* 0x08F13A cmpi.w #$4, d7 */
    equal = (uint16_t)((uint16_t)r->d[7] - 0x4u) == 0;
    negative = (int16_t)((uint16_t)r->d[7] - 0x4u) < 0;
    less = (int16_t)((uint16_t)r->d[7]) < (int16_t)(0x4u);
    /* 0x08F13E beq.b $8f17a */
    if (equal) goto L_08F17A;
    /* 0x08F140 blt.b $8f1c0 */
    if (less) goto L_08F1C0;
    /* 0x08F142 (no capture reaches it yet, not counted) movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08F146 (no capture reaches it yet, not counted) move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x08F14A (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08F14C (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08F14E (no capture reaches it yet, not counted) add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x08F150 (no capture reaches it yet, not counted) move.w #$20, d6 */
    r->d[6] = set_word(r->d[6], 0x20u);
    /* 0x08F154 (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08F156 (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08F158 (no capture reaches it yet, not counted) add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08F15A (no capture reaches it yet, not counted) lea.l $2ee74.l, a0 */
    r->a[0] = 0x02EE74u;
    /* 0x08F160 (no capture reaches it yet, not counted) move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x08F164 (no capture reaches it yet, not counted) move.b (a0, d4.w), d4 */
    r->d[4] = (r->d[4] & 0xffffff00u) | (uint8_t)(rd8(m, r->a[0] + (uint32_t)((int16_t)r->d[4])));
    /* 0x08F168 (no capture reaches it yet, not counted) subq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x1u);
    /* 0x08F16A (no capture reaches it yet, not counted) moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x08F16C (no capture reaches it yet, not counted) lea.l $c466c.l, a0 */
    r->a[0] = 0x0C466Cu;
    /* 0x08F172 (no capture reaches it yet, not counted) jsr $2edcc.l */
    push_long(m, r, 0x08F178u);
    if (Gl_02EDCC(m, r) < 0)
        return -1;
    /* 0x08F178 (no capture reaches it yet, not counted) bra.b $8f1c0 */
    goto L_08F1C0;
L_08F17A:
    /* 0x08F17A movem.l $8(a4), d0-d2 */
    for (unsigned i = 0; i < 3u; ++i)
        r->d[i] = rd32(m, r->a[4] + 0x8u + 4u * i);
    /* 0x08F180 addi.l #$1e00, d0 */
    r->d[0] = r->d[0] + 0x1e00u;
    /* 0x08F186 addi.l #$2800, d1 */
    r->d[1] = r->d[1] + 0x2800u;
    /* 0x08F18C subi.l #$200, d2 */
    r->d[2] = r->d[2] - 0x200u;
    /* 0x08F192 move.w #$4c, d3 */
    r->d[3] = set_word(r->d[3], 0x4cu);
    /* 0x08F196 move.l d2, d4 */
    r->d[4] = r->d[2];
    /* 0x08F198 asr.l #$8, d4 */
    r->d[4] = (int32_t)r->d[4] >> 0x8u;
    /* 0x08F19A andi.l #$ffff, d4 */
    r->d[4] = r->d[4] & 0xffffu;
    /* 0x08F1A0 jsr $3a606.l */
    push_long(m, r, 0x08F1A6u);
    if (rom_03A606(m, r) < 0)
        return -1;
    equal = r->a[1] == 0u;
    /* 0x08F1A6 beq.b $8f1c0 */
    if (equal) goto L_08F1C0;
    /* 0x08F1A8 clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x08F1AC clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1cu, 0u);
    /* 0x08F1B0 clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x08F1B4 move.w #$32, -(a7) */
    push_word(m, r, 0x32u);
    /* 0x08F1B8 jsr $b562a.l */
    push_long(m, r, 0x08F1BEu);
    if (rom_0B562A(m, r) < 0)
        return -1;
    /* 0x08F1BE addq.l #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
L_08F1C0:
    /* 0x08F1C0 tst.l $74(a4) */
    equal = (uint32_t)(rd32(m, r->a[4] + 0x74u)) == 0;
    negative = (int32_t)(rd32(m, r->a[4] + 0x74u)) < 0;
    less = negative;
    /* 0x08F1C4 bne.w $8f21e */
    if (!equal) goto L_08F21E;
    /* 0x08F1C8 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08F1CC move.w #$1b, d6 */
    r->d[6] = set_word(r->d[6], 0x1bu);
    /* 0x08F1D0 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08F1D2 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08F1D4 sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - (uint16_t)r->d[6]);
    /* 0x08F1D6 move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x08F1DA lea.l $2ee74.l, a0 */
    r->a[0] = 0x02EE74u;
    /* 0x08F1E0 move.b (a0, d4.w), d4 */
    r->d[4] = (r->d[4] & 0xffffff00u) | (uint8_t)(rd8(m, r->a[0] + (uint32_t)((int16_t)r->d[4])));
    /* 0x08F1E4 subq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x2u);
    /* 0x08F1E6 moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x08F1E8 lea.l $c463c.l, a0 */
    r->a[0] = 0x0C463Cu;
    /* 0x08F1EE jsr $2edcc.l */
    push_long(m, r, 0x08F1F4u);
    if (Gl_02EDCC(m, r) < 0)
        return -1;
    /* 0x08F1F4 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08F1F8 move.w #$1a, d6 */
    r->d[6] = set_word(r->d[6], 0x1au);
    /* 0x08F1FC muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08F1FE asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08F200 add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x08F202 move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x08F206 lea.l $2ee74.l, a0 */
    r->a[0] = 0x02EE74u;
    /* 0x08F20C move.b (a0, d4.w), d4 */
    r->d[4] = (r->d[4] & 0xffffff00u) | (uint8_t)(rd8(m, r->a[0] + (uint32_t)((int16_t)r->d[4])));
    /* 0x08F210 subq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x2u);
    /* 0x08F212 moveq #$4, d5 */
    r->d[5] = 0x4u;
    /* 0x08F214 lea.l $c463c.l, a0 */
    r->a[0] = 0x0C463Cu;
    /* 0x08F21A bra.w $8f2e8 */
    goto L_08F2E8;
L_08F21E:
    /* 0x08F21E tst.w $1c4(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c4u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c4u)) < 0;
    less = negative;
    /* 0x08F222 bpl.b $8f22e */
    if (!negative) goto L_08F22E;
    /* 0x08F224 tst.w $20e(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x20eu)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x20eu)) < 0;
    less = negative;
    /* 0x08F228 bmi.b $8f282 */
    if (negative) goto L_08F282;
    /* 0x08F22A subq.w #$1, $20e(a4) */
    wr16(m, r->a[4] + 0x20eu, rd16(m, r->a[4] + 0x20eu) - 0x1u);
L_08F22E:
    /* 0x08F22E movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08F232 lea.l $c463c.l, a0 */
    r->a[0] = 0x0C463Cu;
    /* 0x08F238 movem.l $8(a4), d0-d2 */
    for (unsigned i = 0; i < 3u; ++i)
        r->d[i] = rd32(m, r->a[4] + 0x8u + 4u * i);
    /* 0x08F23E add.l $78(a4), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x78u);
    /* 0x08F242 addi.l #$fffffb00, d0 */
    r->d[0] = r->d[0] + 0xfffffb00u;
    /* 0x08F248 add.l $7c(a4), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[4] + 0x7cu);
    /* 0x08F24C subi.l #$200, d2 */
    r->d[2] = r->d[2] - 0x200u;
    /* 0x08F252 sub.l $80(a4), d2 */
    equal = (uint32_t)(r->d[2] - rd32(m, r->a[4] + 0x80u)) == 0;
    negative = (int32_t)(r->d[2] - rd32(m, r->a[4] + 0x80u)) < 0;
    less = (int32_t)(r->d[2]) < (int32_t)(rd32(m, r->a[4] + 0x80u));
    r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x80u);
    /* 0x08F256 bpl.b $8f25a */
    if (!negative) goto L_08F25A;
    /* 0x08F258 moveq #$0, d2 */
    r->d[2] = 0x0u;
L_08F25A:
    /* 0x08F25A cmpi.w #$2, d3 */
    equal = (uint16_t)((uint16_t)r->d[3] - 0x2u) == 0;
    negative = (int16_t)((uint16_t)r->d[3] - 0x2u) < 0;
    less = (int16_t)((uint16_t)r->d[3]) < (int16_t)(0x2u);
    /* 0x08F25E beq.b $8f278 */
    if (equal) goto L_08F278;
    /* 0x08F260 tst.l d2 */
    equal = (uint32_t)(r->d[2]) == 0;
    negative = (int32_t)(r->d[2]) < 0;
    less = negative;
    /* 0x08F262 bne.b $8f268 */
    if (!equal) goto L_08F268;
    /* 0x08F264 move.w #$8c, d3 */
    r->d[3] = set_word(r->d[3], 0x8cu);
L_08F268:
    /* 0x08F268 tst.w $1d6(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d6u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d6u)) < 0;
    less = negative;
    /* 0x08F26C bmi.b $8f278 */
    if (negative) goto L_08F278;
    /* 0x08F26E subq.w #$1, $1d6(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d6u) - 0x1u) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d6u) - 0x1u) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1d6u)) < (int16_t)(0x1u);
    wr16(m, r->a[4] + 0x1d6u, rd16(m, r->a[4] + 0x1d6u) - 0x1u);
    /* 0x08F272 bmi.b $8f278 */
    if (negative) goto L_08F278;
    /* 0x08F274 move.w #$2, d3 */
    r->d[3] = set_word(r->d[3], 0x2u);
L_08F278:
    /* 0x08F278 move.w $184(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x184u));
    /* 0x08F27C jsr $29bd8.l */
    push_long(m, r, 0x08F282u);
    if (Gl_029BD8(m, r) < 0)
        return -1;
L_08F282:
    /* 0x08F282 tst.w $1c6(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c6u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c6u)) < 0;
    less = negative;
    /* 0x08F286 bpl.b $8f292 */
    if (!negative) goto L_08F292;
    /* 0x08F288 (no capture reaches it yet, not counted) tst.w $210(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x210u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x210u)) < 0;
    less = negative;
    /* 0x08F28C (no capture reaches it yet, not counted) bmi.b $8f2e8 */
    if (negative) goto L_08F2E8;
    /* 0x08F28E (no capture reaches it yet, not counted) subq.w #$1, $210(a4) */
    wr16(m, r->a[4] + 0x210u, rd16(m, r->a[4] + 0x210u) - 0x1u);
L_08F292:
    /* 0x08F292 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08F296 lea.l $c463c.l, a0 */
    r->a[0] = 0x0C463Cu;
    /* 0x08F29C movem.l $8(a4), d0-d2 */
    for (unsigned i = 0; i < 3u; ++i)
        r->d[i] = rd32(m, r->a[4] + 0x8u + 4u * i);
    /* 0x08F2A2 sub.l $78(a4), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x78u);
    /* 0x08F2A6 subi.l #$fffffb00, d0 */
    r->d[0] = r->d[0] - 0xfffffb00u;
    /* 0x08F2AC add.l $7c(a4), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[4] + 0x7cu);
    /* 0x08F2B0 subi.l #$200, d2 */
    r->d[2] = r->d[2] - 0x200u;
    /* 0x08F2B6 sub.l $80(a4), d2 */
    equal = (uint32_t)(r->d[2] - rd32(m, r->a[4] + 0x80u)) == 0;
    negative = (int32_t)(r->d[2] - rd32(m, r->a[4] + 0x80u)) < 0;
    less = (int32_t)(r->d[2]) < (int32_t)(rd32(m, r->a[4] + 0x80u));
    r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x80u);
    /* 0x08F2BA bpl.b $8f2be */
    if (!negative) goto L_08F2BE;
    /* 0x08F2BC moveq #$0, d2 */
    r->d[2] = 0x0u;
L_08F2BE:
    /* 0x08F2BE cmpi.w #$2, d3 */
    equal = (uint16_t)((uint16_t)r->d[3] - 0x2u) == 0;
    negative = (int16_t)((uint16_t)r->d[3] - 0x2u) < 0;
    less = (int16_t)((uint16_t)r->d[3]) < (int16_t)(0x2u);
    /* 0x08F2C2 beq.b $8f2dc */
    if (equal) goto L_08F2DC;
    /* 0x08F2C4 tst.l d2 */
    equal = (uint32_t)(r->d[2]) == 0;
    negative = (int32_t)(r->d[2]) < 0;
    less = negative;
    /* 0x08F2C6 bne.b $8f2cc */
    if (!equal) goto L_08F2CC;
    /* 0x08F2C8 move.w #$8c, d3 */
    r->d[3] = set_word(r->d[3], 0x8cu);
L_08F2CC:
    /* 0x08F2CC tst.w $1d8(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d8u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d8u)) < 0;
    less = negative;
    /* 0x08F2D0 bmi.b $8f2dc */
    if (negative) goto L_08F2DC;
    /* 0x08F2D2 subq.w #$1, $1d8(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d8u) - 0x1u) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d8u) - 0x1u) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1d8u)) < (int16_t)(0x1u);
    wr16(m, r->a[4] + 0x1d8u, rd16(m, r->a[4] + 0x1d8u) - 0x1u);
    /* 0x08F2D6 bmi.b $8f2dc */
    if (negative) goto L_08F2DC;
    /* 0x08F2D8 (no capture reaches it yet, not counted) move.w #$2, d3 */
    r->d[3] = set_word(r->d[3], 0x2u);
L_08F2DC:
    /* 0x08F2DC moveq #$4, d5 */
    r->d[5] = 0x4u;
    /* 0x08F2DE add.w $184(a4), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] + rd16(m, r->a[4] + 0x184u));
    /* 0x08F2E2 jsr $29bd8.l */
    push_long(m, r, 0x08F2E8u);
    if (Gl_029BD8(m, r) < 0)
        return -1;
L_08F2E8:
    /* 0x08F2E8 movea.l $178(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x178u);
    /* 0x08F2EC jmp (a0) */
    return 0;
L_08F2EE:
    /* 0x08F2EE (no capture reaches it yet, not counted) move.l #$10000, d0 */
    r->d[0] = 0x10000u;
    /* 0x08F2F4 (no capture reaches it yet, not counted) jsr $1f24.l */
    push_long(m, r, 0x08F2FAu);
    if (Gl_001F24(m, r) < 0)
        return -1;
    /* 0x08F2FA (no capture reaches it yet, not counted) bclr.b #$0, $23f(a4) */
    wr8(m, r->a[4] + 0x23fu, rd8(m, r->a[4] + 0x23fu) & ~(1u << (0x0u & 7u)));
    /* 0x08F300 (no capture reaches it yet, not counted) move.w #$1, d0 */
    r->d[0] = set_word(r->d[0], 0x1u);
    /* 0x08F304 (no capture reaches it yet, not counted) lea.l $910c6(pc), a0 */
    r->a[0] = 0x0910C6u;
    /* 0x08F308 (no capture reaches it yet, not counted) jsr $3bbaa.l */
    return -1; /* Untranslated call to 0x03BBAA. */
    /* 0x08F30E (no capture reaches it yet, not counted) bra.w $8ea96 */
    goto L_08EA96;
L_08F312:
    /* 0x08F312 (no capture reaches it yet, not counted) move.l #$10000, d0 */
    r->d[0] = 0x10000u;
    /* 0x08F318 (no capture reaches it yet, not counted) jsr $1f24.l */
    push_long(m, r, 0x08F31Eu);
    if (Gl_001F24(m, r) < 0)
        return -1;
    /* 0x08F31E (no capture reaches it yet, not counted) bclr.b #$1, $23f(a4) */
    wr8(m, r->a[4] + 0x23fu, rd8(m, r->a[4] + 0x23fu) & ~(1u << (0x1u & 7u)));
    /* 0x08F324 (no capture reaches it yet, not counted) move.w #$0, d0 */
    r->d[0] = set_word(r->d[0], 0x0u);
    /* 0x08F328 (no capture reaches it yet, not counted) lea.l $910c6(pc), a0 */
    r->a[0] = 0x0910C6u;
    /* 0x08F32C (no capture reaches it yet, not counted) jsr $3bbaa.l */
    return -1; /* Untranslated call to 0x03BBAA. */
    /* 0x08F332 (no capture reaches it yet, not counted) bra.w $8eb4c */
    goto L_08EB4C;
}

/* ROM 0x025676: Test a rectangle against shots and player hitboxes */
static int rom_025676(const f3mem_t *m, f3regs_t *r)
{
    /* 0x025676 jsr $256aa(pc) */
    push_long(m, r, 0x02567Au);
    if (Gl_0256AA(m, r) < 0)
        return -1;
    /* 0x02567A bra.w $25930 */
    return Gl_025930(m, r);
}

/* ROM 0x03A606: Allocate a visual effect slot from alternating scan directions */
static int rom_03A606(const f3mem_t *m, f3regs_t *r)
{
    /* 0x03A606 save D7. 0x03A608 toggle scan direction. */
    push_long(m, r, r->d[7]);
    uint32_t direction_addr = r->a[5] + 0x620du;
    uint8_t direction = (uint8_t)~rd8(m, direction_addr);
    wr8(m, direction_addr, direction);

    /* 0x03A60C..0x03A622, 0x03A62C..0x03A640 scan 48 slots. */
    uint32_t slot = (direction & 0x80u) ? 0x41dd88u : 0x41c608u;
    uint32_t stride = (direction & 0x80u) ? 0xffffff80u : 0x80u;
    for (unsigned i = 0; i < 48; ++i, slot += stride) {
        if (rd16(m, slot) != 0u)
            continue;
        /* 0x03A64A..0x03A674 initialize the free slot. */
        wr16(m, slot, (uint16_t)r->d[3]);
        wr32(m, slot + 4u, rd32(m, 0x0394b4u + (uint32_t)((int16_t)r->d[3] * 4)));
        for (unsigned j = 0; j < 3; ++j)
            wr32(m, slot + 8u + 4u * j, r->d[j]);
        wr32(m, slot + 0x40u, r->d[4]);
        wr32(m, slot + 0x3cu, 0u);
        wr16(m, slot + 0x34u, 0u);
        wr16(m, slot + 0x3au, 0u);
        wr16(m, slot + 0x24u, 0x7ffu);
        wr16(m, slot + 0x26u, 0x7ffu);
        /* 0x03A676..0x03A67A restore D7 and return with A1 set. */
        r->d[7] = rd32(m, r->a[7]);
        r->a[1] = slot;
        r->a[7] += 8u;
        return 0;
    }

    /* 0x03A624..0x03A62A, 0x03A642..0x03A648 return with A1 cleared. */
    r->d[7] = rd32(m, r->a[7]);
    r->a[1] = 0u;
    r->a[7] += 8u;
    return 0;
}

/* ROM 0x0B562A: Submit a conditional sound command */
/* ROM 0x0B55EA: copy the staging packet into the sound ring and advance its index. */
static void write_sound_packet(const f3mem_t *m, f3regs_t *r, uint32_t return_pc,
                               uint16_t *index, uint16_t header, const uint8_t *payload)
{
    uint32_t staging = r->a[5] + 0x7122u;
    unsigned count = header >> 8;

    /* Each caller fills the work RAM packet before its BSR. */
    wr16(m, staging, header);
    for (unsigned i = 0; i < count - 2u; ++i)
        wr8(m, staging + 2u + i, payload[i]);
    push_long(m, r, return_pc);

    /* 0x0B55EA..0x0B5608 */
    for (unsigned i = 0; i < count; ++i) {
        wr8(m, 0xc00000u + *index, rd8(m, staging + i));
        *index = (uint16_t)((*index + 1u) & 0x3ffu);
    }
    r->a[7] += 4u;
}

/* ROM 0x0B574E: queue a replacement and two setup packets for an effect. */
static void queue_sound_effect(const f3mem_t *m, f3regs_t *r,
                               uint16_t *index, uint32_t effect)
{
    /* 0x0B574E..0x0B5768 */
    uint8_t bank = rd8(m, effect);
    uint8_t channel = rd8(m, effect + 2u);
    uint16_t slot_offset = (uint16_t)((bank - 1u) * 8u);
    slot_offset = (slot_offset & 0xff00u) | (uint8_t)(slot_offset + channel);
    uint32_t slot = r->a[5] + 0x7075u + (uint32_t)(int16_t)slot_offset;
    push_long(m, r, slot);
    uint8_t current = rd8(m, slot);
    uint8_t replacement = rd8(m, effect + 5u);
    if (current != 0u) {
        /* 0x0B576A..0x0B577A */
        const uint8_t payload[] = {bank, channel, current};
        write_sound_packet(m, r, 0x0b577eu, index, 0x058fu, payload);
    }

    /* 0x0B577E..0x0B5794 */
    const uint8_t setup[] = {bank, channel, rd8(m, effect + 3u), rd8(m, effect + 4u)};
    write_sound_packet(m, r, 0x0b5798u, index, 0x068du, setup);

    /* 0x0B5798..0x0B57AE */
    const uint8_t start[] = {bank, channel, replacement, rd8(m, effect + 1u)};
    write_sound_packet(m, r, 0x0b57b2u, index, 0x068eu, start);

    /* 0x0B57B2..0x0B57B8 */
    wr8(m, rd32(m, r->a[7]), replacement);
    r->a[7] += 8u;
}

static int rom_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t entry_sp = r->a[7];

    /* 0x0B562A..0x0B5642 gate writes on sound state. */
    if ((int8_t)rd8(m, a5 - 0x5d1cu) >= 0 &&
        (rd8(m, a5 - 0x5d50u) == 0u || rd8(m, a5 - 0x5cf7u) == 0u)) {
        r->a[7] += 4u;
        return 0;
    }
    if ((int8_t)rd8(m, a5 - 0x7f5cu) < 0) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x0B5644 preserve D0-D2/A0-A2, including their stack image. */
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->a[i]);
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->d[i]);

    /* 0x0B5648..0x0B565C validate the command. */
    int16_t command = (int16_t)rd16(m, entry_sp + 4u);
    if (rd8(m, a5 + 0x70a0u) == 0u && command >= 0 &&
        command <= (int16_t)rd16(m, 0x0b5eb4u)) {
        /* 0x0B565E..0x0B567E load the effect descriptor and dispatch its kind. */
        uint16_t index = rd16(m, 0xc00480u) >> 1;
        uint32_t table = rd32(m, a5 + 0x709cu);
        uint32_t descriptor = rd32(m, table + (uint32_t)command * 4u);
        uint8_t kind = rd8(m, descriptor);
        if (kind != 2u)
            return -1;
        push_long(m, r, 0x0b5682u);
        queue_sound_effect(m, r, &index, descriptor + 1u);

        /* 0x0B5682..0x0B5684 publish the sound write pointer. */
        wr16(m, 0xc00480u, (uint16_t)(index * 2u));
    }

    /* 0x0B5688..0x0B568C The model leaves the saved registers untouched. */
    r->a[7] = entry_sp + 4u;
    return 0;
}
