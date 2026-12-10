/* ROM 0x08E366: Project the boss body, wings, and secondary body */
#include "gl_auto.h"


static int rom_02EB26(const f3mem_t *m, f3regs_t *r);
static int rom_03043A(const f3mem_t *m, f3regs_t *r);
static int rom_0306E6(const f3mem_t *m, f3regs_t *r);
static int rom_08DB34(const f3mem_t *m, f3regs_t *r);
static int rom_08DCF2(const f3mem_t *m, f3regs_t *r);
static int rom_08E6F8(const f3mem_t *m, f3regs_t *r);
static int rom_08E7DC(const f3mem_t *m, f3regs_t *r);
static int rom_08E96E(const f3mem_t *m, f3regs_t *r);
static int rom_08FF4A(const f3mem_t *m, f3regs_t *r);

int Gl_08E366(const f3mem_t *m, f3regs_t *r)
{
    int equal = 0;

    /* 0x08E366 jsr $8db34(pc) */
    push_long(m, r, 0x08E36Au);
    if (rom_08DB34(m, r) < 0)
        return -1;
    /* 0x08E36A lea.l $c41a0.l, a0 */
    r->a[0] = 0x0C41A0u;
    /* 0x08E370 movem.l $8(a4), d0-d2 */
    for (unsigned i = 0; i < 3u; ++i)
        r->d[i] = rd32(m, r->a[4] + 0x8u + 4u * i);
    /* 0x08E376 move.w $234(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x234u));
    /* 0x08E37A move.w d4, -(a7) */
    push_word(m, r, (uint16_t)r->d[4]);
    /* 0x08E37C move.w #$88, d3 */
    r->d[3] = set_word(r->d[3], 0x88u);
    /* 0x08E380 jsr $29f96.l */
    push_long(m, r, 0x08E386u);
    if (Gl_029F96(m, r) < 0)
        return -1;
    /* 0x08E386 move.w d0, $24(a4) */
    wr16(m, r->a[4] + 0x24u, (uint16_t)r->d[0]);
    /* 0x08E38A move.w d1, $26(a4) */
    wr16(m, r->a[4] + 0x26u, (uint16_t)r->d[1]);
    /* 0x08E38E move.w d4, $44(a4) */
    wr16(m, r->a[4] + 0x44u, (uint16_t)r->d[4]);
    /* 0x08E392 move.w $238(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x238u));
    /* 0x08E396 move.w $236(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x236u));
    /* 0x08E39A move.w (a7), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[7]));
    /* 0x08E39C movem.l d0-d5, -(a7) */
    for (int i = 5; i >= 0; --i)
        push_long(m, r, r->d[i]);
    /* 0x08E3A0 jsr $8e6f8(pc) */
    push_long(m, r, 0x08E3A4u);
    if (rom_08E6F8(m, r) < 0)
        return -1;
    /* 0x08E3A4 jsr $8e7dc(pc) */
    push_long(m, r, 0x08E3A8u);
    if (rom_08E7DC(m, r) < 0)
        return -1;
    /* 0x08E3A8 jsr $8ff4a(pc) */
    push_long(m, r, 0x08E3ACu);
    if (rom_08FF4A(m, r) < 0)
        return -1;
    /* 0x08E3AC tst.w $1e2(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1e2u)) == 0;
    /* 0x08E3B0 bne.b $8e3d4 */
    if (!equal) goto L_08E3D4;
    /* 0x08E3B2 lea.l $c42ae.l, a0 */
    r->a[0] = 0x0C42AEu;
    /* 0x08E3B8 movem.l (a7)+, d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    r->a[7] += 24u;
    /* 0x08E3BC moveq #$10, d6 */
    r->d[6] = 0x10u;
    /* 0x08E3BE muls.l d5, d6 */
    r->d[6] = (uint32_t)(int32_t)r->d[6] * (uint32_t)(int32_t)r->d[5];
    /* 0x08E3C2 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E3C4 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08E3C6 subq.l #$1, d2 */
    r->d[2] = r->d[2] - 0x1u;
    /* 0x08E3C8 move.w #$88, d3 */
    r->d[3] = set_word(r->d[3], 0x88u);
    /* 0x08E3CC moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x08E3CE jsr $2ecce.l */
    push_long(m, r, 0x08E3D4u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
L_08E3D4:
    /* 0x08E3D4 lea.l $c41d2.l, a0 */
    r->a[0] = 0x0C41D2u;
    /* 0x08E3DA move.l $60(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x60u);
    /* 0x08E3DE move.l $64(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0x64u);
    /* 0x08E3E2 move.l $10(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x08E3E6 addi.l #$100, d2 */
    r->d[2] = r->d[2] + 0x100u;
    /* 0x08E3EC move.w #$88, d3 */
    r->d[3] = set_word(r->d[3], 0x88u);
    /* 0x08E3F0 move.w (a7), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[7]));
    /* 0x08E3F2 jsr $29f96.l */
    push_long(m, r, 0x08E3F8u);
    if (Gl_029F96(m, r) < 0)
        return -1;
    /* 0x08E3F8 move.w $238(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x238u));
    /* 0x08E3FC move.w $236(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x236u));
    /* 0x08E400 move.w (a7)+, d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[7]));
    r->a[7] += 2u;
    /* 0x08E402 movem.l d0-d5, -(a7) */
    for (int i = 5; i >= 0; --i)
        push_long(m, r, r->d[i]);
    /* 0x08E406 jsr $8e96e(pc) */
    push_long(m, r, 0x08E40Au);
    if (rom_08E96E(m, r) < 0)
        return -1;
    /* 0x08E40A movem.l (a7)+, d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    r->a[7] += 24u;
    /* 0x08E40E jsr $8dcf2(pc) */
    push_long(m, r, 0x08E412u);
    if (rom_08DCF2(m, r) < 0)
        return -1;
    /* 0x08E412 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x02EB26: Queue a projected sprite with the alternate render handler */
static int rom_02EB26(const f3mem_t *m, f3regs_t *r)
{
    int negative = 0;
    int less = 0;
    int equal = 0;

    /* 0x02EB26 move.l d6, -(a7) */
    push_long(m, r, r->d[6]);
    /* 0x02EB28 move.w -$291a(a5), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[5] - 0x291au));
    /* 0x02EB2C cmpi.w #$7f, d6 */
    equal = (uint16_t)((uint16_t)r->d[6] - 0x7fu) == 0;
    negative = (int16_t)((uint16_t)r->d[6] - 0x7fu) < 0;
    less = (int16_t)((uint16_t)r->d[6]) < (int16_t)(0x7fu);
    /* 0x02EB30 bge.b $2eb6a */
    if (!less) goto L_02EB6A;
    /* 0x02EB32 tst.w d2 */
    equal = (uint16_t)((uint16_t)r->d[2]) == 0;
    negative = (int16_t)((uint16_t)r->d[2]) < 0;
    less = negative;
    /* 0x02EB34 beq.b $2eb6a */
    if (equal) goto L_02EB6A;
    /* 0x02EB36 bmi.b $2eb6a */
    if (negative) goto L_02EB6A;
    /* 0x02EB38 addq.w #$1, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] + 0x1u);
    /* 0x02EB3A move.w d6, -$291a(a5) */
    wr16(m, r->a[5] - 0x291au, (uint16_t)r->d[6]);
    /* 0x02EB3E movea.l -$2918(a5), a1 */
    r->a[1] = rd32(m, r->a[5] - 0x2918u);
    /* 0x02EB42 move.w d6, (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[6]);
    r->a[1] += 2u;
    /* 0x02EB44 move.w d2, (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[2]);
    r->a[1] += 2u;
    /* 0x02EB46 move.l a1, -$2918(a5) */
    wr32(m, r->a[5] - 0x2918u, r->a[1]);
    /* 0x02EB4A movea.l -$2914(a5), a1 */
    r->a[1] = rd32(m, r->a[5] - 0x2914u);
    /* 0x02EB4E clr.w (a1)+ */
    wr16(m, r->a[1], 0u);
    r->a[1] += 2u;
    /* 0x02EB50 move.w d4, (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[4]);
    r->a[1] += 2u;
    /* 0x02EB52 move.w d3, (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[3]);
    r->a[1] += 2u;
    /* 0x02EB54 move.w d0, (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[0]);
    r->a[1] += 2u;
    /* 0x02EB56 move.w d1, (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[1]);
    r->a[1] += 2u;
    /* 0x02EB58 move.w d5, (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[5]);
    r->a[1] += 2u;
    /* 0x02EB5A move.l a0, (a1)+ */
    wr32(m, r->a[1], r->a[0]);
    r->a[1] += 4u;
    /* 0x02EB5C move.l #$326e4, (a1)+ */
    wr32(m, r->a[1], 0x326e4u);
    r->a[1] += 4u;
    /* 0x02EB62 move.l a1, -$2914(a5) */
    wr32(m, r->a[5] - 0x2914u, r->a[1]);
    /* 0x02EB66 move.l (a7)+, d6 */
    r->d[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x02EB68 rts */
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

/* 0x03043A (no capture reaches it yet, not counted): Dispatch active collision slot updates */
static int rom_03043A(const f3mem_t *m, f3regs_t *r)
{
    int negative = 0;

    /* 0x03043A (no capture reaches it yet, not counted) tst.b $45ec(a5) */
    negative = (int8_t)(rd8(m, r->a[5] + 0x45ecu)) < 0;
    /* 0x03043E (no capture reaches it yet, not counted) bpl.b $30446 */
    if (!negative) return Gl_030446(m, r);
    /* 0x030440 (no capture reaches it yet, not counted) jmp $30884(pc) */
    return Gl_030884(m, r);
}

/* 0x0306E6 (no capture reaches it yet, not counted): Update detached collision slots and carry through register effects */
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
    int negative = 0;
    int less = 0;
    int equal = 0;

    /* 0x08DB34 tst.w $1b8(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1b8u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1b8u)) < 0;
    less = negative;
    /* 0x08DB38 bmi.b $8db70 */
    if (negative) goto L_08DB70;
    /* 0x08DB3A (no capture reaches it yet, not counted) lea.l $120(a4), a0 */
    r->a[0] = r->a[4] + 0x120u;
    /* 0x08DB3E (no capture reaches it yet, not counted) jsr $307f8.l */
    push_long(m, r, 0x08DB44u);
    if (Gl_0307F8(m, r) < 0)
        return -1;
    equal = (uint16_t)r->d[1] == 0u;
    /* 0x08DB44 (no capture reaches it yet, not counted) beq.b $8db70 */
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
    /* 0x08DC40 (no capture reaches it yet, not counted) lea.l $12c(a4), a0 */
    r->a[0] = r->a[4] + 0x12cu;
    /* 0x08DC44 (no capture reaches it yet, not counted) jsr $307f8.l */
    push_long(m, r, 0x08DC4Au);
    if (Gl_0307F8(m, r) < 0)
        return -1;
    equal = (uint16_t)r->d[1] == 0u;
    /* 0x08DC4A (no capture reaches it yet, not counted) beq.b $8dc76 */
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
    /* 0x08DCBA (no capture reaches it yet, not counted) lea.l $130(a4), a0 */
    r->a[0] = r->a[4] + 0x130u;
    /* 0x08DCBE (no capture reaches it yet, not counted) jsr $307f8.l */
    push_long(m, r, 0x08DCC4u);
    if (Gl_0307F8(m, r) < 0)
        return -1;
    equal = (uint16_t)r->d[1] == 0u;
    /* 0x08DCC4 (no capture reaches it yet, not counted) beq.b $8dcf0 */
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
    int negative = 0;
    int less = 0;
    int equal = 0;

    /* 0x08DCF2 tst.w $1b8(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1b8u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1b8u)) < 0;
    less = negative;
    /* 0x08DCF6 bmi.b $8dd48 */
    if (negative) goto L_08DD48;
    /* 0x08DCF8 (no capture reaches it yet, not counted) lea.l $120(a4), a0 */
    r->a[0] = r->a[4] + 0x120u;
    /* 0x08DCFC (no capture reaches it yet, not counted) move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x08DD00 (no capture reaches it yet, not counted) move.w $26(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u));
    /* 0x08DD04 (no capture reaches it yet, not counted) move.w $236(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x236u));
    /* 0x08DD08 (no capture reaches it yet, not counted) move.w $1ee(a4), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0x1eeu));
    /* 0x08DD0C (no capture reaches it yet, not counted) subi.w #$50, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] - 0x50u);
    /* 0x08DD10 (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08DD12 (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08DD14 (no capture reaches it yet, not counted) add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08DD16 (no capture reaches it yet, not counted) move.w $1b8(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x1b8u));
    /* 0x08DD1A (no capture reaches it yet, not counted) swap d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    /* 0x08DD1C (no capture reaches it yet, not counted) move.w #$3, d2 */
    r->d[2] = set_word(r->d[2], 0x3u);
    /* 0x08DD20 (no capture reaches it yet, not counted) move.w #$3, d3 */
    r->d[3] = set_word(r->d[3], 0x3u);
    /* 0x08DD24 (no capture reaches it yet, not counted) move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x08DD28 (no capture reaches it yet, not counted) move.l $8(a4), d5 */
    r->d[5] = rd32(m, r->a[4] + 0x8u);
    /* 0x08DD2C (no capture reaches it yet, not counted) move.w $1ee(a4), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0x1eeu));
    /* 0x08DD30 (no capture reaches it yet, not counted) ext.l d6 */
    r->d[6] = (uint32_t)(int16_t)r->d[6];
    /* 0x08DD32 (no capture reaches it yet, not counted) lsl.l #$8, d6 */
    r->d[6] = r->d[6] << 0x8u;
    /* 0x08DD34 (no capture reaches it yet, not counted) subi.l #$6400, d6 */
    r->d[6] = r->d[6] - 0x6400u;
    /* 0x08DD3A (no capture reaches it yet, not counted) add.l $c(a4), d6 */
    r->d[6] = r->d[6] + rd32(m, r->a[4] + 0xcu);
    /* 0x08DD3E (no capture reaches it yet, not counted) move.l $10(a4), d7 */
    r->d[7] = rd32(m, r->a[4] + 0x10u);
    /* 0x08DD42 (no capture reaches it yet, not counted) jsr $3043a.l */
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
    /* 0x08DE50 (no capture reaches it yet, not counted) tst.w $1ba(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1bau)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1bau)) < 0;
    less = negative;
    /* 0x08DE54 (no capture reaches it yet, not counted) bmi.b $8de94 */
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
    /* 0x08DE94 (no capture reaches it yet, not counted) lea.l $12c(a4), a0 */
    r->a[0] = r->a[4] + 0x12cu;
    /* 0x08DE98 (no capture reaches it yet, not counted) move.w $19c(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x19cu));
    /* 0x08DE9C (no capture reaches it yet, not counted) move.w $19e(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x19eu));
    /* 0x08DEA0 (no capture reaches it yet, not counted) move.w $236(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x236u));
    /* 0x08DEA4 (no capture reaches it yet, not counted) move.w #$30, d6 */
    r->d[6] = set_word(r->d[6], 0x30u);
    /* 0x08DEA8 (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08DEAA (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08DEAC (no capture reaches it yet, not counted) sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - (uint16_t)r->d[6]);
    /* 0x08DEAE (no capture reaches it yet, not counted) move.w #$8, d6 */
    r->d[6] = set_word(r->d[6], 0x8u);
    /* 0x08DEB2 (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08DEB4 (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08DEB6 (no capture reaches it yet, not counted) sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - (uint16_t)r->d[6]);
    /* 0x08DEB8 (no capture reaches it yet, not counted) movem.l $84(a4), d5-d7 */
    for (unsigned i = 0; i < 3u; ++i)
        r->d[5u + i] = rd32(m, r->a[4] + 0x84u + 4u * i);
    /* 0x08DEBE (no capture reaches it yet, not counted) subi.l #$3c00, d5 */
    r->d[5] = r->d[5] - 0x3c00u;
    /* 0x08DEC4 (no capture reaches it yet, not counted) subi.l #$a00, d6 */
    r->d[6] = r->d[6] - 0xa00u;
    /* 0x08DECA (no capture reaches it yet, not counted) jsr $306e6.l */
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
    /* 0x08DF8C (no capture reaches it yet, not counted) tst.w $1bc(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1bcu)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1bcu)) < 0;
    less = negative;
    /* 0x08DF90 (no capture reaches it yet, not counted) bmi.b $8dfd0 */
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
    /* 0x08DFD0 (no capture reaches it yet, not counted) lea.l $130(a4), a0 */
    r->a[0] = r->a[4] + 0x130u;
    /* 0x08DFD4 (no capture reaches it yet, not counted) move.w $1a0(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x1a0u));
    /* 0x08DFD8 (no capture reaches it yet, not counted) move.w $1a2(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x1a2u));
    /* 0x08DFDC (no capture reaches it yet, not counted) move.w $236(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x236u));
    /* 0x08DFE0 (no capture reaches it yet, not counted) move.w #$30, d6 */
    r->d[6] = set_word(r->d[6], 0x30u);
    /* 0x08DFE4 (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08DFE6 (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08DFE8 (no capture reaches it yet, not counted) add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x08DFEA (no capture reaches it yet, not counted) move.w #$8, d6 */
    r->d[6] = set_word(r->d[6], 0x8u);
    /* 0x08DFEE (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08DFF0 (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08DFF2 (no capture reaches it yet, not counted) sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - (uint16_t)r->d[6]);
    /* 0x08DFF4 (no capture reaches it yet, not counted) movem.l $90(a4), d5-d7 */
    for (unsigned i = 0; i < 3u; ++i)
        r->d[5u + i] = rd32(m, r->a[4] + 0x90u + 4u * i);
    /* 0x08DFFA (no capture reaches it yet, not counted) addi.l #$3c00, d5 */
    r->d[5] = r->d[5] + 0x3c00u;
    /* 0x08E000 (no capture reaches it yet, not counted) subi.l #$a00, d6 */
    r->d[6] = r->d[6] - 0xa00u;
    /* 0x08E006 (no capture reaches it yet, not counted) jsr $306e6.l */
    push_long(m, r, 0x08E00Cu);
    if (rom_0306E6(m, r) < 0)
        return -1;
L_08E00C:
    /* 0x08E00C rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x08E6F8: Queue the left wing and update its flash timers */
static int rom_08E6F8(const f3mem_t *m, f3regs_t *r)
{
    int negative = 0;
    int less = 0;
    int equal = 0;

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
    /* 0x08E70A subq.w #$1, $212(a4) */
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
    /* 0x08E73A moveq #$2, d3 */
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
    /* 0x08E77A moveq #$2, d3 */
    r->d[3] = 0x2u;
    /* 0x08E77C bra.b $8e78e */
    goto L_08E78E;
L_08E77E:
    /* 0x08E77E tst.w $1ce(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1ceu)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1ceu)) < 0;
    less = negative;
    /* 0x08E782 bmi.b $8e78e */
    if (negative) goto L_08E78E;
    /* 0x08E784 subq.w #$1, $1ce(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1ceu) - 0x1u) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1ceu) - 0x1u) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1ceu)) < (int16_t)(0x1u);
    wr16(m, r->a[4] + 0x1ceu, rd16(m, r->a[4] + 0x1ceu) - 0x1u);
    /* 0x08E788 bmi.b $8e78e */
    if (negative) goto L_08E78E;
    /* 0x08E78A move.w #$a0, d3 */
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
    /* 0x08E7A0 move.w #$ffc1, d6 */
    r->d[6] = set_word(r->d[6], 0xffc1u);
    /* 0x08E7A4 lea.l $8b824(pc), a0 */
    r->a[0] = 0x08B824u;
    /* 0x08E7A8 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E7AC muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E7AE asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E7B0 add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x08E7B2 move.w #$fff4, d6 */
    r->d[6] = set_word(r->d[6], 0xfff4u);
    /* 0x08E7B6 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E7B8 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E7BA add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08E7BC subq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x2u);
    /* 0x08E7BE move.w #$a0, d3 */
    r->d[3] = set_word(r->d[3], 0xa0u);
    /* 0x08E7C2 move.w #$ff90, d4 */
    r->d[4] = set_word(r->d[4], 0xff90u);
    /* 0x08E7C6 jsr $2eb26.l */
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
    /* 0x08E7D2 subq.w #$1, $1d2(a4) */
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
    int negative = 0;
    int less = 0;
    int equal = 0;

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
    /* 0x08E7EE subq.w #$1, $214(a4) */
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
    /* 0x08E81E moveq #$2, d3 */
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
    /* 0x08E860 moveq #$2, d3 */
    r->d[3] = 0x2u;
    /* 0x08E862 bra.b $8e874 */
    goto L_08E874;
L_08E864:
    /* 0x08E864 tst.w $1d0(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d0u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d0u)) < 0;
    less = negative;
    /* 0x08E868 bmi.b $8e874 */
    if (negative) goto L_08E874;
    /* 0x08E86A subq.w #$1, $1d0(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d0u) - 0x1u) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d0u) - 0x1u) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1d0u)) < (int16_t)(0x1u);
    wr16(m, r->a[4] + 0x1d0u, rd16(m, r->a[4] + 0x1d0u) - 0x1u);
    /* 0x08E86E bmi.b $8e874 */
    if (negative) goto L_08E874;
    /* 0x08E870 move.w #$a0, d3 */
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
    /* 0x08E886 lea.l $8b824(pc), a0 */
    r->a[0] = 0x08B824u;
    /* 0x08E88A movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E88E move.w #$3e, d6 */
    r->d[6] = set_word(r->d[6], 0x3eu);
    /* 0x08E892 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E894 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E896 add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x08E898 move.w #$fff4, d6 */
    r->d[6] = set_word(r->d[6], 0xfff4u);
    /* 0x08E89C muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E89E asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E8A0 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08E8A2 subq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x2u);
    /* 0x08E8A4 move.w #$a0, d3 */
    r->d[3] = set_word(r->d[3], 0xa0u);
    /* 0x08E8A8 move.w #$ff90, d4 */
    r->d[4] = set_word(r->d[4], 0xff90u);
    /* 0x08E8AC jsr $2eb26.l */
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
    /* 0x08E8B8 subq.w #$1, $1d4(a4) */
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
