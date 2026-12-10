/* ROM 0x09C38E: Update and emit active particles into the sprite list. */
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

static uint32_t divs_word(uint32_t value, int16_t divisor)
{
    const int32_t dividend = (int32_t)value;
    if (divisor == 0 || (dividend == INT32_MIN && divisor == -1)) {
        return value;
    }
    const int32_t quotient = dividend / divisor;
    if (quotient < INT16_MIN || quotient > INT16_MAX) {
        return value;
    }
    return (uint32_t)(uint16_t)(dividend % divisor) << 16 | (uint16_t)quotient;
}

int Gl_09C38E(const f3mem_t *m, f3regs_t *r)
{
    unsigned flags = 0u;

    /* 0x09C38E movea.l $6204(a5), a1 */
    r->a[1] = rd32(m, r->a[5] + 0x6204u);
    /* 0x09C392 lea.l $10(a1), a1 */
    r->a[1] = r->a[1] + 0x10u;
    /* 0x09C396 lea.l $35050.l, a2 */
    r->a[2] = 0x35050u;
    /* 0x09C39C move.l -$2968(a5), d6 */
    r->d[6] = rd32(m, r->a[5] - 0x2968u);
    /* 0x09C3A0 lea.l $80(a4), a4 */
    r->a[4] = r->a[4] + 0x80u;
    /* 0x09C3A4 moveq #$f, d7 */
    r->d[7] = 0xFu;
L_09C3A6:
    /* 0x09C3A6 move.w (a4), d5 */
    {
        uint16_t value = (uint16_t)(rd16(m, r->a[4]));
        r->d[5] = set_word(r->d[5], value);
        flags = value_flags(value, 16u);
    }
    /* 0x09C3A8 bpl.b $9c3b4 */
    if (!(flags & FLAG_N)) {
        goto L_09C3B4;
    }
L_09C3AA:
    /* 0x09C3AA lea.l $10(a4), a4 */
    r->a[4] = r->a[4] + 0x10u;
    /* 0x09C3AE dbra d7, $9c3a6 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) {
        goto L_09C3A6;
    }
    /* 0x09C3B2 rts */
    r->a[7] += 4u;
    return 0;
L_09C3B4:
    /* 0x09C3B4 cmpa.l a1, a0 */
    flags = sub_flags(r->a[0] - r->a[1], 32u, r->a[0], r->a[1]);
    /* 0x09C3B6 bls.b $9c3aa */
    if (flags & (FLAG_C | FLAG_Z)) {
        goto L_09C3AA;
    }
    /* 0x09C3B8 subq.w #$8, a0 */
    r->a[0] -= 0x8u;
    /* 0x09C3BA move.w #$ca, (a0) */
    wr16(m, r->a[0], 0xCAu);
    /* 0x09C3BE move.w $2(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x2u));
    /* 0x09C3C2 lsl.w #$6, d1 */
    r->d[1] = set_word(r->d[1], (uint32_t)r->d[1] << 0x6u);
    /* 0x09C3C4 move.w $2(a2, d1.w), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 0x2u + (uint32_t)(int32_t)(int16_t)r->d[1]));
    /* 0x09C3C8 move.l $4(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x4u);
    /* 0x09C3CC move.l d0, d2 */
    r->d[2] = r->d[0];
    /* 0x09C3CE sub.l d6, d0 */
    r->d[0] = r->d[0] - r->d[6];
    /* 0x09C3D0 divs.w $c(a4), d0 */
    r->d[0] = divs_word(r->d[0], (int16_t)rd16(m, r->a[4] + 0xCu));
    /* 0x09C3D4 sub.w d1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - r->d[1]);
    /* 0x09C3D6 andi.w #$fff, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFFFu);
    /* 0x09C3DA move.w d0, -(a0) */
    r->a[0] -= 2u;
    wr16(m, r->a[0], r->d[0]);
    /* 0x09C3DC addi.l #$640, d2 */
    r->d[2] = r->d[2] + 0x640u;
    /* 0x09C3E2 add.l $6908(a5), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[5] + 0x6908u);
    /* 0x09C3E6 add.l $6908(a5), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[5] + 0x6908u);
    /* 0x09C3EA move.l d2, $4(a4) */
    wr32(m, r->a[4] + 0x4u, r->d[2]);
    /* 0x09C3EE move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x09C3F2 move.l d0, d2 */
    r->d[2] = r->d[0];
    /* 0x09C3F4 divs.w $c(a4), d0 */
    r->d[0] = divs_word(r->d[0], (int16_t)rd16(m, r->a[4] + 0xCu));
    /* 0x09C3F8 sub.w d1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - r->d[1]);
    /* 0x09C3FA andi.w #$fff, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFFFu);
    /* 0x09C3FE move.w d0, -(a0) */
    r->a[0] -= 2u;
    wr16(m, r->a[0], r->d[0]);
    /* 0x09C400 addi.l #$fffffc00, d2 */
    r->d[2] = r->d[2] + 0xFFFFFC00u;
    /* 0x09C406 add.l $690c(a5), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[5] + 0x690Cu);
    /* 0x09C40A add.l $690c(a5), d2 */
    r->d[2] = r->d[2] + rd32(m, r->a[5] + 0x690Cu);
    /* 0x09C40E move.l d2, $8(a4) */
    wr32(m, r->a[4] + 0x8u, r->d[2]);
    /* 0x09C412 move.w $3(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x3u));
    /* 0x09C416 move.b $3(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x3u));
    /* 0x09C41A move.w d0, -(a0) */
    r->a[0] -= 2u;
    wr16(m, r->a[0], r->d[0]);
    /* 0x09C41C andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFFu);
    /* 0x09C420 addq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x1u);
    /* 0x09C422 cmpi.w #$100, d0 */
    flags = sub_flags(r->d[0] - 0x100u, 16u, r->d[0], 0x100u);
    /* 0x09C426 bcc.b $9c42c */
    if (!(flags & FLAG_C)) {
        goto L_09C42C;
    }
    /* 0x09C428 move.w d0, $2(a4) */
    wr16(m, r->a[4] + 0x2u, r->d[0]);
L_09C42C:
    /* 0x09C42C move.w d5, d0 */
    r->d[0] = set_word(r->d[0], r->d[5]);
    /* 0x09C42E addq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x1u);
    /* 0x09C430 move.w d0, (a4) */
    wr16(m, r->a[4], r->d[0]);
    /* 0x09C432 cmpi.w #$b, d0 */
    flags = sub_flags(r->d[0] - 0xBu, 16u, r->d[0], 0xBu);
    /* 0x09C436 bcs.b $9c43c */
    if (flags & FLAG_C) {
        goto L_09C43C;
    }
    /* 0x09C438 move.w #$ffff, (a4) */
    wr16(m, r->a[4], 0xFFFFu);
L_09C43C:
    /* 0x09C43C move.w $9c454(pc, d5.w), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, 0x9C454u + (uint32_t)(int32_t)(int16_t)r->d[5] * 2u));
    /* 0x09C440 nop */
    /* 0x09C442 add.w $c88d6.l, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] + rd16(m, 0xC88D6u));
    /* 0x09C448 move.w d5, -(a0) */
    r->a[0] -= 2u;
    wr16(m, r->a[0], r->d[5]);
    /* 0x09C44A lea.l $10(a4), a4 */
    r->a[4] = r->a[4] + 0x10u;
    /* 0x09C44E dbra d7, $9c3a6 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) {
        goto L_09C3A6;
    }
    /* 0x09C452 rts */
    r->a[7] += 4u;
    return 0;
}
