/* ROM 0x03C6B8: grab an effect slot via 0x3C61C, pick the 0x3C59E size word from D4 and the
   0x404B11 mode byte, aim at the caller's (D0,D1) with Gl_00A6C2, then store the two 8.6 scaled
   offsets at slot+0x14/+0x18 from the 0x9F76 / 0x9EF6 byte tables. */
#include "gl_auto.h"

/* ROM 0x009E5E: D0 = sign-extended word of the 0x9F76 byte-angle table indexed by D0.b. */
static int a1_ang9E5E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009F76u;                              /* 0x009E5E lea.l $116(pc), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x009E62 andi.w #$ff,d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(uint16_t)r->d[0] * 2u)); /* 0x009E66 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                      /* 0x009E6C rts */
    return 0;
}

/* ROM 0x009E4E: D0 = sign-extended word of the 0x9EF6 byte-angle table indexed by D0.b. */
static int a1_ang9E4E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009EF6u;                              /* 0x009E4E lea.l $a6(pc), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x009E52 andi.w #$ff,d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(uint16_t)r->d[0] * 2u)); /* 0x009E56 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                      /* 0x009E5C rts */
    return 0;
}

/* ROM 0x03C61C: claim a free 0x24-byte effect slot above A5+0x6220 (or below A5+0x68E0 when the
   0x40E21C toggle flips) and initialise its 0x12-byte descriptor record; A1 = 0 when full. */
static int a1_alloc3C61C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint16_t d6w;
    uint8_t b;

    /* 0x03C61C tst.w -$5ce4(a5) ; 0x03C620 bne.b $3c642 */
    if (rd16(m, a5 - 0x5CE4u) != 0u) {
        goto none;
    }
    /* 0x03C622 cmpi.l #$ffff8000, d1 ; 0x03C628 ble.b $3c642 */
    if ((int32_t)r->d[1] <= (int32_t)0xFFFF8000u) {
        goto none;
    }
    /* 0x03C62A not.b $621c(a5) ; 0x03C62E bmi.b $3c64a */
    b = (uint8_t)~rd8(m, a5 + 0x621Cu);
    wr8(m, a5 + 0x621Cu, b);
    if ((b & 0x80u) != 0u) {
        /* 0x03C64A lea.l $68e0(a5), a1 ; 0x03C64E moveq #$2f, d6 */
        a1 = a5 + 0x68E0u;
        r->d[6] = 0x0000002Fu;
        d6w = 0x002Fu;
        for (;;) {
            a1 -= 0x24u;                                /* 0x03C650 lea.l -$24(a1), a1 */
            if ((int32_t)rd32(m, a1) < 0) {             /* 0x03C654 tst.l (a1) ; 0x03C656 bmi.b $3c664 */
                goto found;
            }
            d6w = (uint16_t)(d6w - 1u);                 /* 0x03C658 dbra d6, $3c650 */
            r->d[6] = set_word(r->d[6], d6w);
            if (d6w == 0xFFFFu) {
                goto none;
            }
        }
    }

    /* 0x03C630 lea.l $6220(a5), a1 ; 0x03C634 moveq #$2f, d6 */
    a1 = a5 + 0x6220u;
    r->d[6] = 0x0000002Fu;
    d6w = 0x002Fu;
    for (;;) {
        if ((int32_t)rd32(m, a1) < 0) {                 /* 0x03C636 tst.l (a1) ; 0x03C638 bmi.b $3c664 */
            goto found;
        }
        a1 += 0x24u;                                    /* 0x03C63A lea.l $24(a1), a1 */
        d6w = (uint16_t)(d6w - 1u);                     /* 0x03C63E dbra d6, $3c636 */
        r->d[6] = set_word(r->d[6], d6w);
        if (d6w == 0xFFFFu) {
            goto none;
        }
    }

found:
    push_long(m, r, r->a[0]);                           /* 0x03C664 move.l a0, -(a7) */
    /* 0x03C666 move.l d4, d2 ; 0x03C668 swap d2 ; 0x03C66A move.w d2, d3 ;
       0x03C66C add.w d2, d2 ; 0x03C66E add.w d3, d2 */
    {
        uint32_t d2 = (r->d[4] >> 16) | (r->d[4] << 16);
        uint32_t d3 = set_word(r->d[3], (uint16_t)d2);

        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d2));
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d3));
        /* 0x03C670 lea.l $50e(pc, d2.w*4), a0  ->  0x03CB80 + d2.w*4 */
        a0 = 0x0003CB80u + (uint32_t)(((int32_t)(int16_t)(uint16_t)d2) * 4);
        /* 0x03C676 move.l (a0)+, d2 ; 0x03C678 move.w d2, $8(a1) */
        d2 = rd32(m, a0);
        a0 += 4u;
        wr16(m, a1 + 8u, (uint16_t)d2);
        /* 0x03C67C move.l (a0)+, (a1) */
        wr32(m, a1, rd32(m, a0));
        a0 += 4u;
        /* 0x03C67E move.w ([a0]), $4(a1): the long at a0 is a pointer to the word table
           used for slot+4 (the trailing 0x0004 is the destination displacement). */
        wr16(m, a1 + 4u, rd16(m, rd32(m, a0)));
    }
    /* 0x03C684 movea.l (a7)+, a0 */
    a0 = rd32(m, r->a[7]);
    r->a[7] += 4u;

    /* 0x03C686 movem.l d0-d1, $c(a1) */
    wr32(m, a1 + 0x0Cu, r->d[0]);
    wr32(m, a1 + 0x10u, r->d[1]);

    /* 0x03C68C move.l d0, d2 ; 0x03C68E move.l d1, d3 ; 0x03C690 sub.l (a0), d2 ;
       0x03C692 sub.l $4(a0), d3 ; 0x03C696 asr.l #$8, d2 ; 0x03C698 asr.l #$8, d3 ;
       0x03C69A subq.w #$8, d2 ; 0x03C69C subq.w #$8, d3 */
    {
        uint32_t d2 = (uint32_t)((int32_t)(r->d[0] - rd32(m, a0)) >> 8);
        uint32_t d3 = (uint32_t)((int32_t)(r->d[1] - rd32(m, a0 + 4u)) >> 8);

        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 8u));
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 8u));
        wr16(m, a1 + 0x1Cu, (uint16_t)d2);             /* 0x03C69E move.w d2, $1c(a1) */
        wr16(m, a1 + 0x1Eu, (uint16_t)d3);             /* 0x03C6A2 move.w d3, $1e(a1) */
        r->d[2] = d2;
        r->d[3] = d3;
    }
    wr32(m, a1 + 0x20u, a0);                            /* 0x03C6A6 move.l a0, $20(a1) */
    wr16(m, a1 + 6u, 0x0006u);                          /* 0x03C6AA move.w #$6, $6(a1) */
    wr16(m, a1 + 0x0Au, 0u);                            /* 0x03C6B0 clr.w $a(a1) */
    r->a[1] = a1;
    /* 0x03C6B4 tst.l a1 ; 0x03C6B6 rts */
    r->a[7] += 4u;
    return 0;

none:
    /* 0x03C642 addq.l #$4, a7 ; 0x03C644 suba.l a1, a1 ; 0x03C646 tst.l a1 ; 0x03C648 rts */
    r->a[7] += 4u;
    r->a[1] = 0u;
    return 0;
}

int Gl_03C6B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d5b;

    push_long(m, r, 0x0003C6BCu);                       /* 0x03C6B8 jsr $3c61c(pc) */
    a1_alloc3C61C(m, r);

    /* 0x03C6BC andi.w #$3, d4 ; 0x03C6C0 lsl.w #$4, d4 ;
       0x03C6C2 add.w -$5cf0(a5), d4 ; 0x03C6C6 move.w $fed4(pc, d4.w*2), d4  ->  0x3C59C */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] & 0x0003u));
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] << 4));
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + rd16(m, a5 - 0x5CF0u)));
    r->d[4] = set_word(r->d[4], rd16(m, 0x0003C59Cu +
                                     (uint32_t)(((int32_t)(int16_t)(uint16_t)r->d[4]) * 2)));

    /* 0x03C6CC move.b -$34ef(a5), d5 ; 0x03C6D0 beq.w $3c78e */
    d5b = rd8(m, a5 - 0x34EFu);
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | d5b;
    if (d5b == 0u) {
        goto full;
    }

    /* 0x03C6D4 btst.b #$1, d5 ; 0x03C6D8 beq.b $3c71c */
    if ((d5b & 0x02u) == 0u) {
        /* 0x03C71C movem.l -$34e4(a5), d2-d3 ; 0x03C722 jsr $a6c2.l */
        r->d[2] = rd32(m, a5 - 0x34E4u);
        r->d[3] = rd32(m, a5 - 0x34E0u);
        push_long(m, r, 0x0003C728u);
        Gl_00A6C2(m, r);
    } else if ((d5b & 0x01u) == 0u) {
        /* 0x03C6DA btst.b #$0, d5 ; 0x03C6DE beq.b $3c736
           0x03C736 movem.l -$33e4(a5), d2-d3 ; 0x03C73C jsr $a6c2.l */
        r->d[2] = rd32(m, a5 - 0x33E4u);
        r->d[3] = rd32(m, a5 - 0x33E0u);
        push_long(m, r, 0x0003C742u);
        Gl_00A6C2(m, r);
    } else {
        /* 0x03C6E0 movem.l d0-d1, -(a7) ; 0x03C6E4 movem.l -$34e4(a5), d2-d3 ;
           0x03C6EA jsr $a6c2.l */
        push_long(m, r, r->d[1]);
        push_long(m, r, r->d[0]);
        r->d[2] = rd32(m, a5 - 0x34E4u);
        r->d[3] = rd32(m, a5 - 0x34E0u);
        push_long(m, r, 0x0003C6F0u);
        Gl_00A6C2(m, r);
        /* 0x03C6F0 move.b d0, d5 ; 0x03C6F2 move.w d1, d6 ; 0x03C6F4 movem.l (a7)+, d0-d1 */
        d5b = (uint8_t)r->d[0];
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | d5b;
        r->d[6] = set_word(r->d[6], (uint16_t)r->d[1]);
        r->d[0] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->d[1] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        /* 0x03C6F8 movem.l -$33e4(a5), d2-d3 ; 0x03C6FE jsr $a6c2.l */
        r->d[2] = rd32(m, a5 - 0x33E4u);
        r->d[3] = rd32(m, a5 - 0x33E0u);
        push_long(m, r, 0x0003C704u);
        Gl_00A6C2(m, r);
        /* 0x03C704 cmp.w d6, d1 ; 0x03C706 bls.b $3c70c */
        if ((uint16_t)r->d[1] > (uint16_t)r->d[6]) {
            /* 0x03C708 move.b d5, d0 ; 0x03C70A move.w d6, d1 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d5b;
            r->d[1] = set_word(r->d[1], (uint16_t)r->d[6]);
        }
    }

    /* 0x03C70C/0x3C728/0x3C742 cmpi.w #$50, d1 ; blt.w $3c78e ;
       0x03C714/0x3C72E/0x3C748 cmpi.w #$80, d1 */
    if ((int16_t)(uint16_t)r->d[1] < 0x50) {
        goto full;
    }
    if ((uint16_t)r->d[1] >= 0x0080u) {
        /* 0x03C750 addq.b #$4, d0 ; 0x03C752 andi.b #$f8, d0 ;
           0x03C756 move.b -$7f09(a5), d1 ; 0x03C75A andi.b #$f, d1 ;
           0x03C75E subq.b #$7, d1 ; 0x03C760 add.b d1, d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 4u);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0xF8u);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a5 - 0x7F09u);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] & 0x0Fu);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] - 7u);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + (uint8_t)r->d[1]);
    }

    /* 0x03C762 move.b d0, d1 ; 0x03C764 jsr $9e5e.l */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0];
    push_long(m, r, 0x0003C76Au);
    a1_ang9E5E(m, r);
    /* 0x03C76A muls.w d4, d0 ; 0x03C76C asl.l #$6, d0 ; 0x03C76E swap d0 ;
       0x03C770 ext.l d0 ; 0x03C772 move.l d0, $14(a1) */
    {
        uint32_t v = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] *
                                (int32_t)(int16_t)(uint16_t)r->d[4]);

        v <<= 6;
        v = (v >> 16) | (v << 16);
        r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)v;
    }
    wr32(m, r->a[1] + 0x14u, r->d[0]);

    /* 0x03C776 move.b d1, d0 ; 0x03C778 jsr $9e4e.l */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[1];
    push_long(m, r, 0x0003C77Eu);
    a1_ang9E4E(m, r);
    /* 0x03C77E muls.w d4, d0 ; 0x03C780 asl.l #$6, d0 ; 0x03C782 swap d0 ;
       0x03C784 ext.l d0 ; 0x03C786 move.l d0, $18(a1) */
    {
        uint32_t v = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] *
                                (int32_t)(int16_t)(uint16_t)r->d[4]);

        v <<= 6;
        v = (v >> 16) | (v << 16);
        r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)v;
    }
    wr32(m, r->a[1] + 0x18u, r->d[0]);

    /* 0x03C78A tst.l a1 ; 0x03C78C rts */
    r->a[7] += 4u;
    return 0;

full:
    /* 0x03C78E move.l #$ffffffff, (a1) ; 0x03C794 suba.l a1, a1 ;
       0x03C796 tst.l a1 ; 0x03C798 rts */
    wr32(m, r->a[1], 0xFFFFFFFFu);
    r->a[1] = 0u;
    r->a[7] += 4u;
    return 0;
}
