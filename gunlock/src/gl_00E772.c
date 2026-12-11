/* ROM 0x00E772: rasterize remaining scanline-scroll table spans and clear row-scroll terminators. */
#include "gl_auto.h"

int Gl_00E772(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint16_t d4w = (uint16_t)r->d[4];
    uint16_t d5w = (uint16_t)r->d[5];
    uint32_t d6 = r->d[6];
    uint32_t d7 = r->d[7];

    goto l_e772;

l_e772:
    if ((int16_t)(uint16_t)d1 <= (int16_t)d4w) {         /* 0x00E772 cmp.w d4,d1 ; 0x00E774 ble.b $e782 */
        d1 = 0xFFFFFFFFu;                                /* 0x00E782 moveq #$ff,d1 */
        if ((uint16_t)d1 == (uint16_t)d3)                /* 0x00E784 cmp.w d3,d1 ; 0x00E786 bne.b $e79e */
            goto l_e816;                                 /* 0x00E788 bra.w $e816 */
        if ((int16_t)(uint16_t)d1 < (int16_t)(uint16_t)d3) /* 0x00E79E blt.b $e7ce */
            goto l_e7ce;
        goto l_e7a0;
    }
    d1 = set_word(d1, 0x00E0u);                          /* 0x00E776 move.w #$e0,d1 */
    if ((uint16_t)d1 == (uint16_t)d3)                    /* 0x00E77A cmp.w d3,d1 ; 0x00E77C bne.b $e79e */
        goto l_e816;                                     /* 0x00E77E bra.w $e816 */
    if ((int16_t)(uint16_t)d1 < (int16_t)(uint16_t)d3)   /* 0x00E79E blt.b $e7ce */
        goto l_e7ce;
    goto l_e7a0;

l_e78c:
    d1 = rd32(m, a4);                                    /* 0x00E78C move.l (a4)+,d1 */
    a4 += 4u;
    d1 -= a1;                                            /* 0x00E78E sub.l a1,d1 */
    {
        int16_t divisor = (int16_t)rd16(m, a4);          /* 0x00E790 divs.w (a4)+,d1 */
        a4 += 2u;
        if (divisor == 0)
            return -1;
        int32_t num = (int32_t)d1;
        int32_t q = num / (int32_t)divisor;
        if (q < -32768 || q > 32767)                     /* 0x00E792 bvs.b $e788 */
            goto l_e816;
        int32_t rem = num % (int32_t)divisor;
        d1 = ((uint32_t)(uint16_t)rem << 16) | (uint16_t)q;
    }
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + d4w));   /* 0x00E794 add.w d4,d1 */
    if ((uint16_t)d1 >= d5w)                             /* 0x00E796 cmp.w d5,d1 ; 0x00E798 bcc.b $e772 */
        goto l_e772;
    if ((uint16_t)d1 == (uint16_t)d3)                    /* 0x00E79A cmp.w d3,d1 ; 0x00E79C beq.b $e80a */
        goto l_e80a;
    if ((int16_t)(uint16_t)d1 < (int16_t)(uint16_t)d3)   /* 0x00E79E blt.b $e7ce */
        goto l_e7ce;

l_e7a0:
    d2 = set_word(d2, rd16(m, a4));                      /* 0x00E7A0 move.w (a4)+,d2 */
    a4 += 2u;
    d0 = set_word(d0, (uint16_t)((uint16_t)d6 - (uint16_t)d3)); /* 0x00E7A2..00E7A4 */
    do {
        uint32_t off = (uint32_t)(int32_t)(int16_t)(uint16_t)d3 * 2u;
        uint16_t idx2 = (uint16_t)d0 & 0x01FFu;          /* 0x00E7AC andi.w #$1ff,d0 */
        wr8(m, a2 + off + 0x4000u, (uint8_t)d2);         /* 0x00E7A6 move.b d2,$4000(a2,d3.w*2) */
        wr16(m, a2 + off, idx2);                         /* 0x00E7B0 move.w d0,(a2,d3.w*2) */
        d0 = set_word(d0, (uint16_t)(idx2 - 1u));        /* 0x00E7B4 subq.w #$1,d0 */
        wr16(m, a2 + off + 0x6000u,
             rd16(m, a3 + (uint32_t)(int32_t)(int16_t)(uint16_t)d2 * 2u)); /* 0x00E7B6 move.w (a3,d2.w*2),$6000(a2,d3.w*2) */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 1u)); /* 0x00E7BE addq.w #$1,d3 */
    } while ((uint16_t)d3 != (uint16_t)d1);              /* 0x00E7C0 cmp.w d1,d3 ; 0x00E7C2 bne.b $e7a6 */
    d6 = set_word(d6, (uint16_t)((uint16_t)d6 + 1u));    /* 0x00E7C4 addq.w #$1,d6 */
    d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u));    /* 0x00E7C6 dbra d7,$e78c */
    if ((uint16_t)d7 != 0xFFFFu)
        goto l_e78c;
    goto l_e816;

l_e7ce:
    d3 = set_word(d3, (uint16_t)d1);                     /* 0x00E7CE move.w d1,d3 */
    d6 = set_word(d6, (uint16_t)((uint16_t)d6 + 1u));    /* 0x00E7D0 addq.w #$1,d6 */
    a4 += 2u;                                            /* 0x00E7D2 addq.l #$2,a4 */
    d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u));    /* 0x00E7D4 dbra d7,$e78c */
    if ((uint16_t)d7 != 0xFFFFu)
        goto l_e78c;
    goto l_e816;

l_e80a:
    d6 = set_word(d6, (uint16_t)((uint16_t)d6 + 1u));    /* 0x00E80A addq.w #$1,d6 */
    a4 += 2u;                                            /* 0x00E80C addq.l #$2,a4 */
    d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u));    /* 0x00E80E dbra d7,$e78c */
    if ((uint16_t)d7 != 0xFFFFu)
        goto l_e78c;

l_e816:
    r->a[0] = rd32(m, a5 - 0x5CA4u);                     /* 0x00E816 movea.l -$5ca4(a5),a0 */
    wr16(m, r->a[0] - 2u, 0u);                           /* 0x00E81A clr.w -$2(a0) */
    wr16(m, r->a[0] + 0x1C0u, 0u);                       /* 0x00E81E clr.w $1c0(a0) */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[4] = a4;
    r->a[7] += 4u;                                       /* 0x00E822 rts */
    return 0;
}
