/* ROM 0x0932B4: Initialize the falling object and advance its first movement state. */
#include "gl_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t value)
{
    return (reg & 0xFFFFFF00u) | value;
}

int Gl_0932B4(const f3mem_t *m, f3regs_t *r)
{
    /* 0x09336A–0x093542 and 0x093578 are later dispatch states (no capture reaches them yet, not counted). */
    /* 0x0932B4 tst.w -$5ce4(a5) */
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE4u) != 0) /* 0x0932B8 bne.w $93424 */
        goto clear_object;
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[5] - 0x34EFu)); /* 0x0932BC move.b -$34ef(a5), d0 */
    r->d[0] = set_byte(r->d[0], r->d[0] & 0x3u); /* 0x0932C0 andi.b #$3, d0 */
    if ((uint8_t)r->d[0] == 0) /* 0x0932C4 beq.w $93424 */
        goto clear_object;
    wr32(m, r->a[4] + 0x28u, 0x800u); /* 0x0932C8 move.l #$800, $28(a4) */
    wr32(m, r->a[4] + 0x2Cu, 0x800u); /* 0x0932D0 move.l #$800, $2c(a4) */
    wr16(m, r->a[4] + 0x36u, 0x2Fu); /* 0x0932D8 move.w #$2f, $36(a4) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x5CF0u)); /* 0x0932DE move.w -$5cf0(a5), d0 */
    wr32(m, r->a[4] + 0x64u, rd32(m, 0x93274u + 4u * (int16_t)r->d[0])); /* 0x0932E2 move.l $93274(pc, d0.w), $64(a4) */
    wr16(m, r->a[4] + 0x60u, 0); /* 0x0932E8 clr.w $60(a4) */
    r->d[0] = rd32(m, r->a[5] - 0x7F0Au); /* 0x0932EC move.l -$7f0a(a5), d0 */
    r->d[0] = r->d[0] & 0x3FFu; /* 0x0932F0 andi.l #$3ff, d0 */
    r->d[0] = r->d[0] - 0x200u; /* 0x0932F6 subi.l #$200, d0 */
    wr32(m, r->a[4] + 0x18u, r->d[0]); /* 0x0932FC move.l d0, $18(a4) */
    wr32(m, r->a[4] + 0x1Cu, 0); /* 0x093300 clr.l $1c(a4) */
    wr32(m, r->a[4] + 0x20u, 0); /* 0x093304 clr.l $20(a4) */
    wr32(m, r->a[4] + 0x10u, 0x4000u); /* 0x093308 move.l #$4000, $10(a4) */
    wr32(m, r->a[4] + 0x4u, 0x93318u); /* 0x093310 move.l #$93318, $4(a4) */
    /* 0x093318 tst.w -$5ce4(a5) */
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE4u) != 0) /* 0x09331C bne.w $93424 */
        goto clear_object;
    /* 0x093320–0x093324: The launch height was just set to 0x4000. */
    r->d[0] = rd32(m, r->a[4] + 0x18u); /* 0x093326 move.l $18(a4), d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x6u; /* 0x09332A asr.l #$6, d0 */
    wr32(m, r->a[4] + 0x18u, rd32(m, r->a[4] + 0x18u) - r->d[0]); /* 0x09332C sub.l d0, $18(a4) */
    r->d[0] = rd32(m, r->a[4] + 0x64u); /* 0x093330 move.l $64(a4), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x1Cu); /* 0x093334 sub.l $1c(a4), d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x6u; /* 0x093338 asr.l #$6, d0 */
    wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) + r->d[0]); /* 0x09333A add.l d0, $1c(a4) */
    r->d[0] = rd32(m, r->a[4] + 0x18u); /* 0x09333E move.l $18(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0x1Cu); /* 0x093342 move.l $1c(a4), d1 */
    wr32(m, r->a[4] + 0x8u, rd32(m, r->a[4] + 0x8u) + r->d[0]); /* 0x093346 add.l d0, $8(a4) */
    wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]); /* 0x09334A add.l d1, $c(a4) */
    wr32(m, r->a[4] + 0x10u, rd32(m, r->a[4] + 0x10u) - 0x140u); /* 0x09334E subi.l #$140, $10(a4) */
    if ((int32_t)rd32(m, r->a[4] + 0x10u) >= 0) /* 0x093356 bpl.b $9335c */
        goto at_09335C;
    wr32(m, r->a[4] + 0x10u, 0); /* 0x093358 clr.l $10(a4) */

at_09335C:
    wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) + 0x1u); /* 0x09335C addq.w #$1, $60(a4) */
    wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) & 0x3u); /* 0x093360 andi.w #$3, $60(a4) */
    goto draw_airborne; /* 0x093366 bra.w $93544 */

clear_object:
    wr16(m, r->a[4], 0); /* 0x093424 clr.w (a4) */
    r->a[7] += 4u; /* 0x093426 rts */
    return 0;

draw_airborne:
    r->a[0] = 0xC0BCAu; /* 0x093544 lea.l $c0bca.l, a0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u); /* 0x09354A movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, r->a[4] + 0x8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x8u + 8u);
    r->d[3] = set_word(r->d[3], 0xCu); /* 0x093550 move.w #$c, d3 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x60u)); /* 0x093554 move.w $60(a4), d5 */
    push_long(m, r, 0x9355Eu); /* 0x093558 jsr $29b76.l */
    if (Gl_029B76(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], r->d[0] + 0x78u); /* 0x09355E addi.w #$78, d0 */
    /* 0x093562 cmpi.w #$f0, d0 */
    if ((uint16_t)r->d[0] > (uint16_t)0xF0u) /* 0x093566 bhi.w $93424 */
        goto clear_object;
    r->d[1] = set_word(r->d[1], r->d[1] + 0xA8u); /* 0x09356A addi.w #$a8, d1 */
    /* 0x09356E cmpi.w #$150, d1 */
    if ((uint16_t)r->d[1] > (uint16_t)0x150u) /* 0x093572 bhi.w $93424 */
        goto clear_object;
    r->a[7] += 4u; /* 0x093576 rts */
    return 0;
}
