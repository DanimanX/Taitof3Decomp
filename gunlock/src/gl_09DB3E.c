/* ROM 0x09DB3E: Advance the animation phase and draw the active overlays. */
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

/* ROM 0x09DB66: Project the overlay for one live target. */
static int rom_09DB66(const f3mem_t *m, f3regs_t *r)
{
    unsigned flags = 0u;

    /* 0x09DB66 cmpi.b #$1, $29(a3) */
    flags = sub_flags(rd8(m, r->a[3] + 0x29u) - 0x1u, 8u, rd8(m, r->a[3] + 0x29u), 0x1u);
    /* 0x09DB6C bge.b $9dbb4 */
    if (((flags & FLAG_N) != 0u) == ((flags & FLAG_V) != 0u)) {
        goto L_09DBB4;
    }
    /* 0x09DB6E move.w $11(a3), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x11u));
    /* 0x09DB72 addi.w #$100, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x100u);
    /* 0x09DB76 lea.l $2ee74.l, a0 */
    r->a[0] = 0x2EE74u;
    /* 0x09DB7C moveq #$0, d4 */
    r->d[4] = 0x0u;
    /* 0x09DB7E move.b (a0, d0.w), d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0]));
    /* 0x09DB82 neg.w d4 */
    r->d[4] = set_word(r->d[4], 0u - r->d[4]);
    /* 0x09DB84 addi.w #$100, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] + 0x100u);
    /* 0x09DB88 mulu.w $64(a4), d4 */
    r->d[4] = (uint32_t)((uint32_t)(uint16_t)r->d[4] * (uint32_t)(uint16_t)rd16(m, r->a[4] + 0x64u));
    /* 0x09DB8C lsr.w #$8, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[4] >> 0x8u);
    /* 0x09DB8E neg.w d4 */
    r->d[4] = set_word(r->d[4], 0u - r->d[4]);
    /* 0x09DB90 addi.w #$100, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] + 0x100u);
    /* 0x09DB94 movem.l $8(a3), d0-d2 */
    r->d[0] = rd32(m, r->a[3] + 0x8u);
    r->d[1] = rd32(m, r->a[3] + 0x8u + 4u);
    r->d[2] = rd32(m, r->a[3] + 0x8u + 8u);
    /* 0x09DB9A subi.l #$100, d2 */
    r->d[2] = r->d[2] - 0x100u;
    /* 0x09DBA0 move.w #$44, d3 */
    r->d[3] = set_word(r->d[3], 0x44u);
    /* 0x09DBA4 lea.l $c0088.l, a0 */
    r->a[0] = 0xC0088u;
    /* 0x09DBAA move.w $62(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x62u));
    /* 0x09DBAE jsr $29ff2.l */
    push_long(m, r, 0x9DBB4u);
    if (Gl_029FF2(m, r) < 0) {
        return -1;
    }
L_09DBB4:
    /* 0x09DBB4 rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_09DB3E(const f3mem_t *m, f3regs_t *r)
{
    unsigned flags = 0u;

    /* 0x09DB3E addq.w #$1, $62(a4) */
    wr16(m, r->a[4] + 0x62u, rd16(m, r->a[4] + 0x62u) + 0x1u);
    /* 0x09DB42 andi.w #$7, $62(a4) */
    wr16(m, r->a[4] + 0x62u, rd16(m, r->a[4] + 0x62u) & 0x7u);
    /* 0x09DB48 tst.b -$5d1a(a5) */
    flags = value_flags(rd8(m, r->a[5] - 0x5D1Au), 8u);
    /* 0x09DB4C beq.b $9db56 */
    if (flags & FLAG_Z) {
        goto L_09DB56;
    }
    /* 0x09DB4E lea.l -$34ec(a5), a3 */
    r->a[3] = r->a[5] - 0x34ECu;
    /* 0x09DB52 jsr $9db66(pc) */
    push_long(m, r, 0x9DB56u);
    if (rom_09DB66(m, r) < 0) {
        return -1;
    }
L_09DB56:
    /* 0x09DB56 tst.b -$5d18(a5) */
    flags = value_flags(rd8(m, r->a[5] - 0x5D18u), 8u);
    /* 0x09DB5A beq.b $9db64 */
    if (flags & FLAG_Z) {
        goto L_09DB64;
    }
    /* 0x09DB5C lea.l -$33ec(a5), a3 */
    r->a[3] = r->a[5] - 0x33ECu;
    /* 0x09DB60 jsr $9db66(pc) */
    push_long(m, r, 0x9DB64u);
    if (rom_09DB66(m, r) < 0) {
        return -1;
    }
L_09DB64:
    /* 0x09DB64 rts */
    r->a[7] += 4u;
    return 0;
}
