#include "gl_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t value)
{
    return (reg & 0xFFFFFF00u) | value;
}

static uint32_t rotate_right(uint32_t value, uint32_t count)
{
    count &= 31u;
    return (value >> count) | (value << ((32u - count) & 31u));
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

static int local_009E5E(const f3mem_t *m, f3regs_t *r);

static int local_009E4E(const f3mem_t *m, f3regs_t *r);

/* ROM 0x009E5E: Look up the signed cosine component. */
static int local_009E5E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x009E5E lea.l $9f76(pc), a0 */
    r->a[0] = 0x9F76u;
    /* 0x009E62 andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFFu);
    /* 0x009E66 move.w (a0, d0.w * 2), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u));
    /* 0x009E6A ext.l d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];
    /* 0x009E6C rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x009E4E: Look up the signed sine component. */
static int local_009E4E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->a[0] = 0x9EF6u;
    /* 0x009E52 andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFFu);
    /* 0x009E56 move.w (a0, d0.w * 2), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u));
    /* 0x009E5A ext.l d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];
    /* 0x009E5C rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x091E94: Initialize and update a spiralling effect object. */
int Gl_091E94(const f3mem_t *m, f3regs_t *r)
{
    /* 0x091E94 tst.w -$5ce4(a5) */
    /* 0x091E98 bmi.w $92060 */
    if ((int16_t)(rd16(m, r->a[5] - 0x5CE4u)) < 0)
        goto loc_092060;
    /* 0x091E9C clr.w $70(a4) */
    wr16(m, r->a[4] + 0x70u, 0u);
    /* 0x091EA0 movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x091EA6 movem.l d0-d2, $60(a4) */
    wr32(m, r->a[4] + 0x60u, r->d[0]);
    wr32(m, r->a[4] + 0x60u + 4u, r->d[1]);
    wr32(m, r->a[4] + 0x60u + 8u, r->d[2]);
    /* 0x091EAC move.l -$7f0a(a5), d0 */
    r->d[0] = rd32(m, r->a[5] - 0x7F0Au);
    /* 0x091EB0 move.l d0, d1 */
    r->d[1] = r->d[0];
    /* 0x091EB2 move.w $2(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 2u));
    /* 0x091EB6 lsl.w #$4, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] << 4u);
    /* 0x091EB8 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + r->d[2]);
    /* 0x091EBA move.w d0, d3 */
    r->d[3] = set_word(r->d[3], r->d[0]);
    /* 0x091EBC andi.l #$ff, d0 */
    r->d[0] = r->d[0] & 0xFFu;
    /* 0x091EC2 andi.l #$1fff, d3 */
    r->d[3] = r->d[3] & 0x1FFFu;
    /* 0x091EC8 addi.l #$a000, d3 */
    r->d[3] = r->d[3] + 0xA000u;
    /* 0x091ECE move.b d0, d2 */
    r->d[2] = set_byte(r->d[2], r->d[0]);
    /* 0x091ED0 jsr $9e5e.l */
    push_long(m, r, 0x91ED6u);
    if (local_009E5E(m, r) < 0)
        return -1;
    /* 0x091ED6 muls.l d3, d0 */
    r->d[0] = (uint32_t)(int32_t)(r->d[0]) * (uint32_t)(int32_t)(r->d[3]);
    /* 0x091EDA asr.l #$8, d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 8u;
    /* 0x091EDC asr.l #$6, d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 6u;
    /* 0x091EDE add.l $60(a4), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x60u);
    /* 0x091EE2 move.l d0, $8(a4) */
    wr32(m, r->a[4] + 8u, r->d[0]);
    /* 0x091EE6 move.b d2, d0 */
    r->d[0] = set_byte(r->d[0], r->d[2]);
    /* 0x091EE8 jsr $9e4e.l */
    push_long(m, r, 0x91EEEu);
    if (local_009E4E(m, r) < 0)
        return -1;
    /* 0x091EEE muls.l d3, d0 */
    r->d[0] = (uint32_t)(int32_t)(r->d[0]) * (uint32_t)(int32_t)(r->d[3]);
    /* 0x091EF2 asr.l #$8, d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 8u;
    /* 0x091EF4 asr.l #$6, d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 6u;
    /* 0x091EF6 add.l $64(a4), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x64u);
    /* 0x091EFA move.l d0, $c(a4) */
    wr32(m, r->a[4] + 0xCu, r->d[0]);
    /* 0x091EFE move.w $2(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 2u));
    /* 0x091F02 swap d1 */
    r->d[1] = rotate_right(r->d[1], 16u);
    /* 0x091F04 btst.b #$0, d2 */
    /* 0x091F08 bne.b $91f1a */
    if ((uint8_t)((r->d[2] & (1u << 0u))) != 0)
        goto loc_091F1A;
    /* 0x091F0A andi.l #$3fff, d1 */
    r->d[1] = r->d[1] & 0x3FFFu;
    /* 0x091F10 addi.l #$1000, d1 */
    r->d[1] = r->d[1] + 0x1000u;
    /* 0x091F16 neg.l d1 */
    r->d[1] = 0u - r->d[1];
    /* 0x091F18 bra.b $91f26 */
    goto loc_091F26;
loc_091F1A:
    /* 0x091F1A andi.l #$1fff, d1 */
    r->d[1] = r->d[1] & 0x1FFFu;
    /* 0x091F20 neg.l d1 */
    r->d[1] = 0u - r->d[1];
    /* 0x091F22 add.l $68(a4), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[4] + 0x68u);
loc_091F26:
    /* 0x091F26 move.l d1, $10(a4) */
    wr32(m, r->a[4] + 0x10u, r->d[1]);
    /* 0x091F2A movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x091F30 movem.l $60(a4), d3-d5 */
    r->d[3] = rd32(m, r->a[4] + 0x60u);
    r->d[4] = rd32(m, r->a[4] + 0x60u + 4u);
    r->d[5] = rd32(m, r->a[4] + 0x60u + 8u);
    /* 0x091F36 sub.l d0, d3 */
    r->d[3] = r->d[3] - r->d[0];
    /* 0x091F38 move.l d3, d0 */
    r->d[0] = r->d[3];
    /* 0x091F3A bpl.b $91f3e */
    if ((int32_t)(r->d[0]) >= 0)
        goto loc_091F3E;
    /* 0x091F3C neg.l d3 */
    r->d[3] = 0u - r->d[3];
loc_091F3E:
    /* 0x091F3E sub.l d1, d4 */
    r->d[4] = r->d[4] - r->d[1];
    /* 0x091F40 move.l d4, d1 */
    r->d[1] = r->d[4];
    /* 0x091F42 bpl.b $91f46 */
    if ((int32_t)(r->d[1]) >= 0)
        goto loc_091F46;
    /* 0x091F44 neg.l d4 */
    r->d[4] = 0u - r->d[4];
loc_091F46:
    /* 0x091F46 sub.l d2, d5 */
    r->d[5] = r->d[5] - r->d[2];
    /* 0x091F48 move.l d5, d2 */
    r->d[2] = r->d[5];
    /* 0x091F4A bpl.b $91f4e */
    if ((int32_t)(r->d[2]) >= 0)
        goto loc_091F4E;
    /* 0x091F4C neg.l d5 */
    r->d[5] = 0u - r->d[5];
loc_091F4E:
    /* 0x091F4E move.l d3, d6 */
    r->d[6] = r->d[3];
    /* 0x091F50 cmp.l d6, d4 */
    /* 0x091F52 blt.b $91f56 */
    if ((int32_t)(r->d[4]) < (int32_t)(r->d[6]))
        goto loc_091F56;
    /* 0x091F54 move.l d4, d6 */
    r->d[6] = r->d[4];
loc_091F56:
    /* 0x091F56 cmp.l d6, d5 */
    /* 0x091F58 blt.b $91f5c */
    if ((int32_t)(r->d[5]) < (int32_t)(r->d[6]))
        goto loc_091F5C;
    /* 0x091F5A move.l d5, d6 */
    r->d[6] = r->d[5];
loc_091F5C:
    /* 0x091F5C asr.l #$4, d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 4u;
    /* 0x091F5E asr.l #$4, d1 */
    r->d[1] = (int32_t)(r->d[1]) >> 4u;
    /* 0x091F60 asr.l #$4, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 4u;
    /* 0x091F62 move.l d0, $18(a4) */
    wr32(m, r->a[4] + 0x18u, r->d[0]);
    /* 0x091F66 move.l d1, $1c(a4) */
    wr32(m, r->a[4] + 0x1Cu, r->d[1]);
    /* 0x091F6A move.l d2, $20(a4) */
    wr32(m, r->a[4] + 0x20u, r->d[2]);
    /* 0x091F6E move.w $11(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x11u));
    /* 0x091F72 addi.w #$100, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x100u);
    /* 0x091F76 move.l #$10000, d1 */
    r->d[1] = 0x10000u;
    /* 0x091F7C divs.w d0, d1 */
    r->d[1] = divide_signed(r->d[1], r->d[0]);
    /* 0x091F7E move.w #$100, d0 */
    r->d[0] = set_word(r->d[0], 0x100u);
    /* 0x091F82 sub.w d1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - r->d[1]);
    /* 0x091F84 move.w d0, $44(a4) */
    wr16(m, r->a[4] + 0x44u, r->d[0]);
    /* 0x091F88 move.l #$91f90, $4(a4) */
    wr32(m, r->a[4] + 4u, 0x91F90u);
    /* 0x091F90 tst.w -$5ce4(a5) */
    /* 0x091F94 bmi.w $92060 */
    if ((int16_t)(rd16(m, r->a[5] - 0x5CE4u)) < 0)
        goto loc_092060;
    /* 0x091F98 move.l $10(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x10u);
    /* 0x091F9C cmp.l $68(a4), d0 */
    /* 0x091FA0 bge.w $92060 */
    if ((int32_t)(r->d[0]) >= (int32_t)(rd32(m, r->a[4] + 0x68u)))
        goto loc_092060;
    /* 0x091FA4 move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 8u);
    /* 0x091FA8 move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x091FAC move.l $60(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x60u);
    /* 0x091FB0 move.l $64(a4), d3 */
    r->d[3] = rd32(m, r->a[4] + 0x64u);
    /* 0x091FB4 jsr $b7b6.l */
    push_long(m, r, 0x91FBAu);
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    /* 0x091FBA move.w d1, $72(a4) */
    wr16(m, r->a[4] + 0x72u, r->d[1]);
    /* 0x091FBE cmpi.w #$8, d1 */
    /* 0x091FC2 ble.w $92060 */
    if ((int16_t)(r->d[1]) <= (int16_t)(8u))
        goto loc_092060;
    /* 0x091FC6 movem.l $18(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x18u + 8u);
    /* 0x091FCC add.l d0, $8(a4) */
    wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + r->d[0]);
    /* 0x091FD0 add.l d1, $c(a4) */
    wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);
    /* 0x091FD4 add.l d2, $10(a4) */
    wr32(m, r->a[4] + 0x10u, rd32(m, r->a[4] + 0x10u) + r->d[2]);
    /* 0x091FD8 asr.l #$5, d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 5u;
    /* 0x091FDA asr.l #$5, d1 */
    r->d[1] = (int32_t)(r->d[1]) >> 5u;
    /* 0x091FDC asr.l #$5, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 5u;
    /* 0x091FDE move.l d0, d3 */
    r->d[3] = r->d[0];
    /* 0x091FE0 move.l d1, d4 */
    r->d[4] = r->d[1];
    /* 0x091FE2 move.l d2, d5 */
    r->d[5] = r->d[2];
    /* 0x091FE4 asr.l #$1, d3 */
    r->d[3] = (int32_t)(r->d[3]) >> 1u;
    /* 0x091FE6 asr.l #$1, d4 */
    r->d[4] = (int32_t)(r->d[4]) >> 1u;
    /* 0x091FE8 asr.l #$1, d5 */
    r->d[5] = (int32_t)(r->d[5]) >> 1u;
    /* 0x091FEA add.l d3, d0 */
    r->d[0] = r->d[0] + r->d[3];
    /* 0x091FEC add.l d4, d1 */
    r->d[1] = r->d[1] + r->d[4];
    /* 0x091FEE add.l d5, d2 */
    r->d[2] = r->d[2] + r->d[5];
    /* 0x091FF0 sub.l d0, $18(a4) */
    wr32(m, r->a[4] + 0x18u, rd32(m, r->a[4] + 0x18u) - r->d[0]);
    /* 0x091FF4 sub.l d1, $1c(a4) */
    wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) - r->d[1]);
    /* 0x091FF8 sub.l d2, $20(a4) */
    wr32(m, r->a[4] + 0x20u, rd32(m, r->a[4] + 0x20u) - r->d[2]);
    /* 0x091FFC move.w $11(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x11u));
    /* 0x092000 bpl.b $92006 */
    if ((int16_t)(r->d[0]) >= 0)
        goto loc_092006;
    /* 0x092002 moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x092004 bra.b $92018 */
    goto loc_092018;
loc_092006:
    /* 0x092006 addi.w #$100, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x100u);
    /* 0x09200A move.l #$10000, d1 */
    r->d[1] = 0x10000u;
    /* 0x092010 divs.w d0, d1 */
    r->d[1] = divide_signed(r->d[1], r->d[0]);
    /* 0x092012 move.w #$100, d0 */
    r->d[0] = set_word(r->d[0], 0x100u);
    /* 0x092016 sub.w d1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - r->d[1]);
loc_092018:
    /* 0x092018 move.w d0, $44(a4) */
    wr16(m, r->a[4] + 0x44u, r->d[0]);
    /* 0x09201C lea.l $c4f30.l, a0 */
    r->a[0] = 0xC4F30u;
    /* 0x092022 movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x092028 move.w #$8a, d3 */
    r->d[3] = set_word(r->d[3], 0x8Au);
    /* 0x09202C move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x092030 move.w d4, d5 */
    r->d[5] = set_word(r->d[5], r->d[4]);
    /* 0x092032 add.w d4, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] + r->d[4]);
    /* 0x092034 add.w d4, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] + r->d[4]);
    /* 0x092036 asr.w #$1, d5 */
    r->d[5] = set_word(r->d[5], (int16_t)(r->d[5]) >> 1u);
    /* 0x092038 add.w d5, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] + r->d[5]);
    /* 0x09203A cmpi.w #$ff, d4 */
    /* 0x09203E ble.b $92044 */
    if ((int16_t)(r->d[4]) <= (int16_t)(0xFFu))
        goto loc_092044;
    /* 0x092040 move.w #$ff, d4 */
    r->d[4] = set_word(r->d[4], 0xFFu);
loc_092044:
    /* 0x092044 moveq #$1, d5 */
    r->d[5] = 1u;
    /* 0x092046 btst.b #$0, $71(a4) */
    /* 0x09204C bne.b $92054 */
    if ((uint8_t)((rd8(m, r->a[4] + 0x71u) & (1u << 0u))) != 0)
        goto loc_092054;
    /* 0x09204E jsr $2a04e.l */
    push_long(m, r, 0x92054u);
    if (Gl_02A04E(m, r) < 0)
        return -1;
loc_092054:
    /* 0x092054 addq.w #$1, $70(a4) */
    wr16(m, r->a[4] + 0x70u, rd16(m, r->a[4] + 0x70u) + 1u);
    /* 0x092058 andi.w #$3, $70(a4) */
    wr16(m, r->a[4] + 0x70u, rd16(m, r->a[4] + 0x70u) & 3u);
    /* 0x09205E rts */
    r->a[7] += 4u;
    return 0;
loc_092060:
    /* 0x092060 clr.w (a4) */
    wr16(m, r->a[4], 0u);
    /* 0x092062 rts */
    r->a[7] += 4u;
    return 0;
}
