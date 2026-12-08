/* ROM 0x042684: per-frame flight/steering update of a scripted object: chase the
   attached path node, integrate the velocity, cull against the playfield bounds and
   finally derive the sprite angle A4+0x6E and the drift vector A4+0x88/+0x8C. */
#include "gl_auto.h"

/* ROM 0x009E5E: cosine table, 256 words at 0x9F76, sign-extended. */
static int sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);

    r->a[0] = 0x00009F76u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x009E4E: sine table, 256 words at 0x9EF6, sign-extended. */
static int sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);

    r->a[0] = 0x00009EF6u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u);
    r->a[7] += 4u;
    return 0;
}

int Gl_042684(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a1;
    int32_t lo, hi;

    /* 0x042684 tst.w $98(a4) ; 0x042688 beq.b $426c6 */
    if (rd16(m, a4 + 0x98u) == 0u) {
        goto from_velocity;
    }
    /* 0x04268A tst.b $43(a4) ; 0x04268E beq.b $426f4 */
    if (rd8(m, a4 + 0x43u) == 0u) {
        goto after_pos;
    }
    /* 0x042690 move.l $64(a4),d0 ; 0x042694 move.l $68(a4),d1 */
    r->d[0] = rd32(m, a4 + 0x64u);
    r->d[1] = rd32(m, a4 + 0x68u);
    /* 0x042698 movea.l $60(a4),a1 */
    a1 = rd32(m, a4 + 0x60u);
    r->a[1] = a1;
    /* 0x04269C add.l $8(a1),d0 ; 0x0426A0 add.l $c(a1),d1 */
    r->d[0] += rd32(m, a1 + 0x08u);
    r->d[1] += rd32(m, a1 + 0x0Cu);
    /* 0x0426A4 move.l d0,$a0(a4) ; 0x0426A8 move.l d1,$a4(a4) */
    wr32(m, a4 + 0xA0u, r->d[0]);
    wr32(m, a4 + 0xA4u, r->d[1]);
    /* 0x0426AC add.l $a8(a4),d0 ; 0x0426B0 add.l $ac(a4),d1 */
    r->d[0] += rd32(m, a4 + 0xA8u);
    r->d[1] += rd32(m, a4 + 0xACu);
    /* 0x0426B4 move.l d0,$8(a4) ; 0x0426B8 move.l d1,$c(a4) */
    wr32(m, a4 + 0x08u, r->d[0]);
    wr32(m, a4 + 0x0Cu, r->d[1]);
    /* 0x0426BC tst.w (a1) ; 0x0426BE bne.b $426f4 */
    if (rd16(m, a1) == 0u) {
        wr16(m, a4 + 0x98u, 0u);                                /* 0x0426C0 clr.w $98(a4) */
    }
    goto after_pos;                                             /* 0x0426C4 bra.b $426f4 */

from_velocity:
    /* 0x0426C6 move.l $18(a4),d0 ; 0x0426CA move.l $1c(a4),d1 */
    r->d[0] = rd32(m, a4 + 0x18u);
    r->d[1] = rd32(m, a4 + 0x1Cu);
    /* 0x0426CE add.l d0,$8(a4) ; 0x0426D2 add.l d1,$c(a4) */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);
    /* 0x0426D6 move.l $8(a4),d0 ; 0x0426DA move.l $c(a4),d1 */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    /* 0x0426DE cmp2.l (0x427c6).l,d0 ; 0x0426E4 bcs.w $427a8 */
    lo = (int32_t)rd32(m, 0x000427C6u);
    hi = (int32_t)rd32(m, 0x000427CAu);
    if ((int32_t)r->d[0] < lo || (int32_t)r->d[0] > hi) {
        goto destroy;
    }
    /* 0x0426E8 cmp2.l (0x427ce).l,d1 ; 0x0426EE bcs.w $427a8 */
    lo = (int32_t)rd32(m, 0x000427CEu);
    hi = (int32_t)rd32(m, 0x000427D2u);
    if ((int32_t)r->d[1] < lo || (int32_t)r->d[1] > hi) {
        goto destroy;
    }
    goto plot;                                                  /* 0x0426F2 bra.b $4272c */

after_pos:
    /* 0x0426F4 tst.w $b0(a4) ; 0x0426F8 bne.w $42798 */
    if (rd16(m, a4 + 0xB0u) != 0u) {
        goto cull;
    }
    /* 0x0426FC move.l $8(a4),d0 ; 0x042700 move.l $c(a4),d1 */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    /* 0x042704 add.l $78(a4),d0 ; 0x042708 add.l $7c(a4),d1 */
    r->d[0] += rd32(m, a4 + 0x78u);
    r->d[1] += rd32(m, a4 + 0x7Cu);
    /* 0x04270C cmp2.l (0x427c6).l,d0 ; 0x042712 bcs.b $4272c */
    lo = (int32_t)rd32(m, 0x000427C6u);
    hi = (int32_t)rd32(m, 0x000427CAu);
    if ((int32_t)r->d[0] < lo || (int32_t)r->d[0] > hi) {
        goto plot;
    }
    /* 0x042714 cmp2.l (0x427ce).l,d1 ; 0x04271A bcs.b $4272c */
    lo = (int32_t)rd32(m, 0x000427CEu);
    hi = (int32_t)rd32(m, 0x000427D2u);
    if ((int32_t)r->d[1] < lo || (int32_t)r->d[1] > hi) {
        goto plot;
    }
    /* 0x04271C move.l $18(a4),d0 ; 0x042720 move.l $1c(a4),d1 */
    r->d[0] = rd32(m, a4 + 0x18u);
    r->d[1] = rd32(m, a4 + 0x1Cu);
    /* 0x042724 add.l d0,$78(a4) ; 0x042728 add.l d1,$7c(a4) */
    wr32(m, a4 + 0x78u, rd32(m, a4 + 0x78u) + r->d[0]);
    wr32(m, a4 + 0x7Cu, rd32(m, a4 + 0x7Cu) + r->d[1]);

plot:
    /* 0x04272C move.l $8(a4),d0 ; 0x042730 move.l $c(a4),d1 */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    /* 0x042734 move.l d0,d2 ; 0x042736 move.l d1,d3 */
    r->d[2] = r->d[0];
    r->d[3] = r->d[1];
    /* 0x042738 add.l $78(a4),d2 ; 0x04273C add.l $7c(a4),d3 */
    r->d[2] += rd32(m, a4 + 0x78u);
    r->d[3] += rd32(m, a4 + 0x7Cu);
    /* 0x042740 jsr $b7b6.l */
    push_long(m, r, 0x00042746u);
    Gl_00B7B6(m, r);
    /* 0x042746 move.w d1,$6e(a4) ; 0x04274A ext.l d1 */
    wr16(m, a4 + 0x6Eu, (uint16_t)r->d[1]);
    r->d[1] = (uint32_t)(int32_t)(int16_t)r->d[1];
    /* 0x04274C lsl.l #$4,d1 ; 0x04274E divs.w #$98,d1 */
    r->d[1] = r->d[1] << 4;
    {
        int32_t dv = (int32_t)r->d[1];
        int32_t q = dv / 0x98;
        int32_t rem = dv % 0x98;
        r->d[1] = ((uint32_t)rem << 16) | ((uint32_t)q & 0xFFFFu);
    }
    /* 0x042752 subq.w #$1,d1 ; 0x042754 move.w d1,$72(a4) */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] - 1u);
    wr16(m, a4 + 0x72u, (uint16_t)r->d[1]);
    /* 0x042758 clr.l $88(a4) ; 0x04275C clr.l $8c(a4) ; 0x042760 clr.w $9a(a4) */
    wr32(m, a4 + 0x88u, 0u);
    wr32(m, a4 + 0x8Cu, 0u);
    wr16(m, a4 + 0x9Au, 0u);
    /* 0x042764 swap d1 ; 0x042766 asr.w #$4,d1 ; 0x042768 tst.w d1 ; 0x04276A beq.b $42796 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    r->d[1] = (r->d[1] & 0xFFFF0000u)
            | (uint16_t)(int16_t)((int16_t)(uint16_t)r->d[1] >> 4);
    if ((uint16_t)r->d[1] != 0u) {
        /* 0x04276C move.w #$1,$9a(a4) */
        wr16(m, a4 + 0x9Au, 1u);
        /* 0x042772 move.b $38(a4),d2 ; 0x042776 move.b d2,d0 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[2];
        /* 0x042778 jsr $9e5e.l */
        push_long(m, r, 0x0004277Eu);
        sGl_009E5E(m, r);
        /* 0x04277E muls.w d1,d0 ; 0x042780 asr.l #$6,d0 ; 0x042782 move.l d0,$88(a4) */
        r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[1]);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
        wr32(m, a4 + 0x88u, r->d[0]);
        /* 0x042786 move.b d2,d0 ; 0x042788 jsr $9e4e.l */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[2];
        push_long(m, r, 0x0004278Eu);
        sGl_009E4E(m, r);
        /* 0x04278E muls.w d1,d0 ; 0x042790 asr.l #$6,d0 ; 0x042792 move.l d0,$8c(a4) */
        r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[1]);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
        wr32(m, a4 + 0x8Cu, r->d[0]);
    }
    r->a[7] += 4u;                                              /* 0x042796 rts */
    return 0;

cull:
    /* 0x042798 move.b -$34ef(a5),d0 ; 0x04279C andi.b #$3,d0 ; 0x0427A0 bne.b $42796 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[5] - 0x34EFu);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ((uint8_t)r->d[0] & 0x3u);
    if ((uint8_t)r->d[0] == 0u) {
        wr16(m, a4 + 0x98u, 0u);                                /* 0x0427A2 clr.w $98(a4) */
    }
    r->a[7] += 4u;                                              /* 0x0427A6 rts */
    return 0;

destroy:
    /* 0x0427A8 move.w #$4f,-(a7) ; 0x0427AC jsr $b57d2.l */
    push_word(m, r, 0x004Fu);
    push_long(m, r, 0x000427B2u);
    Gl_0B57D2(m, r);
    r->a[7] += 2u;                                              /* 0x0427B2 addq.l #$2,a7 */
    /* 0x0427B4 move.w #$4e,-(a7) ; 0x0427B8 jsr $b57d2.l */
    push_word(m, r, 0x004Eu);
    push_long(m, r, 0x000427BEu);
    Gl_0B57D2(m, r);
    r->a[7] += 2u;                                              /* 0x0427BE addq.l #$2,a7 */
    /* 0x0427C0 clr.w (a4) ; 0x0427C2 addq.l #$4,a7 */
    wr16(m, a4, 0u);
    r->a[7] += 4u;                                              /* 0x0427C4 rts */
    return 0;
}
