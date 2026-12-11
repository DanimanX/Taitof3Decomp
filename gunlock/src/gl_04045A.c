/* ROM 0x04045A: ease the +0x18(A4) velocity toward D0 by 1/64 and add it to the
 * position, then run the shared 0x040B5A tick:
 *
 *   04045A sub.l $18(a4), d0 ; asr.l #$6, d0 ; add.l d0, $18(a4)
 *   040464 move.l $18(a4), d0 ; add.l d0, $8(a4)
 *   04046C jmp $40b5a(pc)
 */
#include "gl_auto.h"

/* ROM 0x0308A4: set (0xFF) the byte at every 0x1C0-stride plane whose bit is set in D0.b (D2 planes). */
static void sScan308A4(const f3mem_t *m, f3regs_t *r, uint32_t a1, uint16_t d2w)
{
    uint16_t d1w = 0u;

    r->d[1] = 0u;                                       /* 0x0308A4 moveq #$0, d1 */
    r->d[2] = set_word(r->d[2], d2w);
    for (;;) {
        if ((r->d[0] & (1u << (d1w & 31u))) != 0u) {    /* 0x0308A6 btst.l d1, d0 ; 0x0308A8 beq */
            wr8(m, a1, 0xFFu);                          /* 0x0308AA st.b (a1) */
        }
        a1 += 0x1C0u;                                   /* 0x0308AC lea.l $1c0(a1), a1 */
        d1w = (uint16_t)(d1w + 1u);                     /* 0x0308B0 addq.w #$1, d1 */
        r->d[1] = set_word(r->d[1], d1w);
        if (!(d1w < d2w)) {                             /* 0x0308B2 cmp.w d2, d1 ; 0x0308B4 bcs */
            break;
        }
    }
    r->a[1] = a1;
    r->a[7] += 4u;                                      /* 0x0308B6 rts */
}

/* ROM 0x030880: release the two 8-bit plane masks at A4+0x3c / +0x3e (0x1C0-stride entries at
   A5+0x464a / A5+0x544a) and clear the 4-byte mask block. */
static int sRelease30880(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0 = a4 + 0x3Cu;

    r->a[0] = a0;                                       /* 0x030880 lea.l $3c(a4), a0 */
    r->d[2] = 8u;                                       /* 0x030884 moveq #$8, d2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0);     /* 0x030886 move.b (a0), d0 */
    if ((uint8_t)r->d[0] != 0u) {                       /* 0x030888 beq.b $30892 */
        r->a[1] = a5 + 0x464Au;                         /* 0x03088A lea.l $464a(a5), a1 */
        push_long(m, r, 0x00030892u);                   /* 0x03088E jsr $308a4(pc) */
        sScan308A4(m, r, r->a[1], 8u);
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0 + 2u); /* 0x030892 move.b $2(a0), d0 */
    if ((uint8_t)r->d[0] != 0u) {                       /* 0x030896 beq.b $308a0 */
        r->a[1] = a5 + 0x544Au;                         /* 0x030898 lea.l $544a(a5), a1 */
        push_long(m, r, 0x000308A0u);                   /* 0x03089C jsr $308a4(pc) */
        sScan308A4(m, r, r->a[1], 8u);
    }
    wr32(m, a0, 0u);                                    /* 0x0308A0 clr.l (a0) */
    r->a[7] += 4u;                                      /* 0x0308A2 rts */
    return 0;
}

/* ROM 0x40D6A: off-screen cull: release the object's plane masks and kill its counter. */
static int sCull40D6A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00040D70u);                       /* 0x040D6A jsr $30880.l */
    sRelease30880(m, r);
    wr16(m, r->a[4], 0u);                               /* 0x040D70 clr.w (a4) */
    r->a[7] += 4u;                                      /* 0x040D72 rts */
    return 0;
}

/* ROM 0x009E5E: D0 = sign-extended word of the 0x9F76 byte-angle table indexed by D0.b. */
static int sAng9E5E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009F76u;                              /* 0x009E5E lea.l $116(pc), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x009E62 andi.w #$ff,d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(uint16_t)r->d[0] * 2u)); /* 0x009E66 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                      /* 0x009E6C rts */
    return 0;
}

/* ROM 0x009E4E: D0 = sign-extended word of the 0x9EF6 byte-angle table indexed by D0.b. */
static int sAng9E4E(const f3mem_t *m, f3regs_t *r)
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
static int sAlloc3C61C(const f3mem_t *m, f3regs_t *r)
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
        /* 0x03C67E move.w ([a0]), $4(a1) */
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

/* ROM 0x03C830: spawn a 0x3C61C effect slot aimed by D5 (two 9E5E/9E4E components scaled by D4);
   when the effect enable byte A5-0x34ef is clear the slot is stamped -1 and A1 = 0. */
static int s3C830(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;

    push_long(m, r, 0x0003C834u);                       /* 0x03C830 jsr $3c61c(pc) */
    sAlloc3C61C(m, r);

    /* 0x03C834 andi.w #$3,d4 ; 0x03C838 lsl.w #$4,d4 ;
       0x03C83A add.w -$5cf0(a5),d4 ; 0x03C83E move.w $fd5c(pc,d4.w*2),d4  ->  0x3C59C */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] & 0x0003u));
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] << 4));
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + rd16(m, a5 - 0x5CF0u)));
    r->d[4] = set_word(r->d[4], rd16(m, 0x0003C59Cu +
                                     (uint32_t)(((int32_t)(int16_t)(uint16_t)r->d[4]) * 2)));

    if (rd8(m, a5 - 0x34EFu) == 0u) {                   /* 0x03C844 tst.b ; 0x03C848 beq.w $3c87a */
        wr32(m, r->a[1], 0xFFFFFFFFu);                  /* 0x03C87A move.l #$ffffffff, (a1) */
        r->a[1] = 0u;                                   /* 0x03C880 suba.l a1, a1 */
        r->a[7] += 4u;                                  /* 0x03C884 rts */
        return 0;
    }

    a1 = r->a[1];
    /* 0x03C84C move.b d5, d0 ; 0x03C84E move.b d0, d1 ; 0x03C850 jsr $9e5e.l */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[5];
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0];
    push_long(m, r, 0x0003C856u);
    sAng9E5E(m, r);
    /* 0x03C856 muls.w d4,d0 ; 0x03C858 asl.l #$6,d0 ; 0x03C85A swap d0 ;
       0x03C85C ext.l d0 ; 0x03C85E move.l d0,$14(a1) */
    {
        uint32_t v = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] *
                                (int32_t)(int16_t)(uint16_t)r->d[4]);

        v <<= 6;
        v = (v >> 16) | (v << 16);
        r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)v;
    }
    wr32(m, a1 + 0x14u, r->d[0]);

    /* 0x03C862 move.b d1, d0 ; 0x03C864 jsr $9e4e.l */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[1];
    push_long(m, r, 0x0003C86Au);
    sAng9E4E(m, r);
    /* 0x03C86A muls.w d4,d0 ; 0x03C86C asl.l #$6,d0 ; 0x03C86E swap d0 ;
       0x03C870 ext.l d0 ; 0x03C872 move.l d0,$18(a1) */
    {
        uint32_t v = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] *
                                (int32_t)(int16_t)(uint16_t)r->d[4]);

        v <<= 6;
        v = (v >> 16) | (v << 16);
        r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)v;
    }
    wr32(m, a1 + 0x18u, r->d[0]);
    /* 0x03C876 tst.l a1 ; 0x03C878 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x40CCA: on-screen tail of the 0x40B5A tick: stamp the +0x6c blink flag, then lay three
   pairs of shadow sprites around the +0x78 owner (angle bucket in +0xb8 indexes the 0x40C4A table). */
static int sBlink40CCA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a2;
    uint16_t d7w;

    wr8(m, a4 + 0x6Cu, 0xFFu);                          /* 0x040CCA st.b $6c(a4) */
    if (rd8(m, a5 - 0x34EFu) == 0u) {                   /* 0x040CCE tst.b ; 0x040CD2 beq.w $40d44 */
        r->a[7] += 4u;                                  /* 0x040D44 rts */
        return 0;
    }

    /* 0x040CD6 movea.l $78(a4), a1 ; 0x040CDA move.l $8(a4), d0 ; 0x040CDE move.l $c(a4), d1 ;
       0x040CE2 move.l $8(a1), d2 ; 0x040CE6 move.l $c(a1), d3 ; 0x040CEA jsr $a6c2.l */
    r->a[1] = rd32(m, a4 + 0x78u);
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, r->a[1] + 8u);
    r->d[3] = rd32(m, r->a[1] + 0x0Cu);
    push_long(m, r, 0x00040CF0u);
    Gl_00A6C2(m, r);

    /* 0x040CF0 addi.b #$40,d0 ; 0x040CF4 bpl.b ; 0x040CF6 neg.b d0 ;
       0x040CF8 andi.w #$70,d0 ; 0x040CFC move.w d0,$b8(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0x40u);
    if ((int8_t)(uint8_t)r->d[0] < 0) {
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u - (uint8_t)r->d[0]);
    }
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0070u));
    wr16(m, a4 + 0xB8u, (uint16_t)r->d[0]);

    /* 0x040D00 moveq #$2,d7 ; 0x040D02 lea.l $40c4a(pc),a2 ; 0x040D06 lea.l (a2,d0.w),a2 */
    r->d[7] = 2u;
    a2 = 0x00040C4Au + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];
    d7w = 2u;
    for (;;) {
        /* 0x040D0A moveq #$0,d5 ; 0x040D0C..0x040D1C */
        r->d[5] = 0u;
        r->d[0] = rd32(m, a4 + 8u) + 0x1800u;
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[5] = set_word(r->d[5], rd16(m, a2));       /* 0x040D1A move.w (a2),d5 */
        r->d[4] = 1u;                                   /* 0x040D1C moveq #$1,d4 */
        push_long(m, r, 0x00040D24u);                   /* 0x040D1E jsr $3c830.l */
        s3C830(m, r);
        /* 0x040D24 move.l $8(a4),d0 ; 0x040D28 move.l $c(a4),d1 ;
           0x040D2C subi.l #$1800,d0 ; 0x040D32 move.w $8(a2),d5 ; 0x040D36 moveq #$1,d4 */
        r->d[0] = rd32(m, a4 + 8u) - 0x1800u;
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[5] = set_word(r->d[5], rd16(m, a2 + 8u));
        r->d[4] = 1u;
        push_long(m, r, 0x00040D3Eu);                   /* 0x040D38 jsr $3c830.l */
        s3C830(m, r);
        /* 0x040D3E addq.l #$2,a2 ; 0x040D40 dbra d7,$40d0a */
        a2 += 2u;
        d7w = (uint16_t)(d7w - 1u);
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu) {
            break;
        }
    }
    r->a[2] = a2;                                       /* 0x040D06 lea.l (a2,d0.w),a2 + 3x addq.l #2 */
    r->a[7] += 4u;                                      /* 0x040D44 rts */
    return 0;
}

/* ROM 0x40B5A: per-frame tick of the 0x40404/0x4045A/0x40272 states: hit points at +0x36
   (0x30798 and 0x25632), shot timer at +0x3a, anchor A0 from +0x8a/+0x76, project via 0x2DB44,
   draw via 0x30738 and 0x2B310, then the +0x6c blink/cull test. */
static int sBody40B5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d0w, d1w, d3w, d5w;

    push_long(m, r, 0x00040B60u);                       /* 0x040B5A jsr $30798.l */
    Gl_030798(m, r);
    /* 0x040B60 tst.l d1 ; 0x040B62 sne.b $d0(a4) */
    wr8(m, a4 + 0xD0u, (r->d[1] != 0u) ? 0xFFu : 0x00u);
    d0w = (uint16_t)r->d[1];                            /* 0x040B66 move.w d1, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                    /* 0x040B68 beq.b $40b7e */
        d1w = (uint16_t)(rd16(m, a4 + 0x36u) - d0w);    /* 0x040B6A sub.w d0, $36(a4) */
        wr16(m, a4 + 0x36u, d1w);
        if ((d1w & 0x8000u) != 0u) {
            return -1;                                  /* 0x040B6E bmi.w $40da2 (no capture reaches it yet, not counted) */
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {         /* 0x040B72 tst.w $3a(a4) */
            wr16(m, a4 + 0x3Au, 1u);                    /* 0x040B78 */
        }
    }
    push_long(m, r, 0x00040B84u);                       /* 0x040B7E jsr $25632.l */
    Gl_025632(m, r);
    d0w = (uint16_t)r->d[1];                            /* 0x040B84 move.w d1, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                    /* 0x040B86 beq.b $40ba0 */
        d0w = (uint16_t)(d0w & 0x3FFFu);                /* 0x040B88 andi.w #$3fff, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        d1w = (uint16_t)(rd16(m, a4 + 0x36u) - d0w);    /* 0x040B8C sub.w d0, $36(a4) */
        wr16(m, a4 + 0x36u, d1w);
        if ((d1w & 0x8000u) != 0u) {
            return -1;                                  /* 0x040B90 bmi.w $40d46 (no capture reaches it yet, not counted) */
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {         /* 0x040B94 */
            wr16(m, a4 + 0x3Au, 1u);                    /* 0x040B9A */
        }
    }

    /* 0x040BA0 move.w $46(a4), d3 ; 0x040BA4 move.w $3a(a4), d0 */
    d3w = rd16(m, a4 + 0x46u);
    r->d[3] = set_word(r->d[3], d3w);
    d0w = rd16(m, a4 + 0x3Au);
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w >= 0) {                            /* 0x040BA8 bmi.b $40bb4 */
        d0w = (uint16_t)(d0w - 1u);                     /* 0x040BAA subq.w #$1, d0 */
        wr16(m, a4 + 0x3Au, d0w);                       /* 0x040BAC */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w >= 0) {                        /* 0x040BB0 bmi.b $40bb4 */
            r->d[3] = 2u;                               /* 0x040BB2 moveq #$2, d3 */
        }
    }
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[3]);      /* 0x040BB4 move.w d3, d7 */
    /* 0x040BB6 move.l $8(a4), d0 ; 0x040BBA move.l $c(a4), d1 ; 0x040BBE moveq #$0, d5 */
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[5] = 0u;

    if (rd8(m, a4 + 0x8Au) != 0u) {                     /* 0x040BC0 bne.w $40b32 */
        d5w = rd16(m, a4 + 0x62u);                      /* 0x040B32 move.w $62(a4), d5 */
        r->d[5] = set_word(r->d[5], d5w);
        a0 = 0x000C0E5Cu;                               /* 0x040B36 lea.l $c0e5c.l, a0 */
    } else if (rd16(m, a4 + 0x76u) != 0u) {             /* 0x040BC8 bne.w $40b40 */
        d5w = (uint16_t)(rd16(m, a4 + 0x76u) & 0x0007u); /* 0x040B40..0x040B44 */
        r->d[5] = set_word(r->d[5], d5w);
        if ((int16_t)d5w >= 4) {                        /* 0x040B48 bmi.b $40b50 */
            r->d[5] = 4u;                               /* 0x040B4E moveq #$4, d5 */
        }
        a0 = 0x000C0E86u;                               /* 0x040B50 lea.l $c0e86.l, a0 */
    } else {
        /* 0x040BD0 move.b $38(a4), d5 ; addq.b #$8 ; lsr.b #$4 ; lea.l $c0eda.l, a0 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);
        r->d[5] = set_word(r->d[5], (uint16_t)(uint8_t)((uint8_t)r->d[5] + 8u));
        r->d[5] = set_word(r->d[5], (uint16_t)(uint8_t)((uint8_t)r->d[5] >> 4));
        a0 = 0x000C0EDAu;
    }

    /* 0x040BDE move.l d7, -(a7) ; 0x040BE0 jsr $2db44.l */
    r->a[0] = a0;
    push_long(m, r, r->d[7]);
    push_long(m, r, 0x00040BE6u);
    Gl_02DB44(m, r);
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);             /* 0x040BE6 */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);             /* 0x040BEA */
    r->d[7] = rd32(m, r->a[7]);                         /* 0x040BEE move.l (a7)+, d7 */
    r->a[7] += 4u;
    /* 0x040BF0 move.l d0, d2 ; 0x040BF2 move.l d1, d6 ; 0x040BF4 addi.w #$100, d6 */
    r->d[2] = r->d[0];
    r->d[6] = r->d[1];
    d1w = (uint16_t)((uint16_t)r->d[6] + 0x0100u);
    r->d[6] = set_word(r->d[6], d1w);
    if (d1w > 0x0200u) {
        return sCull40D6A(m, r);                        /* 0x040BFC bhi.w $40d6a (cull) */
    }
    d0w = (uint16_t)((uint16_t)r->d[2] + 0x00D8u);      /* 0x040C00 addi.w #$d8, d2 */
    r->d[2] = set_word(r->d[2], d0w);
    if (d0w > 0x01B0u) {
        return sCull40D6A(m, r);                        /* 0x040C08 bhi.w $40d6a (cull) */
    }

    /* 0x040C0C movem.l d3-d7/a0, -(a7) ; 0x040C10 jsr $30738.l */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, 0x00040C16u);
    Gl_030738(m, r);
    r->d[3] = rd32(m, r->a[7]);                         /* 0x040C16 movem.l (a7)+, d3-d7/a0 */
    r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[5] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;

    /* 0x040C1A move.l $8(a4), d0 ; 0x040C1E move.l $c(a4), d1 ;
       0x040C22 moveq #$0, d2 ; 0x040C24 jsr $2b310.l */
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = 0u;
    push_long(m, r, 0x00040C2Au);
    Gl_02B310(m, r);

    /* 0x040C2A move.w -$5cf0(a5), d1 ; 0x040C2E move.w $6c(a4), d0 ; 0x040C32 bmi.b $40c48 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x5CF0u));
    d0w = rd16(m, a4 + 0x6Cu);
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w < 0) {
        r->a[7] += 4u;                                  /* 0x040C48 rts */
        return 0;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x000Cu)); /* 0x040C34 andi.w #$c, d1 */
    if ((uint16_t)r->d[1] == 0u) {                      /* 0x040C38 bne.w $40cca */
        r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x7F08u)); /* 0x040C3C */
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0003u)); /* 0x040C40 */
        if ((uint16_t)r->d[1] != 0u) {
            r->a[7] += 4u;                              /* 0x040C48 rts */
            return 0;
        }
    }
    return sBlink40CCA(m, r);                           /* 0x040CCA */
}

int Gl_04045A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x04045A sub.l $18(a4), d0 ; 0x04045E asr.l #$6, d0 */
    r->d[0] = (uint32_t)((int32_t)(r->d[0] - rd32(m, a4 + 0x0018u)) >> 6);
    /* 0x040460 add.l d0, $18(a4) */
    wr32(m, a4 + 0x0018u, rd32(m, a4 + 0x0018u) + r->d[0]);
    /* 0x040464 move.l $18(a4), d0 ; 0x040468 add.l d0, $8(a4) */
    r->d[0] = rd32(m, a4 + 0x0018u);
    wr32(m, a4 + 0x0008u, rd32(m, a4 + 0x0008u) + r->d[0]);
    /* 0x04046C jmp $40b5a(pc) */
    return sBody40B5A(m, r);
}
