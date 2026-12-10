/* ROM 0x08E414: Project the flashing boss and update component hits */
#include "gl_auto.h"


static int rom_025676(const f3mem_t *m, f3regs_t *r);
static int rom_02EB26(const f3mem_t *m, f3regs_t *r);
static int rom_03043A(const f3mem_t *m, f3regs_t *r);
static int rom_0306E6(const f3mem_t *m, f3regs_t *r);
static int rom_03A606(const f3mem_t *m, f3regs_t *r);
static int rom_08DB34(const f3mem_t *m, f3regs_t *r);
static int rom_08DCF2(const f3mem_t *m, f3regs_t *r);
static int rom_08E6F8(const f3mem_t *m, f3regs_t *r);
static int rom_08E7DC(const f3mem_t *m, f3regs_t *r);
static int rom_08E96E(const f3mem_t *m, f3regs_t *r);
static int rom_08E9D0(const f3mem_t *m, f3regs_t *r);
static int rom_08F336(const f3mem_t *m, f3regs_t *r);
static int rom_0B562A(const f3mem_t *m, f3regs_t *r);

int Gl_08E414(const f3mem_t *m, f3regs_t *r)
{
    int negative = 0;
    int equal = 0;

    /* 0x08E414 jsr $8db34(pc) */
    push_long(m, r, 0x08E418u);
    if (rom_08DB34(m, r) < 0)
        return -1;
    /* 0x08E418 move.w #$88, d3 */
    r->d[3] = set_word(r->d[3], 0x88u);
    /* 0x08E41C tst.w $3a(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x3au)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x3au)) < 0;
    /* 0x08E420 bmi.b $8e42a */
    if (negative) goto L_08E42A;
    /* 0x08E422 subq.w #$1, $3a(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x3au) - 0x1u) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x3au) - 0x1u) < 0;
    wr16(m, r->a[4] + 0x3au, rd16(m, r->a[4] + 0x3au) - 0x1u);
    /* 0x08E426 bmi.b $8e42a */
    if (negative) goto L_08E42A;
    /* 0x08E428 moveq #$2, d3 */
    r->d[3] = 0x2u;
L_08E42A:
    /* 0x08E42A lea.l $c41e0.l, a0 */
    r->a[0] = 0x0C41E0u;
    /* 0x08E430 movem.l $8(a4), d0-d2 */
    for (unsigned i = 0; i < 3u; ++i)
        r->d[i] = rd32(m, r->a[4] + 0x8u + 4u * i);
    /* 0x08E436 move.w $234(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x234u));
    /* 0x08E43A move.w d4, -(a7) */
    push_word(m, r, (uint16_t)r->d[4]);
    /* 0x08E43C jsr $29f96.l */
    push_long(m, r, 0x08E442u);
    if (Gl_029F96(m, r) < 0)
        return -1;
    /* 0x08E442 move.w d0, $24(a4) */
    wr16(m, r->a[4] + 0x24u, (uint16_t)r->d[0]);
    /* 0x08E446 move.w d1, $26(a4) */
    wr16(m, r->a[4] + 0x26u, (uint16_t)r->d[1]);
    /* 0x08E44A move.w d4, $44(a4) */
    wr16(m, r->a[4] + 0x44u, (uint16_t)r->d[4]);
    /* 0x08E44E move.w $238(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x238u));
    /* 0x08E452 move.w $236(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x236u));
    /* 0x08E456 move.w (a7), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[7]));
    /* 0x08E458 movem.l d0-d5, -(a7) */
    for (int i = 5; i >= 0; --i)
        push_long(m, r, r->d[i]);
    /* 0x08E45C tst.w $1e2(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1e2u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1e2u)) < 0;
    /* 0x08E460 bne.b $8e47c */
    if (!equal) goto L_08E47C;
    /* 0x08E462 lea.l $c42ae.l, a0 */
    r->a[0] = 0x0C42AEu;
    /* 0x08E468 moveq #$10, d6 */
    r->d[6] = 0x10u;
    /* 0x08E46A muls.l d5, d6 */
    r->d[6] = (uint32_t)(int32_t)r->d[6] * (uint32_t)(int32_t)r->d[5];
    /* 0x08E46E asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E470 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08E472 subq.l #$1, d2 */
    r->d[2] = r->d[2] - 0x1u;
    /* 0x08E474 moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x08E476 jsr $2ecce.l */
    push_long(m, r, 0x08E47Cu);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
L_08E47C:
    /* 0x08E47C jsr $8e6f8(pc) */
    push_long(m, r, 0x08E480u);
    if (rom_08E6F8(m, r) < 0)
        return -1;
    /* 0x08E480 jsr $8e7dc(pc) */
    push_long(m, r, 0x08E484u);
    if (rom_08E7DC(m, r) < 0)
        return -1;
    /* 0x08E484 jsr $8e9d0(pc) */
    push_long(m, r, 0x08E488u);
    if (rom_08E9D0(m, r) < 0)
        return -1;
    /* 0x08E488 jsr $8f336(pc) */
    push_long(m, r, 0x08E48Cu);
    if (rom_08F336(m, r) < 0)
        return -1;
    /* 0x08E48C movem.l (a7)+, d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    r->a[7] += 24u;
    /* 0x08E490 tst.w $23c(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x23cu)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x23cu)) < 0;
    /* 0x08E494 bne.b $8e4cc */
    if (!equal) goto L_08E4CC;
    /* 0x08E496 lea.l $c41d2.l, a0 */
    r->a[0] = 0x0C41D2u;
    /* 0x08E49C move.l $60(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x60u);
    /* 0x08E4A0 move.l $64(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0x64u);
    /* 0x08E4A4 move.l $10(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x08E4A8 move.w #$88, d3 */
    r->d[3] = set_word(r->d[3], 0x88u);
    /* 0x08E4AC move.w (a7), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[7]));
    /* 0x08E4AE jsr $29f96.l */
    push_long(m, r, 0x08E4B4u);
    if (Gl_029F96(m, r) < 0)
        return -1;
    /* 0x08E4B4 move.w $238(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x238u));
    /* 0x08E4B8 move.w $236(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x236u));
    /* 0x08E4BC move.w (a7)+, d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[7]));
    r->a[7] += 2u;
    /* 0x08E4BE movem.l d0-d5, -(a7) */
    for (int i = 5; i >= 0; --i)
        push_long(m, r, r->d[i]);
    /* 0x08E4C2 jsr $8e96e(pc) */
    push_long(m, r, 0x08E4C6u);
    if (rom_08E96E(m, r) < 0)
        return -1;
    /* 0x08E4C6 movem.l (a7)+, d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    r->a[7] += 24u;
    /* 0x08E4CA bra.b $8e4ce */
    goto L_08E4CE;
L_08E4CC:
    /* 0x08E4CC addq.w #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
L_08E4CE:
    /* 0x08E4CE jsr $8dcf2(pc) */
    push_long(m, r, 0x08E4D2u);
    if (rom_08DCF2(m, r) < 0)
        return -1;
    /* 0x08E4D2 rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x025676 (no capture reaches it yet, not counted): Test a rectangle against shots and player hitboxes */
static int rom_025676(const f3mem_t *m, f3regs_t *r)
{
    /* 0x025676 (no capture reaches it yet, not counted) jsr $256aa(pc) */
    push_long(m, r, 0x02567Au);
    if (Gl_0256AA(m, r) < 0)
        return -1;
    /* 0x02567A (no capture reaches it yet, not counted) bra.w $25930 */
    return Gl_025930(m, r);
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
    /* 0x08E774 (no capture reaches it yet, not counted) tst.w $1d2(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d2u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d2u)) < 0;
    less = negative;
    /* 0x08E778 (no capture reaches it yet, not counted) ble.b $8e78e */
    if (less || equal) goto L_08E78E;
    /* 0x08E77A (no capture reaches it yet, not counted) moveq #$2, d3 */
    r->d[3] = 0x2u;
    /* 0x08E77C (no capture reaches it yet, not counted) bra.b $8e78e */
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
    /* 0x08E85A (no capture reaches it yet, not counted) tst.w $1d4(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d4u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d4u)) < 0;
    less = negative;
    /* 0x08E85E (no capture reaches it yet, not counted) ble.b $8e874 */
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

/* ROM 0x08E9D0: Test boss components against shots and update their visual effects */
static int rom_08E9D0(const f3mem_t *m, f3regs_t *r)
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
    /* 0x08E9E0 (no capture reaches it yet, not counted) tst.w $1c4(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c4u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c4u)) < 0;
    less = negative;
    /* 0x08E9E4 (no capture reaches it yet, not counted) bmi.w $8ea96 */
    if (negative) goto L_08EA96;
    /* 0x08E9E8 (no capture reaches it yet, not counted) move.l $8(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x8u);
    /* 0x08E9EC (no capture reaches it yet, not counted) move.l $c(a4), d4 */
    r->d[4] = rd32(m, r->a[4] + 0xcu);
    /* 0x08E9F0 (no capture reaches it yet, not counted) add.l $78(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x78u);
    /* 0x08E9F4 (no capture reaches it yet, not counted) addi.l #$fffffb00, d2 */
    r->d[2] = r->d[2] + 0xfffffb00u;
    /* 0x08E9FA (no capture reaches it yet, not counted) add.l $7c(a4), d4 */
    r->d[4] = r->d[4] + rd32(m, r->a[4] + 0x7cu);
    /* 0x08E9FE (no capture reaches it yet, not counted) move.l d2, d3 */
    r->d[3] = r->d[2];
    /* 0x08EA00 (no capture reaches it yet, not counted) move.l d4, d5 */
    r->d[5] = r->d[4];
    /* 0x08EA02 (no capture reaches it yet, not counted) addi.l #$1900, d3 */
    r->d[3] = r->d[3] + 0x1900u;
    /* 0x08EA08 (no capture reaches it yet, not counted) subi.l #$1900, d4 */
    r->d[4] = r->d[4] - 0x1900u;
    /* 0x08EA0E (no capture reaches it yet, not counted) addi.l #$1f00, d5 */
    r->d[5] = r->d[5] + 0x1f00u;
    /* 0x08EA14 (no capture reaches it yet, not counted) jsr $25676.l */
    push_long(m, r, 0x08EA1Au);
    if (rom_025676(m, r) < 0)
        return -1;
    /* 0x08EA1A (no capture reaches it yet, not counted) move.w d1, d0 */
    equal = (uint16_t)((uint16_t)r->d[1]) == 0;
    negative = (int16_t)((uint16_t)r->d[1]) < 0;
    less = negative;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    /* 0x08EA1C (no capture reaches it yet, not counted) beq.b $8ea3c */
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
    /* 0x08EA3C (no capture reaches it yet, not counted) move.l $8(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x8u);
    /* 0x08EA40 (no capture reaches it yet, not counted) move.l $c(a4), d4 */
    r->d[4] = rd32(m, r->a[4] + 0xcu);
    /* 0x08EA44 (no capture reaches it yet, not counted) add.l $78(a4), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x78u);
    /* 0x08EA48 (no capture reaches it yet, not counted) addi.l #$fffffb00, d2 */
    r->d[2] = r->d[2] + 0xfffffb00u;
    /* 0x08EA4E (no capture reaches it yet, not counted) add.l $7c(a4), d4 */
    r->d[4] = r->d[4] + rd32(m, r->a[4] + 0x7cu);
    /* 0x08EA52 (no capture reaches it yet, not counted) move.l d2, d3 */
    r->d[3] = r->d[2];
    /* 0x08EA54 (no capture reaches it yet, not counted) move.l d4, d5 */
    r->d[5] = r->d[4];
    /* 0x08EA56 (no capture reaches it yet, not counted) subi.l #$1900, d2 */
    r->d[2] = r->d[2] - 0x1900u;
    /* 0x08EA5C (no capture reaches it yet, not counted) subi.l #$100, d3 */
    r->d[3] = r->d[3] - 0x100u;
    /* 0x08EA62 (no capture reaches it yet, not counted) subi.l #$b00, d4 */
    r->d[4] = r->d[4] - 0xb00u;
    /* 0x08EA68 (no capture reaches it yet, not counted) addi.l #$1900, d5 */
    r->d[5] = r->d[5] + 0x1900u;
    /* 0x08EA6E (no capture reaches it yet, not counted) jsr $25676.l */
    push_long(m, r, 0x08EA74u);
    if (rom_025676(m, r) < 0)
        return -1;
    /* 0x08EA74 (no capture reaches it yet, not counted) move.w d1, d0 */
    equal = (uint16_t)((uint16_t)r->d[1]) == 0;
    negative = (int16_t)((uint16_t)r->d[1]) < 0;
    less = negative;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    /* 0x08EA76 (no capture reaches it yet, not counted) beq.b $8ea96 */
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
    /* 0x08EA96 (no capture reaches it yet, not counted) tst.w $1c6(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c6u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c6u)) < 0;
    less = negative;
    /* 0x08EA9A (no capture reaches it yet, not counted) bmi.w $8eb4c */
    if (negative) goto L_08EB4C;
    /* 0x08EA9E (no capture reaches it yet, not counted) move.l $8(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x8u);
    /* 0x08EAA2 (no capture reaches it yet, not counted) move.l $c(a4), d4 */
    r->d[4] = rd32(m, r->a[4] + 0xcu);
    /* 0x08EAA6 (no capture reaches it yet, not counted) sub.l $78(a4), d2 */
    r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x78u);
    /* 0x08EAAA (no capture reaches it yet, not counted) subi.l #$fffffb00, d2 */
    r->d[2] = r->d[2] - 0xfffffb00u;
    /* 0x08EAB0 (no capture reaches it yet, not counted) add.l $7c(a4), d4 */
    r->d[4] = r->d[4] + rd32(m, r->a[4] + 0x7cu);
    /* 0x08EAB4 (no capture reaches it yet, not counted) move.l d2, d3 */
    r->d[3] = r->d[2];
    /* 0x08EAB6 (no capture reaches it yet, not counted) move.l d4, d5 */
    r->d[5] = r->d[4];
    /* 0x08EAB8 (no capture reaches it yet, not counted) subi.l #$1900, d2 */
    r->d[2] = r->d[2] - 0x1900u;
    /* 0x08EABE (no capture reaches it yet, not counted) subi.l #$1900, d4 */
    r->d[4] = r->d[4] - 0x1900u;
    /* 0x08EAC4 (no capture reaches it yet, not counted) addi.l #$1f00, d5 */
    r->d[5] = r->d[5] + 0x1f00u;
    /* 0x08EACA (no capture reaches it yet, not counted) jsr $25676.l */
    push_long(m, r, 0x08EAD0u);
    if (rom_025676(m, r) < 0)
        return -1;
    /* 0x08EAD0 (no capture reaches it yet, not counted) move.w d1, d0 */
    equal = (uint16_t)((uint16_t)r->d[1]) == 0;
    negative = (int16_t)((uint16_t)r->d[1]) < 0;
    less = negative;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    /* 0x08EAD2 (no capture reaches it yet, not counted) beq.b $8eaf2 */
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
    /* 0x08EAF2 (no capture reaches it yet, not counted) move.l $8(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x8u);
    /* 0x08EAF6 (no capture reaches it yet, not counted) move.l $c(a4), d4 */
    r->d[4] = rd32(m, r->a[4] + 0xcu);
    /* 0x08EAFA (no capture reaches it yet, not counted) sub.l $78(a4), d2 */
    r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x78u);
    /* 0x08EAFE (no capture reaches it yet, not counted) subi.l #$fffffb00, d2 */
    r->d[2] = r->d[2] - 0xfffffb00u;
    /* 0x08EB04 (no capture reaches it yet, not counted) add.l $7c(a4), d4 */
    r->d[4] = r->d[4] + rd32(m, r->a[4] + 0x7cu);
    /* 0x08EB08 (no capture reaches it yet, not counted) move.l d2, d3 */
    r->d[3] = r->d[2];
    /* 0x08EB0A (no capture reaches it yet, not counted) move.l d4, d5 */
    r->d[5] = r->d[4];
    /* 0x08EB0C (no capture reaches it yet, not counted) addi.l #$100, d2 */
    r->d[2] = r->d[2] + 0x100u;
    /* 0x08EB12 (no capture reaches it yet, not counted) addi.l #$1900, d3 */
    r->d[3] = r->d[3] + 0x1900u;
    /* 0x08EB18 (no capture reaches it yet, not counted) subi.l #$b00, d4 */
    r->d[4] = r->d[4] - 0xb00u;
    /* 0x08EB1E (no capture reaches it yet, not counted) addi.l #$1900, d5 */
    r->d[5] = r->d[5] + 0x1900u;
    /* 0x08EB24 (no capture reaches it yet, not counted) jsr $25676.l */
    push_long(m, r, 0x08EB2Au);
    if (rom_025676(m, r) < 0)
        return -1;
    /* 0x08EB2A (no capture reaches it yet, not counted) move.w d1, d0 */
    equal = (uint16_t)((uint16_t)r->d[1]) == 0;
    negative = (int16_t)((uint16_t)r->d[1]) < 0;
    less = negative;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    /* 0x08EB2C (no capture reaches it yet, not counted) beq.b $8eb4c */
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
    /* 0x08F258 (no capture reaches it yet, not counted) moveq #$0, d2 */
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
    /* 0x08F264 (no capture reaches it yet, not counted) move.w #$8c, d3 */
    r->d[3] = set_word(r->d[3], 0x8cu);
L_08F268:
    /* 0x08F268 tst.w $1d6(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d6u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d6u)) < 0;
    less = negative;
    /* 0x08F26C bmi.b $8f278 */
    if (negative) goto L_08F278;
    /* 0x08F26E (no capture reaches it yet, not counted) subq.w #$1, $1d6(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d6u) - 0x1u) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d6u) - 0x1u) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1d6u)) < (int16_t)(0x1u);
    wr16(m, r->a[4] + 0x1d6u, rd16(m, r->a[4] + 0x1d6u) - 0x1u);
    /* 0x08F272 (no capture reaches it yet, not counted) bmi.b $8f278 */
    if (negative) goto L_08F278;
    /* 0x08F274 (no capture reaches it yet, not counted) move.w #$2, d3 */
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
    /* 0x08F288 tst.w $210(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x210u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x210u)) < 0;
    less = negative;
    /* 0x08F28C bmi.b $8f2e8 */
    if (negative) goto L_08F2E8;
    /* 0x08F28E subq.w #$1, $210(a4) */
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
    /* 0x08F2BC (no capture reaches it yet, not counted) moveq #$0, d2 */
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
    /* 0x08F2C8 (no capture reaches it yet, not counted) move.w #$8c, d3 */
    r->d[3] = set_word(r->d[3], 0x8cu);
L_08F2CC:
    /* 0x08F2CC tst.w $1d8(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d8u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d8u)) < 0;
    less = negative;
    /* 0x08F2D0 bmi.b $8f2dc */
    if (negative) goto L_08F2DC;
    /* 0x08F2D2 (no capture reaches it yet, not counted) subq.w #$1, $1d8(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1d8u) - 0x1u) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1d8u) - 0x1u) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1d8u)) < (int16_t)(0x1u);
    wr16(m, r->a[4] + 0x1d8u, rd16(m, r->a[4] + 0x1d8u) - 0x1u);
    /* 0x08F2D6 (no capture reaches it yet, not counted) bmi.b $8f2dc */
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

/* ROM 0x08F336: Process hits and flashes on detached boss components */
static int rom_08F336(const f3mem_t *m, f3regs_t *r)
{
    int negative = 0;
    int less = 0;
    int equal = 0;

    /* 0x08F336 move.l (a7)+, $178(a4) */
    wr32(m, r->a[4] + 0x178u, rd32(m, r->a[7]));
    r->a[7] += 4u;
    /* 0x08F33A cmpi.w #$3, $180(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x180u) - 0x3u) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x180u) - 0x3u) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x180u)) < (int16_t)(0x3u);
    /* 0x08F340 bne.w $8f3b8 */
    if (!equal) goto L_08F3B8;
    /* 0x08F344 (no capture reaches it yet, not counted) tst.w $1c8(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c8u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c8u)) < 0;
    less = negative;
    /* 0x08F348 (no capture reaches it yet, not counted) bmi.b $8f37e */
    if (negative) goto L_08F37E;
    /* 0x08F34A (no capture reaches it yet, not counted) tst.w $216(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x216u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x216u)) < 0;
    less = negative;
    /* 0x08F34E (no capture reaches it yet, not counted) beq.w $8f6a0 */
    if (equal) goto L_08F6A0;
    /* 0x08F352 (no capture reaches it yet, not counted) lea.l $134(a4), a0 */
    r->a[0] = r->a[4] + 0x134u;
    /* 0x08F356 (no capture reaches it yet, not counted) jsr $307f8.l */
    push_long(m, r, 0x08F35Cu);
    if (Gl_0307F8(m, r) < 0)
        return -1;
    /* 0x08F35C (no capture reaches it yet, not counted) move.w d1, d0 */
    equal = (uint16_t)((uint16_t)r->d[1]) == 0;
    negative = (int16_t)((uint16_t)r->d[1]) < 0;
    less = negative;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    /* 0x08F35E (no capture reaches it yet, not counted) beq.b $8f37e */
    if (equal) goto L_08F37E;
    /* 0x08F360 (no capture reaches it yet, not counted) andi.w #$3fff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] & 0x3fffu);
    /* 0x08F364 (no capture reaches it yet, not counted) sub.w d0, $1c8(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c8u) - (uint16_t)r->d[0]) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c8u) - (uint16_t)r->d[0]) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1c8u)) < (int16_t)((uint16_t)r->d[0]);
    wr16(m, r->a[4] + 0x1c8u, rd16(m, r->a[4] + 0x1c8u) - (uint16_t)r->d[0]);
    /* 0x08F368 (no capture reaches it yet, not counted) bmi.w $8f6a0 */
    if (negative) goto L_08F6A0;
    /* 0x08F36C (no capture reaches it yet, not counted) tst.w $3a(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x3au)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x3au)) < 0;
    less = negative;
    /* 0x08F370 (no capture reaches it yet, not counted) bpl.b $8f37e */
    if (!negative) goto L_08F37E;
    /* 0x08F372 (no capture reaches it yet, not counted) tst.w $1da(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1dau)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1dau)) < 0;
    less = negative;
    /* 0x08F376 (no capture reaches it yet, not counted) bpl.b $8f37e */
    if (!negative) goto L_08F37E;
    /* 0x08F378 (no capture reaches it yet, not counted) move.w #$1, $1da(a4) */
    wr16(m, r->a[4] + 0x1dau, 0x1u);
L_08F37E:
    /* 0x08F37E (no capture reaches it yet, not counted) tst.w $1ca(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1cau)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1cau)) < 0;
    less = negative;
    /* 0x08F382 (no capture reaches it yet, not counted) bmi.b $8f3b8 */
    if (negative) goto L_08F3B8;
    /* 0x08F384 (no capture reaches it yet, not counted) tst.w $216(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x216u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x216u)) < 0;
    less = negative;
    /* 0x08F388 (no capture reaches it yet, not counted) beq.w $8f6e6 */
    if (equal) goto L_08F6E6;
    /* 0x08F38C (no capture reaches it yet, not counted) lea.l $138(a4), a0 */
    r->a[0] = r->a[4] + 0x138u;
    /* 0x08F390 (no capture reaches it yet, not counted) jsr $307f8.l */
    push_long(m, r, 0x08F396u);
    if (Gl_0307F8(m, r) < 0)
        return -1;
    /* 0x08F396 (no capture reaches it yet, not counted) move.w d1, d0 */
    equal = (uint16_t)((uint16_t)r->d[1]) == 0;
    negative = (int16_t)((uint16_t)r->d[1]) < 0;
    less = negative;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    /* 0x08F398 (no capture reaches it yet, not counted) beq.b $8f3b8 */
    if (equal) goto L_08F3B8;
    /* 0x08F39A (no capture reaches it yet, not counted) andi.w #$3fff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] & 0x3fffu);
    /* 0x08F39E (no capture reaches it yet, not counted) sub.w d0, $1ca(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1cau) - (uint16_t)r->d[0]) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1cau) - (uint16_t)r->d[0]) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1cau)) < (int16_t)((uint16_t)r->d[0]);
    wr16(m, r->a[4] + 0x1cau, rd16(m, r->a[4] + 0x1cau) - (uint16_t)r->d[0]);
    /* 0x08F3A2 (no capture reaches it yet, not counted) bmi.w $8f6e6 */
    if (negative) goto L_08F6E6;
    /* 0x08F3A6 (no capture reaches it yet, not counted) tst.w $3a(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x3au)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x3au)) < 0;
    less = negative;
    /* 0x08F3AA (no capture reaches it yet, not counted) bpl.b $8f3b8 */
    if (!negative) goto L_08F3B8;
    /* 0x08F3AC (no capture reaches it yet, not counted) tst.w $1dc(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1dcu)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1dcu)) < 0;
    less = negative;
    /* 0x08F3B0 (no capture reaches it yet, not counted) bpl.b $8f3b8 */
    if (!negative) goto L_08F3B8;
    /* 0x08F3B2 (no capture reaches it yet, not counted) move.w #$1, $1dc(a4) */
    wr16(m, r->a[4] + 0x1dcu, 0x1u);
L_08F3B8:
    /* 0x08F3B8 tst.w $216(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x216u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x216u)) < 0;
    less = negative;
    /* 0x08F3BC bpl.b $8f412 */
    if (!negative) goto L_08F412;
    /* 0x08F3BE (no capture reaches it yet, not counted) tst.w $1c8(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c8u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c8u)) < 0;
    less = negative;
    /* 0x08F3C2 (no capture reaches it yet, not counted) bpl.b $8f3d0 */
    if (!negative) goto L_08F3D0;
    /* 0x08F3C4 (no capture reaches it yet, not counted) tst.w $20a(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x20au)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x20au)) < 0;
    less = negative;
    /* 0x08F3C8 (no capture reaches it yet, not counted) bmi.w $8f46a */
    if (negative) goto L_08F46A;
    /* 0x08F3CC (no capture reaches it yet, not counted) subq.w #$1, $20a(a4) */
    wr16(m, r->a[4] + 0x20au, rd16(m, r->a[4] + 0x20au) - 0x1u);
L_08F3D0:
    /* 0x08F3D0 (no capture reaches it yet, not counted) move.w $180(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x180u));
    /* 0x08F3D4 (no capture reaches it yet, not counted) movea.l $376(a16, d0.w * 4), a0 */
    r->a[0] = rd32(m, 0x08F74Cu + (uint32_t)((int16_t)r->d[0]) * 4u);
    /* 0x08F3DA (no capture reaches it yet, not counted) movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08F3DE (no capture reaches it yet, not counted) move.w #$20, d6 */
    r->d[6] = set_word(r->d[6], 0x20u);
    /* 0x08F3E2 (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08F3E4 (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08F3E6 (no capture reaches it yet, not counted) sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - (uint16_t)r->d[6]);
    /* 0x08F3E8 (no capture reaches it yet, not counted) move.w #$28, d6 */
    r->d[6] = set_word(r->d[6], 0x28u);
    /* 0x08F3EC (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08F3EE (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08F3F0 (no capture reaches it yet, not counted) add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08F3F2 (no capture reaches it yet, not counted) addq.w #$3, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] + 0x3u);
    /* 0x08F3F4 (no capture reaches it yet, not counted) cmpi.w #$2, d3 */
    equal = (uint16_t)((uint16_t)r->d[3] - 0x2u) == 0;
    negative = (int16_t)((uint16_t)r->d[3] - 0x2u) < 0;
    less = (int16_t)((uint16_t)r->d[3]) < (int16_t)(0x2u);
    /* 0x08F3F8 (no capture reaches it yet, not counted) beq.b $8f40a */
    if (equal) goto L_08F40A;
    /* 0x08F3FA (no capture reaches it yet, not counted) tst.w $1da(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1dau)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1dau)) < 0;
    less = negative;
    /* 0x08F3FE (no capture reaches it yet, not counted) bmi.b $8f40a */
    if (negative) goto L_08F40A;
    /* 0x08F400 (no capture reaches it yet, not counted) subq.w #$1, $1da(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1dau) - 0x1u) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1dau) - 0x1u) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1dau)) < (int16_t)(0x1u);
    wr16(m, r->a[4] + 0x1dau, rd16(m, r->a[4] + 0x1dau) - 0x1u);
    /* 0x08F404 (no capture reaches it yet, not counted) bmi.b $8f40a */
    if (negative) goto L_08F40A;
    /* 0x08F406 (no capture reaches it yet, not counted) move.w #$2, d3 */
    r->d[3] = set_word(r->d[3], 0x2u);
L_08F40A:
    /* 0x08F40A (no capture reaches it yet, not counted) jsr $2ebd0.l */
    push_long(m, r, 0x08F410u);
    if (Gl_02EBD0(m, r) < 0)
        return -1;
    /* 0x08F410 (no capture reaches it yet, not counted) bra.b $8f46a */
    goto L_08F46A;
L_08F412:
    /* 0x08F412 tst.w $1c8(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c8u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c8u)) < 0;
    less = negative;
    /* 0x08F416 bpl.b $8f422 */
    if (!negative) goto L_08F422;
    /* 0x08F418 tst.w $20a(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x20au)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x20au)) < 0;
    less = negative;
    /* 0x08F41C bmi.b $8f46a */
    if (negative) goto L_08F46A;
    /* 0x08F41E subq.w #$1, $20a(a4) */
    wr16(m, r->a[4] + 0x20au, rd16(m, r->a[4] + 0x20au) - 0x1u);
L_08F422:
    /* 0x08F422 move.w $180(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x180u));
    /* 0x08F426 movea.l $324(a16, d0.w * 4), a0 */
    r->a[0] = rd32(m, 0x08F74Cu + (uint32_t)((int16_t)r->d[0]) * 4u);
    /* 0x08F42C movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08F430 move.w $1a4(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x1a4u));
    /* 0x08F434 move.w $1a6(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x1a6u));
    /* 0x08F438 move.w #$20, d6 */
    r->d[6] = set_word(r->d[6], 0x20u);
    /* 0x08F43C muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08F43E asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08F440 sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - (uint16_t)r->d[6]);
    /* 0x08F442 move.w #$28, d6 */
    r->d[6] = set_word(r->d[6], 0x28u);
    /* 0x08F446 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08F448 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08F44A add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08F44C addq.w #$3, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] + 0x3u);
    /* 0x08F44E cmpi.w #$2, d3 */
    equal = (uint16_t)((uint16_t)r->d[3] - 0x2u) == 0;
    negative = (int16_t)((uint16_t)r->d[3] - 0x2u) < 0;
    less = (int16_t)((uint16_t)r->d[3]) < (int16_t)(0x2u);
    /* 0x08F452 beq.b $8f464 */
    if (equal) goto L_08F464;
    /* 0x08F454 tst.w $1da(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1dau)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1dau)) < 0;
    less = negative;
    /* 0x08F458 bmi.b $8f464 */
    if (negative) goto L_08F464;
    /* 0x08F45A subq.w #$1, $1da(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1dau) - 0x1u) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1dau) - 0x1u) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1dau)) < (int16_t)(0x1u);
    wr16(m, r->a[4] + 0x1dau, rd16(m, r->a[4] + 0x1dau) - 0x1u);
    /* 0x08F45E bmi.b $8f464 */
    if (negative) goto L_08F464;
    /* 0x08F460 (no capture reaches it yet, not counted) move.w #$2, d3 */
    r->d[3] = set_word(r->d[3], 0x2u);
L_08F464:
    /* 0x08F464 jsr $2ebd0.l */
    push_long(m, r, 0x08F46Au);
    if (Gl_02EBD0(m, r) < 0)
        return -1;
L_08F46A:
    /* 0x08F46A tst.w $216(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x216u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x216u)) < 0;
    less = negative;
    /* 0x08F46E bpl.b $8f4c4 */
    if (!negative) goto L_08F4C4;
    /* 0x08F470 (no capture reaches it yet, not counted) tst.w $1ca(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1cau)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1cau)) < 0;
    less = negative;
    /* 0x08F474 (no capture reaches it yet, not counted) bpl.b $8f482 */
    if (!negative) goto L_08F482;
    /* 0x08F476 (no capture reaches it yet, not counted) tst.w $20c(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x20cu)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x20cu)) < 0;
    less = negative;
    /* 0x08F47A (no capture reaches it yet, not counted) bmi.w $8f51c */
    if (negative) goto L_08F51C;
    /* 0x08F47E (no capture reaches it yet, not counted) subq.w #$1, $20c(a4) */
    wr16(m, r->a[4] + 0x20cu, rd16(m, r->a[4] + 0x20cu) - 0x1u);
L_08F482:
    /* 0x08F482 (no capture reaches it yet, not counted) move.w $180(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x180u));
    /* 0x08F486 (no capture reaches it yet, not counted) movea.l $2d4(a16, d0.w * 4), a0 */
    r->a[0] = rd32(m, 0x08F75Cu + (uint32_t)((int16_t)r->d[0]) * 4u);
    /* 0x08F48C (no capture reaches it yet, not counted) movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08F490 (no capture reaches it yet, not counted) move.w #$20, d6 */
    r->d[6] = set_word(r->d[6], 0x20u);
    /* 0x08F494 (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08F496 (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08F498 (no capture reaches it yet, not counted) add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x08F49A (no capture reaches it yet, not counted) move.w #$28, d6 */
    r->d[6] = set_word(r->d[6], 0x28u);
    /* 0x08F49E (no capture reaches it yet, not counted) muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08F4A0 (no capture reaches it yet, not counted) asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08F4A2 (no capture reaches it yet, not counted) add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08F4A4 (no capture reaches it yet, not counted) addq.w #$3, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] + 0x3u);
    /* 0x08F4A6 (no capture reaches it yet, not counted) cmpi.w #$2, d3 */
    equal = (uint16_t)((uint16_t)r->d[3] - 0x2u) == 0;
    negative = (int16_t)((uint16_t)r->d[3] - 0x2u) < 0;
    less = (int16_t)((uint16_t)r->d[3]) < (int16_t)(0x2u);
    /* 0x08F4AA (no capture reaches it yet, not counted) beq.b $8f4bc */
    if (equal) goto L_08F4BC;
    /* 0x08F4AC (no capture reaches it yet, not counted) tst.w $1dc(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1dcu)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1dcu)) < 0;
    less = negative;
    /* 0x08F4B0 (no capture reaches it yet, not counted) bmi.b $8f4bc */
    if (negative) goto L_08F4BC;
    /* 0x08F4B2 (no capture reaches it yet, not counted) subq.w #$1, $1dc(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1dcu) - 0x1u) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1dcu) - 0x1u) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1dcu)) < (int16_t)(0x1u);
    wr16(m, r->a[4] + 0x1dcu, rd16(m, r->a[4] + 0x1dcu) - 0x1u);
    /* 0x08F4B6 (no capture reaches it yet, not counted) bmi.b $8f4bc */
    if (negative) goto L_08F4BC;
    /* 0x08F4B8 (no capture reaches it yet, not counted) move.w #$2, d3 */
    r->d[3] = set_word(r->d[3], 0x2u);
L_08F4BC:
    /* 0x08F4BC (no capture reaches it yet, not counted) jsr $2ebd0.l */
    push_long(m, r, 0x08F4C2u);
    if (Gl_02EBD0(m, r) < 0)
        return -1;
    /* 0x08F4C2 (no capture reaches it yet, not counted) bra.b $8f51c */
    goto L_08F51C;
L_08F4C4:
    /* 0x08F4C4 tst.w $1ca(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1cau)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1cau)) < 0;
    less = negative;
    /* 0x08F4C8 bpl.b $8f4d4 */
    if (!negative) goto L_08F4D4;
    /* 0x08F4CA tst.w $20c(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x20cu)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x20cu)) < 0;
    less = negative;
    /* 0x08F4CE bmi.b $8f51c */
    if (negative) goto L_08F51C;
    /* 0x08F4D0 subq.w #$1, $20c(a4) */
    wr16(m, r->a[4] + 0x20cu, rd16(m, r->a[4] + 0x20cu) - 0x1u);
L_08F4D4:
    /* 0x08F4D4 move.w $180(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x180u));
    /* 0x08F4D8 movea.l $282(a16, d0.w * 4), a0 */
    r->a[0] = rd32(m, 0x08F75Cu + (uint32_t)((int16_t)r->d[0]) * 4u);
    /* 0x08F4DE movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08F4E2 move.w $1a8(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x1a8u));
    /* 0x08F4E6 move.w $1aa(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x1aau));
    /* 0x08F4EA move.w #$20, d6 */
    r->d[6] = set_word(r->d[6], 0x20u);
    /* 0x08F4EE muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08F4F0 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08F4F2 add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x08F4F4 move.w #$28, d6 */
    r->d[6] = set_word(r->d[6], 0x28u);
    /* 0x08F4F8 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08F4FA asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08F4FC add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08F4FE addq.w #$3, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] + 0x3u);
    /* 0x08F500 cmpi.w #$2, d3 */
    equal = (uint16_t)((uint16_t)r->d[3] - 0x2u) == 0;
    negative = (int16_t)((uint16_t)r->d[3] - 0x2u) < 0;
    less = (int16_t)((uint16_t)r->d[3]) < (int16_t)(0x2u);
    /* 0x08F504 beq.b $8f516 */
    if (equal) goto L_08F516;
    /* 0x08F506 tst.w $1dc(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1dcu)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1dcu)) < 0;
    less = negative;
    /* 0x08F50A bmi.b $8f516 */
    if (negative) goto L_08F516;
    /* 0x08F50C subq.w #$1, $1dc(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1dcu) - 0x1u) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1dcu) - 0x1u) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x1dcu)) < (int16_t)(0x1u);
    wr16(m, r->a[4] + 0x1dcu, rd16(m, r->a[4] + 0x1dcu) - 0x1u);
    /* 0x08F510 bmi.b $8f516 */
    if (negative) goto L_08F516;
    /* 0x08F512 (no capture reaches it yet, not counted) move.w #$2, d3 */
    r->d[3] = set_word(r->d[3], 0x2u);
L_08F516:
    /* 0x08F516 jsr $2ebd0.l */
    push_long(m, r, 0x08F51Cu);
    if (Gl_02EBD0(m, r) < 0)
        return -1;
L_08F51C:
    /* 0x08F51C cmpi.w #$3, $180(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x180u) - 0x3u) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x180u) - 0x3u) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x180u)) < (int16_t)(0x3u);
    /* 0x08F522 bne.w $8f69a */
    if (!equal) goto L_08F69A;
    /* 0x08F526 (no capture reaches it yet, not counted) tst.w $216(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x216u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x216u)) < 0;
    less = negative;
    /* 0x08F52A (no capture reaches it yet, not counted) bpl.b $8f588 */
    if (!negative) goto L_08F588;
    /* 0x08F52C (no capture reaches it yet, not counted) tst.w $1c8(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c8u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c8u)) < 0;
    less = negative;
    /* 0x08F530 (no capture reaches it yet, not counted) bmi.w $8f5e0 */
    if (negative) goto L_08F5E0;
    /* 0x08F534 (no capture reaches it yet, not counted) lea.l $134(a4), a0 */
    r->a[0] = r->a[4] + 0x134u;
    /* 0x08F538 (no capture reaches it yet, not counted) move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x08F53C (no capture reaches it yet, not counted) move.w $26(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u));
    /* 0x08F540 (no capture reaches it yet, not counted) subi.w #$47, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - 0x47u);
    /* 0x08F544 (no capture reaches it yet, not counted) subi.w #$20, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - 0x20u);
    /* 0x08F548 (no capture reaches it yet, not counted) subi.w #$25, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - 0x25u);
    /* 0x08F54C (no capture reaches it yet, not counted) addi.w #$28, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + 0x28u);
    /* 0x08F550 (no capture reaches it yet, not counted) move.w $1c8(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x1c8u));
    /* 0x08F554 (no capture reaches it yet, not counted) swap d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    /* 0x08F556 (no capture reaches it yet, not counted) move.w #$3, d2 */
    r->d[2] = set_word(r->d[2], 0x3u);
    /* 0x08F55A (no capture reaches it yet, not counted) move.w #$3, d3 */
    r->d[3] = set_word(r->d[3], 0x3u);
    /* 0x08F55E (no capture reaches it yet, not counted) move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x08F562 (no capture reaches it yet, not counted) movem.l $8(a4), d5-d7 */
    for (unsigned i = 0; i < 3u; ++i)
        r->d[5u + i] = rd32(m, r->a[4] + 0x8u + 4u * i);
    /* 0x08F568 (no capture reaches it yet, not counted) subi.l #$58c0, d5 */
    r->d[5] = r->d[5] - 0x58c0u;
    /* 0x08F56E (no capture reaches it yet, not counted) subi.l #$2800, d5 */
    r->d[5] = r->d[5] - 0x2800u;
    /* 0x08F574 (no capture reaches it yet, not counted) subi.l #$2e40, d6 */
    r->d[6] = r->d[6] - 0x2e40u;
    /* 0x08F57A (no capture reaches it yet, not counted) addi.l #$3200, d6 */
    r->d[6] = r->d[6] + 0x3200u;
    /* 0x08F580 (no capture reaches it yet, not counted) jsr $3043a.l */
    push_long(m, r, 0x08F586u);
    if (rom_03043A(m, r) < 0)
        return -1;
    /* 0x08F586 (no capture reaches it yet, not counted) bra.b $8f5e0 */
    goto L_08F5E0;
L_08F588:
    /* 0x08F588 (no capture reaches it yet, not counted) tst.w $1c8(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1c8u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1c8u)) < 0;
    less = negative;
    /* 0x08F58C (no capture reaches it yet, not counted) bmi.b $8f5e0 */
    if (negative) goto L_08F5E0;
    /* 0x08F58E (no capture reaches it yet, not counted) lea.l $134(a4), a0 */
    r->a[0] = r->a[4] + 0x134u;
    /* 0x08F592 (no capture reaches it yet, not counted) move.w $1a4(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x1a4u));
    /* 0x08F596 (no capture reaches it yet, not counted) move.w $1a6(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x1a6u));
    /* 0x08F59A (no capture reaches it yet, not counted) subi.w #$47, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - 0x47u);
    /* 0x08F59E (no capture reaches it yet, not counted) subi.w #$20, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - 0x20u);
    /* 0x08F5A2 (no capture reaches it yet, not counted) subi.w #$25, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - 0x25u);
    /* 0x08F5A6 (no capture reaches it yet, not counted) addi.w #$28, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + 0x28u);
    /* 0x08F5AA (no capture reaches it yet, not counted) move.w $1c8(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x1c8u));
    /* 0x08F5AE (no capture reaches it yet, not counted) swap d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    /* 0x08F5B0 (no capture reaches it yet, not counted) move.w #$3, d2 */
    r->d[2] = set_word(r->d[2], 0x3u);
    /* 0x08F5B4 (no capture reaches it yet, not counted) move.w #$3, d3 */
    r->d[3] = set_word(r->d[3], 0x3u);
    /* 0x08F5B8 (no capture reaches it yet, not counted) move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x08F5BC (no capture reaches it yet, not counted) movem.l $9c(a4), d5-d7 */
    for (unsigned i = 0; i < 3u; ++i)
        r->d[5u + i] = rd32(m, r->a[4] + 0x9cu + 4u * i);
    /* 0x08F5C2 (no capture reaches it yet, not counted) subi.l #$58c0, d5 */
    r->d[5] = r->d[5] - 0x58c0u;
    /* 0x08F5C8 (no capture reaches it yet, not counted) subi.l #$2800, d5 */
    r->d[5] = r->d[5] - 0x2800u;
    /* 0x08F5CE (no capture reaches it yet, not counted) subi.l #$2e40, d6 */
    r->d[6] = r->d[6] - 0x2e40u;
    /* 0x08F5D4 (no capture reaches it yet, not counted) addi.l #$3200, d6 */
    r->d[6] = r->d[6] + 0x3200u;
    /* 0x08F5DA (no capture reaches it yet, not counted) jsr $306e6.l */
    push_long(m, r, 0x08F5E0u);
    if (rom_0306E6(m, r) < 0)
        return -1;
L_08F5E0:
    /* 0x08F5E0 (no capture reaches it yet, not counted) tst.w $216(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x216u)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x216u)) < 0;
    less = negative;
    /* 0x08F5E4 (no capture reaches it yet, not counted) bpl.b $8f642 */
    if (!negative) goto L_08F642;
    /* 0x08F5E6 (no capture reaches it yet, not counted) tst.w $1ca(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1cau)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1cau)) < 0;
    less = negative;
    /* 0x08F5EA (no capture reaches it yet, not counted) bmi.w $8f69a */
    if (negative) goto L_08F69A;
    /* 0x08F5EE (no capture reaches it yet, not counted) lea.l $138(a4), a0 */
    r->a[0] = r->a[4] + 0x138u;
    /* 0x08F5F2 (no capture reaches it yet, not counted) move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x08F5F6 (no capture reaches it yet, not counted) move.w $26(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u));
    /* 0x08F5FA (no capture reaches it yet, not counted) addi.w #$47, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + 0x47u);
    /* 0x08F5FE (no capture reaches it yet, not counted) addi.w #$20, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + 0x20u);
    /* 0x08F602 (no capture reaches it yet, not counted) subi.w #$25, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - 0x25u);
    /* 0x08F606 (no capture reaches it yet, not counted) addi.w #$28, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + 0x28u);
    /* 0x08F60A (no capture reaches it yet, not counted) move.w $1ca(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x1cau));
    /* 0x08F60E (no capture reaches it yet, not counted) swap d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    /* 0x08F610 (no capture reaches it yet, not counted) move.w #$3, d2 */
    r->d[2] = set_word(r->d[2], 0x3u);
    /* 0x08F614 (no capture reaches it yet, not counted) move.w #$3, d3 */
    r->d[3] = set_word(r->d[3], 0x3u);
    /* 0x08F618 (no capture reaches it yet, not counted) move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x08F61C (no capture reaches it yet, not counted) movem.l $8(a4), d5-d7 */
    for (unsigned i = 0; i < 3u; ++i)
        r->d[5u + i] = rd32(m, r->a[4] + 0x8u + 4u * i);
    /* 0x08F622 (no capture reaches it yet, not counted) addi.l #$58c0, d5 */
    r->d[5] = r->d[5] + 0x58c0u;
    /* 0x08F628 (no capture reaches it yet, not counted) addi.l #$2800, d5 */
    r->d[5] = r->d[5] + 0x2800u;
    /* 0x08F62E (no capture reaches it yet, not counted) subi.l #$2e40, d6 */
    r->d[6] = r->d[6] - 0x2e40u;
    /* 0x08F634 (no capture reaches it yet, not counted) addi.l #$3200, d6 */
    r->d[6] = r->d[6] + 0x3200u;
    /* 0x08F63A (no capture reaches it yet, not counted) jsr $3043a.l */
    push_long(m, r, 0x08F640u);
    if (rom_03043A(m, r) < 0)
        return -1;
    /* 0x08F640 (no capture reaches it yet, not counted) bra.b $8f69a */
    goto L_08F69A;
L_08F642:
    /* 0x08F642 (no capture reaches it yet, not counted) tst.w $1ca(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x1cau)) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x1cau)) < 0;
    less = negative;
    /* 0x08F646 (no capture reaches it yet, not counted) bmi.b $8f69a */
    if (negative) goto L_08F69A;
    /* 0x08F648 (no capture reaches it yet, not counted) lea.l $138(a4), a0 */
    r->a[0] = r->a[4] + 0x138u;
    /* 0x08F64C (no capture reaches it yet, not counted) move.w $1a8(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x1a8u));
    /* 0x08F650 (no capture reaches it yet, not counted) move.w $1aa(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x1aau));
    /* 0x08F654 (no capture reaches it yet, not counted) addi.w #$47, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + 0x47u);
    /* 0x08F658 (no capture reaches it yet, not counted) addi.w #$20, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + 0x20u);
    /* 0x08F65C (no capture reaches it yet, not counted) subi.w #$25, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - 0x25u);
    /* 0x08F660 (no capture reaches it yet, not counted) addi.w #$28, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + 0x28u);
    /* 0x08F664 (no capture reaches it yet, not counted) move.w $1ca(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x1cau));
    /* 0x08F668 (no capture reaches it yet, not counted) swap d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    /* 0x08F66A (no capture reaches it yet, not counted) move.w #$3, d2 */
    r->d[2] = set_word(r->d[2], 0x3u);
    /* 0x08F66E (no capture reaches it yet, not counted) move.w #$3, d3 */
    r->d[3] = set_word(r->d[3], 0x3u);
    /* 0x08F672 (no capture reaches it yet, not counted) move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x08F676 (no capture reaches it yet, not counted) movem.l $a8(a4), d5-d7 */
    for (unsigned i = 0; i < 3u; ++i)
        r->d[5u + i] = rd32(m, r->a[4] + 0xa8u + 4u * i);
    /* 0x08F67C (no capture reaches it yet, not counted) addi.l #$58c0, d5 */
    r->d[5] = r->d[5] + 0x58c0u;
    /* 0x08F682 (no capture reaches it yet, not counted) addi.l #$2800, d5 */
    r->d[5] = r->d[5] + 0x2800u;
    /* 0x08F688 (no capture reaches it yet, not counted) subi.l #$2e40, d6 */
    r->d[6] = r->d[6] - 0x2e40u;
    /* 0x08F68E (no capture reaches it yet, not counted) addi.l #$3200, d6 */
    r->d[6] = r->d[6] + 0x3200u;
    /* 0x08F694 (no capture reaches it yet, not counted) jsr $306e6.l */
    push_long(m, r, 0x08F69Au);
    if (rom_0306E6(m, r) < 0)
        return -1;
L_08F69A:
    /* 0x08F69A movea.l $178(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x178u);
    /* 0x08F69E jmp (a0) */
    return 0;
L_08F6A0:
    /* 0x08F6A0 (no capture reaches it yet, not counted) move.l #$10000, d0 */
    r->d[0] = 0x10000u;
    /* 0x08F6A6 (no capture reaches it yet, not counted) jsr $1f24.l */
    push_long(m, r, 0x08F6ACu);
    if (Gl_001F24(m, r) < 0)
        return -1;
    /* 0x08F6AC (no capture reaches it yet, not counted) bclr.b #$2, $23f(a4) */
    wr8(m, r->a[4] + 0x23fu, rd8(m, r->a[4] + 0x23fu) & ~(1u << (0x2u & 7u)));
    /* 0x08F6B2 (no capture reaches it yet, not counted) move.w #$17, $20a(a4) */
    wr16(m, r->a[4] + 0x20au, 0x17u);
    /* 0x08F6B8 (no capture reaches it yet, not counted) move.w #$1, d0 */
    r->d[0] = set_word(r->d[0], 0x1u);
    /* 0x08F6BC (no capture reaches it yet, not counted) lea.l $91048(pc), a0 */
    r->a[0] = 0x091048u;
    /* 0x08F6C0 (no capture reaches it yet, not counted) cmpi.w #$4, $22e(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x22eu) - 0x4u) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x22eu) - 0x4u) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x22eu)) < (int16_t)(0x4u);
    /* 0x08F6C6 (no capture reaches it yet, not counted) bge.b $8f6d2 */
    if (!less) goto L_08F6D2;
    /* 0x08F6C8 (no capture reaches it yet, not counted) jsr $3bbaa.l */
    return -1; /* Untranslated call to 0x03BBAA. */
    /* 0x08F6CE (no capture reaches it yet, not counted) bra.w $8f37e */
    goto L_08F37E;
L_08F6D2:
    /* 0x08F6D2 (no capture reaches it yet, not counted) lea.l $9c(a4), a2 */
    r->a[2] = r->a[4] + 0x9cu;
    /* 0x08F6D6 (no capture reaches it yet, not counted) jsr $3bbc8.l */
    return -1; /* Untranslated call to 0x03BBC8. */
    /* 0x08F6DC (no capture reaches it yet, not counted) move.w #$ffff, $1c8(a4) */
    wr16(m, r->a[4] + 0x1c8u, 0xffffu);
    /* 0x08F6E2 (no capture reaches it yet, not counted) bra.w $8f37e */
    goto L_08F37E;
L_08F6E6:
    /* 0x08F6E6 (no capture reaches it yet, not counted) move.l #$10000, d0 */
    r->d[0] = 0x10000u;
    /* 0x08F6EC (no capture reaches it yet, not counted) jsr $1f24.l */
    push_long(m, r, 0x08F6F2u);
    if (Gl_001F24(m, r) < 0)
        return -1;
    /* 0x08F6F2 (no capture reaches it yet, not counted) bclr.b #$3, $23f(a4) */
    wr8(m, r->a[4] + 0x23fu, rd8(m, r->a[4] + 0x23fu) & ~(1u << (0x3u & 7u)));
    /* 0x08F6F8 (no capture reaches it yet, not counted) move.w #$17, $20c(a4) */
    wr16(m, r->a[4] + 0x20cu, 0x17u);
    /* 0x08F6FE (no capture reaches it yet, not counted) move.w #$0, d0 */
    r->d[0] = set_word(r->d[0], 0x0u);
    /* 0x08F702 (no capture reaches it yet, not counted) lea.l $91048(pc), a0 */
    r->a[0] = 0x091048u;
    /* 0x08F706 (no capture reaches it yet, not counted) cmpi.w #$4, $22e(a4) */
    equal = (uint16_t)(rd16(m, r->a[4] + 0x22eu) - 0x4u) == 0;
    negative = (int16_t)(rd16(m, r->a[4] + 0x22eu) - 0x4u) < 0;
    less = (int16_t)(rd16(m, r->a[4] + 0x22eu)) < (int16_t)(0x4u);
    /* 0x08F70C (no capture reaches it yet, not counted) bge.b $8f718 */
    if (!less) goto L_08F718;
    /* 0x08F70E (no capture reaches it yet, not counted) jsr $3bbaa.l */
    return -1; /* Untranslated call to 0x03BBAA. */
    /* 0x08F714 (no capture reaches it yet, not counted) bra.w $8f3b8 */
    goto L_08F3B8;
L_08F718:
    /* 0x08F718 (no capture reaches it yet, not counted) lea.l $a8(a4), a2 */
    r->a[2] = r->a[4] + 0xa8u;
    /* 0x08F71C (no capture reaches it yet, not counted) jsr $3bbc8.l */
    return -1; /* Untranslated call to 0x03BBC8. */
    /* 0x08F722 (no capture reaches it yet, not counted) move.w #$ffff, $1ca(a4) */
    wr16(m, r->a[4] + 0x1cau, 0xffffu);
    /* 0x08F728 (no capture reaches it yet, not counted) bra.w $8f69a */
    goto L_08F69A;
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
