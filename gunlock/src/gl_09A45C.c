/* ROM 0x09A45C: Restore the inactive segments and initialize their offsets. */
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

/* ROM 0x0990D6: Initialize a segment offset from the angle table. */
static int rom_0990D6(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0990D6 lea.l $99076(pc), a1 */
    r->a[1] = 0x99076u;
    /* 0x0990DA lsl.w #$5, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] << 0x5u);
    /* 0x0990DC lsl.w #$3, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] << 0x3u);
    /* 0x0990DE add.w d1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + r->d[1]);
    /* 0x0990E0 adda.w d0, a1 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)r->d[0];
    /* 0x0990E2 move.l (a1)+, d0 */
    r->d[0] = rd32(m, r->a[1]);
    r->a[1] += 4u;
    /* 0x0990E4 move.l (a1), d1 */
    r->d[1] = rd32(m, r->a[1]);
    /* 0x0990E6 move.l d0, $c(a3) */
    wr32(m, r->a[3] + 0xCu, r->d[0]);
    /* 0x0990EA move.l d1, $10(a3) */
    wr32(m, r->a[3] + 0x10u, r->d[1]);
    /* 0x0990EE swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    /* 0x0990F0 lsl.w #$4, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] << 0x4u);
    /* 0x0990F2 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    /* 0x0990F4 lsl.l #$4, d0 */
    r->d[0] = r->d[0] << 0x4u;
    /* 0x0990F6 lsl.l #$4, d1 */
    r->d[1] = r->d[1] << 0x4u;
    /* 0x0990F8 move.l d0, $14(a3) */
    wr32(m, r->a[3] + 0x14u, r->d[0]);
    /* 0x0990FC move.l d1, $18(a3) */
    wr32(m, r->a[3] + 0x18u, r->d[1]);
    /* 0x099100 rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_09A45C(const f3mem_t *m, f3regs_t *r)
{
    unsigned flags = 0u;

    /* 0x09A45C lea.l $c0(a4), a3 */
    r->a[3] = r->a[4] + 0xC0u;
    /* 0x09A460 moveq #$0, d7 */
    r->d[7] = 0x0u;
    /* 0x09A462 move.w d7, -(a7) */
    r->a[7] -= 2u;
    wr16(m, r->a[7], r->d[7]);
L_09A464:
    /* 0x09A464 tst.w (a3) */
    flags = value_flags(rd16(m, r->a[3]), 16u);
    /* 0x09A466 bpl.w $9a494 */
    if (!(flags & FLAG_N)) {
        goto L_09A494;
    }
    /* 0x09A46A addq.w #$1, (a7) */
    wr16(m, r->a[7], rd16(m, r->a[7]) + 0x1u);
    /* 0x09A46C move.w #$1, (a3) */
    wr16(m, r->a[3], 0x1u);
    /* 0x09A470 move.w #$12b, $4(a3) */
    wr16(m, r->a[3] + 0x4u, 0x12Bu);
    /* 0x09A476 move.w #$ef, $6(a3) */
    wr16(m, r->a[3] + 0x6u, 0xEFu);
    /* 0x09A47C clr.b $45(a3) */
    wr8(m, r->a[3] + 0x45u, 0u);
    /* 0x09A480 clr.b $44(a3) */
    wr8(m, r->a[3] + 0x44u, 0u);
    /* 0x09A484 move.w d7, d1 */
    r->d[1] = set_word(r->d[1], r->d[7]);
    /* 0x09A486 move.w $78(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x78u));
    /* 0x09A48A jsr $990d6(pc) */
    push_long(m, r, 0x9A48Eu);
    if (rom_0990D6(m, r) < 0) {
        return -1;
    }
    /* 0x09A48E move.w #$3c, $1c(a3) */
    wr16(m, r->a[3] + 0x1Cu, 0x3Cu);
L_09A494:
    /* 0x09A494 lea.l $50(a3), a3 */
    r->a[3] = r->a[3] + 0x50u;
    /* 0x09A498 addq.w #$1, d7 */
    r->d[7] = set_word(r->d[7], r->d[7] + 0x1u);
    /* 0x09A49A cmpi.w #$4, d7 */
    flags = sub_flags(r->d[7] - 0x4u, 16u, r->d[7], 0x4u);
    /* 0x09A49E bne.w $9a464 */
    if (!(flags & FLAG_Z)) {
        goto L_09A464;
    }
    /* 0x09A4A2 move.w (a7)+, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
    r->a[7] += 2u;
    /* 0x09A4A4 rts */
    r->a[7] += 4u;
    return 0;
}
