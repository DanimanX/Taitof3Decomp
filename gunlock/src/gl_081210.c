/* ROM 0x081210: Test collisions against the right boss section and update its damage state. */
#include "gl_auto.h"
#include <stdbool.h>
static int local_025676(const f3mem_t *m, f3regs_t *r);
static int local_03A3B8(const f3mem_t *m, f3regs_t *r);
static int local_03BBAA(const f3mem_t *m, f3regs_t *r);
static int local_082F48(const f3mem_t *m, f3regs_t *r);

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

int Gl_081210(const f3mem_t *m, f3regs_t *r)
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
