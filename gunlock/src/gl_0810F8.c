/* ROM 0x0810F8: Test collisions against the left boss section and update its damage state. */
#include "gl_auto.h"
#include <stdbool.h>
static int local_025676(const f3mem_t *m, f3regs_t *r);
static int local_03A3B8(const f3mem_t *m, f3regs_t *r);
static int local_03BBAA(const f3mem_t *m, f3regs_t *r);
static int local_082F00(const f3mem_t *m, f3regs_t *r);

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

int Gl_0810F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value;
    uint32_t left;
    uint32_t right;
    bool negative = false;
    bool zero = false;

    /* 0x0810F8 lea.l $81328(pc), a2 */
    r->a[2] = 0x81328u;
    /* 0x0810FC lea.l $813e8(pc), a3 */
    r->a[3] = 0x813E8u;
    /* 0x081100 moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x081102 move.w $6c(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x6Cu));
    /* 0x081106 clr.l $e0(a4) */
    wr32(m, r->a[4] + 0xE0u, 0u);
    /* 0x08110A asl.l #$4, d0 */
    r->d[0] = r->d[0] << 4;
    /* 0x08110C adda.l d0, a2 */
    r->a[2] = r->a[2] + r->d[0];
    /* 0x08110E adda.l d0, a3 */
    r->a[3] = r->a[3] + r->d[0];
    /* 0x081110 moveq #$3, d7 */
    r->d[7] = 0x3u;
    /* 0x081112 moveq #$0, d6 */
    r->d[6] = 0u;
pc_081114:
    /* 0x081114 move.w (a2), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2]));
    /* 0x081116 move.w $8(a2), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[2] + 0x8u));
    /* 0x08111A move.w (a3), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[3]));
    /* 0x08111C move.w $8(a3), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[3] + 0x8u));
    /* 0x081120 ext.l d2 */
    r->d[2] = (uint32_t)(int32_t)(int16_t)r->d[2];
    /* 0x081122 ext.l d3 */
    r->d[3] = (uint32_t)(int32_t)(int16_t)r->d[3];
    /* 0x081124 ext.l d4 */
    r->d[4] = (uint32_t)(int32_t)(int16_t)r->d[4];
    /* 0x081126 ext.l d5 */
    r->d[5] = (uint32_t)(int32_t)(int16_t)r->d[5];
    /* 0x081128 add.l $8(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x8u);
    /* 0x08112C add.l $8(a4), d3 */
    r->d[3] = r->d[3] + rd32(m, r->a[4] + 0x8u);
    /* 0x081130 add.l $c(a4), d4 */
    r->d[4] = r->d[4] + rd32(m, r->a[4] + 0xCu);
    /* 0x081134 add.l $c(a4), d5 */
    r->d[5] = r->d[5] + rd32(m, r->a[4] + 0xCu);
    /* 0x081138 jsr $25676.l */
    push_long(m, r, 0x8113Eu);
    if (local_025676(m, r) != 0) return -1;
    /* 0x08113E move.w d1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[1]));
    /* 0x081140 andi.w #$3fff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0]) & (uint16_t)(0x3FFFu));
    /* 0x081144 or.w d1, $e2(a4) */
    wr16(m, r->a[4] + 0xE2u, rd16(m, r->a[4] + 0xE2u) | (uint16_t)(r->d[1]));
    /* 0x081148 add.w d0, $e0(a4) */
    wr16(m, r->a[4] + 0xE0u, rd16(m, r->a[4] + 0xE0u) + (uint16_t)(r->d[0]));
    /* 0x08114C lea.l $2(a2), a2 */
    r->a[2] = r->a[2] + 0x2u;
    /* 0x081150 lea.l $2(a3), a3 */
    r->a[3] = r->a[3] + 0x2u;
    /* 0x081154 dbra d7, $81114 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) goto pc_081114;
    /* 0x081158 move.w $e0(a4), d0 */
    value = rd16(m, r->a[4] + 0xE0u);
    r->d[0] = set_word(r->d[0], value);
    zero = (uint16_t)(value) == 0u;
    /* 0x08115C bne.b $81160 */
    if (!zero) goto pc_081160;
    /* 0x08115E rts */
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
