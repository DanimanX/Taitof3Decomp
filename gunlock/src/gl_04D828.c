/* ROM 0x04D828: first tick of the object's formation phase — spawns four
 * shadow copies of the object (offset by +/- the pattern table at 0x4D8CC
 * indexed by A4+0x62) through the pool allocator 0x3C830 and then sets the
 * "spawned" flag A4+0x66. */
#include "gl_auto.h"

/* 0x009E4E: lea.l $9EF6(pc),A0 ; D0 = ext.l(table1[D0 & 0xFF]) ; rts */
static void sub_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t idx = r->d[0] & 0xFFu;
    int16_t v = (int16_t)rd16(m, 0x009EF6u + idx * 2u);

    r->a[0] = 0x009EF6u;                    /* 0x009E4E lea.l $9EF6(pc),A0 */
    r->d[0] = (uint32_t)(int32_t)v;         /* 0x009E52 andi.w #$ff / 0x009E56 move.w (A0,D0*2) / 0x009E5A ext.l */
    r->a[7] += 4u;                          /* 0x009E5C rts pops the pushed return address */
}

/* 0x009E5E: lea.l $9F76(pc),A0 ; D0 = ext.l(table2[D0 & 0xFF]) ; rts */
static void sub_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t idx = r->d[0] & 0xFFu;
    int16_t v = (int16_t)rd16(m, 0x009F76u + idx * 2u);

    r->a[0] = 0x009F76u;                    /* 0x009E5E lea.l $9F76(pc),A0 */
    r->d[0] = (uint32_t)(int32_t)v;         /* 0x009E62 andi.w #$ff / 0x009E66 move.w (A0,D0*2) / 0x009E6A ext.l */
    r->a[7] += 4u;                          /* 0x009E6C rts pops the pushed return address */
}

/* 0x03C61C: take a free 0x24-byte slot from the sprite/effect pool
 * (A5+0x6220 forward or A5+0x68E0 backward, direction toggled by
 * A5+0x621C) and fill it from the 12-byte definition table at 0x3CB80,
 * indexed by (D4 swapped low word)*3. A1 = slot, or 0 when the pool is
 * empty / disabled. D0/D1 are the caller's coordinates. */
static int sub_03C61C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint32_t d2, d3;
    uint16_t d6;
    uint8_t nb;

    if (rd16(m, a5 - 0x5CE4u) != 0u)        /* 0x03C61C tst.w -$5ce4(a5) ; bne.b $3c642 */
        return -1;                          /* pool disabled: fast exit not modelled */
    if ((int32_t)r->d[1] <= (int32_t)0xFFFF8000) /* 0x03C622 cmpi.l #$ffff8000,d1 ; ble.b $3c642 */
        return -1;

    nb = (uint8_t)~rd8(m, a5 + 0x621Cu);    /* 0x03C62A not.b $621c(a5) */
    wr8(m, a5 + 0x621Cu, nb);
    if ((nb & 0x80u) == 0u) {               /* 0x03C62E bmi.b $3c64a */
        a1 = a5 + 0x6220u;                  /* 0x03C630 lea.l $6220(a5),a1 */
        r->d[6] = 0x2Fu;                    /* 0x03C634 moveq #$2f,d6 */
        for (;;) {                          /* 0x03C636 tst.l (a1) ; bmi.b $3c664 */
            if ((int32_t)rd32(m, a1) < 0)
                break;
            a1 += 0x24u;                    /* 0x03C63A lea.l $24(a1),a1 */
            d6 = (uint16_t)(r->d[6] & 0xFFFFu);
            d6 = (uint16_t)(d6 - 1u);       /* 0x03C63E dbra d6,$3c636 */
            r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
            if (d6 == 0xFFFFu)              /* pool full: early exit not modelled */
                return -1;
        }
    } else {
        a1 = a5 + 0x68E0u;                  /* 0x03C64A lea.l $68e0(a5),a1 */
        r->d[6] = 0x2Fu;                    /* 0x03C64E moveq #$2f,d6 */
        for (;;) {                          /* 0x03C650 lea.l -$24(a1),a1 */
            a1 -= 0x24u;
            if ((int32_t)rd32(m, a1) < 0)   /* 0x03C654 tst.l (a1) ; bmi.b $3c664 */
                break;
            d6 = (uint16_t)(r->d[6] & 0xFFFFu);
            d6 = (uint16_t)(d6 - 1u);       /* 0x03C658 dbra d6,$3c650 */
            r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
            if (d6 == 0xFFFFu)
                return -1;
        }
    }

    /* 0x03C664  move.l a0,-(a7) */
    push_long(m, r, a0);

    /* 0x03C666 move.l d4,d2 ; 0x03C668 swap d2 ; 0x03C66A move.w d2,d3
     * 0x03C66C add.w d2,d2 ; 0x03C66E add.w d3,d2 */
    d2 = r->d[4];
    d2 = (d2 << 16) | (d2 >> 16);
    d3 = (r->d[3] & 0xFFFF0000u) | (d2 & 0xFFFFu);
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d2 + d2);
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)d3;
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) + (d3 & 0xFFFFu));
    r->d[2] = d2;
    r->d[3] = d3;

    /* 0x03C670 lea.l $50e(pc,d2.w*4),a0  (base 0x03CB80) */
    a0 = 0x03CB80u + (uint32_t)(int32_t)(int16_t)(d2 & 0xFFFFu) * 4u;

    /* 0x03C676 move.l (a0)+,d2 */
    d2 = rd32(m, a0);
    a0 += 4u;
    r->d[2] = d2;
    /* 0x03C678 move.w d2,$8(a1) */
    wr16(m, a1 + 8u, (uint16_t)d2);
    /* 0x03C67C move.l (a0)+,(a1) */
    wr32(m, a1, rd32(m, a0));
    a0 += 4u;
    /* 0x03C67E move.w ([a0]),$4(a1): the long at a0 is a word-table pointer.
     * (The instruction carries an outer displacement word 0x0004 which the
     * capture shows is not reflected in the value: the word is read at the
     * pointer itself.) */
    wr16(m, a1 + 4u, rd16(m, rd32(m, a0)));
    /* 0x03C684 movea.l (a7)+,a0 */
    r->a[7] += 4u;
    a0 = r->a[0];

    /* 0x03C686 movem.l d0-d1,$c(a1) */
    wr32(m, a1 + 0x0Cu, r->d[0]);
    wr32(m, a1 + 0x10u, r->d[1]);

    /* 0x03C68C move.l d0,d2 ; 0x03C68E move.l d1,d3 */
    d2 = r->d[0];
    d3 = r->d[1];
    /* 0x03C690 sub.l (a0),d2 ; 0x03C692 sub.l $4(a0),d3 */
    d2 -= rd32(m, a0);
    d3 -= rd32(m, a0 + 4u);
    /* 0x03C696 asr.l #$8,d2 ; 0x03C698 asr.l #$8,d3 */
    d2 = (uint32_t)((int32_t)d2 >> 8);
    d3 = (uint32_t)((int32_t)d3 >> 8);
    /* 0x03C69A subq.w #$8,d2 ; 0x03C69C subq.w #$8,d3 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) - 8u);
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((d3 & 0xFFFFu) - 8u);
    r->d[2] = d2;
    r->d[3] = d3;
    /* 0x03C69E move.w d2,$1c(a1) ; 0x03C6A2 move.w d3,$1e(a1) */
    wr16(m, a1 + 0x1Cu, (uint16_t)d2);
    wr16(m, a1 + 0x1Eu, (uint16_t)d3);
    /* 0x03C6A6 move.l a0,$20(a1) */
    wr32(m, a1 + 0x20u, a0);
    /* 0x03C6AA move.w #$6,$6(a1) ; 0x03C6B0 clr.w $a(a1) */
    wr16(m, a1 + 6u, 6u);
    wr16(m, a1 + 0x0Au, 0u);

    r->a[1] = a1;                           /* 0x03C6B4 tst.l a1 ; 0x03C6B6 rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x03C830: allocate one shadow sprite (0x3C61C) and, when the gfx flag
 * A5-0x34EF is set, derive its two velocities from the angle byte D5 and
 * the speed word picked out of the table at 0x3C59C. D4 = 0x70000 | phase. */
static int sub_03C830(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;

    push_long(m, r, 0x03C834u);             /* 0x03C830 jsr $3c61c(pc) */
    if (sub_03C61C(m, r) != 0)
        return -1;

    /* 0x03C834 andi.w #$3,d4 ; 0x03C838 lsl.w #$4,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | ((r->d[4] & 3u) << 4);
    /* 0x03C83A add.w -$5cf0(a5),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u)
            | (uint16_t)((r->d[4] & 0xFFFFu) + rd16(m, a5 - 0x5CF0u));
    /* 0x03C83E move.w $fd5c(a16,d4.w*2),d4 (base 0x03C59C) */
    r->d[4] = (r->d[4] & 0xFFFF0000u)
            | rd16(m, 0x03C59Cu + (uint32_t)(int32_t)(int16_t)(r->d[4] & 0xFFFFu) * 2u);

    a1 = r->a[1];
    if (rd8(m, a5 - 0x34EFu) == 0u) {       /* 0x03C844 tst.b -$34ef(a5) ; beq.w $3c87a */
        wr32(m, a1, 0xFFFFFFFFu);           /* 0x03C87A move.l #$ffffffff,(a1) */
        r->a[1] = 0u;                       /* 0x03C880 suba.l a1,a1 */
        /* 0x03C882 tst.l a1 ; 0x03C884 rts */
        r->a[7] += 4u;
        return 0;
    }

    /* 0x03C84C move.b d5,d0 ; 0x03C84E move.b d0,d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[5] & 0xFFu);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);
    push_long(m, r, 0x03C856u);             /* 0x03C850 jsr $9e5e.l */
    sub_009E5E(m, r);
    /* 0x03C856 muls.w d4,d0 ; 0x03C858 asl.l #$6,d0 ; 0x03C85A swap d0 ; 0x03C85C ext.l d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[4] & 0xFFFFu)
                         * (int32_t)(int16_t)(r->d[0] & 0xFFFFu));
    r->d[0] <<= 6;
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu);
    /* 0x03C85E move.l d0,$14(a1) */
    wr32(m, a1 + 0x14u, r->d[0]);

    /* 0x03C862 move.b d1,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[1] & 0xFFu);
    push_long(m, r, 0x03C86Au);             /* 0x03C864 jsr $9e4e.l */
    sub_009E4E(m, r);
    /* 0x03C86A muls.w d4,d0 ; 0x03C86C asl.l #$6,d0 ; 0x03C86E swap d0 ; 0x03C870 ext.l d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[4] & 0xFFFFu)
                         * (int32_t)(int16_t)(r->d[0] & 0xFFFFu));
    r->d[0] <<= 6;
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu);
    /* 0x03C872 move.l d0,$18(a1) */
    wr32(m, a1 + 0x18u, r->d[0]);

    /* 0x03C876 tst.l a1 ; 0x03C878 rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_04D828(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a2, a3, a0;
    uint32_t d0, d1;

    if (rd16(m, a4 + 0x66u) != 0u) {        /* 0x04D828 tst.w $66(a4) ; bne.w $4d8ca */
        r->a[7] += 4u;                      /* 0x04D8CA rts */
        return 0;
    }

    /* 0x04D830 move.w $62(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x62u);
    /* 0x04D834 lea.l $d6(a16,d0.w*4),a3 (base 0x04D90C) */
    a3 = 0x04D90Cu + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 4u;
    r->a[3] = a3;
    /* 0x04D83A lsl.w #$4,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 0xFFFFu) << 4);
    /* 0x04D83C lea.l $4d8cc(pc),a2 ; 0x04D840 lea.l (a2,d0.w),a2 */
    a2 = 0x04D8CCu + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu);
    r->a[2] = a2;

    /* 0x04D844 movem.l $8(a4),d0-d1 */
    d0 = rd32(m, a4 + 8u);
    d1 = rd32(m, a4 + 0x0Cu);
    r->d[0] = d0;
    r->d[1] = d1;
    /* 0x04D84A movem.l d0-d1,-(a7) */
    push_long(m, r, d1);
    push_long(m, r, d0);

    /* 0x04D84E add.l (a2),d0 ; 0x04D850 add.l $4(a2),d1 */
    r->d[0] = d0 + rd32(m, a2);
    r->d[1] = d1 + rd32(m, a2 + 4u);
    r->d[4] = 0x00070000u;                  /* 0x04D854 move.l #$70000,d4 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a3);      /* 0x04D85A move.b (a3),d5 */
    a0 = a4 + 8u;                           /* 0x04D85C lea.l $8(a4),a0 */
    r->a[0] = a0;
    push_long(m, r, 0x04D866u);             /* 0x04D860 jsr $3c830.l */
    if (sub_03C830(m, r) != 0)
        return -1;

    /* 0x04D866 movem.l (a7),d0-d1 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    /* 0x04D86A add.l $8(a2),d0 ; 0x04D86E add.l $c(a2),d1 */
    r->d[0] += rd32(m, a2 + 8u);
    r->d[1] += rd32(m, a2 + 0x0Cu);
    r->d[4] = 0x00070000u;                  /* 0x04D872 move.l #$70000,d4 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a3 + 1u); /* 0x04D878 move.b $1(a3),d5 */
    r->a[0] = a4 + 8u;                      /* 0x04D87C lea.l $8(a4),a0 */
    push_long(m, r, 0x04D886u);             /* 0x04D880 jsr $3c830.l */
    if (sub_03C830(m, r) != 0)
        return -1;

    /* 0x04D886 movem.l (a7),d0-d1 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    /* 0x04D88A sub.l (a2),d0 ; 0x04D88C add.l $4(a2),d1 */
    r->d[0] -= rd32(m, a2);
    r->d[1] += rd32(m, a2 + 4u);
    r->d[4] = 0x00070000u;                  /* 0x04D890 move.l #$70000,d4 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a3 + 2u); /* 0x04D896 move.b $2(a3),d5 */
    r->a[0] = a4 + 8u;                      /* 0x04D89A lea.l $8(a4),a0 */
    push_long(m, r, 0x04D8A4u);             /* 0x04D89E jsr $3c830.l */
    if (sub_03C830(m, r) != 0)
        return -1;

    /* 0x04D8A4 movem.l (a7)+,d0-d1 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    /* 0x04D8A8 sub.l $8(a2),d0 ; 0x04D8AC add.l $c(a2),d1 */
    r->d[0] -= rd32(m, a2 + 8u);
    r->d[1] += rd32(m, a2 + 0x0Cu);
    r->d[4] = 0x00070000u;                  /* 0x04D8B0 move.l #$70000,d4 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a3 + 3u); /* 0x04D8B6 move.b $3(a3),d5 */
    r->a[0] = a4 + 8u;                      /* 0x04D8BA lea.l $8(a4),a0 */
    push_long(m, r, 0x04D8C4u);             /* 0x04D8BE jsr $3c830.l */
    if (sub_03C830(m, r) != 0)
        return -1;

    /* 0x04D8C4 move.w #$1,$66(a4) */
    wr16(m, a4 + 0x66u, 1u);
    /* 0x04D8CA rts */
    (void)a5;
    (void)a0;
    r->a[7] += 4u;
    return 0;
}
