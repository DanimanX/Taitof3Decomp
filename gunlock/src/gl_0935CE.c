/* ROM 0x0935CE: Track two anchor objects, regenerate winding path every 4 ticks, and draw. */
#include "gl_auto.h"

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

int Gl_0935CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3;
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];

    /* 0x0935CE move.w #$36, $46(a4) */
    wr16(m, a4 + 0x46u, 0x36u);
    /* 0x0935D4 movea.l $60(a4), a3 */
    a3 = rd32(m, a4 + 0x60u);
    /* 0x0935D8 movem.l $8(a4), d0-d2 */
    d0 = rd32(m, a4 + 8u);
    d1 = rd32(m, a4 + 0xCu);
    d2 = rd32(m, a4 + 0x10u);
    /* 0x0935DE sub.l $8(a3), d0 */
    d0 -= rd32(m, a3 + 8u);
    /* 0x0935E2 sub.l $c(a3), d1 */
    d1 -= rd32(m, a3 + 0xCu);
    /* 0x0935E6 sub.l $10(a3), d2 */
    d2 -= rd32(m, a3 + 0x10u);
    /* 0x0935EA movem.l d0-d2, $64(a4) */
    wr32(m, a4 + 0x64u, d0);
    wr32(m, a4 + 0x68u, d1);
    wr32(m, a4 + 0x6Cu, d2);

    /* 0x0935F0 movea.l $70(a4), a3 */
    a3 = rd32(m, a4 + 0x70u);
    /* 0x0935F4 movem.l $28(a4), d0-d2 */
    d0 = rd32(m, a4 + 0x28u);
    d1 = rd32(m, a4 + 0x2Cu);
    d2 = rd32(m, a4 + 0x30u);
    /* 0x0935FA sub.l $8(a3), d0 */
    d0 -= rd32(m, a3 + 8u);
    /* 0x0935FE sub.l $c(a3), d1 */
    d1 -= rd32(m, a3 + 0xCu);
    /* 0x093602 sub.l $10(a3), d2 */
    d2 -= rd32(m, a3 + 0x10u);
    /* 0x093606 movem.l d0-d2, $74(a4) */
    wr32(m, a4 + 0x74u, d0);
    wr32(m, a4 + 0x78u, d1);
    wr32(m, a4 + 0x7Cu, d2);

    /* 0x09360C clr.w $8c(a4) */
    wr16(m, a4 + 0x8Cu, 0u);
    /* 0x093610 clr.w $92(a4) */
    wr16(m, a4 + 0x92u, 0u);
    /* 0x093614 move.l #$9361c, $4(a4) */
    wr32(m, a4 + 4u, 0x09361Cu);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[3] = a3;

    /* 0x09361C tst.w -$5ce4(a5) */
    /* 0x093620 bne.w $936d4 */
    if ((int16_t)rd16(m, r->a[5] - 0x5CE4u) != 0)
        goto loc_0936D4;
    /* 0x093624 tst.w ([$60, a4]) */
    /* 0x09362A beq.w $936d4 */
    if ((int16_t)rd16(m, rd32(m, a4 + 0x60u)) == 0)
        goto loc_0936D4;
    /* 0x09362E cmpi.w #$6d, ([$70, a4]) */
    /* 0x093636 bne.w $936d4 */
    if ((uint16_t)rd16(m, rd32(m, a4 + 0x70u)) != 0x6Du)
        goto loc_0936D4;
    /* 0x09363A tst.w ([$70, a4], $3a) */
    /* 0x093642 bne.w $936d4 */
    if ((int16_t)rd16(m, rd32(m, a4 + 0x70u) + 0x3Au) != 0)
        goto loc_0936D4;
    /* 0x093646 tst.b $43(a4) */
    /* 0x09364A bne.w $936d4 */
    if ((int8_t)rd8(m, a4 + 0x43u) != 0)
        goto loc_0936D4;

    /* 0x09364E tst.w $8c(a4) */
    /* 0x093652 bne.b $936b6 */
    if ((int16_t)rd16(m, a4 + 0x8Cu) == 0) {
        /* 0x093654 movea.l $60(a4), a3 */
        a3 = rd32(m, a4 + 0x60u);
        /* 0x093658 movem.l $8(a3), d0-d2 */
        d0 = rd32(m, a3 + 8u);
        d1 = rd32(m, a3 + 0xCu);
        d2 = rd32(m, a3 + 0x10u);
        /* 0x09365E add.l $64(a4), d0 */
        d0 += rd32(m, a4 + 0x64u);
        /* 0x093662 add.l $68(a4), d1 */
        d1 += rd32(m, a4 + 0x68u);
        /* 0x093666 add.l $6c(a4), d2 */
        d2 += rd32(m, a4 + 0x6Cu);
        /* 0x09366A asr.l #$8, d2 */
        d2 = (uint32_t)((int32_t)d2 >> 8);
        /* 0x09366C addi.w #$100, d2 */
        d2 = set_word(d2, d2 + 0x100u);
        /* 0x093670 sub.l -$2968(a5), d0 */
        d0 -= rd32(m, r->a[5] - 0x2968u);
        /* 0x093674 divs.w d2, d0 */
        d0 = divs_word(d0, (uint16_t)d2);
        /* 0x093676 divs.w d2, d1 */
        d1 = divs_word(d1, (uint16_t)d2);
        /* 0x093678 move.w d0, $24(a4) */
        wr16(m, a4 + 0x24u, (uint16_t)d0);
        /* 0x09367C move.w d1, $26(a4) */
        wr16(m, a4 + 0x26u, (uint16_t)d1);

        /* 0x093680 movea.l $70(a4), a3 */
        a3 = rd32(m, a4 + 0x70u);
        /* 0x093684 movem.l $8(a3), d0-d2 */
        d0 = rd32(m, a3 + 8u);
        d1 = rd32(m, a3 + 0xCu);
        d2 = rd32(m, a3 + 0x10u);
        /* 0x09368A add.l $74(a4), d0 */
        d0 += rd32(m, a4 + 0x74u);
        /* 0x09368E add.l $78(a4), d1 */
        d1 += rd32(m, a4 + 0x78u);
        /* 0x093692 add.l $7c(a4), d2 */
        d2 += rd32(m, a4 + 0x7Cu);
        /* 0x093696 asr.l #$8, d2 */
        d2 = (uint32_t)((int32_t)d2 >> 8);
        /* 0x093698 addi.w #$100, d2 */
        d2 = set_word(d2, d2 + 0x100u);
        /* 0x09369C sub.l -$2968(a5), d0 */
        d0 -= rd32(m, r->a[5] - 0x2968u);
        /* 0x0936A0 divs.w d2, d0 */
        d0 = divs_word(d0, (uint16_t)d2);
        /* 0x0936A2 divs.w d2, d1 */
        d1 = divs_word(d1, (uint16_t)d2);
        /* 0x0936A4 move.w d0, $28(a4) */
        wr16(m, a4 + 0x28u, (uint16_t)d0);
        /* 0x0936A8 move.w d1, $2c(a4) */
        wr16(m, a4 + 0x2Cu, (uint16_t)d1);

        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->a[3] = a3;

        /* 0x0936AC move.w #$4, $8c(a4) */
        wr16(m, a4 + 0x8Cu, 4u);
        /* 0x0936B2 jsr $936d8(pc) */
        push_long(m, r, 0x0936B6u);
        if (Gl_0936D8(m, r) < 0)
            return -1;
    }

    /* 0x0936B6 btst.b #$0, $93(a4) */
    /* 0x0936BC bne.b $936ca */
    if ((rd8(m, a4 + 0x93u) & 1u) == 0) {
        /* 0x0936BE lea.l $937ac(pc), a0 */
        r->a[0] = 0x0937ACu;
        /* 0x0936C2 nop */
        /* 0x0936C4 jsr $2947a.l */
        push_long(m, r, 0x0936CAu);
        if (Gl_02947A(m, r) < 0)
            return -1;
    }

    /* 0x0936CA subq.w #$1, $8c(a4) */
    wr16(m, a4 + 0x8Cu, rd16(m, a4 + 0x8Cu) - 1u);
    /* 0x0936CE addq.w #$1, $92(a4) */
    wr16(m, a4 + 0x92u, rd16(m, a4 + 0x92u) + 1u);
    /* 0x0936D2 rts */
    r->a[7] += 4u;
    return 0;

loc_0936D4:
    /* 0x0936D4 clr.w (a4) */
    wr16(m, a4, 0u);
    /* 0x0936D6 rts */
    r->a[7] += 4u;
    return 0;
}
