/* ROM 0x08E92C: Project detached component coordinates and process their hits */
#include "gl_auto.h"


static int rom_03043A(const f3mem_t *m, f3regs_t *r);
static int rom_0306E6(const f3mem_t *m, f3regs_t *r);
static int rom_08F336(const f3mem_t *m, f3regs_t *r);

int Gl_08E92C(const f3mem_t *m, f3regs_t *r)
{
    /* 0x08E92C move.l (a7)+, $17c(a4) */
    wr32(m, r->a[4] + 0x17cu, rd32(m, r->a[7]));
    r->a[7] += 4u;
    /* 0x08E930 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E934 move.l $9c(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x9cu);
    /* 0x08E938 move.l $a0(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xa0u);
    /* 0x08E93C sub.l -$2968(a5), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x2968u);
    /* 0x08E940 divs.w d2, d0 */
    {
        int32_t divisor = (int16_t)((uint16_t)r->d[2]);
        int64_t dividend = (int32_t)r->d[0];
        if (divisor == 0) return -1;
        int64_t quotient = dividend / divisor;
        if (quotient >= INT16_MIN && quotient <= INT16_MAX)
            r->d[0] = ((uint32_t)(uint16_t)(dividend % divisor) << 16) | (uint16_t)quotient;
    }
    /* 0x08E942 divs.w d2, d1 */
    {
        int32_t divisor = (int16_t)((uint16_t)r->d[2]);
        int64_t dividend = (int32_t)r->d[1];
        if (divisor == 0) return -1;
        int64_t quotient = dividend / divisor;
        if (quotient >= INT16_MIN && quotient <= INT16_MAX)
            r->d[1] = ((uint32_t)(uint16_t)(dividend % divisor) << 16) | (uint16_t)quotient;
    }
    /* 0x08E944 move.w d0, $1a4(a4) */
    wr16(m, r->a[4] + 0x1a4u, (uint16_t)r->d[0]);
    /* 0x08E948 move.w d1, $1a6(a4) */
    wr16(m, r->a[4] + 0x1a6u, (uint16_t)r->d[1]);
    /* 0x08E94C move.l $a8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xa8u);
    /* 0x08E950 move.l $ac(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xacu);
    /* 0x08E954 sub.l -$2968(a5), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x2968u);
    /* 0x08E958 divs.w d2, d0 */
    {
        int32_t divisor = (int16_t)((uint16_t)r->d[2]);
        int64_t dividend = (int32_t)r->d[0];
        if (divisor == 0) return -1;
        int64_t quotient = dividend / divisor;
        if (quotient >= INT16_MIN && quotient <= INT16_MAX)
            r->d[0] = ((uint32_t)(uint16_t)(dividend % divisor) << 16) | (uint16_t)quotient;
    }
    /* 0x08E95A divs.w d2, d1 */
    {
        int32_t divisor = (int16_t)((uint16_t)r->d[2]);
        int64_t dividend = (int32_t)r->d[1];
        if (divisor == 0) return -1;
        int64_t quotient = dividend / divisor;
        if (quotient >= INT16_MIN && quotient <= INT16_MAX)
            r->d[1] = ((uint32_t)(uint16_t)(dividend % divisor) << 16) | (uint16_t)quotient;
    }
    /* 0x08E95C move.w d0, $1a8(a4) */
    wr16(m, r->a[4] + 0x1a8u, (uint16_t)r->d[0]);
    /* 0x08E960 move.w d1, $1aa(a4) */
    wr16(m, r->a[4] + 0x1aau, (uint16_t)r->d[1]);
    /* 0x08E964 jsr $8f336(pc) */
    push_long(m, r, 0x08E968u);
    if (rom_08F336(m, r) < 0)
        return -1;
    /* 0x08E968 movea.l $17c(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x17cu);
    /* 0x08E96C jmp (a0) */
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
