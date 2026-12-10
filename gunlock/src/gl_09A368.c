/* ROM 0x09A368: Initialize debris from up to four destroyed segments. */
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

static uint32_t rotate_right(uint32_t value, unsigned count)
{
    count &= 31u;
    return (value >> count) | (value << ((32u - count) & 31u));
}

/* ROM 0x047DEA: Initialize the segment animation record. */
static int rom_047DEA(const f3mem_t *m, f3regs_t *r)
{
    /* 0x047DEA move.w #$ffff, (a3) */
    wr16(m, r->a[3], 0xFFFFu);
    /* 0x047DEE move.l $dc(a16, d1.w * 4), $c(a3) */
    wr32(m, r->a[3] + 0xCu, rd32(m, 0x47ECCu + (uint32_t)(int32_t)(int16_t)r->d[1] * 4u));
    /* 0x047DF6 movea.l $f4(a16, d0.w * 4), a0 */
    r->a[0] = rd32(m, 0x47EECu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u);
    /* 0x047DFC move.l (a0)+, $8(a3) */
    uint32_t source_047DFC = rd32(m, r->a[0]);
    r->a[0] += 4u;
    wr32(m, r->a[3] + 0x8u, source_047DFC);
    /* 0x047E00 move.w (a0)+, $2(a3) */
    uint16_t source_047E00 = rd16(m, r->a[0]);
    r->a[0] += 2u;
    wr16(m, r->a[3] + 0x2u, source_047E00);
    /* 0x047E04 move.l a0, $4(a3) */
    wr32(m, r->a[3] + 0x4u, r->a[0]);
    /* 0x047E08 rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_09A368(const f3mem_t *m, f3regs_t *r)
{
    unsigned flags = 0u;

    /* 0x09A368 move.w #$0, -(a7) */
    r->a[7] -= 2u;
    wr16(m, r->a[7], 0x0u);
    /* 0x09A36C lea.l $c0(a4), a3 */
    r->a[3] = r->a[4] + 0xC0u;
    /* 0x09A370 moveq #$0, d7 */
    r->d[7] = 0x0u;
L_09A372:
    /* 0x09A372 tst.w (a3) */
    flags = value_flags(rd16(m, r->a[3]), 16u);
    /* 0x09A374 bne.w $9a442 */
    if (!(flags & FLAG_Z)) {
        goto L_09A442;
    }
    /* 0x09A378 tst.w $94(a4) */
    flags = value_flags(rd16(m, r->a[4] + 0x94u), 16u);
    /* 0x09A37C bne.b $9a386 */
    if (!(flags & FLAG_Z)) {
        goto L_09A386;
    }
    /* 0x09A37E tst.b $45(a3) */
    flags = value_flags(rd8(m, r->a[3] + 0x45u), 8u);
    /* 0x09A382 beq.w $9a442 */
    if (flags & FLAG_Z) {
        goto L_09A442;
    }
L_09A386:
    /* 0x09A386 addq.w #$1, (a7) */
    wr16(m, r->a[7], rd16(m, r->a[7]) + 0x1u);
    /* 0x09A388 move.w #$ffff, (a3) */
    wr16(m, r->a[3], 0xFFFFu);
    /* 0x09A38C lea.l $200(a4), a2 */
    r->a[2] = r->a[4] + 0x200u;
    /* 0x09A390 move.w #$40, d6 */
    r->d[6] = set_word(r->d[6], 0x40u);
    /* 0x09A394 mulu.w d7, d6 */
    r->d[6] = (uint32_t)((uint32_t)(uint16_t)r->d[6] * (uint32_t)(uint16_t)r->d[7]);
    /* 0x09A396 adda.l d6, a2 */
    r->a[2] += r->d[6];
    /* 0x09A398 move.b #$1, (a2) */
    wr8(m, r->a[2], 0x1u);
    /* 0x09A39C move.l -$7f0a(a5), d0 */
    r->d[0] = rd32(m, r->a[5] - 0x7F0Au);
    /* 0x09A3A0 ror.l d7, d0 */
    r->d[0] = rotate_right(r->d[0], r->d[7]);
    /* 0x09A3A2 andi.b #$7, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 0x7u);
    /* 0x09A3A6 addi.b #$20, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + 0x20u);
    /* 0x09A3AA move.b d0, $1(a2) */
    wr8(m, r->a[2] + 0x1u, r->d[0]);
    /* 0x09A3AE move.w $1e(a3), $2(a2) */
    wr16(m, r->a[2] + 0x2u, rd16(m, r->a[3] + 0x1Eu));
    /* 0x09A3B4 move.w $18(a3), $6(a2) */
    wr16(m, r->a[2] + 0x6u, rd16(m, r->a[3] + 0x18u));
    /* 0x09A3BA move.w $16(a3), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x16u));
    /* 0x09A3BE addi.w #$2000, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x2000u);
    /* 0x09A3C2 sub.w $6(a2), d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - rd16(m, r->a[2] + 0x6u));
    /* 0x09A3C6 andi.w #$3fff, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x3FFFu);
    /* 0x09A3CA move.w d0, $4(a2) */
    wr16(m, r->a[2] + 0x4u, r->d[0]);
    /* 0x09A3CE move.b $45(a3), $e(a2) */
    wr8(m, r->a[2] + 0xEu, rd8(m, r->a[3] + 0x45u));
    /* 0x09A3D4 move.w $1a(a3), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x1Au));
    /* 0x09A3D8 move.w d0, $8(a2) */
    wr16(m, r->a[2] + 0x8u, r->d[0]);
    /* 0x09A3DC move.w $9a454(pc, d7.w), $a(a2) */
    wr16(m, r->a[2] + 0xAu, rd16(m, 0x9A454u + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u));
    /* 0x09A3E2 nop */
    /* 0x09A3E4 move.l $18(a4), $10(a2) */
    wr32(m, r->a[2] + 0x10u, rd32(m, r->a[4] + 0x18u));
    /* 0x09A3EA move.l $1c(a4), $14(a2) */
    wr32(m, r->a[2] + 0x14u, rd32(m, r->a[4] + 0x1Cu));
    /* 0x09A3F0 move.l $30(a3), d0 */
    r->d[0] = rd32(m, r->a[3] + 0x30u);
    /* 0x09A3F4 move.l $34(a3), d1 */
    r->d[1] = rd32(m, r->a[3] + 0x34u);
    /* 0x09A3F8 add.l $8(a4), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x8u);
    /* 0x09A3FC add.l $c(a4), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[4] + 0xCu);
    /* 0x09A400 add.l $f11e(a16, d7.w * 8), d0 */
    r->d[0] = r->d[0] + rd32(m, 0x99520u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u);
    /* 0x09A406 add.l $f11c(a16, d7.w * 8), d1 */
    r->d[1] = r->d[1] + rd32(m, 0x99524u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u);
    /* 0x09A40C move.l d0, $18(a2) */
    wr32(m, r->a[2] + 0x18u, r->d[0]);
    /* 0x09A410 move.l d1, $1c(a2) */
    wr32(m, r->a[2] + 0x1Cu, r->d[1]);
    /* 0x09A414 clr.l $20(a2) */
    wr32(m, r->a[2] + 0x20u, 0u);
    /* 0x09A418 move.w $14(a3), $c(a2) */
    wr16(m, r->a[2] + 0xCu, rd16(m, r->a[3] + 0x14u));
    /* 0x09A41E tst.w $94(a4) */
    flags = value_flags(rd16(m, r->a[4] + 0x94u), 16u);
    /* 0x09A422 bne.b $9a43c */
    if (!(flags & FLAG_Z)) {
        goto L_09A43C;
    }
    /* 0x09A424 move.w #$0, d0 */
    r->d[0] = set_word(r->d[0], 0x0u);
    /* 0x09A428 move.w #$6, d1 */
    r->d[1] = set_word(r->d[1], 0x6u);
    /* 0x09A42C move.l a3, -(a7) */
    r->a[7] -= 4u;
    wr32(m, r->a[7], r->a[3]);
    /* 0x09A42E lea.l $30(a2), a3 */
    r->a[3] = r->a[2] + 0x30u;
    /* 0x09A432 jsr $47dea.l */
    push_long(m, r, 0x9A438u);
    if (rom_047DEA(m, r) < 0) {
        return -1;
    }
    /* 0x09A438 movea.l (a7)+, a3 */
    r->a[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x09A43A bra.b $9a442 */
    goto L_09A442;
L_09A43C:
    /* 0x09A43C move.b #$5, $1(a2) */
    wr8(m, r->a[2] + 0x1u, 0x5u);
L_09A442:
    /* 0x09A442 lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x09A446 addq.w #$1, d7 */
    r->d[7] = set_word(r->d[7], r->d[7] + 0x1u);
    /* 0x09A448 cmpi.w #$4, d7 */
    flags = sub_flags(r->d[7] - 0x4u, 16u, r->d[7], 0x4u);
    /* 0x09A44C bne.w $9a372 */
    if (!(flags & FLAG_Z)) {
        goto L_09A372;
    }
    /* 0x09A450 move.w (a7)+, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
    r->a[7] += 2u;
    /* 0x09A452 rts */
    r->a[7] += 4u;
    return 0;
}
