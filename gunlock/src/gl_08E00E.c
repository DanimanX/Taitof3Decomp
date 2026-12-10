/* ROM 0x08E00E: Project the boss body and append its component sprites */
#include "gl_auto.h"


static int rom_02EB26(const f3mem_t *m, f3regs_t *r);
static int rom_03043A(const f3mem_t *m, f3regs_t *r);
static int rom_0306E6(const f3mem_t *m, f3regs_t *r);
static int rom_08DB34(const f3mem_t *m, f3regs_t *r);
static int rom_08DCF2(const f3mem_t *m, f3regs_t *r);
static int rom_08E604(const f3mem_t *m, f3regs_t *r);
static int rom_08E6F8(const f3mem_t *m, f3regs_t *r);
static int rom_08E7DC(const f3mem_t *m, f3regs_t *r);
static int rom_08E96E(const f3mem_t *m, f3regs_t *r);
static int rom_08FF4A(const f3mem_t *m, f3regs_t *r);
static int rom_0902A4(const f3mem_t *m, f3regs_t *r);

int Gl_08E00E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x08E00E jsr $8db34(pc) */
    push_long(m, r, 0x08E012u);
    if (rom_08DB34(m, r) < 0)
        return -1;
    /* 0x08E012 lea.l $c416e.l, a0 */
    r->a[0] = 0x0C416Eu;
    /* 0x08E018 movem.l $8(a4), d0-d2 */
    for (unsigned i = 0; i < 3u; ++i)
        r->d[i] = rd32(m, r->a[4] + 0x8u + 4u * i);
    /* 0x08E01E move.w #$88, d3 */
    r->d[3] = set_word(r->d[3], 0x88u);
    /* 0x08E022 move.w $234(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x234u));
    /* 0x08E026 move.w d4, -(a7) */
    push_word(m, r, (uint16_t)r->d[4]);
    /* 0x08E028 jsr $29f96.l */
    push_long(m, r, 0x08E02Eu);
    if (Gl_029F96(m, r) < 0)
        return -1;
    /* 0x08E02E move.w d0, $24(a4) */
    wr16(m, r->a[4] + 0x24u, (uint16_t)r->d[0]);
    /* 0x08E032 move.w d1, $26(a4) */
    wr16(m, r->a[4] + 0x26u, (uint16_t)r->d[1]);
    /* 0x08E036 move.w d4, $44(a4) */
    wr16(m, r->a[4] + 0x44u, (uint16_t)r->d[4]);
    /* 0x08E03A move.w $238(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x238u));
    /* 0x08E03E move.w $236(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x236u));
    /* 0x08E042 move.w (a7)+, d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[7]));
    r->a[7] += 2u;
    /* 0x08E044 movem.l d0-d5, -(a7) */
    for (int i = 5; i >= 0; --i)
        push_long(m, r, r->d[i]);
    /* 0x08E048 jsr $902a4(pc) */
    push_long(m, r, 0x08E04Cu);
    if (rom_0902A4(m, r) < 0)
        return -1;
    /* 0x08E04C jsr $8e6f8(pc) */
    push_long(m, r, 0x08E050u);
    if (rom_08E6F8(m, r) < 0)
        return -1;
    /* 0x08E050 jsr $8e7dc(pc) */
    push_long(m, r, 0x08E054u);
    if (rom_08E7DC(m, r) < 0)
        return -1;
    /* 0x08E054 lea.l $c42ae.l, a0 */
    r->a[0] = 0x0C42AEu;
    /* 0x08E05A movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E05E moveq #$10, d6 */
    r->d[6] = 0x10u;
    /* 0x08E060 muls.l d5, d6 */
    r->d[6] = (uint32_t)(int32_t)r->d[6] * (uint32_t)(int32_t)r->d[5];
    /* 0x08E064 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E066 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08E068 subq.l #$1, d2 */
    r->d[2] = r->d[2] - 0x1u;
    /* 0x08E06A move.w #$88, d3 */
    r->d[3] = set_word(r->d[3], 0x88u);
    /* 0x08E06E move.w $1e2(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x1e2u));
    /* 0x08E072 jsr $2ecce.l */
    push_long(m, r, 0x08E078u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x08E078 lea.l $c428a.l, a0 */
    r->a[0] = 0x0C428Au;
    /* 0x08E07E movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E082 moveq #$18, d6 */
    r->d[6] = 0x18u;
    /* 0x08E084 muls.l d5, d6 */
    r->d[6] = (uint32_t)(int32_t)r->d[6] * (uint32_t)(int32_t)r->d[5];
    /* 0x08E088 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E08A sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - (uint16_t)r->d[6]);
    /* 0x08E08C addq.l #$1, d2 */
    r->d[2] = r->d[2] + 0x1u;
    /* 0x08E08E move.w $1e4(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x1e4u));
    /* 0x08E092 jsr $2ecce.l */
    push_long(m, r, 0x08E098u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x08E098 jsr $8e604(pc) */
    push_long(m, r, 0x08E09Cu);
    if (rom_08E604(m, r) < 0)
        return -1;
    /* 0x08E09C lea.l $c42a8.l, a0 */
    r->a[0] = 0x0C42A8u;
    /* 0x08E0A2 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E0A6 moveq #$30, d6 */
    r->d[6] = 0x30u;
    /* 0x08E0A8 muls.l d5, d6 */
    r->d[6] = (uint32_t)(int32_t)r->d[6] * (uint32_t)(int32_t)r->d[5];
    /* 0x08E0AC asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E0AE sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - (uint16_t)r->d[6]);
    /* 0x08E0B0 addq.l #$3, d2 */
    r->d[2] = r->d[2] + 0x3u;
    /* 0x08E0B2 jsr $2ead2.l */
    push_long(m, r, 0x08E0B8u);
    if (Gl_02EAD2(m, r) < 0)
        return -1;
    /* 0x08E0B8 jsr $8e96e(pc) */
    push_long(m, r, 0x08E0BCu);
    if (rom_08E96E(m, r) < 0)
        return -1;
    /* 0x08E0BC jsr $8ff4a(pc) */
    push_long(m, r, 0x08E0C0u);
    if (rom_08FF4A(m, r) < 0)
        return -1;
    /* 0x08E0C0 movem.l (a7)+, d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    r->a[7] += 24u;
    /* 0x08E0C4 jsr $8dcf2(pc) */
    push_long(m, r, 0x08E0C8u);
    if (rom_08DCF2(m, r) < 0)
        return -1;
    /* 0x08E0C8 rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x02EB26 (no capture reaches it yet, not counted): Queue a projected sprite with the alternate render handler */
static int rom_02EB26(const f3mem_t *m, f3regs_t *r)
{
    int equal = 0;
    int negative = 0;
    int less = 0;

    /* 0x02EB26 (no capture reaches it yet, not counted) move.l d6, -(a7) */
    push_long(m, r, r->d[6]);
    /* 0x02EB28 (no capture reaches it yet, not counted) move.w -$291a(a5), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[5] - 0x291au));
    /* 0x02EB2C (no capture reaches it yet, not counted) cmpi.w #$7f, d6 */
    equal = (uint16_t)((uint16_t)r->d[6] - 0x7fu) == 0;
    negative = (int16_t)((uint16_t)r->d[6] - 0x7fu) < 0;
    less = (int16_t)((uint16_t)r->d[6]) < (int16_t)(0x7fu);
    /* 0x02EB30 (no capture reaches it yet, not counted) bge.b $2eb6a */
    if (!less) goto L_02EB6A;
    /* 0x02EB32 (no capture reaches it yet, not counted) tst.w d2 */
    equal = (uint16_t)((uint16_t)r->d[2]) == 0;
    negative = (int16_t)((uint16_t)r->d[2]) < 0;
    less = negative;
    /* 0x02EB34 (no capture reaches it yet, not counted) beq.b $2eb6a */
    if (equal) goto L_02EB6A;
    /* 0x02EB36 (no capture reaches it yet, not counted) bmi.b $2eb6a */
    if (negative) goto L_02EB6A;
    /* 0x02EB38 (no capture reaches it yet, not counted) addq.w #$1, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] + 0x1u);
    /* 0x02EB3A (no capture reaches it yet, not counted) move.w d6, -$291a(a5) */
    wr16(m, r->a[5] - 0x291au, (uint16_t)r->d[6]);
    /* 0x02EB3E (no capture reaches it yet, not counted) movea.l -$2918(a5), a1 */
    r->a[1] = rd32(m, r->a[5] - 0x2918u);
    /* 0x02EB42 (no capture reaches it yet, not counted) move.w d6, (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[6]);
    r->a[1] += 2u;
    /* 0x02EB44 (no capture reaches it yet, not counted) move.w d2, (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[2]);
    r->a[1] += 2u;
    /* 0x02EB46 (no capture reaches it yet, not counted) move.l a1, -$2918(a5) */
    wr32(m, r->a[5] - 0x2918u, r->a[1]);
    /* 0x02EB4A (no capture reaches it yet, not counted) movea.l -$2914(a5), a1 */
    r->a[1] = rd32(m, r->a[5] - 0x2914u);
    /* 0x02EB4E (no capture reaches it yet, not counted) clr.w (a1)+ */
    wr16(m, r->a[1], 0u);
    r->a[1] += 2u;
    /* 0x02EB50 (no capture reaches it yet, not counted) move.w d4, (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[4]);
    r->a[1] += 2u;
    /* 0x02EB52 (no capture reaches it yet, not counted) move.w d3, (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[3]);
    r->a[1] += 2u;
    /* 0x02EB54 (no capture reaches it yet, not counted) move.w d0, (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[0]);
    r->a[1] += 2u;
    /* 0x02EB56 (no capture reaches it yet, not counted) move.w d1, (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[1]);
    r->a[1] += 2u;
    /* 0x02EB58 (no capture reaches it yet, not counted) move.w d5, (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[5]);
    r->a[1] += 2u;
    /* 0x02EB5A (no capture reaches it yet, not counted) move.l a0, (a1)+ */
    wr32(m, r->a[1], r->a[0]);
    r->a[1] += 4u;
    /* 0x02EB5C (no capture reaches it yet, not counted) move.l #$326e4, (a1)+ */
    wr32(m, r->a[1], 0x326e4u);
    r->a[1] += 4u;
    /* 0x02EB62 (no capture reaches it yet, not counted) move.l a1, -$2914(a5) */
    wr32(m, r->a[5] - 0x2914u, r->a[1]);
    /* 0x02EB66 (no capture reaches it yet, not counted) move.l (a7)+, d6 */
    r->d[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x02EB68 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
L_02EB6A:
    /* 0x02EB6A (no capture reaches it yet, not counted) move.l (a7)+, d6 */
    r->d[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x02EB6C (no capture reaches it yet, not counted) move.w #$7ff, d0 */
    r->d[0] = set_word(r->d[0], 0x7ffu);
    /* 0x02EB70 (no capture reaches it yet, not counted) move.w #$7ff, d1 */
    r->d[1] = set_word(r->d[1], 0x7ffu);
    /* 0x02EB74 (no capture reaches it yet, not counted) move.w #$ffff, d2 */
    r->d[2] = set_word(r->d[2], 0xffffu);
    /* 0x02EB78 (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x03043A: Dispatch active collision slot updates */
static int rom_03043A(const f3mem_t *m, f3regs_t *r)
{
    int negative = 0;

    /* 0x03043A tst.b $45ec(a5) */
    negative = (int8_t)(rd8(m, r->a[5] + 0x45ecu)) < 0;
    /* 0x03043E bpl.b $30446 */
    if (!negative) return Gl_030446(m, r);
    /* 0x030440 (no capture reaches it yet, not counted) jmp $30884(pc) */
    return Gl_030884(m, r);
}

/* ROM 0x0306E6: Update detached collision slots and carry through register effects */
static int rom_0306E6(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0306EA, 0x03070E write the low byte of D1. The existing translation
       leaves the rest of the byte-write and scan register effects implicit. */
    uint32_t d1_upper = r->d[1] & 0xffffff00u;
    uint8_t left_mask = rd8(m, r->a[0]);
    uint8_t right_mask = rd8(m, r->a[0] + 2u);
    if (Gl_0306E6(m, r) < 0)
        return -1;
    r->d[1] |= d1_upper;

    /* 0x0306EE..0x03070C, 0x030714..0x030732 */
    if (left_mask || right_mask) {
        r->d[0] = 8u;
        r->d[4] = 8u;
        r->a[1] = r->a[5] + (right_mask ? 0x6200u : 0x5400u);
    }
    return 0;
}

/* ROM 0x08DB34: Check hits on the main boss body and wing components */
static int rom_08DB34(const f3mem_t *m, f3regs_t *r)
{
    int equal = 0;
    int negative = 0;
    int less = 0;

    /* 0x08DB34 tst.w $1b8(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1b8u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1b8u)) < 0;
    less = negative;
    /* 0x08DB38 bmi.b $8db70 */
    if (negative) goto L_08DB70;
    /* 0x08DB3A lea.l $120(a4), a0 */
    r->a[0] = r->a[4] + 0x120u;
    /* 0x08DB3E jsr $307f8.l */
    push_long(m, r, 0x08DB44u);
    if (Gl_0307F8(m, r) < 0)
        return -1;
    equal = (uint16_t)r->d[1] == 0u;
    /* 0x08DB44 beq.b $8db70 */
    if (equal) goto L_08DB70;
    /* 0x08DB46 (no capture reaches it yet, not counted) move.w d1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    /* 0x08DB48 (no capture reaches it yet, not counted) andi.w #$3fff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] & 0x3fffu);
    /* 0x08DB4C (no capture reaches it yet, not counted) sub.w d0, $1b8(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1b8u) - (uint16_t)r->d[0]) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1b8u) - (uint16_t)r->d[0]) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1b8u)) < (int16_t)((uint16_t)r->d[0]);
    wr16(m, r->a[4] + 0x1b8u, rd16(m, r->a[4] + 0x1b8u) - (uint16_t)r->d[0]);
    /* 0x08DB50 (no capture reaches it yet, not counted) bpl.b $8db64 */
    if (!negative) goto L_08DB64;
    /* 0x08DB52 (no capture reaches it yet, not counted) move.l #$10000, d0 */
    r->d[0] = 0x10000u;
    /* 0x08DB58 (no capture reaches it yet, not counted) jsr $1f24.l */
    push_long(m, r, 0x08DB5Eu);
    if (Gl_001F24(m, r) < 0)
        return -1;
    /* 0x08DB5E (no capture reaches it yet, not counted) jsr $8e0ca(pc) */
    return -1; /* Untranslated call to 0x08E0CA. */
    /* 0x08DB62 (no capture reaches it yet, not counted) bra.b $8db70 */
    goto L_08DB70;
L_08DB64:
    /* 0x08DB64 (no capture reaches it yet, not counted) tst.w $1cc(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1ccu)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1ccu)) < 0;
    less = negative;
    /* 0x08DB68 (no capture reaches it yet, not counted) bpl.b $8db70 */
    if (!negative) goto L_08DB70;
    /* 0x08DB6A (no capture reaches it yet, not counted) move.w #$1, $1cc(a4) */
    wr16(m, r->a[4] + 0x1ccu, 0x1u);
L_08DB70:
    /* 0x08DB70 tst.w $21c(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x21cu)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x21cu)) < 0;
    less = negative;
    /* 0x08DB74 bne.b $8db86 */
    if (!equal) goto L_08DB86;
    /* 0x08DB76 (no capture reaches it yet, not counted) tst.w $1be(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1beu)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1beu)) < 0;
    less = negative;
    /* 0x08DB7A (no capture reaches it yet, not counted) bmi.b $8db86 */
    if (negative) goto L_08DB86;
    /* 0x08DB7C (no capture reaches it yet, not counted) move.w #$ffff, $1be(a4) */
    wr16(m, r->a[4] + 0x1beu, 0xffffu);
    /* 0x08DB82 (no capture reaches it yet, not counted) jsr $8e1ea(pc) */
    return -1; /* Untranslated call to 0x08E1EA. */
L_08DB86:
    /* 0x08DB86 cmpi.w #$5, $22e(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x22eu) - 0x5u) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x22eu) - 0x5u) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x22eu)) < (int16_t)(0x5u);
    /* 0x08DB8C blt.b $8dbd4 */
    if (less) goto L_08DBD4;
    /* 0x08DB8E (no capture reaches it yet, not counted) tst.w $36(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x36u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x36u)) < 0;
    less = negative;
    /* 0x08DB92 (no capture reaches it yet, not counted) bmi.w $8dbd4 */
    if (negative) goto L_08DBD4;
    /* 0x08DB96 (no capture reaches it yet, not counted) tst.w $246(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x246u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x246u)) < 0;
    less = negative;
    /* 0x08DB9A (no capture reaches it yet, not counted) bgt.b $8dbae */
    if (!less && !equal) goto L_08DBAE;
    /* 0x08DB9C (no capture reaches it yet, not counted) move.b -$34ef(a5), d0 */
    r->d[0] = (r->d[0] & 0xffffff00u) | (uint8_t)(rd8(m, r->a[5] - 0x34efu));
    /* 0x08DBA0 (no capture reaches it yet, not counted) andi.b #$3, d0 */
    equal = (uint8_t)((uint8_t)r->d[0] & 0x3u) == 0;
    negative = (int8_t)((uint8_t)r->d[0] & 0x3u) < 0;
    less = negative;
    r->d[0] = (r->d[0] & 0xffffff00u) | (uint8_t)((uint8_t)r->d[0] & 0x3u);
    /* 0x08DBA4 (no capture reaches it yet, not counted) bne.w $8e2f8 */
    if (!equal) return -1; /* Branch to unverified 0x08E2F8. */
    /* 0x08DBA8 (no capture reaches it yet, not counted) move.w #$1, $246(a4) */
    wr16(m, r->a[4] + 0x246u, 0x1u);
L_08DBAE:
    /* 0x08DBAE (no capture reaches it yet, not counted) lea.l $3c(a4), a0 */
    r->a[0] = r->a[4] + 0x3cu;
    /* 0x08DBB2 (no capture reaches it yet, not counted) jsr $307f8.l */
    push_long(m, r, 0x08DBB8u);
    if (Gl_0307F8(m, r) < 0)
        return -1;
    equal = (uint16_t)r->d[1] == 0u;
    /* 0x08DBB8 (no capture reaches it yet, not counted) beq.b $8dbd4 */
    if (equal) goto L_08DBD4;
    /* 0x08DBBA (no capture reaches it yet, not counted) move.w d1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    /* 0x08DBBC (no capture reaches it yet, not counted) andi.w #$3fff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] & 0x3fffu);
    /* 0x08DBC0 (no capture reaches it yet, not counted) sub.w d0, $36(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x36u) - (uint16_t)r->d[0]) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x36u) - (uint16_t)r->d[0]) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x36u)) < (int16_t)((uint16_t)r->d[0]);
    wr16(m, r->a[4] + 0x36u, rd16(m, r->a[4] + 0x36u) - (uint16_t)r->d[0]);
    /* 0x08DBC4 (no capture reaches it yet, not counted) bmi.w $8e2e8 */
    if (negative) return -1; /* Branch to unverified 0x08E2E8. */
    /* 0x08DBC8 (no capture reaches it yet, not counted) tst.w $3a(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x3au)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x3au)) < 0;
    less = negative;
    /* 0x08DBCC (no capture reaches it yet, not counted) bpl.b $8dbd4 */
    if (!negative) goto L_08DBD4;
    /* 0x08DBCE (no capture reaches it yet, not counted) move.w #$1, $3a(a4) */
    wr16(m, r->a[4] + 0x3au, 0x1u);
L_08DBD4:
    /* 0x08DBD4 tst.w $21a(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x21au)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x21au)) < 0;
    less = negative;
    /* 0x08DBD8 bne.b $8dbfc */
    if (!equal) goto L_08DBFC;
    /* 0x08DBDA (no capture reaches it yet, not counted) tst.w $1c0(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c0u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c0u)) < 0;
    less = negative;
    /* 0x08DBDE (no capture reaches it yet, not counted) bmi.b $8dbea */
    if (negative) goto L_08DBEA;
    /* 0x08DBE0 (no capture reaches it yet, not counted) move.w #$ffff, $1c0(a4) */
    wr16(m, r->a[4] + 0x1c0u, 0xffffu);
    /* 0x08DBE6 (no capture reaches it yet, not counted) jsr $8e210(pc) */
    return -1; /* Untranslated call to 0x08E210. */
L_08DBEA:
    /* 0x08DBEA (no capture reaches it yet, not counted) tst.w $1c2(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c2u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c2u)) < 0;
    less = negative;
    /* 0x08DBEE (no capture reaches it yet, not counted) bmi.b $8dbfa */
    if (negative) goto L_08DBFA;
    /* 0x08DBF0 (no capture reaches it yet, not counted) move.w #$ffff, $1c2(a4) */
    wr16(m, r->a[4] + 0x1c2u, 0xffffu);
    /* 0x08DBF6 (no capture reaches it yet, not counted) jsr $8e24a(pc) */
    return -1; /* Untranslated call to 0x08E24A. */
L_08DBFA:
    /* 0x08DBFA (no capture reaches it yet, not counted) rts */
    r->a[7] += 4u;
    return 0;
L_08DBFC:
    /* 0x08DBFC tst.w $1ba(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1bau)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1bau)) < 0;
    less = negative;
    /* 0x08DC00 bmi.b $8dc3a */
    if (negative) goto L_08DC3A;
    /* 0x08DC02 (no capture reaches it yet, not counted) lea.l $124(a4), a0 */
    r->a[0] = r->a[4] + 0x124u;
    /* 0x08DC06 (no capture reaches it yet, not counted) jsr $307f8.l */
    push_long(m, r, 0x08DC0Cu);
    if (Gl_0307F8(m, r) < 0)
        return -1;
    equal = (uint16_t)r->d[1] == 0u;
    /* 0x08DC0C (no capture reaches it yet, not counted) beq.b $8dc76 */
    if (equal) goto L_08DC76;
    /* 0x08DC0E (no capture reaches it yet, not counted) move.w d1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    /* 0x08DC10 (no capture reaches it yet, not counted) andi.w #$3fff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] & 0x3fffu);
    /* 0x08DC14 (no capture reaches it yet, not counted) sub.w d0, $1ba(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1bau) - (uint16_t)r->d[0]) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1bau) - (uint16_t)r->d[0]) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1bau)) < (int16_t)((uint16_t)r->d[0]);
    wr16(m, r->a[4] + 0x1bau, rd16(m, r->a[4] + 0x1bau) - (uint16_t)r->d[0]);
    /* 0x08DC18 (no capture reaches it yet, not counted) bpl.b $8dc2c */
    if (!negative) goto L_08DC2C;
    /* 0x08DC1A (no capture reaches it yet, not counted) move.l #$5000, d0 */
    r->d[0] = 0x5000u;
    /* 0x08DC20 (no capture reaches it yet, not counted) jsr $1f24.l */
    push_long(m, r, 0x08DC26u);
    if (Gl_001F24(m, r) < 0)
        return -1;
    /* 0x08DC26 (no capture reaches it yet, not counted) jsr $8e284(pc) */
    return -1; /* Untranslated call to 0x08E284. */
    /* 0x08DC2A (no capture reaches it yet, not counted) bra.b $8dc76 */
    goto L_08DC76;
L_08DC2C:
    /* 0x08DC2C (no capture reaches it yet, not counted) tst.w $1ce(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1ceu)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1ceu)) < 0;
    less = negative;
    /* 0x08DC30 (no capture reaches it yet, not counted) bpl.b $8dc76 */
    if (!negative) goto L_08DC76;
    /* 0x08DC32 (no capture reaches it yet, not counted) move.w #$1, $1ce(a4) */
    wr16(m, r->a[4] + 0x1ceu, 0x1u);
    /* 0x08DC38 (no capture reaches it yet, not counted) bra.b $8dc76 */
    goto L_08DC76;
L_08DC3A:
    /* 0x08DC3A tst.w $1c0(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c0u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c0u)) < 0;
    less = negative;
    /* 0x08DC3E bmi.b $8dc76 */
    if (negative) goto L_08DC76;
    /* 0x08DC40 lea.l $12c(a4), a0 */
    r->a[0] = r->a[4] + 0x12cu;
    /* 0x08DC44 jsr $307f8.l */
    push_long(m, r, 0x08DC4Au);
    if (Gl_0307F8(m, r) < 0)
        return -1;
    equal = (uint16_t)r->d[1] == 0u;
    /* 0x08DC4A beq.b $8dc76 */
    if (equal) goto L_08DC76;
    /* 0x08DC4C (no capture reaches it yet, not counted) move.w d1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    /* 0x08DC4E (no capture reaches it yet, not counted) andi.w #$3fff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] & 0x3fffu);
    /* 0x08DC52 (no capture reaches it yet, not counted) sub.w d0, $1c0(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c0u) - (uint16_t)r->d[0]) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c0u) - (uint16_t)r->d[0]) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1c0u)) < (int16_t)((uint16_t)r->d[0]);
    wr16(m, r->a[4] + 0x1c0u, rd16(m, r->a[4] + 0x1c0u) - (uint16_t)r->d[0]);
    /* 0x08DC56 (no capture reaches it yet, not counted) bpl.b $8dc6a */
    if (!negative) goto L_08DC6A;
    /* 0x08DC58 (no capture reaches it yet, not counted) move.l #$10000, d0 */
    r->d[0] = 0x10000u;
    /* 0x08DC5E (no capture reaches it yet, not counted) jsr $1f24.l */
    push_long(m, r, 0x08DC64u);
    if (Gl_001F24(m, r) < 0)
        return -1;
    /* 0x08DC64 (no capture reaches it yet, not counted) jsr $8e210(pc) */
    return -1; /* Untranslated call to 0x08E210. */
    /* 0x08DC68 (no capture reaches it yet, not counted) bra.b $8dc76 */
    goto L_08DC76;
L_08DC6A:
    /* 0x08DC6A (no capture reaches it yet, not counted) tst.w $1d2(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d2u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d2u)) < 0;
    less = negative;
    /* 0x08DC6E (no capture reaches it yet, not counted) bpl.b $8dc76 */
    if (!negative) goto L_08DC76;
    /* 0x08DC70 (no capture reaches it yet, not counted) move.w #$1, $1d2(a4) */
    wr16(m, r->a[4] + 0x1d2u, 0x1u);
L_08DC76:
    /* 0x08DC76 tst.w $1bc(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1bcu)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1bcu)) < 0;
    less = negative;
    /* 0x08DC7A bmi.b $8dcb4 */
    if (negative) goto L_08DCB4;
    /* 0x08DC7C (no capture reaches it yet, not counted) lea.l $128(a4), a0 */
    r->a[0] = r->a[4] + 0x128u;
    /* 0x08DC80 (no capture reaches it yet, not counted) jsr $307f8.l */
    push_long(m, r, 0x08DC86u);
    if (Gl_0307F8(m, r) < 0)
        return -1;
    equal = (uint16_t)r->d[1] == 0u;
    /* 0x08DC86 (no capture reaches it yet, not counted) beq.b $8dcf0 */
    if (equal) goto L_08DCF0;
    /* 0x08DC88 (no capture reaches it yet, not counted) move.w d1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    /* 0x08DC8A (no capture reaches it yet, not counted) andi.w #$3fff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] & 0x3fffu);
    /* 0x08DC8E (no capture reaches it yet, not counted) sub.w d0, $1bc(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1bcu) - (uint16_t)r->d[0]) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1bcu) - (uint16_t)r->d[0]) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1bcu)) < (int16_t)((uint16_t)r->d[0]);
    wr16(m, r->a[4] + 0x1bcu, rd16(m, r->a[4] + 0x1bcu) - (uint16_t)r->d[0]);
    /* 0x08DC92 (no capture reaches it yet, not counted) bpl.b $8dca6 */
    if (!negative) goto L_08DCA6;
    /* 0x08DC94 (no capture reaches it yet, not counted) move.l #$5000, d0 */
    r->d[0] = 0x5000u;
    /* 0x08DC9A (no capture reaches it yet, not counted) jsr $1f24.l */
    push_long(m, r, 0x08DCA0u);
    if (Gl_001F24(m, r) < 0)
        return -1;
    /* 0x08DCA0 (no capture reaches it yet, not counted) jsr $8e2b6(pc) */
    return -1; /* Untranslated call to 0x08E2B6. */
    /* 0x08DCA4 (no capture reaches it yet, not counted) bra.b $8dcf0 */
    goto L_08DCF0;
L_08DCA6:
    /* 0x08DCA6 (no capture reaches it yet, not counted) tst.w $1d0(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d0u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d0u)) < 0;
    less = negative;
    /* 0x08DCAA (no capture reaches it yet, not counted) bpl.b $8dcf0 */
    if (!negative) goto L_08DCF0;
    /* 0x08DCAC (no capture reaches it yet, not counted) move.w #$1, $1d0(a4) */
    wr16(m, r->a[4] + 0x1d0u, 0x1u);
    /* 0x08DCB2 (no capture reaches it yet, not counted) bra.b $8dcf0 */
    goto L_08DCF0;
L_08DCB4:
    /* 0x08DCB4 tst.w $1c2(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c2u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c2u)) < 0;
    less = negative;
    /* 0x08DCB8 bmi.b $8dcf0 */
    if (negative) goto L_08DCF0;
    /* 0x08DCBA lea.l $130(a4), a0 */
    r->a[0] = r->a[4] + 0x130u;
    /* 0x08DCBE jsr $307f8.l */
    push_long(m, r, 0x08DCC4u);
    if (Gl_0307F8(m, r) < 0)
        return -1;
    equal = (uint16_t)r->d[1] == 0u;
    /* 0x08DCC4 beq.b $8dcf0 */
    if (equal) goto L_08DCF0;
    /* 0x08DCC6 (no capture reaches it yet, not counted) move.w d1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    /* 0x08DCC8 (no capture reaches it yet, not counted) andi.w #$3fff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] & 0x3fffu);
    /* 0x08DCCC (no capture reaches it yet, not counted) sub.w d0, $1c2(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c2u) - (uint16_t)r->d[0]) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c2u) - (uint16_t)r->d[0]) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1c2u)) < (int16_t)((uint16_t)r->d[0]);
    wr16(m, r->a[4] + 0x1c2u, rd16(m, r->a[4] + 0x1c2u) - (uint16_t)r->d[0]);
    /* 0x08DCD0 (no capture reaches it yet, not counted) bpl.b $8dce4 */
    if (!negative) goto L_08DCE4;
    /* 0x08DCD2 (no capture reaches it yet, not counted) move.l #$10000, d0 */
    r->d[0] = 0x10000u;
    /* 0x08DCD8 (no capture reaches it yet, not counted) jsr $1f24.l */
    push_long(m, r, 0x08DCDEu);
    if (Gl_001F24(m, r) < 0)
        return -1;
    /* 0x08DCDE (no capture reaches it yet, not counted) jsr $8e24a(pc) */
    return -1; /* Untranslated call to 0x08E24A. */
    /* 0x08DCE2 (no capture reaches it yet, not counted) bra.b $8dcf0 */
    goto L_08DCF0;
L_08DCE4:
    /* 0x08DCE4 (no capture reaches it yet, not counted) tst.w $1d4(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d4u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d4u)) < 0;
    less = negative;
    /* 0x08DCE8 (no capture reaches it yet, not counted) bpl.b $8dcf0 */
    if (!negative) goto L_08DCF0;
    /* 0x08DCEA (no capture reaches it yet, not counted) move.w #$1, $1d4(a4) */
    wr16(m, r->a[4] + 0x1d4u, 0x1u);
L_08DCF0:
    /* 0x08DCF0 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x08DCF2: Update collision bounds for the active boss components */
static int rom_08DCF2(const f3mem_t *m, f3regs_t *r)
{
    int equal = 0;
    int negative = 0;
    int less = 0;

    /* 0x08DCF2 tst.w $1b8(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1b8u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1b8u)) < 0;
    less = negative;
    /* 0x08DCF6 bmi.b $8dd48 */
    if (negative) goto L_08DD48;
    /* 0x08DCF8 lea.l $120(a4), a0 */
    r->a[0] = r->a[4] + 0x120u;
    /* 0x08DCFC move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x08DD00 move.w $26(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u));
    /* 0x08DD04 move.w $236(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x236u));
    /* 0x08DD08 move.w $1ee(a4), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0x1eeu));
    /* 0x08DD0C subi.w #$50, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] - 0x50u);
    /* 0x08DD10 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08DD12 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08DD14 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08DD16 move.w $1b8(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x1b8u));
    /* 0x08DD1A swap d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    /* 0x08DD1C move.w #$3, d2 */
    r->d[2] = set_word(r->d[2], 0x3u);
    /* 0x08DD20 move.w #$3, d3 */
    r->d[3] = set_word(r->d[3], 0x3u);
    /* 0x08DD24 move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x08DD28 move.l $8(a4), d5 */
    r->d[5] = rd32(m, r->a[4] + 0x8u);
    /* 0x08DD2C move.w $1ee(a4), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0x1eeu));
    /* 0x08DD30 ext.l d6 */
    r->d[6] = (uint32_t)(int16_t)r->d[6];
    /* 0x08DD32 lsl.l #$8, d6 */
    r->d[6] = r->d[6] << 0x8u;
    /* 0x08DD34 subi.l #$6400, d6 */
    r->d[6] = r->d[6] - 0x6400u;
    /* 0x08DD3A add.l $c(a4), d6 */
    r->d[6] = r->d[6] + rd32(m, r->a[4] + 0xcu);
    /* 0x08DD3E move.l $10(a4), d7 */
    r->d[7] = rd32(m, r->a[4] + 0x10u);
    /* 0x08DD42 jsr $3043a.l */
    push_long(m, r, 0x08DD48u);
    if (rom_03043A(m, r) < 0)
        return -1;
L_08DD48:
    /* 0x08DD48 cmpi.w #$5, $22e(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x22eu) - 0x5u) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x22eu) - 0x5u) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x22eu)) < (int16_t)(0x5u);
    /* 0x08DD4E blt.b $8dd94 */
    if (less) goto L_08DD94;
    /* 0x08DD50 (no capture reaches it yet, not counted) lea.l $3c(a4), a0 */
    r->a[0] = r->a[4] + 0x3cu;
    /* 0x08DD54 (no capture reaches it yet, not counted) move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x08DD58 (no capture reaches it yet, not counted) move.w $26(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u));
    /* 0x08DD5C (no capture reaches it yet, not counted) move.w $236(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x236u));
    /* 0x08DD60 (no capture reaches it yet, not counted) move.w #$10, d6 */
    r->d[6] = set_word(r->d[6], 0x10u);
    /* 0x08DD64 (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08DD66 (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08DD68 (no capture reaches it yet, not counted) add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08DD6A (no capture reaches it yet, not counted) move.w $36(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x36u));
    /* 0x08DD6E (no capture reaches it yet, not counted) swap d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    /* 0x08DD70 (no capture reaches it yet, not counted) move.w #$3, d2 */
    r->d[2] = set_word(r->d[2], 0x3u);
    /* 0x08DD74 (no capture reaches it yet, not counted) move.w #$3, d3 */
    r->d[3] = set_word(r->d[3], 0x3u);
    /* 0x08DD78 (no capture reaches it yet, not counted) move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x08DD7C (no capture reaches it yet, not counted) move.l $8(a4), d5 */
    r->d[5] = rd32(m, r->a[4] + 0x8u);
    /* 0x08DD80 (no capture reaches it yet, not counted) move.l $c(a4), d6 */
    r->d[6] = rd32(m, r->a[4] + 0xcu);
    /* 0x08DD84 (no capture reaches it yet, not counted) addi.l #$1400, d6 */
    r->d[6] = r->d[6] + 0x1400u;
    /* 0x08DD8A (no capture reaches it yet, not counted) move.l $10(a4), d7 */
    r->d[7] = rd32(m, r->a[4] + 0x10u);
    /* 0x08DD8E (no capture reaches it yet, not counted) jsr $3043a.l */
    push_long(m, r, 0x08DD94u);
    if (rom_03043A(m, r) < 0)
        return -1;
L_08DD94:
    /* 0x08DD94 tst.w $21a(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x21au)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x21au)) < 0;
    less = negative;
    /* 0x08DD98 bpl.w $8de50 */
    if (!negative) goto L_08DE50;
    /* 0x08DD9C tst.w $1ba(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1bau)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1bau)) < 0;
    less = negative;
    /* 0x08DDA0 bmi.b $8ddf4 */
    if (negative) goto L_08DDF4;
    /* 0x08DDA2 (no capture reaches it yet, not counted) lea.l $124(a4), a0 */
    r->a[0] = r->a[4] + 0x124u;
    /* 0x08DDA6 (no capture reaches it yet, not counted) move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x08DDAA (no capture reaches it yet, not counted) move.w $26(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u));
    /* 0x08DDAE (no capture reaches it yet, not counted) move.w $236(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x236u));
    /* 0x08DDB2 (no capture reaches it yet, not counted) move.w #$29, d6 */
    r->d[6] = set_word(r->d[6], 0x29u);
    /* 0x08DDB6 (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08DDB8 (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08DDBA (no capture reaches it yet, not counted) sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - (uint16_t)r->d[6]);
    /* 0x08DDBC (no capture reaches it yet, not counted) move.w #$21, d6 */
    r->d[6] = set_word(r->d[6], 0x21u);
    /* 0x08DDC0 (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08DDC2 (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08DDC4 (no capture reaches it yet, not counted) sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - (uint16_t)r->d[6]);
    /* 0x08DDC6 (no capture reaches it yet, not counted) move.w $1ba(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x1bau));
    /* 0x08DDCA (no capture reaches it yet, not counted) swap d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    /* 0x08DDCC (no capture reaches it yet, not counted) move.w #$3, d2 */
    r->d[2] = set_word(r->d[2], 0x3u);
    /* 0x08DDD0 (no capture reaches it yet, not counted) move.w #$3, d3 */
    r->d[3] = set_word(r->d[3], 0x3u);
    /* 0x08DDD4 (no capture reaches it yet, not counted) move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x08DDD8 (no capture reaches it yet, not counted) movem.l $8(a4), d5-d7 */
    for (unsigned i = 0; i < 3u; ++i)
        r->d[5u + i] = rd32(m, r->a[4] + 0x8u + 4u * i);
    /* 0x08DDDE (no capture reaches it yet, not counted) subi.l #$3340, d5 */
    r->d[5] = r->d[5] - 0x3340u;
    /* 0x08DDE4 (no capture reaches it yet, not counted) subi.l #$2940, d6 */
    r->d[6] = r->d[6] - 0x2940u;
    /* 0x08DDEA (no capture reaches it yet, not counted) jsr $3043a.l */
    push_long(m, r, 0x08DDF0u);
    if (rom_03043A(m, r) < 0)
        return -1;
    /* 0x08DDF0 (no capture reaches it yet, not counted) bra.w $8ded0 */
    goto L_08DED0;
L_08DDF4:
    /* 0x08DDF4 cmpi.w #$2, $22e(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x22eu) - 0x2u) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x22eu) - 0x2u) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x22eu)) < (int16_t)(0x2u);
    /* 0x08DDFA ble.w $8ded0 */
    if (less || equal) goto L_08DED0;
    /* 0x08DDFE (no capture reaches it yet, not counted) lea.l $12c(a4), a0 */
    r->a[0] = r->a[4] + 0x12cu;
    /* 0x08DE02 (no capture reaches it yet, not counted) move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x08DE06 (no capture reaches it yet, not counted) move.w $26(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u));
    /* 0x08DE0A (no capture reaches it yet, not counted) move.w $236(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x236u));
    /* 0x08DE0E (no capture reaches it yet, not counted) move.w #$30, d6 */
    r->d[6] = set_word(r->d[6], 0x30u);
    /* 0x08DE12 (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08DE14 (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08DE16 (no capture reaches it yet, not counted) sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - (uint16_t)r->d[6]);
    /* 0x08DE18 (no capture reaches it yet, not counted) move.w #$8, d6 */
    r->d[6] = set_word(r->d[6], 0x8u);
    /* 0x08DE1C (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08DE1E (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08DE20 (no capture reaches it yet, not counted) sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - (uint16_t)r->d[6]);
    /* 0x08DE22 (no capture reaches it yet, not counted) move.w $1c0(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x1c0u));
    /* 0x08DE26 (no capture reaches it yet, not counted) swap d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    /* 0x08DE28 (no capture reaches it yet, not counted) move.w #$3, d2 */
    r->d[2] = set_word(r->d[2], 0x3u);
    /* 0x08DE2C (no capture reaches it yet, not counted) move.w #$3, d3 */
    r->d[3] = set_word(r->d[3], 0x3u);
    /* 0x08DE30 (no capture reaches it yet, not counted) move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x08DE34 (no capture reaches it yet, not counted) movem.l $8(a4), d5-d7 */
    for (unsigned i = 0; i < 3u; ++i)
        r->d[5u + i] = rd32(m, r->a[4] + 0x8u + 4u * i);
    /* 0x08DE3A (no capture reaches it yet, not counted) subi.l #$3c00, d5 */
    r->d[5] = r->d[5] - 0x3c00u;
    /* 0x08DE40 (no capture reaches it yet, not counted) subi.l #$a00, d6 */
    r->d[6] = r->d[6] - 0xa00u;
    /* 0x08DE46 (no capture reaches it yet, not counted) jsr $3043a.l */
    push_long(m, r, 0x08DE4Cu);
    if (rom_03043A(m, r) < 0)
        return -1;
    /* 0x08DE4C (no capture reaches it yet, not counted) bra.w $8ded0 */
    goto L_08DED0;
L_08DE50:
    /* 0x08DE50 tst.w $1ba(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1bau)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1bau)) < 0;
    less = negative;
    /* 0x08DE54 bmi.b $8de94 */
    if (negative) goto L_08DE94;
    /* 0x08DE56 (no capture reaches it yet, not counted) lea.l $124(a4), a0 */
    r->a[0] = r->a[4] + 0x124u;
    /* 0x08DE5A (no capture reaches it yet, not counted) move.w $19c(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x19cu));
    /* 0x08DE5E (no capture reaches it yet, not counted) move.w $19e(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x19eu));
    /* 0x08DE62 (no capture reaches it yet, not counted) move.w $236(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x236u));
    /* 0x08DE66 (no capture reaches it yet, not counted) move.w #$29, d6 */
    r->d[6] = set_word(r->d[6], 0x29u);
    /* 0x08DE6A (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08DE6C (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08DE6E (no capture reaches it yet, not counted) sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - (uint16_t)r->d[6]);
    /* 0x08DE70 (no capture reaches it yet, not counted) move.w #$21, d6 */
    r->d[6] = set_word(r->d[6], 0x21u);
    /* 0x08DE74 (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08DE76 (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08DE78 (no capture reaches it yet, not counted) sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - (uint16_t)r->d[6]);
    /* 0x08DE7A (no capture reaches it yet, not counted) movem.l $84(a4), d5-d7 */
    for (unsigned i = 0; i < 3u; ++i)
        r->d[5u + i] = rd32(m, r->a[4] + 0x84u + 4u * i);
    /* 0x08DE80 (no capture reaches it yet, not counted) subi.l #$3340, d5 */
    r->d[5] = r->d[5] - 0x3340u;
    /* 0x08DE86 (no capture reaches it yet, not counted) subi.l #$2940, d6 */
    r->d[6] = r->d[6] - 0x2940u;
    /* 0x08DE8C (no capture reaches it yet, not counted) jsr $306e6.l */
    push_long(m, r, 0x08DE92u);
    if (rom_0306E6(m, r) < 0)
        return -1;
    /* 0x08DE92 (no capture reaches it yet, not counted) bra.b $8ded0 */
    goto L_08DED0;
L_08DE94:
    /* 0x08DE94 lea.l $12c(a4), a0 */
    r->a[0] = r->a[4] + 0x12cu;
    /* 0x08DE98 move.w $19c(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x19cu));
    /* 0x08DE9C move.w $19e(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x19eu));
    /* 0x08DEA0 move.w $236(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x236u));
    /* 0x08DEA4 move.w #$30, d6 */
    r->d[6] = set_word(r->d[6], 0x30u);
    /* 0x08DEA8 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08DEAA asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08DEAC sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - (uint16_t)r->d[6]);
    /* 0x08DEAE move.w #$8, d6 */
    r->d[6] = set_word(r->d[6], 0x8u);
    /* 0x08DEB2 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08DEB4 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08DEB6 sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - (uint16_t)r->d[6]);
    /* 0x08DEB8 movem.l $84(a4), d5-d7 */
    for (unsigned i = 0; i < 3u; ++i)
        r->d[5u + i] = rd32(m, r->a[4] + 0x84u + 4u * i);
    /* 0x08DEBE subi.l #$3c00, d5 */
    r->d[5] = r->d[5] - 0x3c00u;
    /* 0x08DEC4 subi.l #$a00, d6 */
    r->d[6] = r->d[6] - 0xa00u;
    /* 0x08DECA jsr $306e6.l */
    push_long(m, r, 0x08DED0u);
    if (rom_0306E6(m, r) < 0)
        return -1;
L_08DED0:
    /* 0x08DED0 tst.w $21a(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x21au)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x21au)) < 0;
    less = negative;
    /* 0x08DED4 bpl.w $8df8c */
    if (!negative) goto L_08DF8C;
    /* 0x08DED8 tst.w $1bc(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1bcu)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1bcu)) < 0;
    less = negative;
    /* 0x08DEDC bmi.b $8df30 */
    if (negative) goto L_08DF30;
    /* 0x08DEDE (no capture reaches it yet, not counted) lea.l $128(a4), a0 */
    r->a[0] = r->a[4] + 0x128u;
    /* 0x08DEE2 (no capture reaches it yet, not counted) move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x08DEE6 (no capture reaches it yet, not counted) move.w $26(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u));
    /* 0x08DEEA (no capture reaches it yet, not counted) move.w $236(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x236u));
    /* 0x08DEEE (no capture reaches it yet, not counted) move.w #$29, d6 */
    r->d[6] = set_word(r->d[6], 0x29u);
    /* 0x08DEF2 (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08DEF4 (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08DEF6 (no capture reaches it yet, not counted) add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x08DEF8 (no capture reaches it yet, not counted) move.w #$21, d6 */
    r->d[6] = set_word(r->d[6], 0x21u);
    /* 0x08DEFC (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08DEFE (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08DF00 (no capture reaches it yet, not counted) sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - (uint16_t)r->d[6]);
    /* 0x08DF02 (no capture reaches it yet, not counted) move.w $1bc(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x1bcu));
    /* 0x08DF06 (no capture reaches it yet, not counted) swap d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    /* 0x08DF08 (no capture reaches it yet, not counted) move.w #$3, d2 */
    r->d[2] = set_word(r->d[2], 0x3u);
    /* 0x08DF0C (no capture reaches it yet, not counted) move.w #$3, d3 */
    r->d[3] = set_word(r->d[3], 0x3u);
    /* 0x08DF10 (no capture reaches it yet, not counted) move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x08DF14 (no capture reaches it yet, not counted) movem.l $8(a4), d5-d7 */
    for (unsigned i = 0; i < 3u; ++i)
        r->d[5u + i] = rd32(m, r->a[4] + 0x8u + 4u * i);
    /* 0x08DF1A (no capture reaches it yet, not counted) addi.l #$3340, d5 */
    r->d[5] = r->d[5] + 0x3340u;
    /* 0x08DF20 (no capture reaches it yet, not counted) subi.l #$2940, d6 */
    r->d[6] = r->d[6] - 0x2940u;
    /* 0x08DF26 (no capture reaches it yet, not counted) jsr $3043a.l */
    push_long(m, r, 0x08DF2Cu);
    if (rom_03043A(m, r) < 0)
        return -1;
    /* 0x08DF2C (no capture reaches it yet, not counted) bra.w $8e00c */
    goto L_08E00C;
L_08DF30:
    /* 0x08DF30 cmpi.w #$2, $22e(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x22eu) - 0x2u) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x22eu) - 0x2u) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x22eu)) < (int16_t)(0x2u);
    /* 0x08DF36 ble.w $8e00c */
    if (less || equal) goto L_08E00C;
    /* 0x08DF3A (no capture reaches it yet, not counted) lea.l $130(a4), a0 */
    r->a[0] = r->a[4] + 0x130u;
    /* 0x08DF3E (no capture reaches it yet, not counted) move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x08DF42 (no capture reaches it yet, not counted) move.w $26(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u));
    /* 0x08DF46 (no capture reaches it yet, not counted) move.w $236(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x236u));
    /* 0x08DF4A (no capture reaches it yet, not counted) move.w #$30, d6 */
    r->d[6] = set_word(r->d[6], 0x30u);
    /* 0x08DF4E (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08DF50 (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08DF52 (no capture reaches it yet, not counted) add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x08DF54 (no capture reaches it yet, not counted) move.w #$8, d6 */
    r->d[6] = set_word(r->d[6], 0x8u);
    /* 0x08DF58 (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08DF5A (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08DF5C (no capture reaches it yet, not counted) sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - (uint16_t)r->d[6]);
    /* 0x08DF5E (no capture reaches it yet, not counted) move.w $1c2(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x1c2u));
    /* 0x08DF62 (no capture reaches it yet, not counted) swap d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    /* 0x08DF64 (no capture reaches it yet, not counted) move.w #$3, d2 */
    r->d[2] = set_word(r->d[2], 0x3u);
    /* 0x08DF68 (no capture reaches it yet, not counted) move.w #$3, d3 */
    r->d[3] = set_word(r->d[3], 0x3u);
    /* 0x08DF6C (no capture reaches it yet, not counted) move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x08DF70 (no capture reaches it yet, not counted) movem.l $8(a4), d5-d7 */
    for (unsigned i = 0; i < 3u; ++i)
        r->d[5u + i] = rd32(m, r->a[4] + 0x8u + 4u * i);
    /* 0x08DF76 (no capture reaches it yet, not counted) addi.l #$3c00, d5 */
    r->d[5] = r->d[5] + 0x3c00u;
    /* 0x08DF7C (no capture reaches it yet, not counted) subi.l #$a00, d6 */
    r->d[6] = r->d[6] - 0xa00u;
    /* 0x08DF82 (no capture reaches it yet, not counted) jsr $3043a.l */
    push_long(m, r, 0x08DF88u);
    if (rom_03043A(m, r) < 0)
        return -1;
    /* 0x08DF88 (no capture reaches it yet, not counted) bra.w $8e00c */
    goto L_08E00C;
L_08DF8C:
    /* 0x08DF8C tst.w $1bc(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1bcu)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1bcu)) < 0;
    less = negative;
    /* 0x08DF90 bmi.b $8dfd0 */
    if (negative) goto L_08DFD0;
    /* 0x08DF92 (no capture reaches it yet, not counted) lea.l $128(a4), a0 */
    r->a[0] = r->a[4] + 0x128u;
    /* 0x08DF96 (no capture reaches it yet, not counted) move.w $1a0(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x1a0u));
    /* 0x08DF9A (no capture reaches it yet, not counted) move.w $1a2(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x1a2u));
    /* 0x08DF9E (no capture reaches it yet, not counted) move.w $236(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x236u));
    /* 0x08DFA2 (no capture reaches it yet, not counted) move.w #$29, d6 */
    r->d[6] = set_word(r->d[6], 0x29u);
    /* 0x08DFA6 (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08DFA8 (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08DFAA (no capture reaches it yet, not counted) add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x08DFAC (no capture reaches it yet, not counted) move.w #$21, d6 */
    r->d[6] = set_word(r->d[6], 0x21u);
    /* 0x08DFB0 (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08DFB2 (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08DFB4 (no capture reaches it yet, not counted) sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - (uint16_t)r->d[6]);
    /* 0x08DFB6 (no capture reaches it yet, not counted) movem.l $90(a4), d5-d7 */
    for (unsigned i = 0; i < 3u; ++i)
        r->d[5u + i] = rd32(m, r->a[4] + 0x90u + 4u * i);
    /* 0x08DFBC (no capture reaches it yet, not counted) addi.l #$3340, d5 */
    r->d[5] = r->d[5] + 0x3340u;
    /* 0x08DFC2 (no capture reaches it yet, not counted) subi.l #$2940, d6 */
    r->d[6] = r->d[6] - 0x2940u;
    /* 0x08DFC8 (no capture reaches it yet, not counted) jsr $306e6.l */
    push_long(m, r, 0x08DFCEu);
    if (rom_0306E6(m, r) < 0)
        return -1;
    /* 0x08DFCE (no capture reaches it yet, not counted) bra.b $8e00c */
    goto L_08E00C;
L_08DFD0:
    /* 0x08DFD0 lea.l $130(a4), a0 */
    r->a[0] = r->a[4] + 0x130u;
    /* 0x08DFD4 move.w $1a0(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x1a0u));
    /* 0x08DFD8 move.w $1a2(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x1a2u));
    /* 0x08DFDC move.w $236(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x236u));
    /* 0x08DFE0 move.w #$30, d6 */
    r->d[6] = set_word(r->d[6], 0x30u);
    /* 0x08DFE4 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08DFE6 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08DFE8 add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x08DFEA move.w #$8, d6 */
    r->d[6] = set_word(r->d[6], 0x8u);
    /* 0x08DFEE muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08DFF0 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08DFF2 sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - (uint16_t)r->d[6]);
    /* 0x08DFF4 movem.l $90(a4), d5-d7 */
    for (unsigned i = 0; i < 3u; ++i)
        r->d[5u + i] = rd32(m, r->a[4] + 0x90u + 4u * i);
    /* 0x08DFFA addi.l #$3c00, d5 */
    r->d[5] = r->d[5] + 0x3c00u;
    /* 0x08E000 subi.l #$a00, d6 */
    r->d[6] = r->d[6] - 0xa00u;
    /* 0x08E006 jsr $306e6.l */
    push_long(m, r, 0x08E00Cu);
    if (rom_0306E6(m, r) < 0)
        return -1;
L_08E00C:
    /* 0x08E00C rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x08E604: Queue the five segments of the boss upper appendage */
static int rom_08E604(const f3mem_t *m, f3regs_t *r)
{
    int negative = 0;

    /* 0x08E604 move.l (a7)+, $178(a4) */
    wr32(m, r->a[4] + 0x178u, rd32(m, r->a[7]));
    r->a[7] += 4u;
    /* 0x08E608 tst.w $1b8(a4) */
    negative = (int16_t)(rd16(m, r->a[4] + 0x1b8u)) < 0;
    /* 0x08E60C bmi.w $8e6f2 */
    if (negative) goto L_08E6F2;
    /* 0x08E610 lea.l $c42b8.l, a0 */
    r->a[0] = 0x0C42B8u;
    /* 0x08E616 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E61A move.w $1ee(a4), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0x1eeu));
    /* 0x08E61E subi.w #$50, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] - 0x50u);
    /* 0x08E622 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E624 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E626 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08E628 addq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] + 0x2u);
    /* 0x08E62A move.w #$88, d3 */
    r->d[3] = set_word(r->d[3], 0x88u);
    /* 0x08E62E tst.w $1cc(a4) */
    negative = (int16_t)(rd16(m, r->a[4] + 0x1ccu)) < 0;
    /* 0x08E632 bmi.b $8e63e */
    if (negative) goto L_08E63E;
    /* 0x08E634 subq.w #$1, $1cc(a4) */
    negative = (int16_t)(rd16(m, r->a[4] + 0x1ccu) - 0x1u) < 0;
    wr16(m, r->a[4] + 0x1ccu, rd16(m, r->a[4] + 0x1ccu) - 0x1u);
    /* 0x08E638 bmi.b $8e63e */
    if (negative) goto L_08E63E;
    /* 0x08E63A move.w #$a0, d3 */
    r->d[3] = set_word(r->d[3], 0xa0u);
L_08E63E:
    /* 0x08E63E move.w d3, d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[3]);
    /* 0x08E640 moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x08E642 jsr $2ecce.l */
    push_long(m, r, 0x08E648u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x08E648 lea.l $c42b8.l, a0 */
    r->a[0] = 0x0C42B8u;
    /* 0x08E64E movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E652 move.w $1ee(a4), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0x1eeu));
    /* 0x08E656 subi.w #$50, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] - 0x50u);
    /* 0x08E65A muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E65C asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E65E add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08E660 subi.w #$10, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - 0x10u);
    /* 0x08E664 addq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] + 0x2u);
    /* 0x08E666 move.w d7, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[7]);
    /* 0x08E668 moveq #$1, d5 */
    r->d[5] = 0x1u;
    /* 0x08E66A jsr $2ecce.l */
    push_long(m, r, 0x08E670u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x08E670 lea.l $c42b8.l, a0 */
    r->a[0] = 0x0C42B8u;
    /* 0x08E676 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E67A move.w $1ee(a4), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0x1eeu));
    /* 0x08E67E move.w d6, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[6]);
    /* 0x08E680 asr.w #$2, d3 */
    r->d[3] = set_word(r->d[3], (int16_t)(uint16_t)r->d[3] >> 0x2u);
    /* 0x08E682 sub.w d3, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] - (uint16_t)r->d[3]);
    /* 0x08E684 subi.w #$50, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] - 0x50u);
    /* 0x08E688 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E68A asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E68C add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08E68E subi.w #$10, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - 0x10u);
    /* 0x08E692 addq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] + 0x2u);
    /* 0x08E694 move.w d7, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[7]);
    /* 0x08E696 moveq #$1, d5 */
    r->d[5] = 0x1u;
    /* 0x08E698 jsr $2ecce.l */
    push_long(m, r, 0x08E69Eu);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x08E69E lea.l $c42b8.l, a0 */
    r->a[0] = 0x0C42B8u;
    /* 0x08E6A4 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E6A8 move.w $1ee(a4), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0x1eeu));
    /* 0x08E6AC asr.w #$1, d6 */
    r->d[6] = set_word(r->d[6], (int16_t)(uint16_t)r->d[6] >> 0x1u);
    /* 0x08E6AE subi.w #$50, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] - 0x50u);
    /* 0x08E6B2 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E6B4 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E6B6 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08E6B8 subi.w #$10, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - 0x10u);
    /* 0x08E6BC addq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] + 0x2u);
    /* 0x08E6BE move.w d7, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[7]);
    /* 0x08E6C0 moveq #$1, d5 */
    r->d[5] = 0x1u;
    /* 0x08E6C2 jsr $2ecce.l */
    push_long(m, r, 0x08E6C8u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x08E6C8 lea.l $c42b8.l, a0 */
    r->a[0] = 0x0C42B8u;
    /* 0x08E6CE movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E6D2 move.w $1ee(a4), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0x1eeu));
    /* 0x08E6D6 asr.w #$2, d6 */
    r->d[6] = set_word(r->d[6], (int16_t)(uint16_t)r->d[6] >> 0x2u);
    /* 0x08E6D8 subi.w #$50, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] - 0x50u);
    /* 0x08E6DC muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E6DE asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E6E0 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08E6E2 subi.w #$10, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - 0x10u);
    /* 0x08E6E6 addq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] + 0x2u);
    /* 0x08E6E8 move.w d7, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[7]);
    /* 0x08E6EA moveq #$1, d5 */
    r->d[5] = 0x1u;
    /* 0x08E6EC jsr $2ecce.l */
    push_long(m, r, 0x08E6F2u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
L_08E6F2:
    /* 0x08E6F2 movea.l $178(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x178u);
    /* 0x08E6F6 jmp (a0) */
    return 0;
}

/* ROM 0x08E6F8: Queue the left wing and update its flash timers */
static int rom_08E6F8(const f3mem_t *m, f3regs_t *r)
{
    int equal = 0;
    int negative = 0;
    int less = 0;

    /* 0x08E6F8 move.l (a7)+, $178(a4) */
    wr32(m, r->a[4] + 0x178u, rd32(m, r->a[7]));
    r->a[7] += 4u;
    /* 0x08E6FC tst.w $1c0(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c0u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c0u)) < 0;
    less = negative;
    /* 0x08E700 bpl.b $8e70e */
    if (!negative) goto L_08E70E;
    /* 0x08E702 tst.w $212(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x212u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x212u)) < 0;
    less = negative;
    /* 0x08E706 bmi.w $8e7d6 */
    if (negative) goto L_08E7D6;
    /* 0x08E70A (no capture reaches it yet, not counted) subq.w #$1, $212(a4) */
    wr16(m, r->a[4] + 0x212u, rd16(m, r->a[4] + 0x212u) - 0x1u);
L_08E70E:
    /* 0x08E70E lea.l $c41ee.l, a0 */
    r->a[0] = 0x0C41EEu;
    /* 0x08E714 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E718 move.w #$30, d6 */
    r->d[6] = set_word(r->d[6], 0x30u);
    /* 0x08E71C muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E71E asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E720 sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - (uint16_t)r->d[6]);
    /* 0x08E722 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x08E726 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E728 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E72A add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08E72C subq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x1u);
    /* 0x08E72E cmpi.w #$88, d3 */
    equal = (uint16_t)((uint16_t)r->d[3] - 0x88u) == 0;
    negative = (int16_t)((uint16_t)r->d[3] - 0x88u) < 0;
    less = (int16_t)((uint16_t)r->d[3]) < (int16_t)(0x88u);
    /* 0x08E732 bne.b $8e73c */
    if (!equal) goto L_08E73C;
    /* 0x08E734 tst.w $1d2(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d2u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d2u)) < 0;
    less = negative;
    /* 0x08E738 ble.b $8e73c */
    if (less || equal) goto L_08E73C;
    /* 0x08E73A (no capture reaches it yet, not counted) moveq #$2, d3 */
    r->d[3] = 0x2u;
L_08E73C:
    /* 0x08E73C move.w $188(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x188u));
    /* 0x08E740 jsr $2edcc.l */
    push_long(m, r, 0x08E746u);
    if (Gl_02EDCC(m, r) < 0)
        return -1;
    /* 0x08E746 lea.l $c421e.l, a0 */
    r->a[0] = 0x0C421Eu;
    /* 0x08E74C movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E750 move.w #$30, d6 */
    r->d[6] = set_word(r->d[6], 0x30u);
    /* 0x08E754 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E756 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E758 sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - (uint16_t)r->d[6]);
    /* 0x08E75A move.w #$20, d6 */
    r->d[6] = set_word(r->d[6], 0x20u);
    /* 0x08E75E muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E760 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E762 sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - (uint16_t)r->d[6]);
    /* 0x08E764 subq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x1u);
    /* 0x08E766 cmpi.w #$88, d3 */
    equal = (uint16_t)((uint16_t)r->d[3] - 0x88u) == 0;
    negative = (int16_t)((uint16_t)r->d[3] - 0x88u) < 0;
    less = (int16_t)((uint16_t)r->d[3]) < (int16_t)(0x88u);
    /* 0x08E76A bne.b $8e78e */
    if (!equal) goto L_08E78E;
    /* 0x08E76C cmpi.b #$5, $1f2(a4) */
    equal = (uint8_t)(rd8(m, r->a[4] + 0x1f2u) - 0x5u) == 0;
    negative = (int8_t)(rd8(m, r->a[4] + 0x1f2u) - 0x5u) < 0;
    less = (int8_t)(rd8(m, r->a[4] + 0x1f2u)) < (int8_t)(0x5u);
    /* 0x08E772 bne.b $8e77e */
    if (!equal) goto L_08E77E;
    /* 0x08E774 tst.w $1d2(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d2u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d2u)) < 0;
    less = negative;
    /* 0x08E778 ble.b $8e78e */
    if (less || equal) goto L_08E78E;
    /* 0x08E77A (no capture reaches it yet, not counted) moveq #$2, d3 */
    r->d[3] = 0x2u;
    /* 0x08E77C (no capture reaches it yet, not counted) bra.b $8e78e */
    goto L_08E78E;
L_08E77E:
    /* 0x08E77E (no capture reaches it yet, not counted) tst.w $1ce(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1ceu)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1ceu)) < 0;
    less = negative;
    /* 0x08E782 (no capture reaches it yet, not counted) bmi.b $8e78e */
    if (negative) goto L_08E78E;
    /* 0x08E784 (no capture reaches it yet, not counted) subq.w #$1, $1ce(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1ceu) - 0x1u) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1ceu) - 0x1u) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1ceu)) < (int16_t)(0x1u);
    wr16(m, r->a[4] + 0x1ceu, rd16(m, r->a[4] + 0x1ceu) - 0x1u);
    /* 0x08E788 (no capture reaches it yet, not counted) bmi.b $8e78e */
    if (negative) goto L_08E78E;
    /* 0x08E78A (no capture reaches it yet, not counted) move.w #$a0, d3 */
    r->d[3] = set_word(r->d[3], 0xa0u);
L_08E78E:
    /* 0x08E78E moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x08E790 move.b $1f2(a4), d5 */
    r->d[5] = (r->d[5] & 0xffffff00u) | (uint8_t)(rd8(m, r->a[4] + 0x1f2u));
    /* 0x08E794 jsr $2ecce.l */
    push_long(m, r, 0x08E79Au);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x08E79A cmpi.w #$a0, d3 */
    equal = (uint16_t)((uint16_t)r->d[3] - 0xa0u) == 0;
    negative = (int16_t)((uint16_t)r->d[3] - 0xa0u) < 0;
    less = (int16_t)((uint16_t)r->d[3]) < (int16_t)(0xa0u);
    /* 0x08E79E bne.b $8e7cc */
    if (!equal) goto L_08E7CC;
    /* 0x08E7A0 (no capture reaches it yet, not counted) move.w #$ffc1, d6 */
    r->d[6] = set_word(r->d[6], 0xffc1u);
    /* 0x08E7A4 (no capture reaches it yet, not counted) lea.l $8b824(pc), a0 */
    r->a[0] = 0x08B824u;
    /* 0x08E7A8 (no capture reaches it yet, not counted) movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E7AC (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E7AE (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E7B0 (no capture reaches it yet, not counted) add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x08E7B2 (no capture reaches it yet, not counted) move.w #$fff4, d6 */
    r->d[6] = set_word(r->d[6], 0xfff4u);
    /* 0x08E7B6 (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E7B8 (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E7BA (no capture reaches it yet, not counted) add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08E7BC (no capture reaches it yet, not counted) subq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x2u);
    /* 0x08E7BE (no capture reaches it yet, not counted) move.w #$a0, d3 */
    r->d[3] = set_word(r->d[3], 0xa0u);
    /* 0x08E7C2 (no capture reaches it yet, not counted) move.w #$ff90, d4 */
    r->d[4] = set_word(r->d[4], 0xff90u);
    /* 0x08E7C6 (no capture reaches it yet, not counted) jsr $2eb26.l */
    push_long(m, r, 0x08E7CCu);
    if (rom_02EB26(m, r) < 0)
        return -1;
L_08E7CC:
    /* 0x08E7CC tst.w $1d2(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d2u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d2u)) < 0;
    less = negative;
    /* 0x08E7D0 bmi.b $8e7d6 */
    if (negative) goto L_08E7D6;
    /* 0x08E7D2 (no capture reaches it yet, not counted) subq.w #$1, $1d2(a4) */
    wr16(m, r->a[4] + 0x1d2u, rd16(m, r->a[4] + 0x1d2u) - 0x1u);
L_08E7D6:
    /* 0x08E7D6 movea.l $178(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x178u);
    /* 0x08E7DA jmp (a0) */
    return 0;
}

/* ROM 0x08E7DC: Queue the right wing and update its flash timers */
static int rom_08E7DC(const f3mem_t *m, f3regs_t *r)
{
    int equal = 0;
    int negative = 0;
    int less = 0;

    /* 0x08E7DC move.l (a7)+, $178(a4) */
    wr32(m, r->a[4] + 0x178u, rd32(m, r->a[7]));
    r->a[7] += 4u;
    /* 0x08E7E0 tst.w $1c2(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c2u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c2u)) < 0;
    less = negative;
    /* 0x08E7E4 bpl.b $8e7f2 */
    if (!negative) goto L_08E7F2;
    /* 0x08E7E6 tst.w $214(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x214u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x214u)) < 0;
    less = negative;
    /* 0x08E7EA bmi.w $8e8bc */
    if (negative) goto L_08E8BC;
    /* 0x08E7EE (no capture reaches it yet, not counted) subq.w #$1, $214(a4) */
    wr16(m, r->a[4] + 0x214u, rd16(m, r->a[4] + 0x214u) - 0x1u);
L_08E7F2:
    /* 0x08E7F2 lea.l $c41ee.l, a0 */
    r->a[0] = 0x0C41EEu;
    /* 0x08E7F8 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E7FC move.w #$30, d6 */
    r->d[6] = set_word(r->d[6], 0x30u);
    /* 0x08E800 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E802 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E804 add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x08E806 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x08E80A muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E80C asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E80E add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08E810 subq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x1u);
    /* 0x08E812 cmpi.w #$88, d3 */
    equal = (uint16_t)((uint16_t)r->d[3] - 0x88u) == 0;
    negative = (int16_t)((uint16_t)r->d[3] - 0x88u) < 0;
    less = (int16_t)((uint16_t)r->d[3]) < (int16_t)(0x88u);
    /* 0x08E816 bne.b $8e820 */
    if (!equal) goto L_08E820;
    /* 0x08E818 tst.w $1d4(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d4u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d4u)) < 0;
    less = negative;
    /* 0x08E81C ble.b $8e820 */
    if (less || equal) goto L_08E820;
    /* 0x08E81E (no capture reaches it yet, not counted) moveq #$2, d3 */
    r->d[3] = 0x2u;
L_08E820:
    /* 0x08E820 move.w $188(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x188u));
    /* 0x08E824 addq.w #$4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] + 0x4u);
    /* 0x08E826 jsr $2edcc.l */
    push_long(m, r, 0x08E82Cu);
    if (Gl_02EDCC(m, r) < 0)
        return -1;
    /* 0x08E82C lea.l $c421e.l, a0 */
    r->a[0] = 0x0C421Eu;
    /* 0x08E832 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E836 move.w #$30, d6 */
    r->d[6] = set_word(r->d[6], 0x30u);
    /* 0x08E83A muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E83C asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E83E add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x08E840 move.w #$20, d6 */
    r->d[6] = set_word(r->d[6], 0x20u);
    /* 0x08E844 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E846 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E848 sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - (uint16_t)r->d[6]);
    /* 0x08E84A subq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x1u);
    /* 0x08E84C cmpi.w #$88, d3 */
    equal = (uint16_t)((uint16_t)r->d[3] - 0x88u) == 0;
    negative = (int16_t)((uint16_t)r->d[3] - 0x88u) < 0;
    less = (int16_t)((uint16_t)r->d[3]) < (int16_t)(0x88u);
    /* 0x08E850 bne.b $8e874 */
    if (!equal) goto L_08E874;
    /* 0x08E852 cmpi.b #$5, $1f4(a4) */
    equal = (uint8_t)(rd8(m, r->a[4] + 0x1f4u) - 0x5u) == 0;
    negative = (int8_t)(rd8(m, r->a[4] + 0x1f4u) - 0x5u) < 0;
    less = (int8_t)(rd8(m, r->a[4] + 0x1f4u)) < (int8_t)(0x5u);
    /* 0x08E858 bne.b $8e864 */
    if (!equal) goto L_08E864;
    /* 0x08E85A tst.w $1d4(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d4u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d4u)) < 0;
    less = negative;
    /* 0x08E85E ble.b $8e874 */
    if (less || equal) goto L_08E874;
    /* 0x08E860 (no capture reaches it yet, not counted) moveq #$2, d3 */
    r->d[3] = 0x2u;
    /* 0x08E862 (no capture reaches it yet, not counted) bra.b $8e874 */
    goto L_08E874;
L_08E864:
    /* 0x08E864 tst.w $1d0(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d0u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d0u)) < 0;
    less = negative;
    /* 0x08E868 bmi.b $8e874 */
    if (negative) goto L_08E874;
    /* 0x08E86A (no capture reaches it yet, not counted) subq.w #$1, $1d0(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d0u) - 0x1u) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d0u) - 0x1u) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1d0u)) < (int16_t)(0x1u);
    wr16(m, r->a[4] + 0x1d0u, rd16(m, r->a[4] + 0x1d0u) - 0x1u);
    /* 0x08E86E (no capture reaches it yet, not counted) bmi.b $8e874 */
    if (negative) goto L_08E874;
    /* 0x08E870 (no capture reaches it yet, not counted) move.w #$a0, d3 */
    r->d[3] = set_word(r->d[3], 0xa0u);
L_08E874:
    /* 0x08E874 moveq #$6, d5 */
    r->d[5] = 0x6u;
    /* 0x08E876 add.b $1f4(a4), d5 */
    r->d[5] = (r->d[5] & 0xffffff00u) | (uint8_t)((uint8_t)r->d[5] + rd8(m, r->a[4] + 0x1f4u));
    /* 0x08E87A jsr $2ecce.l */
    push_long(m, r, 0x08E880u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x08E880 cmpi.w #$a0, d3 */
    equal = (uint16_t)((uint16_t)r->d[3] - 0xa0u) == 0;
    negative = (int16_t)((uint16_t)r->d[3] - 0xa0u) < 0;
    less = (int16_t)((uint16_t)r->d[3]) < (int16_t)(0xa0u);
    /* 0x08E884 bne.b $8e8b2 */
    if (!equal) goto L_08E8B2;
    /* 0x08E886 (no capture reaches it yet, not counted) lea.l $8b824(pc), a0 */
    r->a[0] = 0x08B824u;
    /* 0x08E88A (no capture reaches it yet, not counted) movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E88E (no capture reaches it yet, not counted) move.w #$3e, d6 */
    r->d[6] = set_word(r->d[6], 0x3eu);
    /* 0x08E892 (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E894 (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E896 (no capture reaches it yet, not counted) add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x08E898 (no capture reaches it yet, not counted) move.w #$fff4, d6 */
    r->d[6] = set_word(r->d[6], 0xfff4u);
    /* 0x08E89C (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E89E (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E8A0 (no capture reaches it yet, not counted) add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08E8A2 (no capture reaches it yet, not counted) subq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x2u);
    /* 0x08E8A4 (no capture reaches it yet, not counted) move.w #$a0, d3 */
    r->d[3] = set_word(r->d[3], 0xa0u);
    /* 0x08E8A8 (no capture reaches it yet, not counted) move.w #$ff90, d4 */
    r->d[4] = set_word(r->d[4], 0xff90u);
    /* 0x08E8AC (no capture reaches it yet, not counted) jsr $2eb26.l */
    push_long(m, r, 0x08E8B2u);
    if (rom_02EB26(m, r) < 0)
        return -1;
L_08E8B2:
    /* 0x08E8B2 tst.w $1d4(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d4u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d4u)) < 0;
    less = negative;
    /* 0x08E8B6 bmi.b $8e8bc */
    if (negative) goto L_08E8BC;
    /* 0x08E8B8 (no capture reaches it yet, not counted) subq.w #$1, $1d4(a4) */
    wr16(m, r->a[4] + 0x1d4u, rd16(m, r->a[4] + 0x1d4u) - 0x1u);
L_08E8BC:
    /* 0x08E8BC movea.l $178(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x178u);
    /* 0x08E8C0 jmp (a0) */
    return 0;
}

/* ROM 0x08E96E: Queue the symmetric pair of secondary body pieces */
static int rom_08E96E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x08E96E move.l (a7)+, $178(a4) */
    wr32(m, r->a[4] + 0x178u, rd32(m, r->a[7]));
    r->a[7] += 4u;
    /* 0x08E972 lea.l $c4250.l, a0 */
    r->a[0] = 0x0C4250u;
    /* 0x08E978 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E97C move.w #$38, d6 */
    r->d[6] = set_word(r->d[6], 0x38u);
    /* 0x08E980 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E982 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E984 sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - (uint16_t)r->d[6]);
    /* 0x08E986 move.w #$2c, d6 */
    r->d[6] = set_word(r->d[6], 0x2cu);
    /* 0x08E98A muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E98C asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E98E sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - (uint16_t)r->d[6]);
    /* 0x08E990 addq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] + 0x1u);
    /* 0x08E992 moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x08E994 move.b $1f8(a4), d5 */
    r->d[5] = (r->d[5] & 0xffffff00u) | (uint8_t)(rd8(m, r->a[4] + 0x1f8u));
    /* 0x08E998 jsr $2ecce.l */
    push_long(m, r, 0x08E99Eu);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x08E99E lea.l $c4250.l, a0 */
    r->a[0] = 0x0C4250u;
    /* 0x08E9A4 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E9A8 move.w #$38, d6 */
    r->d[6] = set_word(r->d[6], 0x38u);
    /* 0x08E9AC muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E9AE asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E9B0 add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x08E9B2 move.w #$2c, d6 */
    r->d[6] = set_word(r->d[6], 0x2cu);
    /* 0x08E9B6 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E9B8 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E9BA sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - (uint16_t)r->d[6]);
    /* 0x08E9BC addq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] + 0x1u);
    /* 0x08E9BE moveq #$7, d5 */
    r->d[5] = 0x7u;
    /* 0x08E9C0 add.b $1f8(a4), d5 */
    r->d[5] = (r->d[5] & 0xffffff00u) | (uint8_t)((uint8_t)r->d[5] + rd8(m, r->a[4] + 0x1f8u));
    /* 0x08E9C4 jsr $2ecce.l */
    push_long(m, r, 0x08E9CAu);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x08E9CA movea.l $178(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x178u);
    /* 0x08E9CE jmp (a0) */
    return 0;
}

/* ROM 0x08FF4A: Queue boss exhaust sprites */
static int rom_08FF4A(const f3mem_t *m, f3regs_t *r)
{
    /* 0x08FF4A move.l (a7)+, $178(a4) */
    wr32(m, r->a[4] + 0x178u, rd32(m, r->a[7]));
    r->a[7] += 4u;
    /* 0x08FF4E movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08FF52 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x08FF56 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08FF58 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08FF5A sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - (uint16_t)r->d[6]);
    /* 0x08FF5C move.w #$12, d6 */
    r->d[6] = set_word(r->d[6], 0x12u);
    /* 0x08FF60 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08FF62 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08FF64 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08FF66 move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x08FF6A lea.l $2ee74.l, a0 */
    r->a[0] = 0x02EE74u;
    /* 0x08FF70 move.b (a0, d4.w), d4 */
    r->d[4] = (r->d[4] & 0xffffff00u) | (uint8_t)(rd8(m, r->a[0] + (uint32_t)((int16_t)r->d[4])));
    /* 0x08FF74 subq.w #$7, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x7u);
    /* 0x08FF76 moveq #$1, d5 */
    r->d[5] = 0x1u;
    /* 0x08FF78 lea.l $c466c.l, a0 */
    r->a[0] = 0x0C466Cu;
    /* 0x08FF7E jsr $2ecce.l */
    push_long(m, r, 0x08FF84u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x08FF84 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08FF88 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x08FF8C muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08FF8E asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08FF90 sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - (uint16_t)r->d[6]);
    /* 0x08FF92 move.w #$d, d6 */
    r->d[6] = set_word(r->d[6], 0xdu);
    /* 0x08FF96 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08FF98 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08FF9A add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08FF9C move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x08FFA0 lea.l $2ee74.l, a0 */
    r->a[0] = 0x02EE74u;
    /* 0x08FFA6 move.b (a0, d4.w), d4 */
    r->d[4] = (r->d[4] & 0xffffff00u) | (uint8_t)(rd8(m, r->a[0] + (uint32_t)((int16_t)r->d[4])));
    /* 0x08FFAA subq.w #$6, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x6u);
    /* 0x08FFAC moveq #$1, d5 */
    r->d[5] = 0x1u;
    /* 0x08FFAE lea.l $c466c.l, a0 */
    r->a[0] = 0x0C466Cu;
    /* 0x08FFB4 jsr $2ecce.l */
    push_long(m, r, 0x08FFBAu);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x08FFBA movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08FFBE move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x08FFC2 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08FFC4 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08FFC6 sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - (uint16_t)r->d[6]);
    /* 0x08FFC8 move.w #$16, d6 */
    r->d[6] = set_word(r->d[6], 0x16u);
    /* 0x08FFCC muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08FFCE asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08FFD0 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08FFD2 move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x08FFD6 lea.l $2ee74.l, a0 */
    r->a[0] = 0x02EE74u;
    /* 0x08FFDC move.b (a0, d4.w), d4 */
    r->d[4] = (r->d[4] & 0xffffff00u) | (uint8_t)(rd8(m, r->a[0] + (uint32_t)((int16_t)r->d[4])));
    /* 0x08FFE0 subq.w #$5, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x5u);
    /* 0x08FFE2 moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x08FFE4 lea.l $c466c.l, a0 */
    r->a[0] = 0x0C466Cu;
    /* 0x08FFEA jsr $2ecce.l */
    push_long(m, r, 0x08FFF0u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x08FFF0 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08FFF4 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x08FFF8 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08FFFA asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08FFFC sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - (uint16_t)r->d[6]);
    /* 0x08FFFE move.w #$19, d6 */
    r->d[6] = set_word(r->d[6], 0x19u);
    /* 0x090002 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x090004 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x090006 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x090008 move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x09000C lea.l $2ee74.l, a0 */
    r->a[0] = 0x02EE74u;
    /* 0x090012 move.b (a0, d4.w), d4 */
    r->d[4] = (r->d[4] & 0xffffff00u) | (uint8_t)(rd8(m, r->a[0] + (uint32_t)((int16_t)r->d[4])));
    /* 0x090016 subq.w #$4, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x4u);
    /* 0x090018 moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x09001A lea.l $c466c.l, a0 */
    r->a[0] = 0x0C466Cu;
    /* 0x090020 jsr $2ecce.l */
    push_long(m, r, 0x090026u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x090026 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x09002A move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x09002E muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x090030 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x090032 sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - (uint16_t)r->d[6]);
    /* 0x090034 move.w #$1d, d6 */
    r->d[6] = set_word(r->d[6], 0x1du);
    /* 0x090038 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x09003A asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x09003C add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x09003E move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x090042 lea.l $2ee74.l, a0 */
    r->a[0] = 0x02EE74u;
    /* 0x090048 move.b (a0, d4.w), d4 */
    r->d[4] = (r->d[4] & 0xffffff00u) | (uint8_t)(rd8(m, r->a[0] + (uint32_t)((int16_t)r->d[4])));
    /* 0x09004C subq.w #$3, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x3u);
    /* 0x09004E moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x090050 lea.l $c466c.l, a0 */
    r->a[0] = 0x0C466Cu;
    /* 0x090056 jsr $2ecce.l */
    push_long(m, r, 0x09005Cu);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x09005C movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x090060 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x090064 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x090066 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x090068 sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - (uint16_t)r->d[6]);
    /* 0x09006A move.w #$20, d6 */
    r->d[6] = set_word(r->d[6], 0x20u);
    /* 0x09006E muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x090070 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x090072 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x090074 lea.l $2ee74.l, a0 */
    r->a[0] = 0x02EE74u;
    /* 0x09007A move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x09007E move.b (a0, d4.w), d4 */
    r->d[4] = (r->d[4] & 0xffffff00u) | (uint8_t)(rd8(m, r->a[0] + (uint32_t)((int16_t)r->d[4])));
    /* 0x090082 subq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x2u);
    /* 0x090084 moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x090086 lea.l $c466c.l, a0 */
    r->a[0] = 0x0C466Cu;
    /* 0x09008C jsr $2edcc.l */
    push_long(m, r, 0x090092u);
    if (Gl_02EDCC(m, r) < 0)
        return -1;
    /* 0x090092 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x090096 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x09009A muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x09009C asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x09009E add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x0900A0 move.w #$12, d6 */
    r->d[6] = set_word(r->d[6], 0x12u);
    /* 0x0900A4 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x0900A6 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x0900A8 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x0900AA move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x0900AE lea.l $2ee74.l, a0 */
    r->a[0] = 0x02EE74u;
    /* 0x0900B4 move.b (a0, d4.w), d4 */
    r->d[4] = (r->d[4] & 0xffffff00u) | (uint8_t)(rd8(m, r->a[0] + (uint32_t)((int16_t)r->d[4])));
    /* 0x0900B8 subq.w #$7, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x7u);
    /* 0x0900BA moveq #$1, d5 */
    r->d[5] = 0x1u;
    /* 0x0900BC lea.l $c466c.l, a0 */
    r->a[0] = 0x0C466Cu;
    /* 0x0900C2 jsr $2ecce.l */
    push_long(m, r, 0x0900C8u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x0900C8 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x0900CC move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x0900D0 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x0900D2 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x0900D4 add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x0900D6 move.w #$d, d6 */
    r->d[6] = set_word(r->d[6], 0xdu);
    /* 0x0900DA muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x0900DC asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x0900DE add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x0900E0 move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x0900E4 lea.l $2ee74.l, a0 */
    r->a[0] = 0x02EE74u;
    /* 0x0900EA move.b (a0, d4.w), d4 */
    r->d[4] = (r->d[4] & 0xffffff00u) | (uint8_t)(rd8(m, r->a[0] + (uint32_t)((int16_t)r->d[4])));
    /* 0x0900EE subq.w #$6, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x6u);
    /* 0x0900F0 moveq #$1, d5 */
    r->d[5] = 0x1u;
    /* 0x0900F2 lea.l $c466c.l, a0 */
    r->a[0] = 0x0C466Cu;
    /* 0x0900F8 jsr $2ecce.l */
    push_long(m, r, 0x0900FEu);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x0900FE movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x090102 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x090106 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x090108 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x09010A add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x09010C move.w #$16, d6 */
    r->d[6] = set_word(r->d[6], 0x16u);
    /* 0x090110 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x090112 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x090114 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x090116 move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x09011A lea.l $2ee74.l, a0 */
    r->a[0] = 0x02EE74u;
    /* 0x090120 move.b (a0, d4.w), d4 */
    r->d[4] = (r->d[4] & 0xffffff00u) | (uint8_t)(rd8(m, r->a[0] + (uint32_t)((int16_t)r->d[4])));
    /* 0x090124 subq.w #$5, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x5u);
    /* 0x090126 moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x090128 lea.l $c466c.l, a0 */
    r->a[0] = 0x0C466Cu;
    /* 0x09012E jsr $2ecce.l */
    push_long(m, r, 0x090134u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x090134 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x090138 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x09013C muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x09013E asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x090140 add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x090142 move.w #$19, d6 */
    r->d[6] = set_word(r->d[6], 0x19u);
    /* 0x090146 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x090148 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x09014A add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x09014C move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x090150 lea.l $2ee74.l, a0 */
    r->a[0] = 0x02EE74u;
    /* 0x090156 move.b (a0, d4.w), d4 */
    r->d[4] = (r->d[4] & 0xffffff00u) | (uint8_t)(rd8(m, r->a[0] + (uint32_t)((int16_t)r->d[4])));
    /* 0x09015A subq.w #$4, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x4u);
    /* 0x09015C moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x09015E lea.l $c466c.l, a0 */
    r->a[0] = 0x0C466Cu;
    /* 0x090164 jsr $2ecce.l */
    push_long(m, r, 0x09016Au);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x09016A movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x09016E move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x090172 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x090174 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x090176 add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x090178 move.w #$1d, d6 */
    r->d[6] = set_word(r->d[6], 0x1du);
    /* 0x09017C muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x09017E asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x090180 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x090182 move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x090186 lea.l $2ee74.l, a0 */
    r->a[0] = 0x02EE74u;
    /* 0x09018C move.b (a0, d4.w), d4 */
    r->d[4] = (r->d[4] & 0xffffff00u) | (uint8_t)(rd8(m, r->a[0] + (uint32_t)((int16_t)r->d[4])));
    /* 0x090190 subq.w #$3, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x3u);
    /* 0x090192 moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x090194 lea.l $c466c.l, a0 */
    r->a[0] = 0x0C466Cu;
    /* 0x09019A jsr $2ecce.l */
    push_long(m, r, 0x0901A0u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x0901A0 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x0901A4 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x0901A8 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x0901AA asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x0901AC add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x0901AE move.w #$20, d6 */
    r->d[6] = set_word(r->d[6], 0x20u);
    /* 0x0901B2 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x0901B4 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x0901B6 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x0901B8 lea.l $2ee74.l, a0 */
    r->a[0] = 0x02EE74u;
    /* 0x0901BE move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x0901C2 move.b (a0, d4.w), d4 */
    r->d[4] = (r->d[4] & 0xffffff00u) | (uint8_t)(rd8(m, r->a[0] + (uint32_t)((int16_t)r->d[4])));
    /* 0x0901C6 subq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x2u);
    /* 0x0901C8 moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x0901CA lea.l $c466c.l, a0 */
    r->a[0] = 0x0C466Cu;
    /* 0x0901D0 jsr $2edcc.l */
    push_long(m, r, 0x0901D6u);
    if (Gl_02EDCC(m, r) < 0)
        return -1;
    /* 0x0901D6 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x0901DA move.w #$1b, d6 */
    r->d[6] = set_word(r->d[6], 0x1bu);
    /* 0x0901DE muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x0901E0 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x0901E2 sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - (uint16_t)r->d[6]);
    /* 0x0901E4 move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x0901E8 lea.l $2ee74.l, a0 */
    r->a[0] = 0x02EE74u;
    /* 0x0901EE move.b (a0, d4.w), d4 */
    r->d[4] = (r->d[4] & 0xffffff00u) | (uint8_t)(rd8(m, r->a[0] + (uint32_t)((int16_t)r->d[4])));
    /* 0x0901F2 subq.w #$8, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x8u);
    /* 0x0901F4 moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x0901F6 lea.l $c463c.l, a0 */
    r->a[0] = 0x0C463Cu;
    /* 0x0901FC jsr $2edcc.l */
    push_long(m, r, 0x090202u);
    if (Gl_02EDCC(m, r) < 0)
        return -1;
    /* 0x090202 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x090206 move.w #$1a, d6 */
    r->d[6] = set_word(r->d[6], 0x1au);
    /* 0x09020A muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x09020C asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x09020E add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x090210 move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x090214 lea.l $2ee74.l, a0 */
    r->a[0] = 0x02EE74u;
    /* 0x09021A move.b (a0, d4.w), d4 */
    r->d[4] = (r->d[4] & 0xffffff00u) | (uint8_t)(rd8(m, r->a[0] + (uint32_t)((int16_t)r->d[4])));
    /* 0x09021E subq.w #$8, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x8u);
    /* 0x090220 moveq #$4, d5 */
    r->d[5] = 0x4u;
    /* 0x090222 lea.l $c463c.l, a0 */
    r->a[0] = 0x0C463Cu;
    /* 0x090228 jsr $2edcc.l */
    push_long(m, r, 0x09022Eu);
    if (Gl_02EDCC(m, r) < 0)
        return -1;
    /* 0x09022E movea.l $178(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x178u);
    /* 0x090232 jmp (a0) */
    return 0;
}

/* ROM 0x0902A4: Queue the additional wings when enabled */
static int rom_0902A4(const f3mem_t *m, f3regs_t *r)
{
    int equal = 0;
    int negative = 0;
    int less = 0;

    /* 0x0902A4 move.l (a7)+, $178(a4) */
    wr32(m, r->a[4] + 0x178u, rd32(m, r->a[7]));
    r->a[7] += 4u;
    /* 0x0902A8 tst.w $232(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x232u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x232u)) < 0;
    less = negative;
    /* 0x0902AC beq.w $90358 */
    if (equal) goto L_090358;
    /* 0x0902B0 lea.l $c4534.l, a0 */
    r->a[0] = 0x0C4534u;
    /* 0x0902B6 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x0902BA move.w #$28, d6 */
    r->d[6] = set_word(r->d[6], 0x28u);
    /* 0x0902BE muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x0902C0 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x0902C2 sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - (uint16_t)r->d[6]);
    /* 0x0902C4 subq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x1u);
    /* 0x0902C6 move.w #$1e, d3 */
    r->d[3] = set_word(r->d[3], 0x1eu);
    /* 0x0902CA jsr $2ead2.l */
    push_long(m, r, 0x0902D0u);
    if (Gl_02EAD2(m, r) < 0)
        return -1;
    /* 0x0902D0 tst.w $1c0(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c0u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c0u)) < 0;
    less = negative;
    /* 0x0902D4 bmi.w $90314 */
    if (negative) goto L_090314;
    /* 0x0902D8 lea.l $c4522.l, a0 */
    r->a[0] = 0x0C4522u;
    /* 0x0902DE movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x0902E2 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x0902E6 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x0902E8 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x0902EA sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - (uint16_t)r->d[6]);
    /* 0x0902EC move.w #$28, d6 */
    r->d[6] = set_word(r->d[6], 0x28u);
    /* 0x0902F0 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x0902F2 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x0902F4 sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - (uint16_t)r->d[6]);
    /* 0x0902F6 subq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x2u);
    /* 0x0902F8 moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x0902FA cmpi.b #$5, $1f2(a4) */
    equal = (uint8_t)(rd8(m, r->a[4] + 0x1f2u) - 0x5u) == 0;
    negative = (int8_t)(rd8(m, r->a[4] + 0x1f2u) - 0x5u) < 0;
    less = (int8_t)(rd8(m, r->a[4] + 0x1f2u)) < (int8_t)(0x5u);
    /* 0x090300 bne.b $90304 */
    if (!equal) goto L_090304;
    /* 0x090302 addq.w #$1, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] + 0x1u);
L_090304:
    /* 0x090304 tst.w $1ce(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1ceu)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1ceu)) < 0;
    less = negative;
    /* 0x090308 ble.b $9030e */
    if (less || equal) goto L_09030E;
    /* 0x09030A (no capture reaches it yet, not counted) move.w #$a0, d3 */
    r->d[3] = set_word(r->d[3], 0xa0u);
L_09030E:
    /* 0x09030E jsr $2ecce.l */
    push_long(m, r, 0x090314u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
L_090314:
    /* 0x090314 tst.w $1c2(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c2u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c2u)) < 0;
    less = negative;
    /* 0x090318 bmi.w $90358 */
    if (negative) goto L_090358;
    /* 0x09031C lea.l $c4522.l, a0 */
    r->a[0] = 0x0C4522u;
    /* 0x090322 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x090326 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x09032A muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x09032C asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x09032E add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x090330 move.w #$28, d6 */
    r->d[6] = set_word(r->d[6], 0x28u);
    /* 0x090334 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x090336 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x090338 sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - (uint16_t)r->d[6]);
    /* 0x09033A subq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x2u);
    /* 0x09033C moveq #$2, d5 */
    r->d[5] = 0x2u;
    /* 0x09033E cmpi.b #$5, $1f4(a4) */
    equal = (uint8_t)(rd8(m, r->a[4] + 0x1f4u) - 0x5u) == 0;
    negative = (int8_t)(rd8(m, r->a[4] + 0x1f4u) - 0x5u) < 0;
    less = (int8_t)(rd8(m, r->a[4] + 0x1f4u)) < (int8_t)(0x5u);
    /* 0x090344 bne.b $90348 */
    if (!equal) goto L_090348;
    /* 0x090346 addq.w #$1, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] + 0x1u);
L_090348:
    /* 0x090348 tst.w $1d0(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d0u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d0u)) < 0;
    less = negative;
    /* 0x09034C ble.b $90352 */
    if (less || equal) goto L_090352;
    /* 0x09034E (no capture reaches it yet, not counted) move.w #$a0, d3 */
    r->d[3] = set_word(r->d[3], 0xa0u);
L_090352:
    /* 0x090352 jsr $2ecce.l */
    push_long(m, r, 0x090358u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
L_090358:
    /* 0x090358 movea.l $178(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x178u);
    /* 0x09035C jmp (a0) */
    return 0;
}
