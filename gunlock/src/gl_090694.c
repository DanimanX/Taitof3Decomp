#include "gl_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t value)
{
    return (reg & 0xFFFFFF00u) | value;
}

/* ROM 0x090694: Fire mirrored boss emitters at a table-selected angle. */
int Gl_090694(const f3mem_t *m, f3regs_t *r)
{
    /* 0x090694 movem.w d0-d1, -(a7) */
    r->a[7] -= 4u;
    wr16(m, r->a[7], r->d[0]);
    wr16(m, r->a[7] + 2u, r->d[1]);
    /* 0x090698 move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x09069C move.w $26(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u));
    /* 0x0906A0 move.l $10(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x0906A4 subi.w #$2c, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - 0x2Cu);
    /* 0x0906A8 addi.w #$14, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0x14u);
    /* 0x0906AC subi.l #$200, d2 */
    r->d[2] = r->d[2] - 0x200u;
    /* 0x0906B2 move.l #$1070005, d4 */
    r->d[4] = 0x1070005u;
    /* 0x0906B8 movem.w (a7), d5-d6 */
    r->d[5] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
    r->d[6] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    /* 0x0906BC move.b $90710(pc, d5.w), d5 */
    r->d[5] = set_byte(r->d[5], rd8(m, 0x90710u + (uint32_t)(int32_t)(int16_t)r->d[5]));
    /* 0x0906C0 andi.b #$7, d6 */
    r->d[6] = set_byte(r->d[6], r->d[6] & 7u);
    /* 0x0906C4 subq.b #$4, d6 */
    r->d[6] = set_byte(r->d[6], r->d[6] - 4u);
    /* 0x0906C6 add.b d6, d5 */
    r->d[5] = set_byte(r->d[5], r->d[5] + r->d[6]);
    /* 0x0906C8 jsr $48bf0.l */
    push_long(m, r, 0x906CEu);
    if (Gl_048BF0(m, r) < 0)
        return -1;
    /* 0x0906CE move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x0906D2 move.w $26(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u));
    /* 0x0906D6 move.l $10(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x0906DA addi.w #$2c, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x2Cu);
    /* 0x0906DE addi.w #$14, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0x14u);
    /* 0x0906E2 subi.l #$200, d2 */
    r->d[2] = r->d[2] - 0x200u;
    /* 0x0906E8 move.l #$1070005, d4 */
    r->d[4] = 0x1070005u;
    /* 0x0906EE movem.w (a7), d5-d6 */
    r->d[5] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
    r->d[6] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    /* 0x0906F2 move.b $90710(pc, d5.w), d5 */
    r->d[5] = set_byte(r->d[5], rd8(m, 0x90710u + (uint32_t)(int32_t)(int16_t)r->d[5]));
    /* 0x0906F6 neg.b d5 */
    r->d[5] = set_byte(r->d[5], 0u - r->d[5]);
    /* 0x0906F8 addi.b #$80, d5 */
    r->d[5] = set_byte(r->d[5], r->d[5] + 0x80u);
    /* 0x0906FC andi.b #$7, d6 */
    r->d[6] = set_byte(r->d[6], r->d[6] & 7u);
    /* 0x090700 subq.b #$4, d6 */
    r->d[6] = set_byte(r->d[6], r->d[6] - 4u);
    /* 0x090702 add.b d6, d5 */
    r->d[5] = set_byte(r->d[5], r->d[5] + r->d[6]);
    /* 0x090704 jsr $48bf0.l */
    push_long(m, r, 0x9070Au);
    if (Gl_048BF0(m, r) < 0)
        return -1;
    /* 0x09070A movem.w (a7)+, d0-d1 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->a[7] += 4u;
    /* 0x09070E rts */
    r->a[7] += 4u;
    return 0;
}
