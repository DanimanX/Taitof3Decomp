/* ROM 0x0961DE: Multi-part boss/craft init and state-machine tick. */
#include "gl_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t v)
{
    return (reg & 0xFFFFFF00u) | v;
}

static uint32_t divs_word(uint32_t reg, uint16_t div)
{
    int32_t n = (int32_t)reg;
    int32_t d = (int16_t)div;
    if (d == 0 || (n == INT32_MIN && d == -1))
        return reg;
    int32_t q = n / d;
    if (q < INT16_MIN || q > INT16_MAX)
        return reg;
    return ((uint32_t)(uint16_t)(n % d) << 16) | (uint16_t)q;
}

/* ROM 0x0972CE: Initialize 6 fixed-step deltas at A4+0xA8..0xB2. */
static int sGl_0972CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    /* 0x0972CE..0x0972DE */
    d0 = divs_word(0x6515u - 0xCB90u, 0x3Fu);
    wr16(m, a4 + 0xA8u, (uint16_t)d0);
    /* 0x0972E2..0x0972F2 */
    d0 = divs_word(0x4D25u - 0xEA65u, 0x3Fu);
    wr16(m, a4 + 0xAAu, (uint16_t)d0);
    /* 0x0972F6..0x097306 */
    d0 = divs_word(0x2E0Fu - 0x0F07u, 0x3Fu);
    wr16(m, a4 + 0xACu, (uint16_t)d0);
    /* 0x09730A..0x09731A */
    d0 = divs_word(0x2A33u - 0x10C2u, 0x3Fu);
    wr16(m, a4 + 0xAEu, (uint16_t)d0);
    /* 0x09731E..0x09732E */
    d0 = divs_word(0x2266u - 0x0CA3u, 0x3Fu);
    wr16(m, a4 + 0xB0u, (uint16_t)d0);
    /* 0x097332..0x097342 */
    d0 = divs_word(0x1B33u - 0x083Du, 0x3Fu);
    wr16(m, a4 + 0xB2u, (uint16_t)d0);

    r->d[0] = d0;
    /* 0x097346 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x097510: Draw 7-part articulated body and cull if offscreen. */
static int sGl_097510(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp;

    /* 0x097510 tst.w $108(a4) */
    /* 0x097514 bne.w $976a4 */
    if ((int16_t)rd16(m, a4 + 0x108u) != 0)
        goto loc_0976A4;
    /* 0x097518 tst.w $ca(a4) */
    /* 0x09751C bmi.b $97522 */
    if ((int16_t)rd16(m, a4 + 0xCAu) >= 0) {
        /* 0x09751E jsr $976a6(pc) */
        push_long(m, r, 0x097522u);
        if (Gl_0976A6(m, r) < 0)
            return -1;
    }
    /* 0x097522 move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    /* 0x097526 tst.w $3a(a4) */
    /* 0x09752A bmi.b $97534 */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {
        /* 0x09752C subq.w #$1, $3a(a4) */
        int16_t v = (int16_t)(rd16(m, a4 + 0x3Au) - 1u);
        wr16(m, a4 + 0x3Au, (uint16_t)v);
        /* 0x097530 bmi.b $97534 */
        if (v >= 0) {
            /* 0x097532 moveq #$2, d3 */
            r->d[3] = 2u;
        }
    }
    /* 0x097534 movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0xCu);
    r->d[2] = rd32(m, a4 + 0x10u);
    /* 0x09753A moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x09753C movem.l d0-d5, -(a7) */
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    sp = r->a[7];

    /* 0x097540 move.b $c6(a4), d5 */
    r->d[5] = set_byte(r->d[5], rd8(m, a4 + 0xC6u));
    /* 0x097544 lea.l $c1398.l, a0 */
    r->a[0] = 0x0C1398u;
    /* 0x09754A jsr $2dd84.l */
    push_long(m, r, 0x097550u);
    if (Gl_02DD84(m, r) < 0)
        return -1;
    /* 0x097550 move.w d0, $24(a4) */
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    /* 0x097554 move.w d1, $26(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

    /* 0x097558 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, sp);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 0xCu);
    r->d[4] = rd32(m, sp + 0x10u);
    r->d[5] = rd32(m, sp + 0x14u);
    /* 0x09755C add.l $9c(a4), d0 */
    r->d[0] += rd32(m, a4 + 0x9Cu);
    /* 0x097560 add.l $a0(a4), d1 */
    r->d[1] += rd32(m, a4 + 0xA0u);
    /* 0x097564 subi.l #$e00, d1 */
    r->d[1] -= 0xE00u;
    /* 0x09756A move.b $c4(a4), d5 */
    r->d[5] = set_byte(r->d[5], rd8(m, a4 + 0xC4u));
    /* 0x09756E addq.w #$4, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] + 4u);
    /* 0x097570 lea.l $c1338.l, a0 */
    r->a[0] = 0x0C1338u;
    /* 0x097576 jsr $2de44.l */
    push_long(m, r, 0x09757Cu);
    if (Gl_02DE44(m, r) < 0)
        return -1;

    /* 0x09757C movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, sp);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 0xCu);
    r->d[4] = rd32(m, sp + 0x10u);
    r->d[5] = rd32(m, sp + 0x14u);
    /* 0x097580 sub.l $9c(a4), d0 */
    r->d[0] -= rd32(m, a4 + 0x9Cu);
    /* 0x097584 add.l $a0(a4), d1 */
    r->d[1] += rd32(m, a4 + 0xA0u);
    /* 0x097588 subi.l #$e00, d1 */
    r->d[1] -= 0xE00u;
    /* 0x09758E move.b $c4(a4), d5 */
    r->d[5] = set_byte(r->d[5], rd8(m, a4 + 0xC4u));
    /* 0x097592 addq.w #$4, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] + 4u);
    /* 0x097594 lea.l $c12d8.l, a0 */
    r->a[0] = 0x0C12D8u;
    /* 0x09759A jsr $2de44.l */
    push_long(m, r, 0x0975A0u);
    if (Gl_02DE44(m, r) < 0)
        return -1;

    /* 0x0975A0 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, sp);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 0xCu);
    r->d[4] = rd32(m, sp + 0x10u);
    r->d[5] = rd32(m, sp + 0x14u);
    /* 0x0975A4 add.l $94(a4), d0 */
    r->d[0] += rd32(m, a4 + 0x94u);
    /* 0x0975A8 add.l $98(a4), d1 */
    r->d[1] += rd32(m, a4 + 0x98u);
    /* 0x0975AC subi.l #$e00, d1 */
    r->d[1] -= 0xE00u;
    /* 0x0975B2 move.b $c4(a4), d5 */
    r->d[5] = set_byte(r->d[5], rd8(m, a4 + 0xC4u));
    /* 0x0975B6 addq.w #$2, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] + 2u);
    /* 0x0975B8 lea.l $c1338.l, a0 */
    r->a[0] = 0x0C1338u;
    /* 0x0975BE jsr $2de44.l */
    push_long(m, r, 0x0975C4u);
    if (Gl_02DE44(m, r) < 0)
        return -1;

    /* 0x0975C4 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, sp);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 0xCu);
    r->d[4] = rd32(m, sp + 0x10u);
    r->d[5] = rd32(m, sp + 0x14u);
    /* 0x0975C8 sub.l $94(a4), d0 */
    r->d[0] -= rd32(m, a4 + 0x94u);
    /* 0x0975CC add.l $98(a4), d1 */
    r->d[1] += rd32(m, a4 + 0x98u);
    /* 0x0975D0 subi.l #$e00, d1 */
    r->d[1] -= 0xE00u;
    /* 0x0975D6 move.b $c4(a4), d5 */
    r->d[5] = set_byte(r->d[5], rd8(m, a4 + 0xC4u));
    /* 0x0975DA addq.w #$2, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] + 2u);
    /* 0x0975DC lea.l $c12d8.l, a0 */
    r->a[0] = 0x0C12D8u;
    /* 0x0975E2 jsr $2de44.l */
    push_long(m, r, 0x0975E8u);
    if (Gl_02DE44(m, r) < 0)
        return -1;

    /* 0x0975E8 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, sp);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 0xCu);
    r->d[4] = rd32(m, sp + 0x10u);
    r->d[5] = rd32(m, sp + 0x14u);
    /* 0x0975EC add.l $8c(a4), d0 */
    r->d[0] += rd32(m, a4 + 0x8Cu);
    /* 0x0975F0 add.l $90(a4), d1 */
    r->d[1] += rd32(m, a4 + 0x90u);
    /* 0x0975F4 subi.l #$e00, d1 */
    r->d[1] -= 0xE00u;
    /* 0x0975FA move.b $c4(a4), d5 */
    r->d[5] = set_byte(r->d[5], rd8(m, a4 + 0xC4u));
    /* 0x0975FE lea.l $c1338.l, a0 */
    r->a[0] = 0x0C1338u;
    /* 0x097604 jsr $2de44.l */
    push_long(m, r, 0x09760Au);
    if (Gl_02DE44(m, r) < 0)
        return -1;

    /* 0x09760A movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, sp);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 0xCu);
    r->d[4] = rd32(m, sp + 0x10u);
    r->d[5] = rd32(m, sp + 0x14u);
    /* 0x09760E sub.l $8c(a4), d0 */
    r->d[0] -= rd32(m, a4 + 0x8Cu);
    /* 0x097612 add.l $90(a4), d1 */
    r->d[1] += rd32(m, a4 + 0x90u);
    /* 0x097616 subi.l #$e00, d1 */
    r->d[1] -= 0xE00u;
    /* 0x09761C move.b $c4(a4), d5 */
    r->d[5] = set_byte(r->d[5], rd8(m, a4 + 0xC4u));
    /* 0x097620 lea.l $c12d8.l, a0 */
    r->a[0] = 0x0C12D8u;
    /* 0x097626 jsr $2de44.l */
    push_long(m, r, 0x09762Cu);
    if (Gl_02DE44(m, r) < 0)
        return -1;

    /* 0x09762C movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, sp);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 0xCu);
    r->d[4] = rd32(m, sp + 0x10u);
    r->d[5] = rd32(m, sp + 0x14u);
    /* 0x097630 add.l $84(a4), d0 */
    r->d[0] += rd32(m, a4 + 0x84u);
    /* 0x097634 add.l $88(a4), d1 */
    r->d[1] += rd32(m, a4 + 0x88u);
    /* 0x097638 subi.l #$e00, d1 */
    r->d[1] -= 0xE00u;
    /* 0x09763E move.b $c2(a4), d5 */
    r->d[5] = set_byte(r->d[5], rd8(m, a4 + 0xC2u));
    /* 0x097642 lea.l $c12ae.l, a0 */
    r->a[0] = 0x0C12AEu;
    /* 0x097648 jsr $2de44.l */
    push_long(m, r, 0x09764Eu);
    if (Gl_02DE44(m, r) < 0)
        return -1;

    /* 0x09764E movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, sp);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 0xCu);
    r->d[4] = rd32(m, sp + 0x10u);
    r->d[5] = rd32(m, sp + 0x14u);
    /* 0x097652 sub.l $84(a4), d0 */
    r->d[0] -= rd32(m, a4 + 0x84u);
    /* 0x097656 add.l $88(a4), d1 */
    r->d[1] += rd32(m, a4 + 0x88u);
    /* 0x09765A subi.l #$e00, d1 */
    r->d[1] -= 0xE00u;
    /* 0x097660 move.b $c2(a4), d5 */
    r->d[5] = set_byte(r->d[5], rd8(m, a4 + 0xC2u));
    /* 0x097664 lea.l $c1284.l, a0 */
    r->a[0] = 0x0C1284u;
    /* 0x09766A jsr $2de44.l */
    push_long(m, r, 0x097670u);
    if (Gl_02DE44(m, r) < 0)
        return -1;

    /* 0x097670 movem.l (a7)+, d0-d5 */
    r->d[0] = rd32(m, sp);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 0xCu);
    r->d[4] = rd32(m, sp + 0x10u);
    r->d[5] = rd32(m, sp + 0x14u);
    r->a[7] = sp + 0x18u;

    /* 0x097674 move.b $c0(a4), d5 */
    r->d[5] = set_byte(r->d[5], rd8(m, a4 + 0xC0u));
    /* 0x097678 lea.l $c126a.l, a0 */
    r->a[0] = 0x0C126Au;
    /* 0x09767E jsr $2dd84.l */
    push_long(m, r, 0x097684u);
    if (Gl_02DD84(m, r) < 0)
        return -1;

    /* 0x097684 move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x24u));
    /* 0x097688 move.w $26(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x26u));
    /* 0x09768C addi.w #$d8, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0xD8u);
    /* 0x097690 cmpi.w #$1b0, d0 */
    /* 0x097694 bhi.w $979f0 */
    if ((uint16_t)r->d[0] > 0x1B0u) {
        /* 0x0979F0 clr.w (a4) */
        wr16(m, a4, 0u);
        /* 0x0979F2 rts */
        r->a[7] += 4u;
        return 0;
    }
    /* 0x097698 addi.w #$120, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0x120u);
    /* 0x09769C cmpi.w #$240, d1 */
    /* 0x0976A0 bhi.w $979f0 */
    if ((uint16_t)r->d[1] > 0x240u) {
        /* 0x0979F0 clr.w (a4) */
        wr16(m, a4, 0u);
        /* 0x0979F2 rts */
        r->a[7] += 4u;
        return 0;
    }
loc_0976A4:
    /* 0x0976A4 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x03A3B8: Allocate and initialize a $180-byte effect slot. */
static int sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[7]);
    wr8(m, r->a[5] + 0x6209u, (uint8_t)~rd8(m, r->a[5] + 0x6209u));
    if ((int8_t)rd8(m, r->a[5] + 0x6209u) < 0) {
        r->a[1] = 0x418A08u;
        r->d[7] = set_word(r->d[7], 0x2Fu);
        do {
            r->a[1] -= 0x180u;
            if ((uint16_t)rd16(m, r->a[1]) == 0u)
                goto found_slot;
            r->d[7] = set_word(r->d[7], r->d[7] - 1u);
        } while ((uint16_t)r->d[7] != 0xFFFFu);
    } else {
        r->a[1] = 0x414208u;
        r->d[7] = set_word(r->d[7], 0x2Fu);
        do {
            if ((uint16_t)rd16(m, r->a[1]) == 0u)
                goto found_slot;
            r->a[1] += 0x180u;
            r->d[7] = set_word(r->d[7], r->d[7] - 1u);
        } while ((uint16_t)r->d[7] != 0xFFFFu);
    }
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = 0u;
    r->a[7] += 4u;
    return 0;

found_slot:
    wr16(m, r->a[1], (uint16_t)r->d[3]);
    wr32(m, r->a[1] + 4u, rd32(m, 0x3904Cu + (uint32_t)(int32_t)(int16_t)r->d[3] * 4u));
    wr32(m, r->a[1] + 8u, r->d[0]);
    wr32(m, r->a[1] + 0xCu, r->d[1]);
    wr32(m, r->a[1] + 0x10u, r->d[2]);
    wr32(m, r->a[1] + 0x40u, r->d[4]);
    wr32(m, r->a[1] + 0x3Cu, 0u);
    wr16(m, r->a[1] + 0x34u, 0u);
    wr16(m, r->a[1] + 0x3Au, 0u);
    wr16(m, r->a[1] + 0x24u, 0x7FFu);
    wr16(m, r->a[1] + 0x26u, 0x7FFu);
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x03BBAA: Spawn child effect slot (type 0xB) attached to A4+0x8. */
static int sGl_03BBAA(const f3mem_t *m, f3regs_t *r)
{
    /* 0x03BBAA move.l $46(a4), d4 */
    r->d[4] = rd32(m, r->a[4] + 0x46u);
    /* 0x03BBAE move.w d0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);
    /* 0x03BBB0 moveq #$b, d3 */
    r->d[3] = 0xBu;
    /* 0x03BBB2 jsr $3a3b8.l */
    push_long(m, r, 0x03BBB8u);
    if (sGl_03A3B8(m, r) < 0)
        return -1;
    /* 0x03BBB8 beq.b $3bbc6 */
    if (r->a[1] != 0u) {
        /* 0x03BBBA move.l a0, $64(a1) */
        wr32(m, r->a[1] + 0x64u, r->a[0]);
        /* 0x03BBBE lea.l $8(a4), a0 */
        r->a[0] = r->a[4] + 8u;
        /* 0x03BBC2 move.l a0, $60(a1) */
        wr32(m, r->a[1] + 0x60u, r->a[0]);
    }
    /* 0x03BBC6 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x096A60: Spawn thruster effect and ease velocity toward stop. */
static int sGl_096A60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;

    /* 0x096A60 tst.w $cc(a4) */
    /* 0x096A64 bne.w $96a80 */
    if ((int16_t)rd16(m, a4 + 0xCCu) != 0)
        goto loc_096A80;
    /* 0x096A68 clr.w d0 */
    r->d[0] = set_word(r->d[0], 0u);
    /* 0x096A6A lea.l $96ac8(pc), a0 */
    r->a[0] = 0x096AC8u;
    /* 0x096A6E nop */
    /* 0x096A70 jsr $3bbaa.l */
    push_long(m, r, 0x096A76u);
    if (sGl_03BBAA(m, r) < 0)
        return -1;
    /* 0x096A76 clr.w $76(a4) */
    wr16(m, a4 + 0x76u, 0u);
    /* 0x096A7A move.w #$1, $cc(a4) */
    wr16(m, a4 + 0xCCu, 1u);

loc_096A80:
    /* 0x096A80 move.l $18(a4), d0 */
    d0 = rd32(m, a4 + 0x18u);
    /* 0x096A84 move.l d0, d1 */
    d1 = d0;
    /* 0x096A86 asr.l #$5, d1 */
    d1 = (uint32_t)((int32_t)d1 >> 5);
    /* 0x096A88 sub.l d1, d0 */
    d0 -= d1;
    /* 0x096A8A move.l d0, $18(a4) */
    wr32(m, a4 + 0x18u, d0);
    /* 0x096A8E add.l d0, $8(a4) */
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + d0);

    /* 0x096A92 move.l $1c(a4), d0 */
    d0 = rd32(m, a4 + 0x1Cu);
    /* 0x096A96 move.l d0, d1 */
    d1 = d0;
    /* 0x096A98 asr.l #$5, d1 */
    d1 = (uint32_t)((int32_t)d1 >> 5);
    /* 0x096A9A sub.l d1, d0 */
    d0 -= d1;
    /* 0x096A9C move.l d0, $1c(a4) */
    wr32(m, a4 + 0x1Cu, d0);
    /* 0x096AA0 add.l d0, $c(a4) */
    wr32(m, a4 + 0xCu, rd32(m, a4 + 0xCu) + d0);

    r->d[0] = d0;
    r->d[1] = d1;

    /* 0x096AA4 cmpi.w #$2d, $76(a4) */
    /* 0x096AAA bne.b $96ab2 */
    if ((int16_t)rd16(m, a4 + 0x76u) == 0x2D) {
        /* 0x096AAC move.w #$1, $108(a4) */
        wr16(m, a4 + 0x108u, 1u);
    }
    /* 0x096AB2 addq.w #$1, $76(a4) */
    wr16(m, a4 + 0x76u, rd16(m, a4 + 0x76u) + 1u);
    /* 0x096AB6 cmpi.w #$36, $76(a4) */
    /* 0x096ABC bne.b $96ac6 */
    if ((int16_t)rd16(m, a4 + 0x76u) == 0x36) {
        /* 0x096ABE jsr $5948.l (no capture reaches it yet, not counted) */
        return -1;
    }
    /* 0x096AC6 rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_0961DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;
    uint32_t target;

    /* 0x0961DE clr.l $3c(a4) */
    wr32(m, a4 + 0x3Cu, 0u);
    /* 0x0961E2 clr.w $38(a4) */
    wr16(m, a4 + 0x38u, 0u);
    /* 0x0961E6 move.l -$7f0a(a5), d0 */
    d0 = rd32(m, r->a[5] - 0x7F0Au);
    /* 0x0961EA andi.l #$ffff, d0 */
    d0 &= 0xFFFFu;
    /* 0x0961F0 move.l d0, d1 */
    d1 = d0;
    /* 0x0961F2 lsr.l #$3, d1 */
    d1 >>= 3u;
    /* 0x0961F4 sub.l d1, d0 */
    d0 -= d1;
    /* 0x0961F6 asr.l #$2, d0 */
    d0 = (uint32_t)((int32_t)d0 >> 2);
    /* 0x0961F8 subi.l #$1c00, d0 */
    d0 -= 0x1C00u;
    /* 0x0961FE add.l -$2968(a5), d0 */
    d0 += rd32(m, r->a[5] - 0x2968u);
    /* 0x096202 move.l d0, $8(a4) */
    wr32(m, a4 + 8u, d0);
    /* 0x096206 move.l #$11800, $c(a4) */
    wr32(m, a4 + 0xCu, 0x11800u);
    /* 0x09620E move.l #$0, $10(a4) */
    wr32(m, a4 + 0x10u, 0u);
    /* 0x096216 move.w #$ffff, $60(a4) */
    wr16(m, a4 + 0x60u, 0xFFFFu);
    /* 0x09621C move.w #$78, $70(a4) */
    wr16(m, a4 + 0x70u, 0x78u);
    r->d[0] = d0;
    r->d[1] = d1;
    /* 0x096222 jsr $972ce(pc) */
    push_long(m, r, 0x096226u);
    if (sGl_0972CE(m, r) < 0)
        return -1;
    /* 0x096226 clr.w $a4(a4) */
    wr16(m, a4 + 0xA4u, 0u);
    /* 0x09622A move.w #$1, $a6(a4) */
    wr16(m, a4 + 0xA6u, 1u);
    /* 0x096230 clr.w $76(a4) */
    wr16(m, a4 + 0x76u, 0u);
    /* 0x096234 clr.w $c8(a4) */
    wr16(m, a4 + 0xC8u, 0u);
    /* 0x096238 clr.l $d0(a4) */
    wr32(m, a4 + 0xD0u, 0u);
    /* 0x09623C clr.w $ca(a4) */
    wr16(m, a4 + 0xCAu, 0u);
    /* 0x096240 clr.w $6a(a4) */
    wr16(m, a4 + 0x6Au, 0u);
    /* 0x096244 clr.w $cc(a4) */
    wr16(m, a4 + 0xCCu, 0u);
    /* 0x096248 clr.l $e8(a4) */
    wr32(m, a4 + 0xE8u, 0u);
    /* 0x09624C clr.w $ec(a4) */
    wr16(m, a4 + 0xECu, 0u);
    /* 0x096250 clr.b $75(a4) */
    wr8(m, a4 + 0x75u, 0u);
    /* 0x096254 clr.w $ce(a4) */
    wr16(m, a4 + 0xCEu, 0u);
    /* 0x096258 clr.w $102(a4) */
    wr16(m, a4 + 0x102u, 0u);
    /* 0x09625C clr.w $108(a4) */
    wr16(m, a4 + 0x108u, 0u);
    /* 0x096260 move.w #$ffff, $104(a4) */
    wr16(m, a4 + 0x104u, 0xFFFFu);
    /* 0x096266 move.l #$20000, $d4(a4) */
    wr32(m, a4 + 0xD4u, 0x20000u);
    /* 0x09626E move.b $41(a4), d0 */
    r->d[0] = set_byte(r->d[0], rd8(m, a4 + 0x41u));
    /* 0x096272 andi.b #$1, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)r->d[0] & 1u);
    /* 0x096276 ext.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)r->d[0]);
    /* 0x096278 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + r->d[0]);
    /* 0x09627A add.w d0, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + r->d[0]);
    /* 0x09627C move.w d0, $10a(a4) */
    wr16(m, a4 + 0x10Au, (uint16_t)r->d[0]);
    /* 0x096280 move.l #$96288, $4(a4) */
    wr32(m, a4 + 4u, 0x096288u);

    /* 0x096288 move.w $10a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x10Au));
    /* 0x09628C movea.l $962b8(pc, d0.w), a0 */
    r->a[0] = rd32(m, 0x0962B8u + (int32_t)(int16_t)r->d[0]);
    /* 0x096290 move.w $ca(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0xCAu));
    /* 0x096294 move.w (a0, d0.w * 2), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (int32_t)(int16_t)r->d[0] * 2));
    /* 0x096298 lea.l $962c0(pc), a0 */
    r->a[0] = 0x0962C0u;
    /* 0x09629C nop */
    /* 0x09629E movea.l (a0, d0.w * 4), a0 */
    target = rd32(m, r->a[0] + (int32_t)(int16_t)r->d[0] * 4);
    r->a[0] = target;
    /* 0x0962A2 jsr (a0) */
    push_long(m, r, 0x0962A4u);
    if (target == 0x096A60u) {
        if (sGl_096A60(m, r) < 0)
            return -1;
    } else if (target == 0x096732u) {
        if (Gl_096732(m, r) < 0)
            return -1;
    } else if (target == 0x0969BCu) {
        if (Gl_0969BC(m, r) < 0)
            return -1;
    } else {
        return -1;
    }
    /* 0x0962A4 jsr $97348(pc) */
    push_long(m, r, 0x0962A8u);
    if (Gl_097348(m, r) < 0)
        return -1;
    /* 0x0962A8 jsr $974a2(pc) */
    push_long(m, r, 0x0962ACu);
    if (Gl_0974A2(m, r) < 0)
        return -1;
    /* 0x0962AC move.w $a4(a4), $a6(a4) */
    wr16(m, a4 + 0xA6u, rd16(m, a4 + 0xA4u));
    /* 0x0962B2 bra.w $97510 */
    return sGl_097510(m, r);
}
