/* ROM 0x08076E: Update and render the boss and its moving parts. */
#include "gl_auto.h"
#include <stdbool.h>
static uint32_t divide_signed(uint32_t dividend_bits, uint16_t divisor_bits)
{
    int64_t dividend = (int32_t)dividend_bits;
    int32_t divisor = (int16_t)divisor_bits;
    if (divisor == 0)
        return dividend_bits;
    int64_t quotient = dividend / divisor;
    if (quotient < INT16_MIN || quotient > INT16_MAX)
        return dividend_bits;
    return ((uint32_t)(uint16_t)(dividend % divisor) << 16) | (uint16_t)quotient;
}
static uint32_t divide_unsigned(uint32_t dividend, uint16_t divisor)
{
    if (divisor == 0 || dividend / divisor > UINT16_MAX)
        return dividend;
    return ((dividend % divisor) << 16) | (dividend / divisor);
}
static int local_005948(const f3mem_t *m, f3regs_t *r);
static int local_025676(const f3mem_t *m, f3regs_t *r);
static int local_029E7E(const f3mem_t *m, f3regs_t *r);
static int local_0307F4(const f3mem_t *m, f3regs_t *r);
static int local_030880(const f3mem_t *m, f3regs_t *r);
static int local_03A3B8(const f3mem_t *m, f3regs_t *r);
static int local_03A606(const f3mem_t *m, f3regs_t *r);
static int local_03BBAA(const f3mem_t *m, f3regs_t *r);
static int local_080E24(const f3mem_t *m, f3regs_t *r);
static int local_080EC6(const f3mem_t *m, f3regs_t *r);
static int local_0810F8(const f3mem_t *m, f3regs_t *r);
static int local_081210(const f3mem_t *m, f3regs_t *r);
static int local_082D64(const f3mem_t *m, f3regs_t *r);
static int local_082F00(const f3mem_t *m, f3regs_t *r);
static int local_082F48(const f3mem_t *m, f3regs_t *r);
static int local_082FAA(const f3mem_t *m, f3regs_t *r);
static int local_0B562A(const f3mem_t *m, f3regs_t *r);
static int local_0B563C(const f3mem_t *m, f3regs_t *r);
static int local_0B563E(const f3mem_t *m, f3regs_t *r);

/* ROM 0x029E7E: Execute the shared object-update code. */
static int local_029E7E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;
    uint32_t left;
    uint32_t right;
    bool negative = false;
    bool overflow = false;
    bool zero = false;

    /* 0x029E7E move.w -$291a(a5), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[5] - 0x291Au));
    /* 0x029E82 cmpi.w #$7f, d6 */
    right = (uint16_t)(0x7Fu);
    left = (uint16_t)(r->d[6]);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    overflow = ((left ^ right) & (left ^ value) & 0x8000u) != 0u;
    /* 0x029E86 bge.w $29ece */
    if (negative == overflow) goto pc_029ECE;
    /* 0x029E8A asr.l #$8, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 8;
    /* 0x029E8C addi.w #$100, d2 */
    right = (uint16_t)(0x100u);
    left = (uint16_t)(r->d[2]);
    value = (uint16_t)(left + right);
    r->d[2] = set_word(r->d[2], value);
    negative = (int16_t)(value) < 0;
    zero = (uint16_t)(value) == 0u;
    /* 0x029E90 bmi.b $29ece */
    if (negative) goto pc_029ECE;
    /* 0x029E92 beq.b $29ece */
    if (zero) goto pc_029ECE;
    /* 0x029E94 sub.l -$2968(a5), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x2968u);
    /* 0x029E98 divs.w d2, d0 */
    r->d[0] = divide_signed(r->d[0], (uint16_t)(r->d[2]));
    /* 0x029E9A divs.w d2, d1 */
    r->d[1] = divide_signed(r->d[1], (uint16_t)(r->d[2]));
    /* 0x029E9C addq.w #$1, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6]) + (uint16_t)(0x1u));
    /* 0x029E9E move.w d6, -$291a(a5) */
    wr16(m, r->a[5] - 0x291Au, (uint16_t)(r->d[6]));
    /* 0x029EA2 movea.l -$2918(a5), a1 */
    r->a[1] = rd32(m, r->a[5] - 0x2918u);
    /* 0x029EA6 move.w d6, (a1)+ */
    wr16(m, r->a[1], (uint16_t)(r->d[6]));
    r->a[1] += 2u;
    /* 0x029EA8 move.w d2, (a1)+ */
    wr16(m, r->a[1], (uint16_t)(r->d[2]));
    r->a[1] += 2u;
    /* 0x029EAA move.l a1, -$2918(a5) */
    wr32(m, r->a[5] - 0x2918u, r->a[1]);
    /* 0x029EAE movea.l -$2914(a5), a1 */
    r->a[1] = rd32(m, r->a[5] - 0x2914u);
    /* 0x029EB2 clr.w (a1)+ */
    wr16(m, r->a[1], 0u);
    r->a[1] += 2u;
    /* 0x029EB4 moveq #$0, d4 */
    r->d[4] = 0u;
    /* 0x029EB6 move.w d4, (a1)+ */
    wr16(m, r->a[1], (uint16_t)(r->d[4]));
    r->a[1] += 2u;
    /* 0x029EB8 move.w d3, (a1)+ */
    wr16(m, r->a[1], (uint16_t)(r->d[3]));
    r->a[1] += 2u;
    /* 0x029EBA move.w d0, (a1)+ */
    wr16(m, r->a[1], (uint16_t)(r->d[0]));
    r->a[1] += 2u;
    /* 0x029EBC move.w d1, (a1)+ */
    wr16(m, r->a[1], (uint16_t)(r->d[1]));
    r->a[1] += 2u;
    /* 0x029EBE move.w d5, (a1)+ */
    wr16(m, r->a[1], (uint16_t)(r->d[5]));
    r->a[1] += 2u;
    /* 0x029EC0 move.l a0, (a1)+ */
    wr32(m, r->a[1], r->a[0]);
    r->a[1] += 4u;
    /* 0x029EC2 move.l #$3247c, (a1)+ */
    wr32(m, r->a[1], 0x3247Cu);
    r->a[1] += 4u;
    /* 0x029EC8 move.l a1, -$2914(a5) */
    wr32(m, r->a[5] - 0x2914u, r->a[1]);
    /* 0x029ECC rts */
    r->a[7] += 4u;
    return 0;
pc_029ECE:
    /* 0x029ECE (no capture reaches it yet, not counted) move.w #$7ff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0x7FFu));
    /* 0x029ED2 (no capture reaches it yet, not counted) move.w #$7ff, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0x7FFu));
    /* 0x029ED6 (no capture reaches it yet, not counted) move.w #$ffff, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(0xFFFFu));
    /* 0x029EDA (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x0810F8 (no capture reaches it yet, not counted). */
static int local_0810F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;
    uint32_t left;
    uint32_t right;
    bool negative = false;
    bool zero = false;

    /* 0x0810F8 (no capture reaches it yet, not counted) lea.l $81328(pc), a2 */
    r->a[2] = 0x81328u;
    /* 0x0810FC (no capture reaches it yet, not counted) lea.l $813e8(pc), a3 */
    r->a[3] = 0x813E8u;
    /* 0x081100 (no capture reaches it yet, not counted) moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x081102 (no capture reaches it yet, not counted) move.w $6c(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x6Cu));
    /* 0x081106 (no capture reaches it yet, not counted) clr.l $e0(a4) */
    wr32(m, r->a[4] + 0xE0u, 0u);
    /* 0x08110A (no capture reaches it yet, not counted) asl.l #$4, d0 */
    r->d[0] = r->d[0] << 4;
    /* 0x08110C (no capture reaches it yet, not counted) adda.l d0, a2 */
    r->a[2] = r->a[2] + r->d[0];
    /* 0x08110E (no capture reaches it yet, not counted) adda.l d0, a3 */
    r->a[3] = r->a[3] + r->d[0];
    /* 0x081110 (no capture reaches it yet, not counted) moveq #$3, d7 */
    r->d[7] = 0x3u;
    /* 0x081112 (no capture reaches it yet, not counted) moveq #$0, d6 */
    r->d[6] = 0u;
pc_081114:
    /* 0x081114 (no capture reaches it yet, not counted) move.w (a2), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2]));
    /* 0x081116 (no capture reaches it yet, not counted) move.w $8(a2), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[2] + 0x8u));
    /* 0x08111A (no capture reaches it yet, not counted) move.w (a3), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[3]));
    /* 0x08111C (no capture reaches it yet, not counted) move.w $8(a3), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[3] + 0x8u));
    /* 0x081120 (no capture reaches it yet, not counted) ext.l d2 */
    r->d[2] = (uint32_t)(int32_t)(int16_t)r->d[2];
    /* 0x081122 (no capture reaches it yet, not counted) ext.l d3 */
    r->d[3] = (uint32_t)(int32_t)(int16_t)r->d[3];
    /* 0x081124 (no capture reaches it yet, not counted) ext.l d4 */
    r->d[4] = (uint32_t)(int32_t)(int16_t)r->d[4];
    /* 0x081126 (no capture reaches it yet, not counted) ext.l d5 */
    r->d[5] = (uint32_t)(int32_t)(int16_t)r->d[5];
    /* 0x081128 (no capture reaches it yet, not counted) add.l $8(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x8u);
    /* 0x08112C (no capture reaches it yet, not counted) add.l $8(a4), d3 */
    r->d[3] = r->d[3] + rd32(m, r->a[4] + 0x8u);
    /* 0x081130 (no capture reaches it yet, not counted) add.l $c(a4), d4 */
    r->d[4] = r->d[4] + rd32(m, r->a[4] + 0xCu);
    /* 0x081134 (no capture reaches it yet, not counted) add.l $c(a4), d5 */
    r->d[5] = r->d[5] + rd32(m, r->a[4] + 0xCu);
    /* 0x081138 (no capture reaches it yet, not counted) jsr $25676.l */
    push_long(m, r, 0x8113Eu);
    if (local_025676(m, r) != 0) return -1;
    /* 0x08113E (no capture reaches it yet, not counted) move.w d1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[1]));
    /* 0x081140 (no capture reaches it yet, not counted) andi.w #$3fff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) & (uint16_t)(0x3FFFu));
    /* 0x081144 (no capture reaches it yet, not counted) or.w d1, $e2(a4) */
    wr16(m, r->a[4] + 0xE2u, rd16(m, r->a[4] + 0xE2u) | (uint16_t)(r->d[1]));
    /* 0x081148 (no capture reaches it yet, not counted) add.w d0, $e0(a4) */
    wr16(m, r->a[4] + 0xE0u, rd16(m, r->a[4] + 0xE0u) + (uint16_t)(r->d[0]));
    /* 0x08114C (no capture reaches it yet, not counted) lea.l $2(a2), a2 */
    r->a[2] = r->a[2] + 0x2u;
    /* 0x081150 (no capture reaches it yet, not counted) lea.l $2(a3), a3 */
    r->a[3] = r->a[3] + 0x2u;
    /* 0x081154 (no capture reaches it yet, not counted) dbra d7, $81114 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) goto pc_081114;
    /* 0x081158 (no capture reaches it yet, not counted) move.w $e0(a4), d0 */
    value = rd16(m, r->a[4] + 0xE0u);
    r->d[0] = set_word(r->d[0], value);
    zero = (uint16_t)(value) == 0u;
    /* 0x08115C (no capture reaches it yet, not counted) bne.b $81160 */
    if (!zero) goto pc_081160;
    /* 0x08115E (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_081160:
    /* 0x081160 (no capture reaches it yet, not counted) tst.b $b8(a4) */
    value = rd8(m, r->a[4] + 0xB8u);
    zero = (uint8_t)(value) == 0u;
    /* 0x081164 (no capture reaches it yet, not counted) beq.b $81190 */
    if (zero) goto pc_081190;
    /* 0x081166 (no capture reaches it yet, not counted) sub.w d0, $62(a4) */
    right = (uint16_t)(r->d[0]);
    left = rd16(m, r->a[4] + 0x62u);
    value = (uint16_t)(left - right);
    wr16(m, r->a[4] + 0x62u, value);
    negative = (int16_t)(value) < 0;
    /* 0x08116A (no capture reaches it yet, not counted) bpl.b $81190 */
    if (!negative) goto pc_081190;
    /* 0x08116C (no capture reaches it yet, not counted) move.w $e2(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xE2u));
    /* 0x081170 (no capture reaches it yet, not counted) move.l #$5000, d0 */
    r->d[0] = 0x5000u;
    /* 0x081176 (no capture reaches it yet, not counted) jsr $1f24.l */
    push_long(m, r, 0x8117Cu);
    if (Gl_001F24(m, r) != 0) return -1;
    /* 0x08117C (no capture reaches it yet, not counted) move.w #$6, $6c(a4) */
    wr16(m, r->a[4] + 0x6Cu, (uint16_t)(0x6u));
    /* 0x081182 (no capture reaches it yet, not counted) moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x081184 (no capture reaches it yet, not counted) lea.l $825e2(pc), a0 */
    r->a[0] = 0x825E2u;
    /* 0x081188 (no capture reaches it yet, not counted) jsr $3bbaa.l */
    push_long(m, r, 0x8118Eu);
    if (local_03BBAA(m, r) != 0) return -1;
    /* 0x08118E (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_081190:
    /* 0x081190 (no capture reaches it yet, not counted) cmpi.w #$4, $6c(a4) */
    right = (uint16_t)(0x4u);
    left = rd16(m, r->a[4] + 0x6Cu);
    value = (uint16_t)(left - right);
    zero = (uint16_t)(value) == 0u;
    /* 0x081196 (no capture reaches it yet, not counted) bne.b $811cc */
    if (!zero) goto pc_0811CC;
    /* 0x081198 (no capture reaches it yet, not counted) cmpi.w #$168, $62(a4) */
    right = (uint16_t)(0x168u);
    left = rd16(m, r->a[4] + 0x62u);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    /* 0x08119E (no capture reaches it yet, not counted) bpl.b $81202 */
    if (!negative) goto pc_081202;
    /* 0x0811A0 (no capture reaches it yet, not counted) move.l #$5000, d0 */
    r->d[0] = 0x5000u;
    /* 0x0811A6 (no capture reaches it yet, not counted) move.w $e2(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xE2u));
    /* 0x0811AA (no capture reaches it yet, not counted) jsr $1f24.l */
    push_long(m, r, 0x811B0u);
    if (Gl_001F24(m, r) != 0) return -1;
    /* 0x0811B0 (no capture reaches it yet, not counted) addq.w #$8, -$4732(a5) */
    wr16(m, r->a[5] - 0x4732u, rd16(m, r->a[5] - 0x4732u) + (uint16_t)(0x8u));
    /* 0x0811B4 (no capture reaches it yet, not counted) move.w #$5, $6c(a4) */
    wr16(m, r->a[4] + 0x6Cu, (uint16_t)(0x5u));
    /* 0x0811BA (no capture reaches it yet, not counted) moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x0811BC (no capture reaches it yet, not counted) lea.l $824be(pc), a0 */
    r->a[0] = 0x824BEu;
    /* 0x0811C0 (no capture reaches it yet, not counted) jsr $3bbaa.l */
    push_long(m, r, 0x811C6u);
    if (local_03BBAA(m, r) != 0) return -1;
    /* 0x0811C6 (no capture reaches it yet, not counted) jsr $82f00(pc) */
    push_long(m, r, 0x811CAu);
    if (local_082F00(m, r) != 0) return -1;
    /* 0x0811CA (no capture reaches it yet, not counted) bra.b $81202 */
    goto pc_081202;
pc_0811CC:
    /* 0x0811CC (no capture reaches it yet, not counted) cmpi.w #$258, $62(a4) */
    right = (uint16_t)(0x258u);
    left = rd16(m, r->a[4] + 0x62u);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    /* 0x0811D2 (no capture reaches it yet, not counted) bpl.b $81202 */
    if (!negative) goto pc_081202;
    /* 0x0811D4 (no capture reaches it yet, not counted) cmpi.w #$4, $6c(a4) */
    right = (uint16_t)(0x4u);
    left = rd16(m, r->a[4] + 0x6Cu);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    /* 0x0811DA (no capture reaches it yet, not counted) bpl.b $81202 */
    if (!negative) goto pc_081202;
    /* 0x0811DC (no capture reaches it yet, not counted) move.l #$5000, d0 */
    r->d[0] = 0x5000u;
    /* 0x0811E2 (no capture reaches it yet, not counted) move.w $e2(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xE2u));
    /* 0x0811E6 (no capture reaches it yet, not counted) jsr $1f24.l */
    push_long(m, r, 0x811ECu);
    if (Gl_001F24(m, r) != 0) return -1;
    /* 0x0811EC (no capture reaches it yet, not counted) addq.w #$5, -$4732(a5) */
    wr16(m, r->a[5] - 0x4732u, rd16(m, r->a[5] - 0x4732u) + (uint16_t)(0x5u));
    /* 0x0811F0 (no capture reaches it yet, not counted) move.w #$4, $6c(a4) */
    wr16(m, r->a[4] + 0x6Cu, (uint16_t)(0x4u));
    /* 0x0811F6 (no capture reaches it yet, not counted) moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x0811F8 (no capture reaches it yet, not counted) lea.l $82418(pc), a0 */
    r->a[0] = 0x82418u;
    /* 0x0811FC (no capture reaches it yet, not counted) jsr $3bbaa.l */
    push_long(m, r, 0x81202u);
    if (local_03BBAA(m, r) != 0) return -1;
pc_081202:
    /* 0x081202 (no capture reaches it yet, not counted) tst.w $68(a4) */
    value = rd16(m, r->a[4] + 0x68u);
    negative = (int16_t)(value) < 0;
    /* 0x081206 (no capture reaches it yet, not counted) bpl.b $8120e */
    if (!negative) goto pc_08120E;
    /* 0x081208 (no capture reaches it yet, not counted) move.w #$1, $68(a4) */
    wr16(m, r->a[4] + 0x68u, (uint16_t)(0x1u));
pc_08120E:
    /* 0x08120E (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x025676: Check the hit rectangle against the attack list and update collision bookkeeping. */
static int local_025676(const f3mem_t *m, f3regs_t *r)
{

    /* 0x025676 jsr $256aa(pc) */
    push_long(m, r, 0x2567Au);
    if (Gl_0256AA(m, r) != 0) return -1;
    /* 0x02567A bra.w $25930 */
    return Gl_025930(m, r);
}

/* 0x03BBAA (no capture reaches it yet, not counted). */
static int local_03BBAA(const f3mem_t *m, f3regs_t *r)
{
    bool zero = false;

    /* 0x03BBAA (no capture reaches it yet, not counted) move.l $46(a4), d4 */
    r->d[4] = rd32(m, r->a[4] + 0x46u);
    /* 0x03BBAE (no capture reaches it yet, not counted) move.w d0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[0]));
    /* 0x03BBB0 (no capture reaches it yet, not counted) moveq #$b, d3 */
    r->d[3] = 0xBu;
    /* 0x03BBB2 (no capture reaches it yet, not counted) jsr $3a3b8.l */
    push_long(m, r, 0x3BBB8u);
    if (local_03A3B8(m, r) != 0) return -1;
    zero = r->a[1] == 0u;
    /* 0x03BBB8 (no capture reaches it yet, not counted) beq.b $3bbc6 */
    if (zero) goto pc_03BBC6;
    /* 0x03BBBA (no capture reaches it yet, not counted) move.l a0, $64(a1) */
    wr32(m, r->a[1] + 0x64u, r->a[0]);
    /* 0x03BBBE (no capture reaches it yet, not counted) lea.l $8(a4), a0 */
    r->a[0] = r->a[4] + 0x8u;
    /* 0x03BBC2 (no capture reaches it yet, not counted) move.l a0, $60(a1) */
    wr32(m, r->a[1] + 0x60u, r->a[0]);
pc_03BBC6:
    /* 0x03BBC6 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x03A3B8 (no capture reaches it yet, not counted). */
static int local_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;
    uint32_t address;
    bool negative = false;
    bool zero = false;

    /* 0x03A3B8 (no capture reaches it yet, not counted) move.l d7, -(a7) */
    r->a[7] -= 4u;
    wr32(m, r->a[7], r->d[7]);
    /* 0x03A3BA (no capture reaches it yet, not counted) not.b $6209(a5) */
    value = ~rd8(m, r->a[5] + 0x6209u);
    wr8(m, r->a[5] + 0x6209u, value);
    negative = (int8_t)(value) < 0;
    /* 0x03A3BE (no capture reaches it yet, not counted) bmi.b $3a3de */
    if (negative) goto pc_03A3DE;
    /* 0x03A3C0 (no capture reaches it yet, not counted) lea.l $414208.l, a1 */
    r->a[1] = 0x414208u;
    /* 0x03A3C6 (no capture reaches it yet, not counted) move.w #$2f, d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(0x2Fu));
pc_03A3CA:
    /* 0x03A3CA (no capture reaches it yet, not counted) tst.w (a1) */
    value = rd16(m, r->a[1]);
    zero = (uint16_t)(value) == 0u;
    /* 0x03A3CC (no capture reaches it yet, not counted) beq.b $3a3fc */
    if (zero) goto pc_03A3FC;
    /* 0x03A3CE (no capture reaches it yet, not counted) lea.l $180(a1), a1 */
    r->a[1] = r->a[1] + 0x180u;
    /* 0x03A3D2 (no capture reaches it yet, not counted) dbra d7, $3a3ca */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) goto pc_03A3CA;
    /* 0x03A3D6 (no capture reaches it yet, not counted) move.l (a7)+, d7 */
    value = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[7] = value;
    /* 0x03A3D8 (no capture reaches it yet, not counted) suba.l a1, a1 */
    r->a[1] = r->a[1] - r->a[1];
    /* 0x03A3DA (no capture reaches it yet, not counted) tst.l a1 */
    /* 0x03A3DC (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_03A3DE:
    /* 0x03A3DE (no capture reaches it yet, not counted) lea.l $418a08.l, a1 */
    r->a[1] = 0x418A08u;
    /* 0x03A3E4 (no capture reaches it yet, not counted) move.w #$2f, d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(0x2Fu));
pc_03A3E8:
    /* 0x03A3E8 (no capture reaches it yet, not counted) lea.l -$180(a1), a1 */
    r->a[1] = r->a[1] - 0x180u;
    /* 0x03A3EC (no capture reaches it yet, not counted) tst.w (a1) */
    value = rd16(m, r->a[1]);
    zero = (uint16_t)(value) == 0u;
    /* 0x03A3EE (no capture reaches it yet, not counted) beq.b $3a3fc */
    if (zero) goto pc_03A3FC;
    /* 0x03A3F0 (no capture reaches it yet, not counted) dbra d7, $3a3e8 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) goto pc_03A3E8;
    /* 0x03A3F4 (no capture reaches it yet, not counted) move.l (a7)+, d7 */
    value = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[7] = value;
    /* 0x03A3F6 (no capture reaches it yet, not counted) suba.l a1, a1 */
    r->a[1] = r->a[1] - r->a[1];
    /* 0x03A3F8 (no capture reaches it yet, not counted) tst.l a1 */
    /* 0x03A3FA (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_03A3FC:
    /* 0x03A3FC (no capture reaches it yet, not counted) move.w d3, (a1) */
    wr16(m, r->a[1], (uint16_t)(r->d[3]));
    /* 0x03A3FE (no capture reaches it yet, not counted) move.l $ec4c(a16, d3.w * 4), $4(a1) */
    wr32(m, r->a[1] + 0x4u, rd32(m, 0x3904Cu + (uint32_t)(int32_t)(int16_t)r->d[3] * 4u));
    /* 0x03A406 (no capture reaches it yet, not counted) movem.l d0-d2, $8(a1) */
    address = r->a[1] + 0x8u;
    wr32(m, address, r->d[0]);
    wr32(m, address + 0x4u, r->d[1]);
    wr32(m, address + 0x8u, r->d[2]);
    /* 0x03A40C (no capture reaches it yet, not counted) move.l d4, $40(a1) */
    wr32(m, r->a[1] + 0x40u, r->d[4]);
    /* 0x03A410 (no capture reaches it yet, not counted) clr.l $3c(a1) */
    wr32(m, r->a[1] + 0x3Cu, 0u);
    /* 0x03A414 (no capture reaches it yet, not counted) clr.w $34(a1) */
    wr16(m, r->a[1] + 0x34u, 0u);
    /* 0x03A418 (no capture reaches it yet, not counted) clr.w $3a(a1) */
    wr16(m, r->a[1] + 0x3Au, 0u);
    /* 0x03A41C (no capture reaches it yet, not counted) move.w #$7ff, $24(a1) */
    wr16(m, r->a[1] + 0x24u, (uint16_t)(0x7FFu));
    /* 0x03A422 (no capture reaches it yet, not counted) move.w #$7ff, $26(a1) */
    wr16(m, r->a[1] + 0x26u, (uint16_t)(0x7FFu));
    /* 0x03A428 (no capture reaches it yet, not counted) move.l (a7)+, d7 */
    value = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[7] = value;
    /* 0x03A42A (no capture reaches it yet, not counted) tst.l a1 */
    /* 0x03A42C (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x082F00 (no capture reaches it yet, not counted). */
static int local_082F00(const f3mem_t *m, f3regs_t *r)
{
    bool zero = false;

    /* 0x082F00 (no capture reaches it yet, not counted) move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x082F04 (no capture reaches it yet, not counted) subi.l #$6000, d0 */
    r->d[0] = r->d[0] - 0x6000u;
    /* 0x082F0A (no capture reaches it yet, not counted) move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x082F0E (no capture reaches it yet, not counted) addi.l #$1800, d1 */
    r->d[1] = r->d[1] + 0x1800u;
    /* 0x082F14 (no capture reaches it yet, not counted) moveq #$0, d2 */
    r->d[2] = 0u;
    /* 0x082F16 (no capture reaches it yet, not counted) moveq #$f, d3 */
    r->d[3] = 0xFu;
    /* 0x082F18 (no capture reaches it yet, not counted) move.w #$1c, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(0x1Cu));
    /* 0x082F1C (no capture reaches it yet, not counted) swap d4 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);
    /* 0x082F1E (no capture reaches it yet, not counted) move.w -$7f08(a5), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] - 0x7F08u));
    /* 0x082F22 (no capture reaches it yet, not counted) andi.w #$3, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4]) & (uint16_t)(0x3u));
    /* 0x082F26 (no capture reaches it yet, not counted) jsr $3a3b8.l */
    push_long(m, r, 0x82F2Cu);
    if (local_03A3B8(m, r) != 0) return -1;
    zero = r->a[1] == 0u;
    /* 0x082F2C (no capture reaches it yet, not counted) beq.b $82f46 */
    if (zero) goto pc_082F46;
    /* 0x082F2E (no capture reaches it yet, not counted) move.l #$82f90, $28(a1) */
    wr32(m, r->a[1] + 0x28u, 0x82F90u);
    /* 0x082F36 (no capture reaches it yet, not counted) clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x082F3A (no capture reaches it yet, not counted) clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1Cu, 0u);
    /* 0x082F3E (no capture reaches it yet, not counted) move.l #$40, $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0x40u);
pc_082F46:
    /* 0x082F46 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0307F4: Read the hit masks stored in the boss object. */
static int local_0307F4(const f3mem_t *m, f3regs_t *r)
{

    /* 0x0307F4 lea.l $3c(a4), a0 */
    r->a[0] = r->a[4] + 0x3Cu;
    return Gl_0307F8(m, r);
}

/* ROM 0x081210: Test collisions against the right boss section and update its damage state. */
static int local_081210(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;
    uint32_t left;
    uint32_t right;
    bool negative = false;
    bool zero = false;

    /* 0x081210 lea.l $81388(pc), a2 */
    r->a[2] = 0x81388u;
    /* 0x081214 lea.l $813e8(pc), a3 */
    r->a[3] = 0x813E8u;
    /* 0x081218 moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x08121A move.w $6e(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x6Eu));
    /* 0x08121E clr.l $e0(a4) */
    wr32(m, r->a[4] + 0xE0u, 0u);
    /* 0x081222 asl.w #$4, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] << 4);
    /* 0x081224 adda.l d0, a2 */
    r->a[2] = r->a[2] + r->d[0];
    /* 0x081226 adda.l d0, a3 */
    r->a[3] = r->a[3] + r->d[0];
    /* 0x081228 moveq #$3, d7 */
    r->d[7] = 0x3u;
    /* 0x08122A moveq #$0, d6 */
    r->d[6] = 0u;
pc_08122C:
    /* 0x08122C move.w (a2), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2]));
    /* 0x08122E move.w $8(a2), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[2] + 0x8u));
    /* 0x081232 move.w (a3), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[3]));
    /* 0x081234 move.w $8(a3), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[3] + 0x8u));
    /* 0x081238 ext.l d2 */
    r->d[2] = (uint32_t)(int32_t)(int16_t)r->d[2];
    /* 0x08123A ext.l d3 */
    r->d[3] = (uint32_t)(int32_t)(int16_t)r->d[3];
    /* 0x08123C ext.l d4 */
    r->d[4] = (uint32_t)(int32_t)(int16_t)r->d[4];
    /* 0x08123E ext.l d5 */
    r->d[5] = (uint32_t)(int32_t)(int16_t)r->d[5];
    /* 0x081240 add.l $8(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x8u);
    /* 0x081244 add.l $8(a4), d3 */
    r->d[3] = r->d[3] + rd32(m, r->a[4] + 0x8u);
    /* 0x081248 add.l $c(a4), d4 */
    r->d[4] = r->d[4] + rd32(m, r->a[4] + 0xCu);
    /* 0x08124C add.l $c(a4), d5 */
    r->d[5] = r->d[5] + rd32(m, r->a[4] + 0xCu);
    /* 0x081250 jsr $25676.l */
    push_long(m, r, 0x81256u);
    if (local_025676(m, r) != 0) return -1;
    /* 0x081256 move.w d1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[1]));
    /* 0x081258 andi.w #$3fff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) & (uint16_t)(0x3FFFu));
    /* 0x08125C or.w d1, $e2(a4) */
    wr16(m, r->a[4] + 0xE2u, rd16(m, r->a[4] + 0xE2u) | (uint16_t)(r->d[1]));
    /* 0x081260 add.w d0, $e0(a4) */
    wr16(m, r->a[4] + 0xE0u, rd16(m, r->a[4] + 0xE0u) + (uint16_t)(r->d[0]));
    /* 0x081264 lea.l $2(a2), a2 */
    r->a[2] = r->a[2] + 0x2u;
    /* 0x081268 lea.l $2(a3), a3 */
    r->a[3] = r->a[3] + 0x2u;
    /* 0x08126C dbra d7, $8122c */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) goto pc_08122C;
    /* 0x081270 move.w $e0(a4), d0 */
    value = rd16(m, r->a[4] + 0xE0u);
    r->d[0] = set_word(r->d[0], value);
    zero = (uint16_t)(value) == 0u;
    /* 0x081274 bne.b $81278 */
    if (!zero) goto pc_081278;
    /* 0x081276 rts */
    r->a[7] += 4u;
    return 0;
pc_081278:
    /* 0x081278 (no capture reaches it yet, not counted) tst.b $b8(a4) */
    value = rd8(m, r->a[4] + 0xB8u);
    zero = (uint8_t)(value) == 0u;
    /* 0x08127C (no capture reaches it yet, not counted) beq.b $812a8 */
    if (zero) goto pc_0812A8;
    /* 0x08127E (no capture reaches it yet, not counted) sub.w d0, $64(a4) */
    right = (uint16_t)(r->d[0]);
    left = rd16(m, r->a[4] + 0x64u);
    value = (uint16_t)(left - right);
    wr16(m, r->a[4] + 0x64u, value);
    negative = (int16_t)(value) < 0;
    /* 0x081282 (no capture reaches it yet, not counted) bpl.b $812a8 */
    if (!negative) goto pc_0812A8;
    /* 0x081284 (no capture reaches it yet, not counted) move.l #$5000, d0 */
    r->d[0] = 0x5000u;
    /* 0x08128A (no capture reaches it yet, not counted) move.w $e2(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xE2u));
    /* 0x08128E (no capture reaches it yet, not counted) jsr $1f24.l */
    push_long(m, r, 0x81294u);
    if (Gl_001F24(m, r) != 0) return -1;
    /* 0x081294 (no capture reaches it yet, not counted) move.w #$6, $6e(a4) */
    wr16(m, r->a[4] + 0x6Eu, (uint16_t)(0x6u));
    /* 0x08129A (no capture reaches it yet, not counted) moveq #$1, d0 */
    r->d[0] = 0x1u;
    /* 0x08129C (no capture reaches it yet, not counted) lea.l $825e2(pc), a0 */
    r->a[0] = 0x825E2u;
    /* 0x0812A0 (no capture reaches it yet, not counted) jsr $3bbaa.l */
    push_long(m, r, 0x812A6u);
    if (local_03BBAA(m, r) != 0) return -1;
    /* 0x0812A6 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_0812A8:
    /* 0x0812A8 (no capture reaches it yet, not counted) cmpi.w #$4, $6e(a4) */
    right = (uint16_t)(0x4u);
    left = rd16(m, r->a[4] + 0x6Eu);
    value = (uint16_t)(left - right);
    zero = (uint16_t)(value) == 0u;
    /* 0x0812AE (no capture reaches it yet, not counted) bne.b $812e4 */
    if (!zero) goto pc_0812E4;
    /* 0x0812B0 (no capture reaches it yet, not counted) cmpi.w #$168, $64(a4) */
    right = (uint16_t)(0x168u);
    left = rd16(m, r->a[4] + 0x64u);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    /* 0x0812B6 (no capture reaches it yet, not counted) bpl.b $8131a */
    if (!negative) goto pc_08131A;
    /* 0x0812B8 (no capture reaches it yet, not counted) move.l #$5000, d0 */
    r->d[0] = 0x5000u;
    /* 0x0812BE (no capture reaches it yet, not counted) move.w $e2(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xE2u));
    /* 0x0812C2 (no capture reaches it yet, not counted) addq.w #$8, -$4732(a5) */
    wr16(m, r->a[5] - 0x4732u, rd16(m, r->a[5] - 0x4732u) + (uint16_t)(0x8u));
    /* 0x0812C6 (no capture reaches it yet, not counted) jsr $1f24.l */
    push_long(m, r, 0x812CCu);
    if (Gl_001F24(m, r) != 0) return -1;
    /* 0x0812CC (no capture reaches it yet, not counted) move.w #$5, $6e(a4) */
    wr16(m, r->a[4] + 0x6Eu, (uint16_t)(0x5u));
    /* 0x0812D2 (no capture reaches it yet, not counted) moveq #$1, d0 */
    r->d[0] = 0x1u;
    /* 0x0812D4 (no capture reaches it yet, not counted) lea.l $824be(pc), a0 */
    r->a[0] = 0x824BEu;
    /* 0x0812D8 (no capture reaches it yet, not counted) jsr $3bbaa.l */
    push_long(m, r, 0x812DEu);
    if (local_03BBAA(m, r) != 0) return -1;
    /* 0x0812DE (no capture reaches it yet, not counted) jsr $82f48(pc) */
    push_long(m, r, 0x812E2u);
    if (local_082F48(m, r) != 0) return -1;
    /* 0x0812E2 (no capture reaches it yet, not counted) bra.b $8131a */
    goto pc_08131A;
pc_0812E4:
    /* 0x0812E4 (no capture reaches it yet, not counted) cmpi.w #$258, $64(a4) */
    right = (uint16_t)(0x258u);
    left = rd16(m, r->a[4] + 0x64u);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    /* 0x0812EA (no capture reaches it yet, not counted) bpl.b $8131a */
    if (!negative) goto pc_08131A;
    /* 0x0812EC (no capture reaches it yet, not counted) cmpi.w #$4, $6e(a4) */
    right = (uint16_t)(0x4u);
    left = rd16(m, r->a[4] + 0x6Eu);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    /* 0x0812F2 (no capture reaches it yet, not counted) bpl.b $8131a */
    if (!negative) goto pc_08131A;
    /* 0x0812F4 (no capture reaches it yet, not counted) move.l #$5000, d0 */
    r->d[0] = 0x5000u;
    /* 0x0812FA (no capture reaches it yet, not counted) move.w $e2(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xE2u));
    /* 0x0812FE (no capture reaches it yet, not counted) jsr $1f24.l */
    push_long(m, r, 0x81304u);
    if (Gl_001F24(m, r) != 0) return -1;
    /* 0x081304 (no capture reaches it yet, not counted) addq.w #$5, -$4732(a5) */
    wr16(m, r->a[5] - 0x4732u, rd16(m, r->a[5] - 0x4732u) + (uint16_t)(0x5u));
    /* 0x081308 (no capture reaches it yet, not counted) move.w #$4, $6e(a4) */
    wr16(m, r->a[4] + 0x6Eu, (uint16_t)(0x4u));
    /* 0x08130E (no capture reaches it yet, not counted) moveq #$1, d0 */
    r->d[0] = 0x1u;
    /* 0x081310 (no capture reaches it yet, not counted) lea.l $82418(pc), a0 */
    r->a[0] = 0x82418u;
    /* 0x081314 (no capture reaches it yet, not counted) jsr $3bbaa.l */
    push_long(m, r, 0x8131Au);
    if (local_03BBAA(m, r) != 0) return -1;
pc_08131A:
    /* 0x08131A (no capture reaches it yet, not counted) tst.w $6a(a4) */
    value = rd16(m, r->a[4] + 0x6Au);
    negative = (int16_t)(value) < 0;
    /* 0x08131E (no capture reaches it yet, not counted) bpl.b $81326 */
    if (!negative) goto pc_081326;
    /* 0x081320 (no capture reaches it yet, not counted) move.w #$1, $6a(a4) */
    wr16(m, r->a[4] + 0x6Au, (uint16_t)(0x1u));
pc_081326:
    /* 0x081326 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x082F48 (no capture reaches it yet, not counted). */
static int local_082F48(const f3mem_t *m, f3regs_t *r)
{
    bool zero = false;

    /* 0x082F48 (no capture reaches it yet, not counted) move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x082F4C (no capture reaches it yet, not counted) addi.l #$6000, d0 */
    r->d[0] = r->d[0] + 0x6000u;
    /* 0x082F52 (no capture reaches it yet, not counted) move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x082F56 (no capture reaches it yet, not counted) addi.l #$1800, d1 */
    r->d[1] = r->d[1] + 0x1800u;
    /* 0x082F5C (no capture reaches it yet, not counted) moveq #$0, d2 */
    r->d[2] = 0u;
    /* 0x082F5E (no capture reaches it yet, not counted) moveq #$f, d3 */
    r->d[3] = 0xFu;
    /* 0x082F60 (no capture reaches it yet, not counted) move.w #$1c, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(0x1Cu));
    /* 0x082F64 (no capture reaches it yet, not counted) swap d4 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);
    /* 0x082F66 (no capture reaches it yet, not counted) move.w -$7f08(a5), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] - 0x7F08u));
    /* 0x082F6A (no capture reaches it yet, not counted) andi.w #$3, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4]) & (uint16_t)(0x3u));
    /* 0x082F6E (no capture reaches it yet, not counted) jsr $3a3b8.l */
    push_long(m, r, 0x82F74u);
    if (local_03A3B8(m, r) != 0) return -1;
    zero = r->a[1] == 0u;
    /* 0x082F74 (no capture reaches it yet, not counted) beq.b $82f8e */
    if (zero) goto pc_082F8E;
    /* 0x082F76 (no capture reaches it yet, not counted) move.l #$82f90, $28(a1) */
    wr32(m, r->a[1] + 0x28u, 0x82F90u);
    /* 0x082F7E (no capture reaches it yet, not counted) clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x082F82 (no capture reaches it yet, not counted) clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1Cu, 0u);
    /* 0x082F86 (no capture reaches it yet, not counted) move.l #$40, $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0x40u);
pc_082F8E:
    /* 0x082F8E (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x082FAA (no capture reaches it yet, not counted). */
static int local_082FAA(const f3mem_t *m, f3regs_t *r)
{
    bool zero = false;

    /* 0x082FAA (no capture reaches it yet, not counted) move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x082FAE (no capture reaches it yet, not counted) move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x082FB2 (no capture reaches it yet, not counted) subi.l #$800, d1 */
    r->d[1] = r->d[1] - 0x800u;
    /* 0x082FB8 (no capture reaches it yet, not counted) move.l #$2000, d2 */
    r->d[2] = 0x2000u;
    /* 0x082FBE (no capture reaches it yet, not counted) moveq #$f, d3 */
    r->d[3] = 0xFu;
    /* 0x082FC0 (no capture reaches it yet, not counted) move.w #$1c, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(0x1Cu));
    /* 0x082FC4 (no capture reaches it yet, not counted) swap d4 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);
    /* 0x082FC6 (no capture reaches it yet, not counted) move.w -$7f08(a5), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] - 0x7F08u));
    /* 0x082FCA (no capture reaches it yet, not counted) andi.w #$3, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4]) & (uint16_t)(0x3u));
    /* 0x082FCE (no capture reaches it yet, not counted) jsr $3a3b8.l */
    push_long(m, r, 0x82FD4u);
    if (local_03A3B8(m, r) != 0) return -1;
    zero = r->a[1] == 0u;
    /* 0x082FD4 (no capture reaches it yet, not counted) beq.b $82fee */
    if (zero) goto pc_082FEE;
    /* 0x082FD6 (no capture reaches it yet, not counted) move.l #$82ff0, $28(a1) */
    wr32(m, r->a[1] + 0x28u, 0x82FF0u);
    /* 0x082FDE (no capture reaches it yet, not counted) clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x082FE2 (no capture reaches it yet, not counted) clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1Cu, 0u);
    /* 0x082FE6 (no capture reaches it yet, not counted) move.l #$ffffff80, $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0xFFFFFF80u);
pc_082FEE:
    /* 0x082FEE (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x005948 (no capture reaches it yet, not counted). */
static int local_005948(const f3mem_t *m, f3regs_t *r)
{

    /* 0x005948 (no capture reaches it yet, not counted) move.w #$3, -$5cf2(a5) */
    wr16(m, r->a[5] - 0x5CF2u, (uint16_t)(0x3u));
    /* 0x00594E (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x080EC6 (no capture reaches it yet, not counted). */
static int local_080EC6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;
    uint32_t left;
    uint32_t right;
    bool negative = false;
    bool zero = false;

    /* 0x080EC6 (no capture reaches it yet, not counted) cmpi.w #$6, $6c(a4) */
    right = (uint16_t)(0x6u);
    left = rd16(m, r->a[4] + 0x6Cu);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    /* 0x080ECC (no capture reaches it yet, not counted) bpl.b $80f00 */
    if (!negative) goto pc_080F00;
    /* 0x080ECE (no capture reaches it yet, not counted) cmpi.w #$5, $6c(a4) */
    right = (uint16_t)(0x5u);
    left = rd16(m, r->a[4] + 0x6Cu);
    value = (uint16_t)(left - right);
    zero = (uint16_t)(value) == 0u;
    /* 0x080ED4 (no capture reaches it yet, not counted) bne.b $80eea */
    if (!zero) goto pc_080EEA;
    /* 0x080ED6 (no capture reaches it yet, not counted) move.w #$6, $6c(a4) */
    wr16(m, r->a[4] + 0x6Cu, (uint16_t)(0x6u));
    /* 0x080EDC (no capture reaches it yet, not counted) moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x080EDE (no capture reaches it yet, not counted) lea.l $825e2(pc), a0 */
    r->a[0] = 0x825E2u;
    /* 0x080EE2 (no capture reaches it yet, not counted) jsr $3bbaa.l */
    push_long(m, r, 0x80EE8u);
    if (local_03BBAA(m, r) != 0) return -1;
    /* 0x080EE8 (no capture reaches it yet, not counted) bra.b $80f00 */
    goto pc_080F00;
pc_080EEA:
    /* 0x080EEA (no capture reaches it yet, not counted) move.w #$6, $6c(a4) */
    wr16(m, r->a[4] + 0x6Cu, (uint16_t)(0x6u));
    /* 0x080EF0 (no capture reaches it yet, not counted) moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x080EF2 (no capture reaches it yet, not counted) lea.l $824be(pc), a0 */
    r->a[0] = 0x824BEu;
    /* 0x080EF6 (no capture reaches it yet, not counted) jsr $3bbaa.l */
    push_long(m, r, 0x80EFCu);
    if (local_03BBAA(m, r) != 0) return -1;
    /* 0x080EFC (no capture reaches it yet, not counted) jsr $82f00(pc) */
    push_long(m, r, 0x80F00u);
    if (local_082F00(m, r) != 0) return -1;
pc_080F00:
    /* 0x080F00 (no capture reaches it yet, not counted) cmpi.w #$6, $6e(a4) */
    right = (uint16_t)(0x6u);
    left = rd16(m, r->a[4] + 0x6Eu);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    /* 0x080F06 (no capture reaches it yet, not counted) bpl.b $80f3a */
    if (!negative) goto pc_080F3A;
    /* 0x080F08 (no capture reaches it yet, not counted) cmpi.w #$5, $6e(a4) */
    right = (uint16_t)(0x5u);
    left = rd16(m, r->a[4] + 0x6Eu);
    value = (uint16_t)(left - right);
    zero = (uint16_t)(value) == 0u;
    /* 0x080F0E (no capture reaches it yet, not counted) bne.b $80f24 */
    if (!zero) goto pc_080F24;
    /* 0x080F10 (no capture reaches it yet, not counted) move.w #$6, $6e(a4) */
    wr16(m, r->a[4] + 0x6Eu, (uint16_t)(0x6u));
    /* 0x080F16 (no capture reaches it yet, not counted) moveq #$1, d0 */
    r->d[0] = 0x1u;
    /* 0x080F18 (no capture reaches it yet, not counted) lea.l $825e2(pc), a0 */
    r->a[0] = 0x825E2u;
    /* 0x080F1C (no capture reaches it yet, not counted) jsr $3bbaa.l */
    push_long(m, r, 0x80F22u);
    if (local_03BBAA(m, r) != 0) return -1;
    /* 0x080F22 (no capture reaches it yet, not counted) bra.b $80f3a */
    goto pc_080F3A;
pc_080F24:
    /* 0x080F24 (no capture reaches it yet, not counted) move.w #$6, $6e(a4) */
    wr16(m, r->a[4] + 0x6Eu, (uint16_t)(0x6u));
    /* 0x080F2A (no capture reaches it yet, not counted) moveq #$1, d0 */
    r->d[0] = 0x1u;
    /* 0x080F2C (no capture reaches it yet, not counted) lea.l $824be(pc), a0 */
    r->a[0] = 0x824BEu;
    /* 0x080F30 (no capture reaches it yet, not counted) jsr $3bbaa.l */
    push_long(m, r, 0x80F36u);
    if (local_03BBAA(m, r) != 0) return -1;
    /* 0x080F36 (no capture reaches it yet, not counted) jsr $82f48(pc) */
    push_long(m, r, 0x80F3Au);
    if (local_082F48(m, r) != 0) return -1;
pc_080F3A:
    /* 0x080F3A (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x082D64 (no capture reaches it yet, not counted). */
static int local_082D64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;
    uint32_t left;
    uint32_t right;
    bool negative = false;
    bool zero = false;

    /* 0x082D64 (no capture reaches it yet, not counted) move.w $106(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x106u));
    /* 0x082D68 (no capture reaches it yet, not counted) sub.w $36(a4), d0 */
    right = rd16(m, r->a[4] + 0x36u);
    left = (uint16_t)(r->d[0]);
    value = (uint16_t)(left - right);
    r->d[0] = set_word(r->d[0], value);
    zero = (uint16_t)(value) == 0u;
    /* 0x082D6C (no capture reaches it yet, not counted) beq.b $82dc6 */
    if (zero) goto pc_082DC6;
    /* 0x082D6E (no capture reaches it yet, not counted) cmpi.w #$6ff, d0 */
    right = (uint16_t)(0x6FFu);
    left = (uint16_t)(r->d[0]);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    /* 0x082D72 (no capture reaches it yet, not counted) bmi.b $82dc6 */
    if (negative) goto pc_082DC6;
    /* 0x082D74 (no capture reaches it yet, not counted) move.w $36(a4), $106(a4) */
    wr16(m, r->a[4] + 0x106u, rd16(m, r->a[4] + 0x36u));
    /* 0x082D7A (no capture reaches it yet, not counted) ext.l d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];
    /* 0x082D7C (no capture reaches it yet, not counted) divu.w #$6ff, d0 */
    r->d[0] = divide_unsigned(r->d[0], (uint16_t)(0x6FFu));
    /* 0x082D80 (no capture reaches it yet, not counted) andi.l #$f, d0 */
    r->d[0] = r->d[0] & 0xFu;
    /* 0x082D86 (no capture reaches it yet, not counted) move.l d0, d1 */
    r->d[1] = r->d[0];
    /* 0x082D88 (no capture reaches it yet, not counted) move.l d0, d2 */
    r->d[2] = r->d[0];
    /* 0x082D8A (no capture reaches it yet, not counted) asl.w #$3, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] << 3);
    /* 0x082D8C (no capture reaches it yet, not counted) mulu.w #$62, d1 */
    r->d[1] = (uint16_t)((uint16_t)(0x62u)) * (uint16_t)(r->d[1]);
    /* 0x082D90 (no capture reaches it yet, not counted) mulu.w #$14, d2 */
    r->d[2] = (uint16_t)((uint16_t)(0x14u)) * (uint16_t)(r->d[2]);
    /* 0x082D94 (no capture reaches it yet, not counted) movea.l $108(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x108u);
    /* 0x082D98 (no capture reaches it yet, not counted) adda.l d0, a0 */
    r->a[0] = r->a[0] + r->d[0];
    /* 0x082D9A (no capture reaches it yet, not counted) move.l a0, $108(a4) */
    wr32(m, r->a[4] + 0x108u, r->a[0]);
    /* 0x082D9E (no capture reaches it yet, not counted) add.l d1, $c0(a4) */
    wr32(m, r->a[4] + 0xC0u, rd32(m, r->a[4] + 0xC0u) + r->d[1]);
    /* 0x082DA2 (no capture reaches it yet, not counted) add.l d2, $c8(a4) */
    wr32(m, r->a[4] + 0xC8u, rd32(m, r->a[4] + 0xC8u) + r->d[2]);
    /* 0x082DA6 (no capture reaches it yet, not counted) move.w #$46ec, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0x46ECu));
    /* 0x082DAA (no capture reaches it yet, not counted) moveq #$3, d1 */
    r->d[1] = 0x3u;
    /* 0x082DAC (no capture reaches it yet, not counted) jsr $2c50.l */
    push_long(m, r, 0x82DB2u);
    if (Gl_002C50(m, r) != 0) return -1;
    /* 0x082DB2 (no capture reaches it yet, not counted) tst.b $7c(a4) */
    /* 0x082DB6 (no capture reaches it yet, not counted) movea.l $c8(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0xC8u);
    /* 0x082DBA (no capture reaches it yet, not counted) move.w #$4704, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0x4704u));
    /* 0x082DBE (no capture reaches it yet, not counted) moveq #$9, d1 */
    r->d[1] = 0x9u;
    /* 0x082DC0 (no capture reaches it yet, not counted) jsr $2c50.l */
    push_long(m, r, 0x82DC6u);
    if (Gl_002C50(m, r) != 0) return -1;
pc_082DC6:
    /* 0x082DC6 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x080E24 (no capture reaches it yet, not counted). */
static int local_080E24(const f3mem_t *m, f3regs_t *r)
{
    bool zero = false;

    /* 0x080E24 (no capture reaches it yet, not counted) st.b $1(a2) */
    wr8(m, r->a[2] + 0x1u, (true) ? 0xFFu : 0u);
    /* 0x080E28 (no capture reaches it yet, not counted) move.l #$fffff6ab, d0 */
    r->d[0] = 0xFFFFF6ABu;
    /* 0x080E2E (no capture reaches it yet, not counted) muls.l d6, d0 */
    r->d[0] = (uint32_t)(int32_t)(int32_t)(r->d[6]) * (uint32_t)(int32_t)(int32_t)r->d[0];
    /* 0x080E32 (no capture reaches it yet, not counted) add.l $8(a4), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x8u);
    /* 0x080E36 (no capture reaches it yet, not counted) addi.l #$ffffd800, d0 */
    r->d[0] = r->d[0] + 0xFFFFD800u;
    /* 0x080E3C (no capture reaches it yet, not counted) move.l $e4(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xE4u);
    /* 0x080E40 (no capture reaches it yet, not counted) move.l $e8(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0xE8u);
    /* 0x080E44 (no capture reaches it yet, not counted) subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x080E4A (no capture reaches it yet, not counted) move.w #$4e, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)(0x4Eu));
    /* 0x080E4E (no capture reaches it yet, not counted) moveq #$0, d4 */
    r->d[4] = 0u;
    /* 0x080E50 (no capture reaches it yet, not counted) move.w $46(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x46u));
    /* 0x080E54 (no capture reaches it yet, not counted) swap d4 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);
    /* 0x080E56 (no capture reaches it yet, not counted) jsr $3a606.l */
    push_long(m, r, 0x80E5Cu);
    if (local_03A606(m, r) != 0) return -1;
    zero = r->a[1] == 0u;
    /* 0x080E5C (no capture reaches it yet, not counted) beq.b $80e76 */
    if (zero) goto pc_080E76;
    /* 0x080E5E (no capture reaches it yet, not counted) move.w #$31, -(a7) */
    r->a[7] -= 2u;
    wr16(m, r->a[7], (uint16_t)(0x31u));
    /* 0x080E62 (no capture reaches it yet, not counted) jsr $b562a.l */
    push_long(m, r, 0x80E68u);
    if (local_0B562A(m, r) != 0) return -1;
    /* 0x080E68 (no capture reaches it yet, not counted) addq.l #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
    /* 0x080E6A (no capture reaches it yet, not counted) clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x080E6E (no capture reaches it yet, not counted) clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1Cu, 0u);
    /* 0x080E72 (no capture reaches it yet, not counted) clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
pc_080E76:
    /* 0x080E76 (no capture reaches it yet, not counted) move.l #$955, d0 */
    r->d[0] = 0x955u;
    /* 0x080E7C (no capture reaches it yet, not counted) muls.l d6, d0 */
    r->d[0] = (uint32_t)(int32_t)(int32_t)(r->d[6]) * (uint32_t)(int32_t)(int32_t)r->d[0];
    /* 0x080E80 (no capture reaches it yet, not counted) add.l $8(a4), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x8u);
    /* 0x080E84 (no capture reaches it yet, not counted) addi.l #$2800, d0 */
    r->d[0] = r->d[0] + 0x2800u;
    /* 0x080E8A (no capture reaches it yet, not counted) move.l $e4(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xE4u);
    /* 0x080E8E (no capture reaches it yet, not counted) move.l $e8(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0xE8u);
    /* 0x080E92 (no capture reaches it yet, not counted) subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x080E98 (no capture reaches it yet, not counted) move.w #$4e, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)(0x4Eu));
    /* 0x080E9C (no capture reaches it yet, not counted) moveq #$0, d4 */
    r->d[4] = 0u;
    /* 0x080E9E (no capture reaches it yet, not counted) move.w $46(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x46u));
    /* 0x080EA2 (no capture reaches it yet, not counted) swap d4 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);
    /* 0x080EA4 (no capture reaches it yet, not counted) jsr $3a606.l */
    push_long(m, r, 0x80EAAu);
    if (local_03A606(m, r) != 0) return -1;
    zero = r->a[1] == 0u;
    /* 0x080EAA (no capture reaches it yet, not counted) beq.b $80ec4 */
    if (zero) goto pc_080EC4;
    /* 0x080EAC (no capture reaches it yet, not counted) move.w #$31, -(a7) */
    r->a[7] -= 2u;
    wr16(m, r->a[7], (uint16_t)(0x31u));
    /* 0x080EB0 (no capture reaches it yet, not counted) jsr $b562a.l */
    push_long(m, r, 0x80EB6u);
    if (local_0B562A(m, r) != 0) return -1;
    /* 0x080EB6 (no capture reaches it yet, not counted) addq.l #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
    /* 0x080EB8 (no capture reaches it yet, not counted) clr.l $18(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x080EBC (no capture reaches it yet, not counted) clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x1Cu, 0u);
    /* 0x080EC0 (no capture reaches it yet, not counted) clr.l $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0u);
pc_080EC4:
    /* 0x080EC4 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x03A606 (no capture reaches it yet, not counted). */
static int local_03A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;
    uint32_t address;
    bool negative = false;
    bool zero = false;

    /* 0x03A606 (no capture reaches it yet, not counted) move.l d7, -(a7) */
    r->a[7] -= 4u;
    wr32(m, r->a[7], r->d[7]);
    /* 0x03A608 (no capture reaches it yet, not counted) not.b $620d(a5) */
    value = ~rd8(m, r->a[5] + 0x620Du);
    wr8(m, r->a[5] + 0x620Du, value);
    negative = (int8_t)(value) < 0;
    /* 0x03A60C (no capture reaches it yet, not counted) bmi.b $3a62c */
    if (negative) goto pc_03A62C;
    /* 0x03A60E (no capture reaches it yet, not counted) lea.l $41c608.l, a1 */
    r->a[1] = 0x41C608u;
    /* 0x03A614 (no capture reaches it yet, not counted) move.w #$2f, d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(0x2Fu));
pc_03A618:
    /* 0x03A618 (no capture reaches it yet, not counted) tst.w (a1) */
    value = rd16(m, r->a[1]);
    zero = (uint16_t)(value) == 0u;
    /* 0x03A61A (no capture reaches it yet, not counted) beq.b $3a64a */
    if (zero) goto pc_03A64A;
    /* 0x03A61C (no capture reaches it yet, not counted) lea.l $80(a1), a1 */
    r->a[1] = r->a[1] + 0x80u;
    /* 0x03A620 (no capture reaches it yet, not counted) dbra d7, $3a618 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) goto pc_03A618;
    /* 0x03A624 (no capture reaches it yet, not counted) move.l (a7)+, d7 */
    value = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[7] = value;
    /* 0x03A626 (no capture reaches it yet, not counted) suba.l a1, a1 */
    r->a[1] = r->a[1] - r->a[1];
    /* 0x03A628 (no capture reaches it yet, not counted) tst.l a1 */
    /* 0x03A62A (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_03A62C:
    /* 0x03A62C (no capture reaches it yet, not counted) lea.l $41de08.l, a1 */
    r->a[1] = 0x41DE08u;
    /* 0x03A632 (no capture reaches it yet, not counted) move.w #$2f, d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(0x2Fu));
pc_03A636:
    /* 0x03A636 (no capture reaches it yet, not counted) lea.l -$80(a1), a1 */
    r->a[1] = r->a[1] - 0x80u;
    /* 0x03A63A (no capture reaches it yet, not counted) tst.w (a1) */
    value = rd16(m, r->a[1]);
    zero = (uint16_t)(value) == 0u;
    /* 0x03A63C (no capture reaches it yet, not counted) beq.b $3a64a */
    if (zero) goto pc_03A64A;
    /* 0x03A63E (no capture reaches it yet, not counted) dbra d7, $3a636 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) goto pc_03A636;
    /* 0x03A642 (no capture reaches it yet, not counted) move.l (a7)+, d7 */
    value = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[7] = value;
    /* 0x03A644 (no capture reaches it yet, not counted) suba.l a1, a1 */
    r->a[1] = r->a[1] - r->a[1];
    /* 0x03A646 (no capture reaches it yet, not counted) tst.l a1 */
    /* 0x03A648 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_03A64A:
    /* 0x03A64A (no capture reaches it yet, not counted) move.w d3, (a1) */
    wr16(m, r->a[1], (uint16_t)(r->d[3]));
    /* 0x03A64C (no capture reaches it yet, not counted) move.l $ee66(a16, d3.w * 4), $4(a1) */
    wr32(m, r->a[1] + 0x4u, rd32(m, 0x394B4u + (uint32_t)(int32_t)(int16_t)r->d[3] * 4u));
    /* 0x03A654 (no capture reaches it yet, not counted) movem.l d0-d2, $8(a1) */
    address = r->a[1] + 0x8u;
    wr32(m, address, r->d[0]);
    wr32(m, address + 0x4u, r->d[1]);
    wr32(m, address + 0x8u, r->d[2]);
    /* 0x03A65A (no capture reaches it yet, not counted) move.l d4, $40(a1) */
    wr32(m, r->a[1] + 0x40u, r->d[4]);
    /* 0x03A65E (no capture reaches it yet, not counted) clr.l $3c(a1) */
    wr32(m, r->a[1] + 0x3Cu, 0u);
    /* 0x03A662 (no capture reaches it yet, not counted) clr.w $34(a1) */
    wr16(m, r->a[1] + 0x34u, 0u);
    /* 0x03A666 (no capture reaches it yet, not counted) clr.w $3a(a1) */
    wr16(m, r->a[1] + 0x3Au, 0u);
    /* 0x03A66A (no capture reaches it yet, not counted) move.w #$7ff, $24(a1) */
    wr16(m, r->a[1] + 0x24u, (uint16_t)(0x7FFu));
    /* 0x03A670 (no capture reaches it yet, not counted) move.w #$7ff, $26(a1) */
    wr16(m, r->a[1] + 0x26u, (uint16_t)(0x7FFu));
    /* 0x03A676 (no capture reaches it yet, not counted) move.l (a7)+, d7 */
    value = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[7] = value;
    /* 0x03A678 (no capture reaches it yet, not counted) tst.l a1 */
    /* 0x03A67A (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x0B562A (no capture reaches it yet, not counted). */
static int local_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;
    bool negative = false;
    bool zero = false;

    /* 0x0B562A (no capture reaches it yet, not counted) tst.b -$5d1c(a5) */
    value = rd8(m, r->a[5] - 0x5D1Cu);
    negative = (int8_t)(value) < 0;
    /* 0x0B562E (no capture reaches it yet, not counted) bmi.b $b563e */
    if (negative) return local_0B563E(m, r);
    /* 0x0B5630 (no capture reaches it yet, not counted) tst.b -$5d50(a5) */
    value = rd8(m, r->a[5] - 0x5D50u);
    zero = (uint8_t)(value) == 0u;
    /* 0x0B5634 (no capture reaches it yet, not counted) beq.b $b563c */
    if (zero) goto pc_0B563C;
    /* 0x0B5636 (no capture reaches it yet, not counted) tst.b -$5cf7(a5) */
    value = rd8(m, r->a[5] - 0x5CF7u);
    zero = (uint8_t)(value) == 0u;
    /* 0x0B563A (no capture reaches it yet, not counted) bne.b $b563e */
    if (!zero) return local_0B563E(m, r);
pc_0B563C:
    /* 0x0B563C (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x0B563E (no capture reaches it yet, not counted). */
static int local_0B563E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;
    bool negative = false;

    /* 0x0B563E (no capture reaches it yet, not counted) tst.b -$7f5c(a5) */
    value = rd8(m, r->a[5] - 0x7F5Cu);
    negative = (int8_t)(value) < 0;
    /* 0x0B5642 (no capture reaches it yet, not counted) bmi.b $b563c */
    if (negative) return local_0B563C(m, r);
    /* 0x0B5644 outside function */
    return -1;
}

/* 0x0B563C (no capture reaches it yet, not counted). */
static int local_0B563C(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    /* 0x0B563C (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x030880 (no capture reaches it yet, not counted). */
static int local_030880(const f3mem_t *m, f3regs_t *r)
{

    /* 0x030880 (no capture reaches it yet, not counted) lea.l $3c(a4), a0 */
    r->a[0] = r->a[4] + 0x3Cu;
    return Gl_030884(m, r);
}

int Gl_08076E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;
    uint32_t left;
    uint32_t right;
    uint32_t bit;
    bool negative = false;
    bool zero = false;

    /* 0x08076E tst.w $60(a4) */
    value = rd16(m, r->a[4] + 0x60u);
    negative = (int16_t)(value) < 0;
    /* 0x080772 bmi.b $80778 */
    if (negative) goto pc_080778;
    /* 0x080774 subq.w #$1, $60(a4) */
    wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) - (uint16_t)(0x1u));
pc_080778:
    /* 0x080778 move.l $14(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x14u);
    /* 0x08077C sub.l -$2964(a5), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x2964u);
    /* 0x080780 move.l d0, $c(a4) */
    wr32(m, r->a[4] + 0xCu, r->d[0]);
    /* 0x080784 move.l #$12000, d1 */
    r->d[1] = 0x12000u;
    /* 0x08078A move.l $10(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x10u);
    /* 0x08078E asr.l #$8, d0 */
    r->d[0] = (int32_t)(r->d[0]) >> 8;
    /* 0x080790 andi.l #$ffff, d0 */
    r->d[0] = r->d[0] & 0xFFFFu;
    /* 0x080796 addi.w #$100, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) + (uint16_t)(0x100u));
    /* 0x08079A divs.w d0, d1 */
    r->d[1] = divide_signed(r->d[1], (uint16_t)(r->d[0]));
    /* 0x08079C move.w #$100, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(0x100u));
    /* 0x0807A0 sub.w d1, d4 */
    right = (uint16_t)(r->d[1]);
    left = (uint16_t)(r->d[4]);
    value = (uint16_t)(left - right);
    r->d[4] = set_word(r->d[4], value);
    negative = (int16_t)(value) < 0;
    /* 0x0807A2 bpl.b $807a6 */
    if (!negative) goto pc_0807A6;
    /* 0x0807A4 (no capture reaches it yet, not counted) moveq #$0, d4 */
    r->d[4] = 0u;
pc_0807A6:
    /* 0x0807A6 move.w d4, $44(a4) */
    wr16(m, r->a[4] + 0x44u, (uint16_t)(r->d[4]));
    /* 0x0807AA move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x0807AE move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x0807B2 move.l $10(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x0807B6 asr.l #$8, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 8;
    /* 0x0807B8 addi.w #$100, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2]) + (uint16_t)(0x100u));
    /* 0x0807BC sub.l -$2968(a5), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x2968u);
    /* 0x0807C0 divs.w d2, d0 */
    r->d[0] = divide_signed(r->d[0], (uint16_t)(r->d[2]));
    /* 0x0807C2 divs.w d2, d1 */
    r->d[1] = divide_signed(r->d[1], (uint16_t)(r->d[2]));
    /* 0x0807C4 move.w d0, $24(a4) */
    wr16(m, r->a[4] + 0x24u, (uint16_t)(r->d[0]));
    /* 0x0807C8 move.w d1, $26(a4) */
    wr16(m, r->a[4] + 0x26u, (uint16_t)(r->d[1]));
    /* 0x0807CC tst.w -$5ce4(a5) */
    value = rd16(m, r->a[5] - 0x5CE4u);
    zero = (uint16_t)(value) == 0u;
    /* 0x0807D0 bne.w $808da */
    if (!zero) goto pc_0808DA;
    /* 0x0807D4 tst.b $110(a4) */
    value = rd8(m, r->a[4] + 0x110u);
    zero = (uint8_t)(value) == 0u;
    /* 0x0807D8 beq.w $808da */
    if (zero) goto pc_0808DA;
    /* 0x0807DC jsr $307f4.l */
    push_long(m, r, 0x807E2u);
    if (local_0307F4(m, r) != 0) return -1;
    /* 0x0807E2 move.w d1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[1]));
    /* 0x0807E4 andi.w #$3fff, d0 */
    right = (uint16_t)(0x3FFFu);
    value = (uint16_t)(r->d[0]) & right;
    r->d[0] = set_word(r->d[0], value);
    zero = (uint16_t)(value) == 0u;
    /* 0x0807E8 beq.w $808da */
    if (zero) goto pc_0808DA;
    /* 0x0807EC (no capture reaches it yet, not counted) sub.w d0, $36(a4) */
    right = (uint16_t)(r->d[0]);
    left = rd16(m, r->a[4] + 0x36u);
    value = (uint16_t)(left - right);
    wr16(m, r->a[4] + 0x36u, value);
    negative = (int16_t)(value) < 0;
    /* 0x0807F0 (no capture reaches it yet, not counted) bpl.b $8085a */
    if (!negative) goto pc_08085A;
    /* 0x0807F2 (no capture reaches it yet, not counted) move.l #$80f5a, $4(a4) */
    wr32(m, r->a[4] + 0x4u, 0x80F5Au);
    /* 0x0807FA (no capture reaches it yet, not counted) move.w #$4f, -(a7) */
    r->a[7] -= 2u;
    wr16(m, r->a[7], (uint16_t)(0x4Fu));
    /* 0x0807FE (no capture reaches it yet, not counted) jsr $b57d2.l */
    push_long(m, r, 0x80804u);
    if (Gl_0B57D2(m, r) != 0) return -1;
    /* 0x080804 (no capture reaches it yet, not counted) addq.l #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
    /* 0x080806 (no capture reaches it yet, not counted) move.w #$4d, -(a7) */
    r->a[7] -= 2u;
    wr16(m, r->a[7], (uint16_t)(0x4Du));
    /* 0x08080A (no capture reaches it yet, not counted) jsr $b57d2.l */
    push_long(m, r, 0x80810u);
    if (Gl_0B57D2(m, r) != 0) return -1;
    /* 0x080810 (no capture reaches it yet, not counted) addq.l #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
    /* 0x080812 (no capture reaches it yet, not counted) move.w #$c000, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0xC000u));
    /* 0x080816 (no capture reaches it yet, not counted) move.l #$350000, d0 */
    r->d[0] = 0x350000u;
    /* 0x08081C (no capture reaches it yet, not counted) jsr $1f24.l */
    push_long(m, r, 0x80822u);
    if (Gl_001F24(m, r) != 0) return -1;
    /* 0x080822 (no capture reaches it yet, not counted) addi.w #$1e, -$4732(a5) */
    wr16(m, r->a[5] - 0x4732u, rd16(m, r->a[5] - 0x4732u) + (uint16_t)(0x1Eu));
    /* 0x080828 (no capture reaches it yet, not counted) move.w #$40, $100(a4) */
    wr16(m, r->a[4] + 0x100u, (uint16_t)(0x40u));
    /* 0x08082E (no capture reaches it yet, not counted) moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x080830 (no capture reaches it yet, not counted) lea.l $814ca(pc), a0 */
    r->a[0] = 0x814CAu;
    /* 0x080834 (no capture reaches it yet, not counted) jsr $3bbaa.l */
    push_long(m, r, 0x8083Au);
    if (local_03BBAA(m, r) != 0) return -1;
    /* 0x08083A (no capture reaches it yet, not counted) move.w #$ffff, -$5ce4(a5) */
    wr16(m, r->a[5] - 0x5CE4u, (uint16_t)(0xFFFFu));
    /* 0x080840 (no capture reaches it yet, not counted) jsr $30880.l */
    push_long(m, r, 0x80846u);
    if (local_030880(m, r) != 0) return -1;
    /* 0x080846 (no capture reaches it yet, not counted) lea.l $70(a4), a0 */
    r->a[0] = r->a[4] + 0x70u;
    /* 0x08084A (no capture reaches it yet, not counted) jsr $30884.l */
    push_long(m, r, 0x80850u);
    if (Gl_030884(m, r) != 0) return -1;
    /* 0x080850 (no capture reaches it yet, not counted) jsr $5948.l */
    push_long(m, r, 0x80856u);
    if (local_005948(m, r) != 0) return -1;
    /* 0x080856 (no capture reaches it yet, not counted) jmp $80f5a(pc) */
    goto pc_080F5A;
pc_08085A:
    /* 0x08085A (no capture reaches it yet, not counted) move.l d1, -(a7) */
    r->a[7] -= 4u;
    wr32(m, r->a[7], r->d[1]);
    /* 0x08085C (no capture reaches it yet, not counted) jsr $82d64(pc) */
    push_long(m, r, 0x80860u);
    if (local_082D64(m, r) != 0) return -1;
    /* 0x080860 (no capture reaches it yet, not counted) move.l (a7)+, d1 */
    value = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[1] = value;
    /* 0x080862 (no capture reaches it yet, not counted) cmpi.w #$347f, $36(a4) */
    right = (uint16_t)(0x347Fu);
    left = rd16(m, r->a[4] + 0x36u);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    /* 0x080868 (no capture reaches it yet, not counted) bpl.w $808ce */
    if (!negative) goto pc_0808CE;
    /* 0x08086C (no capture reaches it yet, not counted) tst.b $7c(a4) */
    value = rd8(m, r->a[4] + 0x7Cu);
    zero = (uint8_t)(value) == 0u;
    /* 0x080870 (no capture reaches it yet, not counted) bne.w $808ce */
    if (!zero) goto pc_0808CE;
    /* 0x080874 (no capture reaches it yet, not counted) st.b $7c(a4) */
    wr8(m, r->a[4] + 0x7Cu, (true) ? 0xFFu : 0u);
    /* 0x080878 (no capture reaches it yet, not counted) andi.w #$c000, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1]) & (uint16_t)(0xC000u));
    /* 0x08087C (no capture reaches it yet, not counted) move.l #$10000, d0 */
    r->d[0] = 0x10000u;
    /* 0x080882 (no capture reaches it yet, not counted) jsr $1f24.l */
    push_long(m, r, 0x80888u);
    if (Gl_001F24(m, r) != 0) return -1;
    /* 0x080888 (no capture reaches it yet, not counted) addq.w #$5, -$4732(a5) */
    wr16(m, r->a[5] - 0x4732u, rd16(m, r->a[5] - 0x4732u) + (uint16_t)(0x5u));
    /* 0x08088C (no capture reaches it yet, not counted) sf.b $10c(a4) */
    wr8(m, r->a[4] + 0x10Cu, (false) ? 0xFFu : 0u);
    /* 0x080890 (no capture reaches it yet, not counted) moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x080892 (no capture reaches it yet, not counted) lea.l $82720(pc), a0 */
    r->a[0] = 0x82720u;
    /* 0x080896 (no capture reaches it yet, not counted) jsr $3bbaa.l */
    push_long(m, r, 0x8089Cu);
    if (local_03BBAA(m, r) != 0) return -1;
    /* 0x08089C (no capture reaches it yet, not counted) tst.w $66(a4) */
    value = rd16(m, r->a[4] + 0x66u);
    negative = (int16_t)(value) < 0;
    /* 0x0808A0 (no capture reaches it yet, not counted) bmi.b $808ce */
    if (negative) goto pc_0808CE;
    /* 0x0808A2 (no capture reaches it yet, not counted) move.w #$ffff, $66(a4) */
    wr16(m, r->a[4] + 0x66u, (uint16_t)(0xFFFFu));
    /* 0x0808A8 (no capture reaches it yet, not counted) move.w #$4f, -(a7) */
    r->a[7] -= 2u;
    wr16(m, r->a[7], (uint16_t)(0x4Fu));
    /* 0x0808AC (no capture reaches it yet, not counted) jsr $b57d2.l */
    push_long(m, r, 0x808B2u);
    if (Gl_0B57D2(m, r) != 0) return -1;
    /* 0x0808B2 (no capture reaches it yet, not counted) addq.l #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
    /* 0x0808B4 (no capture reaches it yet, not counted) lea.l $70(a4), a0 */
    r->a[0] = r->a[4] + 0x70u;
    /* 0x0808B8 (no capture reaches it yet, not counted) jsr $30884.l */
    push_long(m, r, 0x808BEu);
    if (Gl_030884(m, r) != 0) return -1;
    /* 0x0808BE (no capture reaches it yet, not counted) lea.l $81448(pc), a0 */
    r->a[0] = 0x81448u;
    /* 0x0808C2 (no capture reaches it yet, not counted) moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x0808C4 (no capture reaches it yet, not counted) jsr $3bbaa.l */
    push_long(m, r, 0x808CAu);
    if (local_03BBAA(m, r) != 0) return -1;
    /* 0x0808CA (no capture reaches it yet, not counted) jsr $80ec6(pc) */
    push_long(m, r, 0x808CEu);
    if (local_080EC6(m, r) != 0) return -1;
pc_0808CE:
    /* 0x0808CE (no capture reaches it yet, not counted) tst.w $3a(a4) */
    value = rd16(m, r->a[4] + 0x3Au);
    negative = (int16_t)(value) < 0;
    /* 0x0808D2 (no capture reaches it yet, not counted) bpl.b $808da */
    if (!negative) goto pc_0808DA;
    /* 0x0808D4 (no capture reaches it yet, not counted) move.w #$1, $3a(a4) */
    wr16(m, r->a[4] + 0x3Au, (uint16_t)(0x1u));
pc_0808DA:
    /* 0x0808DA move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x0808DE tst.w $3a(a4) */
    value = rd16(m, r->a[4] + 0x3Au);
    negative = (int16_t)(value) < 0;
    /* 0x0808E2 bmi.b $808ec */
    if (negative) goto pc_0808EC;
    /* 0x0808E4 (no capture reaches it yet, not counted) subq.w #$1, $3a(a4) */
    right = (uint16_t)(0x1u);
    left = rd16(m, r->a[4] + 0x3Au);
    value = (uint16_t)(left - right);
    wr16(m, r->a[4] + 0x3Au, value);
    negative = (int16_t)(value) < 0;
    /* 0x0808E8 (no capture reaches it yet, not counted) bmi.b $808ec */
    if (negative) goto pc_0808EC;
    /* 0x0808EA (no capture reaches it yet, not counted) moveq #$2, d3 */
    r->d[3] = 0x2u;
pc_0808EC:
    /* 0x0808EC move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x0808F0 move.w $26(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u));
    /* 0x0808F4 move.l $10(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x0808F8 move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x0808FC moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x0808FE tst.w -$5ce4(a5) */
    value = rd16(m, r->a[5] - 0x5CE4u);
    zero = (uint16_t)(value) == 0u;
    /* 0x080902 beq.b $80906 */
    if (zero) goto pc_080906;
    /* 0x080904 (no capture reaches it yet, not counted) moveq #$1, d5 */
    r->d[5] = 0x1u;
pc_080906:
    /* 0x080906 lea.l $c3e5e.l, a0 */
    r->a[0] = 0xC3E5Eu;
    /* 0x08090C jsr $29a0e.l */
    push_long(m, r, 0x80912u);
    if (Gl_029A0E(m, r) != 0) return -1;
    /* 0x080912 tst.w -$5ce4(a5) */
    value = rd16(m, r->a[5] - 0x5CE4u);
    zero = (uint16_t)(value) == 0u;
    /* 0x080916 bne.b $8094a */
    if (!zero) goto pc_08094A;
    /* 0x080918 tst.b $110(a4) */
    value = rd8(m, r->a[4] + 0x110u);
    zero = (uint8_t)(value) == 0u;
    /* 0x08091C beq.b $8094a */
    if (zero) goto pc_08094A;
    /* 0x08091E move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x080922 move.w $26(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u));
    /* 0x080926 move.w $36(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x36u));
    /* 0x08092A swap d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    /* 0x08092C move.w #$4, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(0x4u));
    /* 0x080930 moveq #$4, d3 */
    r->d[3] = 0x4u;
    /* 0x080932 move.l $8(a4), d5 */
    r->d[5] = rd32(m, r->a[4] + 0x8u);
    /* 0x080936 move.l $c(a4), d6 */
    r->d[6] = rd32(m, r->a[4] + 0xCu);
    /* 0x08093A move.l $10(a4), d7 */
    r->d[7] = rd32(m, r->a[4] + 0x10u);
    /* 0x08093E subi.l #$100, d7 */
    r->d[7] = r->d[7] - 0x100u;
    /* 0x080944 jsr $3058a.l */
    push_long(m, r, 0x8094Au);
    if (Gl_03058A(m, r) != 0) return -1;
pc_08094A:
    /* 0x08094A tst.b $7c(a4) */
    value = rd8(m, r->a[4] + 0x7Cu);
    zero = (uint8_t)(value) == 0u;
    /* 0x08094E bne.b $80984 */
    if (!zero) goto pc_080984;
    /* 0x080950 move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x080954 tst.w $3a(a4) */
    value = rd16(m, r->a[4] + 0x3Au);
    negative = (int16_t)(value) < 0;
    /* 0x080958 bmi.b $8095c */
    if (negative) goto pc_08095C;
    /* 0x08095A (no capture reaches it yet, not counted) moveq #$2, d3 */
    r->d[3] = 0x2u;
pc_08095C:
    /* 0x08095C move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x080960 move.w $26(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u));
    /* 0x080964 addi.w #$40, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1]) + (uint16_t)(0x40u));
    /* 0x080968 move.l $10(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x08096C subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x080972 move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x080976 moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x080978 lea.l $c3e3a.l, a0 */
    r->a[0] = 0xC3E3Au;
    /* 0x08097E jsr $29a0e.l */
    push_long(m, r, 0x80984u);
    if (Gl_029A0E(m, r) != 0) return -1;
pc_080984:
    /* 0x080984 tst.w $66(a4) */
    value = rd16(m, r->a[4] + 0x66u);
    negative = (int16_t)(value) < 0;
    /* 0x080988 bmi.w $80a6c */
    if (negative) goto pc_080A6C;
    /* 0x08098C tst.w -$5ce4(a5) */
    value = rd16(m, r->a[5] - 0x5CE4u);
    zero = (uint16_t)(value) == 0u;
    /* 0x080990 bne.b $809ec */
    if (!zero) goto pc_0809EC;
    /* 0x080992 lea.l $70(a4), a0 */
    r->a[0] = r->a[4] + 0x70u;
    /* 0x080996 jsr $307f8.l */
    push_long(m, r, 0x8099Cu);
    if (Gl_0307F8(m, r) != 0) return -1;
    /* 0x08099C move.w d1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[1]));
    /* 0x08099E andi.w #$3fff, d0 */
    right = (uint16_t)(0x3FFFu);
    value = (uint16_t)(r->d[0]) & right;
    r->d[0] = set_word(r->d[0], value);
    zero = (uint16_t)(value) == 0u;
    /* 0x0809A2 beq.b $809ec */
    if (zero) goto pc_0809EC;
    /* 0x0809A4 (no capture reaches it yet, not counted) sub.w d0, $66(a4) */
    right = (uint16_t)(r->d[0]);
    left = rd16(m, r->a[4] + 0x66u);
    value = (uint16_t)(left - right);
    wr16(m, r->a[4] + 0x66u, value);
    negative = (int16_t)(value) < 0;
    /* 0x0809A8 (no capture reaches it yet, not counted) bpl.b $809e0 */
    if (!negative) goto pc_0809E0;
    /* 0x0809AA (no capture reaches it yet, not counted) move.l #$10000, d0 */
    r->d[0] = 0x10000u;
    /* 0x0809B0 (no capture reaches it yet, not counted) jsr $1f24.l */
    push_long(m, r, 0x809B6u);
    if (Gl_001F24(m, r) != 0) return -1;
    /* 0x0809B6 (no capture reaches it yet, not counted) addq.w #$5, -$4732(a5) */
    wr16(m, r->a[5] - 0x4732u, rd16(m, r->a[5] - 0x4732u) + (uint16_t)(0x5u));
    /* 0x0809BA (no capture reaches it yet, not counted) lea.l $70(a4), a0 */
    r->a[0] = r->a[4] + 0x70u;
    /* 0x0809BE (no capture reaches it yet, not counted) jsr $30884.l */
    push_long(m, r, 0x809C4u);
    if (Gl_030884(m, r) != 0) return -1;
    /* 0x0809C4 (no capture reaches it yet, not counted) lea.l $81448(pc), a0 */
    r->a[0] = 0x81448u;
    /* 0x0809C8 (no capture reaches it yet, not counted) moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x0809CA (no capture reaches it yet, not counted) jsr $3bbaa.l */
    push_long(m, r, 0x809D0u);
    if (local_03BBAA(m, r) != 0) return -1;
    /* 0x0809D0 (no capture reaches it yet, not counted) move.w #$4f, -(a7) */
    r->a[7] -= 2u;
    wr16(m, r->a[7], (uint16_t)(0x4Fu));
    /* 0x0809D4 (no capture reaches it yet, not counted) jsr $b57d2.l */
    push_long(m, r, 0x809DAu);
    if (Gl_0B57D2(m, r) != 0) return -1;
    /* 0x0809DA (no capture reaches it yet, not counted) addq.l #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
    /* 0x0809DC (no capture reaches it yet, not counted) jmp $80a6c(pc) */
    goto pc_080A6C;
pc_0809E0:
    /* 0x0809E0 (no capture reaches it yet, not counted) tst.w $74(a4) */
    value = rd16(m, r->a[4] + 0x74u);
    negative = (int16_t)(value) < 0;
    /* 0x0809E4 (no capture reaches it yet, not counted) bpl.b $809ec */
    if (!negative) goto pc_0809EC;
    /* 0x0809E6 (no capture reaches it yet, not counted) move.w #$1, $74(a4) */
    wr16(m, r->a[4] + 0x74u, (uint16_t)(0x1u));
pc_0809EC:
    /* 0x0809EC move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x0809F0 tst.w $74(a4) */
    value = rd16(m, r->a[4] + 0x74u);
    negative = (int16_t)(value) < 0;
    /* 0x0809F4 bmi.b $809fe */
    if (negative) goto pc_0809FE;
    /* 0x0809F6 (no capture reaches it yet, not counted) subq.w #$1, $74(a4) */
    right = (uint16_t)(0x1u);
    left = rd16(m, r->a[4] + 0x74u);
    value = (uint16_t)(left - right);
    wr16(m, r->a[4] + 0x74u, value);
    negative = (int16_t)(value) < 0;
    /* 0x0809FA (no capture reaches it yet, not counted) bmi.b $809fe */
    if (negative) goto pc_0809FE;
    /* 0x0809FC (no capture reaches it yet, not counted) moveq #$2, d3 */
    r->d[3] = 0x2u;
pc_0809FE:
    /* 0x0809FE move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x080A02 move.w $26(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u));
    /* 0x080A06 addi.w #$ffd0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1]) + (uint16_t)(0xFFD0u));
    /* 0x080A0A move.l $10(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x080A0E subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x080A14 move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x080A18 move.w $7a(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x7Au));
    /* 0x080A1C lea.l $c3e40.l, a0 */
    r->a[0] = 0xC3E40u;
    /* 0x080A22 jsr $29a0e.l */
    push_long(m, r, 0x80A28u);
    if (Gl_029A0E(m, r) != 0) return -1;
    /* 0x080A28 tst.w -$5ce4(a5) */
    value = rd16(m, r->a[5] - 0x5CE4u);
    zero = (uint16_t)(value) == 0u;
    /* 0x080A2C bne.b $80a6c */
    if (!zero) goto pc_080A6C;
    /* 0x080A2E move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x080A32 move.w $26(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u));
    /* 0x080A36 addi.w #$ffd0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1]) + (uint16_t)(0xFFD0u));
    /* 0x080A3A move.w $36(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x36u));
    /* 0x080A3E swap d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    /* 0x080A40 move.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(0x2u));
    /* 0x080A44 moveq #$2, d3 */
    r->d[3] = 0x2u;
    /* 0x080A46 move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x080A4A move.l $8(a4), d5 */
    r->d[5] = rd32(m, r->a[4] + 0x8u);
    /* 0x080A4E move.l $c(a4), d6 */
    r->d[6] = rd32(m, r->a[4] + 0xCu);
    /* 0x080A52 addi.l #$ffffd000, d6 */
    r->d[6] = r->d[6] + 0xFFFFD000u;
    /* 0x080A58 move.l $10(a4), d7 */
    r->d[7] = rd32(m, r->a[4] + 0x10u);
    /* 0x080A5C subi.l #$100, d7 */
    r->d[7] = r->d[7] - 0x100u;
    /* 0x080A62 lea.l $70(a4), a0 */
    r->a[0] = r->a[4] + 0x70u;
    /* 0x080A66 jsr $30446.l */
    push_long(m, r, 0x80A6Cu);
    if (Gl_030446(m, r) != 0) return -1;
pc_080A6C:
    /* 0x080A6C tst.b $7c(a4) */
    value = rd8(m, r->a[4] + 0x7Cu);
    zero = (uint8_t)(value) == 0u;
    /* 0x080A70 bne.w $80bf0 */
    if (!zero) goto pc_080BF0;
    /* 0x080A74 cmpi.w #$6, $6c(a4) */
    right = (uint16_t)(0x6u);
    left = rd16(m, r->a[4] + 0x6Cu);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    /* 0x080A7A bpl.w $80b00 */
    if (!negative) goto pc_080B00;
    /* 0x080A7E (no capture reaches it yet, not counted) jsr $810f8(pc) */
    push_long(m, r, 0x80A82u);
    if (local_0810F8(m, r) != 0) return -1;
    /* 0x080A82 (no capture reaches it yet, not counted) move.w $6c(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x6Cu));
    /* 0x080A86 (no capture reaches it yet, not counted) cmpi.w #$6, d5 */
    right = (uint16_t)(0x6u);
    left = (uint16_t)(r->d[5]);
    value = (uint16_t)(left - right);
    zero = (uint16_t)(value) == 0u;
    /* 0x080A8A (no capture reaches it yet, not counted) beq.w $80b00 */
    if (zero) goto pc_080B00;
    /* 0x080A8E (no capture reaches it yet, not counted) move.w d5, $ec(a4) */
    wr16(m, r->a[4] + 0xECu, (uint16_t)(r->d[5]));
    /* 0x080A92 (no capture reaches it yet, not counted) move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x080A96 (no capture reaches it yet, not counted) tst.w $68(a4) */
    value = rd16(m, r->a[4] + 0x68u);
    negative = (int16_t)(value) < 0;
    /* 0x080A9A (no capture reaches it yet, not counted) bmi.b $80aa4 */
    if (negative) goto pc_080AA4;
    /* 0x080A9C (no capture reaches it yet, not counted) subq.w #$1, $68(a4) */
    right = (uint16_t)(0x1u);
    left = rd16(m, r->a[4] + 0x68u);
    value = (uint16_t)(left - right);
    wr16(m, r->a[4] + 0x68u, value);
    negative = (int16_t)(value) < 0;
    /* 0x080AA0 (no capture reaches it yet, not counted) bmi.b $80aa4 */
    if (negative) goto pc_080AA4;
    /* 0x080AA2 (no capture reaches it yet, not counted) moveq #$2, d3 */
    r->d[3] = 0x2u;
pc_080AA4:
    /* 0x080AA4 (no capture reaches it yet, not counted) move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x080AA8 (no capture reaches it yet, not counted) addi.l #$ffffd000, d0 */
    r->d[0] = r->d[0] + 0xFFFFD000u;
    /* 0x080AAE (no capture reaches it yet, not counted) clr.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u);
    /* 0x080AB0 (no capture reaches it yet, not counted) move.l d0, $e0(a4) */
    wr32(m, r->a[4] + 0xE0u, r->d[0]);
    /* 0x080AB4 (no capture reaches it yet, not counted) move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x080AB8 (no capture reaches it yet, not counted) addi.l #$fffff800, d1 */
    r->d[1] = r->d[1] + 0xFFFFF800u;
    /* 0x080ABE (no capture reaches it yet, not counted) move.l d1, $e4(a4) */
    wr32(m, r->a[4] + 0xE4u, r->d[1]);
    /* 0x080AC2 (no capture reaches it yet, not counted) movea.l $80ae8(pc, d5.w), a0 */
    r->a[0] = rd32(m, 0x80AE8u + (uint32_t)(int32_t)(int16_t)r->d[5] * 4u);
    /* 0x080AC6 (no capture reaches it yet, not counted) nop */
    /* 0x080AC8 (no capture reaches it yet, not counted) move.l a0, $e8(a4) */
    wr32(m, r->a[4] + 0xE8u, r->a[0]);
    /* 0x080ACC (no capture reaches it yet, not counted) cmpi.w #$5, d5 */
    right = (uint16_t)(0x5u);
    left = (uint16_t)(r->d[5]);
    value = (uint16_t)(left - right);
    zero = (uint16_t)(value) == 0u;
    /* 0x080AD0 (no capture reaches it yet, not counted) bne.b $80ade */
    if (!zero) goto pc_080ADE;
    /* 0x080AD2 (no capture reaches it yet, not counted) moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x080AD4 (no capture reaches it yet, not counted) jsr $2d904.l */
    push_long(m, r, 0x80ADAu);
    if (Gl_02D904(m, r) != 0) return -1;
    /* 0x080ADA (no capture reaches it yet, not counted) jmp $80b00(pc) */
    goto pc_080B00;
pc_080ADE:
    /* 0x080ADE (no capture reaches it yet, not counted) moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x080AE0 (no capture reaches it yet, not counted) jsr $2d9c4.l */
    push_long(m, r, 0x80AE6u);
    if (Gl_02D9C4(m, r) != 0) return -1;
    /* 0x080AE6 (no capture reaches it yet, not counted) bra.b $80b00 */
    goto pc_080B00;
pc_080B00:
    /* 0x080B00 cmpi.w #$6, $6e(a4) */
    right = (uint16_t)(0x6u);
    left = rd16(m, r->a[4] + 0x6Eu);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    /* 0x080B06 bpl.w $80b86 */
    if (!negative) goto pc_080B86;
    /* 0x080B0A jsr $81210(pc) */
    push_long(m, r, 0x80B0Eu);
    if (local_081210(m, r) != 0) return -1;
    /* 0x080B0E move.w $6e(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x6Eu));
    /* 0x080B12 cmpi.w #$6, d5 */
    right = (uint16_t)(0x6u);
    left = (uint16_t)(r->d[5]);
    value = (uint16_t)(left - right);
    zero = (uint16_t)(value) == 0u;
    /* 0x080B16 beq.w $80b86 */
    if (zero) goto pc_080B86;
    /* 0x080B1A move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x080B1E tst.w $6a(a4) */
    value = rd16(m, r->a[4] + 0x6Au);
    negative = (int16_t)(value) < 0;
    /* 0x080B22 bmi.b $80b2c */
    if (negative) goto pc_080B2C;
    /* 0x080B24 (no capture reaches it yet, not counted) subq.w #$1, $6a(a4) */
    right = (uint16_t)(0x1u);
    left = rd16(m, r->a[4] + 0x6Au);
    value = (uint16_t)(left - right);
    wr16(m, r->a[4] + 0x6Au, value);
    negative = (int16_t)(value) < 0;
    /* 0x080B28 (no capture reaches it yet, not counted) bmi.b $80b2c */
    if (negative) goto pc_080B2C;
    /* 0x080B2A (no capture reaches it yet, not counted) moveq #$2, d3 */
    r->d[3] = 0x2u;
pc_080B2C:
    /* 0x080B2C move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x080B30 addi.l #$3000, d0 */
    r->d[0] = r->d[0] + 0x3000u;
    /* 0x080B36 clr.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u);
    /* 0x080B38 move.l d0, $e0(a4) */
    wr32(m, r->a[4] + 0xE0u, r->d[0]);
    /* 0x080B3C move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x080B40 addi.l #$fffff800, d1 */
    r->d[1] = r->d[1] + 0xFFFFF800u;
    /* 0x080B46 move.l d1, $e4(a4) */
    wr32(m, r->a[4] + 0xE4u, r->d[1]);
    /* 0x080B4A movea.l $80b6e(pc, d5.w), a0 */
    r->a[0] = rd32(m, 0x80B6Eu + (uint32_t)(int32_t)(int16_t)r->d[5] * 4u);
    /* 0x080B4E nop */
    /* 0x080B50 move.l a0, $e8(a4) */
    wr32(m, r->a[4] + 0xE8u, r->a[0]);
    /* 0x080B54 cmpi.w #$5, d5 */
    right = (uint16_t)(0x5u);
    left = (uint16_t)(r->d[5]);
    value = (uint16_t)(left - right);
    zero = (uint16_t)(value) == 0u;
    /* 0x080B58 bne.b $80b64 */
    if (!zero) goto pc_080B64;
    /* 0x080B5A (no capture reaches it yet, not counted) moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x080B5C (no capture reaches it yet, not counted) jsr $2d904.l */
    push_long(m, r, 0x80B62u);
    if (Gl_02D904(m, r) != 0) return -1;
    /* 0x080B62 (no capture reaches it yet, not counted) bra.b $80b86 */
    goto pc_080B86;
pc_080B64:
    /* 0x080B64 moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x080B66 jsr $2d9c4.l */
    push_long(m, r, 0x80B6Cu);
    if (Gl_02D9C4(m, r) != 0) return -1;
    /* 0x080B6C bra.b $80b86 */
    goto pc_080B86;
pc_080B86:
    /* 0x080B86 btst.b #$0, $7f(a4) */
    bit = 1u << (0u & 7u);
    value = rd8(m, r->a[4] + 0x7Fu);
    zero = (value & bit) == 0u;
    /* 0x080B8C bne.b $80bac */
    if (!zero) goto pc_080BAC;
    /* 0x080B8E cmpi.w #$3d3f, $36(a4) */
    right = (uint16_t)(0x3D3Fu);
    left = rd16(m, r->a[4] + 0x36u);
    value = (uint16_t)(left - right);
    negative = (int16_t)(value) < 0;
    /* 0x080B94 bpl.b $80bac */
    if (!negative) goto pc_080BAC;
    /* 0x080B96 (no capture reaches it yet, not counted) move.w #$1, $7e(a4) */
    wr16(m, r->a[4] + 0x7Eu, (uint16_t)(0x1u));
    /* 0x080B9C (no capture reaches it yet, not counted) lea.l $82664(pc), a0 */
    r->a[0] = 0x82664u;
    /* 0x080BA0 (no capture reaches it yet, not counted) moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x080BA2 (no capture reaches it yet, not counted) jsr $3bbaa.l */
    push_long(m, r, 0x80BA8u);
    if (local_03BBAA(m, r) != 0) return -1;
    /* 0x080BA8 (no capture reaches it yet, not counted) jsr $82faa(pc) */
    push_long(m, r, 0x80BACu);
    if (local_082FAA(m, r) != 0) return -1;
pc_080BAC:
    /* 0x080BAC move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x080BB0 tst.w $3a(a4) */
    value = rd16(m, r->a[4] + 0x3Au);
    negative = (int16_t)(value) < 0;
    /* 0x080BB4 bmi.b $80bb8 */
    if (negative) goto pc_080BB8;
    /* 0x080BB6 (no capture reaches it yet, not counted) moveq #$2, d3 */
    r->d[3] = 0x2u;
pc_080BB8:
    /* 0x080BB8 move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x080BBC clr.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u);
    /* 0x080BBE move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x080BC2 addi.l #$fffff800, d1 */
    r->d[1] = r->d[1] + 0xFFFFF800u;
    /* 0x080BC8 move.l #$400, d2 */
    r->d[2] = 0x400u;
    /* 0x080BCE move.w $7e(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x7Eu));
    /* 0x080BD2 lea.l $c3e30.l, a0 */
    r->a[0] = 0xC3E30u;
    /* 0x080BD8 jsr $29e7e.l */
    push_long(m, r, 0x80BDEu);
    if (local_029E7E(m, r) != 0) return -1;
    /* 0x080BDE bra.b $80bf0 */
    goto pc_080BF0;
pc_080BF0:
    /* 0x080BF0 move.w $78(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x78u));
    /* 0x080BF4 add.w d0, $76(a4) */
    wr16(m, r->a[4] + 0x76u, rd16(m, r->a[4] + 0x76u) + (uint16_t)(r->d[0]));
    /* 0x080BF8 move.b $76(a4), d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x76u));
    /* 0x080BFC andi.w #$3, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5]) & (uint16_t)(0x3u));
    /* 0x080C00 cmpi.b #$3, d5 */
    right = (uint8_t)(0x3u);
    left = (uint8_t)(r->d[5]);
    value = (uint8_t)(left - right);
    negative = (int8_t)(value) < 0;
    /* 0x080C04 bmi.b $80c0c */
    if (negative) goto pc_080C0C;
    /* 0x080C06 moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x080C08 sf.b $76(a4) */
    wr8(m, r->a[4] + 0x76u, (false) ? 0xFFu : 0u);
pc_080C0C:
    /* 0x080C0C move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x080C10 move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x080C14 addi.l #$ffffe800, d1 */
    r->d[1] = r->d[1] + 0xFFFFE800u;
    /* 0x080C1A tst.b $112(a4) */
    value = rd8(m, r->a[4] + 0x112u);
    zero = (uint8_t)(value) == 0u;
    /* 0x080C1E beq.b $80c32 */
    if (zero) goto pc_080C32;
    /* 0x080C20 (no capture reaches it yet, not counted) cmpi.l #$8000, $118(a4) */
    right = 0x8000u;
    left = rd32(m, r->a[4] + 0x118u);
    value = left - right;
    negative = (int32_t)(value) < 0;
    /* 0x080C28 (no capture reaches it yet, not counted) bpl.b $80c32 */
    if (!negative) goto pc_080C32;
    /* 0x080C2A (no capture reaches it yet, not counted) addi.l #$100, $118(a4) */
    wr32(m, r->a[4] + 0x118u, rd32(m, r->a[4] + 0x118u) + 0x100u);
pc_080C32:
    /* 0x080C32 move.l $118(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x118u);
    /* 0x080C36 move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x080C3A movea.l $80be0(pc, d5.w), a0 */
    r->a[0] = rd32(m, 0x80BE0u + (uint32_t)(int32_t)(int16_t)r->d[5] * 4u);
    /* 0x080C3E moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x080C40 jsr $29e20.l */
    push_long(m, r, 0x80C46u);
    if (Gl_029E20(m, r) != 0) return -1;
    /* 0x080C46 tst.b $112(a4) */
    value = rd8(m, r->a[4] + 0x112u);
    zero = (uint8_t)(value) == 0u;
    /* 0x080C4A bne.w $80d22 */
    if (!zero) goto pc_080D22;
    /* 0x080C4E moveq #$5, d7 */
    r->d[7] = 0x5u;
    /* 0x080C50 moveq #$0, d6 */
    r->d[6] = 0u;
    /* 0x080C52 lea.l $160(a4), a3 */
    r->a[3] = r->a[4] + 0x160u;
pc_080C56:
    /* 0x080C56 addq.w #$1, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6]) + (uint16_t)(0x1u));
    /* 0x080C58 move.l (a3), d2 */
    r->d[2] = rd32(m, r->a[3]);
    /* 0x080C5A move.l d2, $e8(a4) */
    wr32(m, r->a[4] + 0xE8u, r->d[2]);
    /* 0x080C5E asr.l #$8, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 8;
    /* 0x080C60 addi.w #$100, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2]) + (uint16_t)(0x100u));
    /* 0x080C64 move.l #$fffff6ab, d0 */
    r->d[0] = 0xFFFFF6ABu;
    /* 0x080C6A muls.l d6, d0 */
    r->d[0] = (uint32_t)(int32_t)(int32_t)(r->d[6]) * (uint32_t)(int32_t)(int32_t)r->d[0];
    /* 0x080C6E add.l $8(a4), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x8u);
    /* 0x080C72 addi.l #$ffffd800, d0 */
    r->d[0] = r->d[0] + 0xFFFFD800u;
    /* 0x080C78 move.l d0, $e0(a4) */
    wr32(m, r->a[4] + 0xE0u, r->d[0]);
    /* 0x080C7C sub.l -$2968(a5), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x2968u);
    /* 0x080C80 divs.w d2, d0 */
    r->d[0] = divide_signed(r->d[0], (uint16_t)(r->d[2]));
    /* 0x080C82 move.l #$fffff800, d1 */
    r->d[1] = 0xFFFFF800u;
    /* 0x080C88 muls.l d6, d1 */
    r->d[1] = (uint32_t)(int32_t)(int32_t)(r->d[6]) * (uint32_t)(int32_t)(int32_t)r->d[1];
    /* 0x080C8C add.l $c(a4), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[4] + 0xCu);
    /* 0x080C90 addi.l #$ffffc800, d1 */
    r->d[1] = r->d[1] + 0xFFFFC800u;
    /* 0x080C96 move.l d1, $e4(a4) */
    wr32(m, r->a[4] + 0xE4u, r->d[1]);
    /* 0x080C9A divs.w d2, d1 */
    r->d[1] = divide_signed(r->d[1], (uint16_t)(r->d[2]));
    /* 0x080C9C move.w d1, $ee(a4) */
    wr16(m, r->a[4] + 0xEEu, (uint16_t)(r->d[1]));
    /* 0x080CA0 lea.l $80d12(pc), a0 */
    r->a[0] = 0x80D12u;
    /* 0x080CA4 move.w (a0, d6.w * 2), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[6] * 2u));
    /* 0x080CA8 move.w d4, $ec(a4) */
    wr16(m, r->a[4] + 0xECu, (uint16_t)(r->d[4]));
    /* 0x080CAC move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x080CB0 moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x080CB2 lea.l $c3e52.l, a0 */
    r->a[0] = 0xC3E52u;
    /* 0x080CB8 move.l d6, -(a7) */
    r->a[7] -= 4u;
    wr32(m, r->a[7], r->d[6]);
    /* 0x080CBA jsr $2ead2.l */
    push_long(m, r, 0x80CC0u);
    if (Gl_02EAD2(m, r) != 0) return -1;
    /* 0x080CC0 move.l (a7)+, d6 */
    value = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[6] = value;
    /* 0x080CC2 move.l $e8(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0xE8u);
    /* 0x080CC6 asr.l #$8, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 8;
    /* 0x080CC8 addi.w #$100, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2]) + (uint16_t)(0x100u));
    /* 0x080CCC move.l #$955, d0 */
    r->d[0] = 0x955u;
    /* 0x080CD2 muls.l d6, d0 */
    r->d[0] = (uint32_t)(int32_t)(int32_t)(r->d[6]) * (uint32_t)(int32_t)(int32_t)r->d[0];
    /* 0x080CD6 add.l $8(a4), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x8u);
    /* 0x080CDA addi.l #$2800, d0 */
    r->d[0] = r->d[0] + 0x2800u;
    /* 0x080CE0 move.l d0, $e0(a4) */
    wr32(m, r->a[4] + 0xE0u, r->d[0]);
    /* 0x080CE4 sub.l -$2968(a5), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x2968u);
    /* 0x080CE8 divs.w d2, d0 */
    r->d[0] = divide_signed(r->d[0], (uint16_t)(r->d[2]));
    /* 0x080CEA move.w $ee(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xEEu));
    /* 0x080CEE move.w $ec(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0xECu));
    /* 0x080CF2 move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x080CF6 moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x080CF8 lea.l $c3e58.l, a0 */
    r->a[0] = 0xC3E58u;
    /* 0x080CFE move.l d6, -(a7) */
    r->a[7] -= 4u;
    wr32(m, r->a[7], r->d[6]);
    /* 0x080D00 jsr $2ead2.l */
    push_long(m, r, 0x80D06u);
    if (Gl_02EAD2(m, r) != 0) return -1;
    /* 0x080D06 move.l (a7)+, d6 */
    value = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[6] = value;
    /* 0x080D08 lea.l $4(a3), a3 */
    r->a[3] = r->a[3] + 0x4u;
    /* 0x080D0C dbra d7, $80c56 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) goto pc_080C56;
    /* 0x080D10 rts */
    r->a[7] += 4u;
    return 0;
pc_080D22:
    /* 0x080D22 (no capture reaches it yet, not counted) moveq #$5, d7 */
    r->d[7] = 0x5u;
    /* 0x080D24 (no capture reaches it yet, not counted) lea.l $160(a4), a3 */
    r->a[3] = r->a[4] + 0x160u;
    /* 0x080D28 (no capture reaches it yet, not counted) lea.l $178(a4), a2 */
    r->a[2] = r->a[4] + 0x178u;
    /* 0x080D2C (no capture reaches it yet, not counted) moveq #$0, d6 */
    r->d[6] = 0u;
pc_080D2E:
    /* 0x080D2E (no capture reaches it yet, not counted) addq.w #$1, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6]) + (uint16_t)(0x1u));
    /* 0x080D30 (no capture reaches it yet, not counted) move.l (a3), d2 */
    r->d[2] = rd32(m, r->a[3]);
    /* 0x080D32 (no capture reaches it yet, not counted) tst.b (a2) */
    value = rd8(m, r->a[2]);
    zero = (uint8_t)(value) == 0u;
    /* 0x080D34 (no capture reaches it yet, not counted) bne.b $80d3e */
    if (!zero) goto pc_080D3E;
    /* 0x080D36 (no capture reaches it yet, not counted) cmp.l $10(a4), d2 */
    right = rd32(m, r->a[4] + 0x10u);
    left = r->d[2];
    value = left - right;
    negative = (int32_t)(value) < 0;
    /* 0x080D3A (no capture reaches it yet, not counted) bpl.b $80d4e */
    if (!negative) goto pc_080D4E;
    /* 0x080D3C (no capture reaches it yet, not counted) st.b (a2) */
    wr8(m, r->a[2], (true) ? 0xFFu : 0u);
pc_080D3E:
    /* 0x080D3E (no capture reaches it yet, not counted) cmpi.l #$7f00, (a3) */
    right = 0x7F00u;
    left = rd32(m, r->a[3]);
    value = left - right;
    negative = (int32_t)(value) < 0;
    /* 0x080D44 (no capture reaches it yet, not counted) bpl.b $80d4e */
    if (!negative) goto pc_080D4E;
    /* 0x080D46 (no capture reaches it yet, not counted) addi.l #$100, (a3) */
    wr32(m, r->a[3], rd32(m, r->a[3]) + 0x100u);
    /* 0x080D4C (no capture reaches it yet, not counted) move.l (a3), d2 */
    r->d[2] = rd32(m, r->a[3]);
pc_080D4E:
    /* 0x080D4E (no capture reaches it yet, not counted) move.l d2, $e8(a4) */
    wr32(m, r->a[4] + 0xE8u, r->d[2]);
    /* 0x080D52 (no capture reaches it yet, not counted) asr.l #$8, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 8;
    /* 0x080D54 (no capture reaches it yet, not counted) addi.w #$100, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2]) + (uint16_t)(0x100u));
    /* 0x080D58 (no capture reaches it yet, not counted) move.l #$fffff6ab, d0 */
    r->d[0] = 0xFFFFF6ABu;
    /* 0x080D5E (no capture reaches it yet, not counted) muls.l d6, d0 */
    r->d[0] = (uint32_t)(int32_t)(int32_t)(r->d[6]) * (uint32_t)(int32_t)(int32_t)r->d[0];
    /* 0x080D62 (no capture reaches it yet, not counted) add.l $8(a4), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x8u);
    /* 0x080D66 (no capture reaches it yet, not counted) addi.l #$ffffd800, d0 */
    r->d[0] = r->d[0] + 0xFFFFD800u;
    /* 0x080D6C (no capture reaches it yet, not counted) move.l d0, $e0(a4) */
    wr32(m, r->a[4] + 0xE0u, r->d[0]);
    /* 0x080D70 (no capture reaches it yet, not counted) sub.l -$2968(a5), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x2968u);
    /* 0x080D74 (no capture reaches it yet, not counted) divs.w d2, d0 */
    r->d[0] = divide_signed(r->d[0], (uint16_t)(r->d[2]));
    /* 0x080D76 (no capture reaches it yet, not counted) move.l #$fffff800, d1 */
    r->d[1] = 0xFFFFF800u;
    /* 0x080D7C (no capture reaches it yet, not counted) muls.l d6, d1 */
    r->d[1] = (uint32_t)(int32_t)(int32_t)(r->d[6]) * (uint32_t)(int32_t)(int32_t)r->d[1];
    /* 0x080D80 (no capture reaches it yet, not counted) add.l $c(a4), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[4] + 0xCu);
    /* 0x080D84 (no capture reaches it yet, not counted) addi.l #$ffffc800, d1 */
    r->d[1] = r->d[1] + 0xFFFFC800u;
    /* 0x080D8A (no capture reaches it yet, not counted) move.l d1, $e4(a4) */
    wr32(m, r->a[4] + 0xE4u, r->d[1]);
    /* 0x080D8E (no capture reaches it yet, not counted) divs.w d2, d1 */
    r->d[1] = divide_signed(r->d[1], (uint16_t)(r->d[2]));
    /* 0x080D90 (no capture reaches it yet, not counted) move.w d1, $ec(a4) */
    wr16(m, r->a[4] + 0xECu, (uint16_t)(r->d[1]));
    /* 0x080D94 (no capture reaches it yet, not counted) move.l (a3), d4 */
    r->d[4] = rd32(m, r->a[3]);
    /* 0x080D96 (no capture reaches it yet, not counted) subi.l #$2000, d4 */
    r->d[4] = r->d[4] - 0x2000u;
    /* 0x080D9C (no capture reaches it yet, not counted) subi.l #$1000, d4 */
    r->d[4] = r->d[4] - 0x1000u;
    /* 0x080DA2 (no capture reaches it yet, not counted) asr.l #$8, d4 */
    r->d[4] = (int32_t)(r->d[4]) >> 8;
    /* 0x080DA4 (no capture reaches it yet, not counted) andi.w #$ff, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4]) & (uint16_t)(0xFFu));
    /* 0x080DA8 (no capture reaches it yet, not counted) move.w d4, $ee(a4) */
    wr16(m, r->a[4] + 0xEEu, (uint16_t)(r->d[4]));
    /* 0x080DAC (no capture reaches it yet, not counted) move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x080DB0 (no capture reaches it yet, not counted) moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x080DB2 (no capture reaches it yet, not counted) lea.l $c3e52.l, a0 */
    r->a[0] = 0xC3E52u;
    /* 0x080DB8 (no capture reaches it yet, not counted) move.l d6, -(a7) */
    r->a[7] -= 4u;
    wr32(m, r->a[7], r->d[6]);
    /* 0x080DBA (no capture reaches it yet, not counted) jsr $2ead2.l */
    push_long(m, r, 0x80DC0u);
    if (Gl_02EAD2(m, r) != 0) return -1;
    /* 0x080DC0 (no capture reaches it yet, not counted) move.l (a7)+, d6 */
    value = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[6] = value;
    /* 0x080DC2 (no capture reaches it yet, not counted) move.l $e8(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0xE8u);
    /* 0x080DC6 (no capture reaches it yet, not counted) asr.l #$8, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 8;
    /* 0x080DC8 (no capture reaches it yet, not counted) addi.w #$100, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2]) + (uint16_t)(0x100u));
    /* 0x080DCC (no capture reaches it yet, not counted) move.l #$955, d0 */
    r->d[0] = 0x955u;
    /* 0x080DD2 (no capture reaches it yet, not counted) muls.l d6, d0 */
    r->d[0] = (uint32_t)(int32_t)(int32_t)(r->d[6]) * (uint32_t)(int32_t)(int32_t)r->d[0];
    /* 0x080DD6 (no capture reaches it yet, not counted) add.l $8(a4), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x8u);
    /* 0x080DDA (no capture reaches it yet, not counted) addi.l #$2800, d0 */
    r->d[0] = r->d[0] + 0x2800u;
    /* 0x080DE0 (no capture reaches it yet, not counted) move.l d0, $e0(a4) */
    wr32(m, r->a[4] + 0xE0u, r->d[0]);
    /* 0x080DE4 (no capture reaches it yet, not counted) sub.l -$2968(a5), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x2968u);
    /* 0x080DE8 (no capture reaches it yet, not counted) divs.w d2, d0 */
    r->d[0] = divide_signed(r->d[0], (uint16_t)(r->d[2]));
    /* 0x080DEA (no capture reaches it yet, not counted) move.w $ec(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xECu));
    /* 0x080DEE (no capture reaches it yet, not counted) move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x080DF2 (no capture reaches it yet, not counted) move.w $ee(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0xEEu));
    /* 0x080DF6 (no capture reaches it yet, not counted) moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x080DF8 (no capture reaches it yet, not counted) lea.l $c3e58.l, a0 */
    r->a[0] = 0xC3E58u;
    /* 0x080DFE (no capture reaches it yet, not counted) move.l d6, -(a7) */
    r->a[7] -= 4u;
    wr32(m, r->a[7], r->d[6]);
    /* 0x080E00 (no capture reaches it yet, not counted) jsr $2ead2.l */
    push_long(m, r, 0x80E06u);
    if (Gl_02EAD2(m, r) != 0) return -1;
    /* 0x080E06 (no capture reaches it yet, not counted) move.l (a7)+, d6 */
    value = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[6] = value;
    /* 0x080E08 (no capture reaches it yet, not counted) tst.b (a2) */
    value = rd8(m, r->a[2]);
    zero = (uint8_t)(value) == 0u;
    /* 0x080E0A (no capture reaches it yet, not counted) beq.b $80e16 */
    if (zero) goto pc_080E16;
    /* 0x080E0C (no capture reaches it yet, not counted) tst.b $1(a2) */
    value = rd8(m, r->a[2] + 0x1u);
    zero = (uint8_t)(value) == 0u;
    /* 0x080E10 (no capture reaches it yet, not counted) bne.b $80e16 */
    if (!zero) goto pc_080E16;
    /* 0x080E12 (no capture reaches it yet, not counted) jsr $80e24(pc) */
    push_long(m, r, 0x80E16u);
    if (local_080E24(m, r) != 0) return -1;
pc_080E16:
    /* 0x080E16 (no capture reaches it yet, not counted) lea.l $4(a3), a3 */
    r->a[3] = r->a[3] + 0x4u;
    /* 0x080E1A (no capture reaches it yet, not counted) lea.l $2(a2), a2 */
    r->a[2] = r->a[2] + 0x2u;
    /* 0x080E1E (no capture reaches it yet, not counted) dbra d7, $80d2e */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) goto pc_080D2E;
    /* 0x080E22 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
pc_080F5A:
    /* 0x080F5A (no capture reaches it yet, not counted) subq.w #$2, $78(a4) */
    right = (uint16_t)(0x2u);
    left = rd16(m, r->a[4] + 0x78u);
    value = (uint16_t)(left - right);
    wr16(m, r->a[4] + 0x78u, value);
    negative = (int16_t)(value) < 0;
    /* 0x080F5E (no capture reaches it yet, not counted) bpl.b $80f70 */
    if (!negative) goto pc_080F70;
    /* 0x080F60 (no capture reaches it yet, not counted) clr.w $78(a4) */
    wr16(m, r->a[4] + 0x78u, 0u);
    /* 0x080F64 (no capture reaches it yet, not counted) move.l #$80f86, $4(a4) */
    wr32(m, r->a[4] + 0x4u, 0x80F86u);
    /* 0x080F6C (no capture reaches it yet, not counted) st.b $112(a4) */
    wr8(m, r->a[4] + 0x112u, (true) ? 0xFFu : 0u);
pc_080F70:
    /* 0x080F70 (no capture reaches it yet, not counted) moveq #$2, d2 */
    r->d[2] = 0x2u;
    /* 0x080F72 (no capture reaches it yet, not counted) lea.l $7e5ca(pc), a0 */
    r->a[0] = 0x7E5CAu;
    /* 0x080F76 (no capture reaches it yet, not counted) move.w #$46c4, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0x46C4u));
    /* 0x080F7A (no capture reaches it yet, not counted) moveq #$e, d1 */
    r->d[1] = 0xEu;
    /* 0x080F7C (no capture reaches it yet, not counted) jsr $2cca.l */
    push_long(m, r, 0x80F82u);
    if (Gl_002CCA(m, r) != 0) return -1;
    /* 0x080F82 (no capture reaches it yet, not counted) jmp $80778(pc) */
    goto pc_080778;
}
