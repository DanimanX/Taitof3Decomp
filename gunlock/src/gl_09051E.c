#include "gl_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t value)
{
    return (reg & 0xFFFFFF00u) | value;
}

static uint32_t rotate_right(uint32_t value, uint32_t count)
{
    count &= 31u;
    return (value >> count) | (value << ((32u - count) & 31u));
}

static uint32_t divide_unsigned(uint32_t reg, uint16_t divisor)
{
    if (divisor == 0 || reg / divisor > UINT16_MAX)
        return reg;
    return ((reg % divisor) << 16) | (uint16_t)(reg / divisor);
}

/* ROM 0x09051E: Aim and fire the two boss emitters with angular variation. */
int Gl_09051E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x09051E movea.l $160(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x160u);
    /* 0x090522 move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 8u);
    /* 0x090526 move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x09052A subi.l #$3700, d0 */
    r->d[0] = r->d[0] - 0x3700u;
    /* 0x090530 addi.l #$1900, d1 */
    r->d[1] = r->d[1] + 0x1900u;
    /* 0x090536 move.l $8(a0), d2 */
    r->d[2] = rd32(m, r->a[0] + 8u);
    /* 0x09053A move.l $c(a0), d3 */
    r->d[3] = rd32(m, r->a[0] + 0xCu);
    /* 0x09053E jsr $afa4.l */
    push_long(m, r, 0x90544u);
    if (Gl_00AFA4(m, r) < 0)
        return -1;
    /* 0x090544 cmp2.b $9068e(pc), d0 */
    /* 0x09054A nop */
    /* 0x09054C bcc.b $90560 */
    if ((int8_t)(r->d[0]) >= (int8_t)rd8(m, 0x90690u) && (int8_t)(r->d[0]) <= (int8_t)rd8(m, 0x90691u))
        goto loc_090560;
    /* 0x09054E move.b d0, d1 */
    r->d[1] = set_byte(r->d[1], r->d[0]);
    /* 0x090550 addi.b #$30, d1 */
    r->d[1] = set_byte(r->d[1], r->d[1] + 0x30u);
    /* 0x090554 move.b #$c0, d0 */
    r->d[0] = set_byte(r->d[0], 0xC0u);
    /* 0x090558 tst.b d1 */
    /* 0x09055A bmi.b $90560 */
    if ((int8_t)(r->d[1]) < 0)
        goto loc_090560;
    /* 0x09055C move.b #$0, d0 */
    r->d[0] = set_byte(r->d[0], 0u);
loc_090560:
    /* 0x090560 move.b d0, d5 */
    r->d[5] = set_byte(r->d[5], r->d[0]);
    /* 0x090562 move.l -$7f0a(a5), d0 */
    r->d[0] = rd32(m, r->a[5] - 0x7F0Au);
    /* 0x090566 move.l d0, d4 */
    r->d[4] = r->d[0];
    /* 0x090568 andi.l #$ff, d4 */
    r->d[4] = r->d[4] & 0xFFu;
    /* 0x09056E divu.w #$4, d4 */
    r->d[4] = divide_unsigned(r->d[4], 4u);
    /* 0x090572 clr.w d4 */
    r->d[4] = set_word(r->d[4], 0u);
    /* 0x090574 swap d4 */
    r->d[4] = rotate_right(r->d[4], 16u);
    /* 0x090576 addi.l #$1070002, d4 */
    r->d[4] = r->d[4] + 0x1070002u;
    /* 0x09057C move.w d4, $178(a4) */
    wr16(m, r->a[4] + 0x178u, r->d[4]);
    /* 0x090580 cmpi.b #$5, d4 */
    /* 0x090584 bge.b $905b4 */
    if ((int8_t)(r->d[4]) >= (int8_t)(5u))
        goto loc_0905B4;
    /* 0x090586 moveq #$0, d3 */
    r->d[3] = 0u;
loc_090588:
    /* 0x090588 ror.l #$3, d0 */
    r->d[0] = rotate_right(r->d[0], 3u);
    /* 0x09058A move.l d0, d1 */
    r->d[1] = r->d[0];
    /* 0x09058C andi.b #$1f, d1 */
    r->d[1] = set_byte(r->d[1], r->d[1] & 0x1Fu);
    /* 0x090590 cmpi.w #$3, d3 */
    /* 0x090594 beq.b $905aa */
    if ((int16_t)(r->d[3]) == (int16_t)(3u))
        goto loc_0905AA;
    /* 0x090596 move.b d1, d2 */
    r->d[2] = set_byte(r->d[2], r->d[1]);
    /* 0x090598 sub.b $21e(a4), d2 */
    r->d[2] = set_byte(r->d[2], r->d[2] - rd8(m, r->a[4] + 0x21Eu));
    /* 0x09059C addi.b #$a, d2 */
    r->d[2] = set_byte(r->d[2], r->d[2] + 0xAu);
    /* 0x0905A0 cmpi.b #$14, d2 */
    /* 0x0905A4 bhi.b $905aa */
    if ((uint8_t)(r->d[2]) > (uint8_t)(0x14u))
        goto loc_0905AA;
    /* 0x0905A6 addq.w #$1, d3 */
    r->d[3] = set_word(r->d[3], r->d[3] + 1u);
    /* 0x0905A8 bra.b $90588 */
    goto loc_090588;
loc_0905AA:
    /* 0x0905AA move.b d1, $21e(a4) */
    wr8(m, r->a[4] + 0x21Eu, r->d[1]);
    /* 0x0905AE subi.b #$f, d1 */
    r->d[1] = set_byte(r->d[1], r->d[1] - 0xFu);
    /* 0x0905B2 add.b d1, d5 */
    r->d[5] = set_byte(r->d[5], r->d[5] + r->d[1]);
loc_0905B4:
    /* 0x0905B4 move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x0905B8 move.w $26(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u));
    /* 0x0905BC move.l $10(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x0905C0 subi.w #$2c, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - 0x2Cu);
    /* 0x0905C4 addi.w #$14, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0x14u);
    /* 0x0905C8 subi.l #$200, d2 */
    r->d[2] = r->d[2] - 0x200u;
    /* 0x0905CE jsr $48bf0.l */
    push_long(m, r, 0x905D4u);
    if (Gl_048BF0(m, r) < 0)
        return -1;
    /* 0x0905D4 movea.l $164(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x164u);
    /* 0x0905D8 move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 8u);
    /* 0x0905DC move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x0905E0 addi.l #$3700, d0 */
    r->d[0] = r->d[0] + 0x3700u;
    /* 0x0905E6 addi.l #$1900, d1 */
    r->d[1] = r->d[1] + 0x1900u;
    /* 0x0905EC move.l $8(a0), d2 */
    r->d[2] = rd32(m, r->a[0] + 8u);
    /* 0x0905F0 move.l $c(a0), d3 */
    r->d[3] = rd32(m, r->a[0] + 0xCu);
    /* 0x0905F4 jsr $afa4.l */
    push_long(m, r, 0x905FAu);
    if (Gl_00AFA4(m, r) < 0)
        return -1;
    /* 0x0905FA cmp2.b $90690(pc), d0 */
    /* 0x090600 nop */
    /* 0x090602 bcc.b $90616 */
    if ((int8_t)(r->d[0]) >= (int8_t)rd8(m, 0x90692u) && (int8_t)(r->d[0]) <= (int8_t)rd8(m, 0x90693u))
        goto loc_090616;
    /* 0x090604 move.b d0, d1 */
    r->d[1] = set_byte(r->d[1], r->d[0]);
    /* 0x090606 addi.b #$40, d1 */
    r->d[1] = set_byte(r->d[1], r->d[1] + 0x40u);
    /* 0x09060A move.b #$80, d0 */
    r->d[0] = set_byte(r->d[0], 0x80u);
    /* 0x09060E tst.b d1 */
    /* 0x090610 bmi.b $90616 */
    if ((int8_t)(r->d[1]) < 0)
        goto loc_090616;
    /* 0x090612 move.b #$c0, d0 */
    r->d[0] = set_byte(r->d[0], 0xC0u);
loc_090616:
    /* 0x090616 move.b d0, d5 */
    r->d[5] = set_byte(r->d[5], r->d[0]);
    /* 0x090618 move.l -$7f0a(a5), d0 */
    r->d[0] = rd32(m, r->a[5] - 0x7F0Au);
    /* 0x09061C ror.l #$5, d0 */
    r->d[0] = rotate_right(r->d[0], 5u);
    /* 0x09061E swap d0 */
    r->d[0] = rotate_right(r->d[0], 16u);
    /* 0x090620 move.l d0, d4 */
    r->d[4] = r->d[0];
    /* 0x090622 andi.l #$ff, d4 */
    r->d[4] = r->d[4] & 0xFFu;
    /* 0x090628 divu.w #$4, d4 */
    r->d[4] = divide_unsigned(r->d[4], 4u);
    /* 0x09062C clr.w d4 */
    r->d[4] = set_word(r->d[4], 0u);
    /* 0x09062E swap d4 */
    r->d[4] = rotate_right(r->d[4], 16u);
    /* 0x090630 addi.l #$1070002, d4 */
    r->d[4] = r->d[4] + 0x1070002u;
    /* 0x090636 move.w d4, $17a(a4) */
    wr16(m, r->a[4] + 0x17Au, r->d[4]);
    /* 0x09063A cmpi.b #$5, d4 */
    /* 0x09063E bge.b $9066e */
    if ((int8_t)(r->d[4]) >= (int8_t)(5u))
        goto loc_09066E;
    /* 0x090640 moveq #$0, d3 */
    r->d[3] = 0u;
loc_090642:
    /* 0x090642 ror.l #$3, d0 */
    r->d[0] = rotate_right(r->d[0], 3u);
    /* 0x090644 move.l d0, d1 */
    r->d[1] = r->d[0];
    /* 0x090646 andi.b #$1f, d1 */
    r->d[1] = set_byte(r->d[1], r->d[1] & 0x1Fu);
    /* 0x09064A cmpi.w #$3, d3 */
    /* 0x09064E beq.b $90664 */
    if ((int16_t)(r->d[3]) == (int16_t)(3u))
        goto loc_090664;
    /* 0x090650 move.b d1, d2 */
    r->d[2] = set_byte(r->d[2], r->d[1]);
    /* 0x090652 sub.b $220(a4), d2 */
    r->d[2] = set_byte(r->d[2], r->d[2] - rd8(m, r->a[4] + 0x220u));
    /* 0x090656 addi.b #$a, d2 */
    r->d[2] = set_byte(r->d[2], r->d[2] + 0xAu);
    /* 0x09065A cmpi.b #$14, d2 */
    /* 0x09065E bhi.b $90664 */
    if ((uint8_t)(r->d[2]) > (uint8_t)(0x14u))
        goto loc_090664;
    /* 0x090660 addq.w #$1, d3 */
    r->d[3] = set_word(r->d[3], r->d[3] + 1u);
    /* 0x090662 bra.b $90642 */
    goto loc_090642;
loc_090664:
    /* 0x090664 move.b d1, $220(a4) */
    wr8(m, r->a[4] + 0x220u, r->d[1]);
    /* 0x090668 subi.b #$f, d1 */
    r->d[1] = set_byte(r->d[1], r->d[1] - 0xFu);
    /* 0x09066C add.b d1, d5 */
    r->d[5] = set_byte(r->d[5], r->d[5] + r->d[1]);
loc_09066E:
    /* 0x09066E move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x090672 move.w $26(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u));
    /* 0x090676 move.l $10(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x09067A addi.w #$2c, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x2Cu);
    /* 0x09067E addi.w #$14, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0x14u);
    /* 0x090682 subi.l #$200, d2 */
    r->d[2] = r->d[2] - 0x200u;
    /* 0x090688 jsr $48bf0.l */
    push_long(m, r, 0x9068Eu);
    if (Gl_048BF0(m, r) < 0)
        return -1;
    /* 0x09068E rts */
    r->a[7] += 4u;
    return 0;
}
