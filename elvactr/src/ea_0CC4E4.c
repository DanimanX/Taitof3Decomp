/* ROM 0x0CC4E4: lay out the stage-1 "moon/spotlight" sprite strips. Once the
 * A5+0x1C84 latch is armed it queues sound id 0x68 through 0x002F3A, claims
 * the A5+0x1B6C ring slot (0x0C772E) and fills its 3-word record (0x0C7832),
 * then walks the three strip layers of the 0x0CC642 pointer table, dropping a
 * 0x0B8/0x0BA sprite record into the A5+0x1D1C ring for every fractional
 * step that lands inside the +-screen band 0xFFC1..0x013F. */
#include "ea_auto.h"

/* ---- 0x003706: slope-corrected pitch byte at A5-0x7E18 ----------------- */
static void s_3706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd16(m, a5 - 0x7F2Au);
    int16_t v;

    if (rd16(m, a5 - 0x7E1Cu) != 0u) {
        v = (int16_t)(uint16_t)(d0 - 0x20u);
        if (v >= 0) {
            v = (int16_t)rd16(m, a5 - 0x7E1Au);
        } else {
            int32_t p = (int32_t)v * (int16_t)rd16(m, a5 - 0x7E1Au);

            v = (int16_t)(uint16_t)(p >> 8);
            v = (int16_t)(uint16_t)(v + rd16(m, a5 - 0x7E1Au));
        }
    } else {
        v = (int16_t)(uint16_t)(d0 - 0x20u);
        if (v > 0) {
            int32_t p = (int32_t)v * (int16_t)rd16(m, a5 - 0x7E1Au);

            v = (int16_t)(uint16_t)(p >> 8);
            v = (int16_t)(uint16_t)(0u - (uint16_t)v);
            v = (int16_t)(uint16_t)(v + rd16(m, a5 - 0x7E1Au));
        } else {
            v = (int16_t)rd16(m, a5 - 0x7E1Au);
        }
    }
    wr8(m, a5 - 0x7E18u, (uint8_t)((uint8_t)v & 0x7Fu));
    r->a[7] += 4u;
}

/* dbra on the low word of a data register; 1 while the branch is taken. */
static int ea_dbra(uint32_t *reg)
{
    uint16_t w = (uint16_t)(*reg & 0xFFFFu);

    if (w == 0u) {
        *reg = (*reg & 0xFFFF0000u) | 0xFFFFu;
        return 0;
    }
    *reg = (*reg & 0xFFFF0000u) | (uint16_t)(w - 1u);
    return 1;
}

/* cmp2.w (ea),Dn: C set when v is outside the signed pair {lo,hi}. */
static int cmp2_out(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);
    int16_t s = (int16_t)v;

    return (lo <= hi) ? !(s >= lo && s <= hi) : !(s > hi || s < lo);
}

/* ---- 0x002F3A sound-record handlers -----------------------------------
 * Each one is entered with A0 one past the record's first byte, A1 = the
 * sound DPRAM and D1 = its write index; the byte read at A0 selects the
 * handler through the word table at 0x2F84 (offset added to 0x2F84). */

/* 0x002F8E / 0x002FD0: the 0x381 + 0x486 pair. */
static void s_2F8E(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    uint32_t a5 = r->a[5], a2;
    uint32_t d0 = rd8(m, a0), d2;

    if ((d0 & 0x80u) == 0u) {
        /* 0x002F94 lea -$7eac(a5),a2 ; move.b (a0),(a2,d0.w) */
        wr8(m, a5 - 0x7EACu + d0, (uint8_t)rd8(m, a0));
        /* 0x002F9C..0x002FA6: record 0x381 + byte(a0) */
        a2 = a5 - 0x7E2Cu;
        wr16(m, a2, 0x0381u);
        a2 += 2u;
        wr8(m, a2, rd8(m, a0));
        push_long(m, r, 0x002FAAu);
        Ea_002E8C(m, r);
        /* 0x002FAA clr.w -$7e1c ; 0x002FAE clr.w -$7e1a ;
         * 0x002FB2 move.b $1(a0),-$7e19 ; 0x002FB8 bsr $3706 */
        wr16(m, a5 - 0x7E1Cu, 0u);
        wr16(m, a5 - 0x7E1Au, 0u);
        wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));
        push_long(m, r, 0x002FBCu);
        s_3706(m, r);
        /* 0x002FBC..0x002FCA: record 0x486 + byte(a0) + A5-0x7E18 */
        a2 = a5 - 0x7E2Cu;
        wr16(m, a2, 0x0486u);
        a2 += 2u;
        wr8(m, a2, rd8(m, a0));
        a2 += 1u;
        wr8(m, a2, rd8(m, a5 - 0x7E18u));
        push_long(m, r, 0x002FCEu);
        Ea_002E8C(m, r);
        return;                                    /* 0x002FCE rts */
    }

    /* 0x002FD0 andi.b #$7f,d0 ; lea -$7eac(a5),a2 ;
     * move.b (a0),(a2,d0.w) ; move.b d0,d2 */
    d0 &= 0x7Fu;
    wr8(m, a5 - 0x7EACu + d0, (uint8_t)rd8(m, a0));
    d2 = (r->d[2] & 0xFFFFFF00u) | d0;
    /* 0x002FDC..0x002FE8: record 0x381 + byte(a0) */
    a2 = a5 - 0x7E2Cu;
    wr16(m, a2, 0x0381u);
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));
    push_long(m, r, 0x002FECu);
    Ea_002E8C(m, r);
    /* 0x002FEC clr.w -$7e1c ; clr.w -$7e1a ; move.b $1(a0),-$7e19 ; bsr $3706 */
    wr16(m, a5 - 0x7E1Cu, 0u);
    wr16(m, a5 - 0x7E1Au, 0u);
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));
    push_long(m, r, 0x002FFEu);
    s_3706(m, r);
    /* 0x002FFE..0x00300C: record 0x486 + byte(a0) + A5-0x7E18 */
    a2 = a5 - 0x7E2Cu;
    wr16(m, a2, 0x0486u);
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));
    a2 += 1u;
    wr8(m, a2, rd8(m, a5 - 0x7E18u));
    push_long(m, r, 0x003010u);
    Ea_002E8C(m, r);
    /* 0x003010..0x00301E: record 0x486 + d2.b + A5-0x7E18 */
    a2 = a5 - 0x7E2Cu;
    wr16(m, a2, 0x0486u);
    a2 += 2u;
    wr8(m, a2, (uint8_t)d2);
    a2 += 1u;
    wr8(m, a2, rd8(m, a5 - 0x7E18u));
    push_long(m, r, 0x003022u);
    Ea_002E8C(m, r);
    r->d[2] = d2;
}

/* 0x003024: the 0x381 + 0x486 + 0x488 triple. */
static void s_3024(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    uint32_t a5 = r->a[5], a2;
    uint32_t d0 = (uint32_t)(rd8(m, a0) & 0x7Fu);

    /* 0x00302C lea -$7eac(a5),a2 ; move.b (a0),(a2,d0.w) */
    wr8(m, a5 - 0x7EACu + d0, (uint8_t)rd8(m, a0));
    /* 0x003034..0x00303E */
    a2 = a5 - 0x7E2Cu;
    wr16(m, a2, 0x0381u);
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));
    push_long(m, r, 0x003042u);
    Ea_002E8C(m, r);
    /* 0x003042 clr.w -$7e1c ; clr.w -$7e1a ; move.b $1(a0),-$7e19 ; bsr $3706 */
    wr16(m, a5 - 0x7E1Cu, 0u);
    wr16(m, a5 - 0x7E1Au, 0u);
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));
    push_long(m, r, 0x003054u);
    s_3706(m, r);
    /* 0x003054..0x003062 */
    a2 = a5 - 0x7E2Cu;
    wr16(m, a2, 0x0486u);
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));
    a2 += 1u;
    wr8(m, a2, rd8(m, a5 - 0x7E18u));
    push_long(m, r, 0x003066u);
    Ea_002E8C(m, r);
    /* 0x003066..0x003074: record 0x488 + byte(a0) + byte(a0+2) */
    a2 = a5 - 0x7E2Cu;
    wr16(m, a2, 0x0488u);
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 2u));
    push_long(m, r, 0x003078u);
    Ea_002E8C(m, r);
}

/* 0x00307A: the 0x58F / 0x68D / 0x68E group plus the two latched bytes. */
static void s_307A(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    uint32_t a5 = r->a[5], a2;
    uint32_t d0 = rd8(m, a0), d0s;

    /* 0x00307E subi.w #$1,d0 ; 0x003082 asl.w #$3,d0 ;
     * 0x003084 add.b $2(a0),d0 */
    d0 = (uint16_t)(d0 - 1u);
    d0 = (uint16_t)(d0 << 3);
    d0 = (d0 & 0xFF00u) | (((d0 & 0xFFu) + rd8(m, a0 + 2u)) & 0xFFu);
    d0s = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;

    /* 0x003088 pea $9eae(a5,d0.w*2) ; 0x00308E pea $9e8f(a5,d0.w)
     * (both displacements are signed: 0x9EAE = -0x6152, 0x9E8F = -0x6171) */
    push_long(m, r, a5 - 0x6152u + 2u * d0s);
    push_long(m, r, a5 - 0x6171u + d0s);

    /* 0x003094 tst.w $9eae(a5,d0.w*2) ; 0x00309A beq $30b8 */
    if (rd16(m, a5 - 0x6152u + 2u * d0s) != 0u) {
        /* 0x00309C move.b $9e8f(a5,d0.w),d0 ; 0x0030A2 beq $30b8 */
        uint16_t gate = rd8(m, a5 - 0x6171u + d0s);

        if (gate != 0u) {
            /* 0x0030A4..0x0030B4: record 0x58F + byte(a0) + byte(a0+2) + gate */
            a2 = a5 - 0x7E2Cu;
            wr16(m, a2, 0x058Fu);
            a2 += 2u;
            wr8(m, a2, rd8(m, a0));
            a2 += 1u;
            wr8(m, a2, rd8(m, a0 + 2u));
            a2 += 1u;
            wr8(m, a2, (uint8_t)gate);
            push_long(m, r, 0x0030B8u);
            Ea_002E8C(m, r);
        }
    }
    /* 0x0030B8..0x0030CE: record 0x68D + bytes 0,2,3,4 */
    a2 = a5 - 0x7E2Cu;
    wr16(m, a2, 0x068Du);
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 2u));
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 3u));
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 4u));
    push_long(m, r, 0x0030D2u);
    Ea_002E8C(m, r);
    /* 0x0030D2 move.w #$ffff,-$7e1c ; 0x0030D8 clr.w -$7e1a ;
     * 0x0030DC move.b $1(a0),-$7e19 ; 0x0030E2 bsr $3706 */
    wr16(m, a5 - 0x7E1Cu, 0xFFFFu);
    wr16(m, a5 - 0x7E1Au, 0u);
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));
    push_long(m, r, 0x0030E6u);
    s_3706(m, r);
    /* 0x0030E6..0x0030FC: record 0x68E + bytes 0,2,5 + A5-0x7E18 */
    a2 = a5 - 0x7E2Cu;
    wr16(m, a2, 0x068Eu);
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 2u));
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 5u));
    a2 += 1u;
    wr8(m, a2, rd8(m, a5 - 0x7E18u));
    push_long(m, r, 0x003100u);
    Ea_002E8C(m, r);
    /* 0x003100 movea.l (a7)+,a2 ; move.b $5(a0),(a2) */
    a2 = rd32(m, r->a[7]);
    r->a[7] += 4u;
    wr8(m, a2, rd8(m, a0 + 5u));
    /* 0x003106 movea.l (a7)+,a2 ; 0x003108 moveq #$0,d0 ;
     * 0x00310A move.b $6(a0),d0 ; 0x00310E ext.w d0 ;
     * 0x003110 bmi $311a ; 0x003112 bne $3116 ; 0x003114 moveq #$1,d0 ;
     * 0x003116 muls.w #$3c,d0 ; 0x00311A move.w d0,(a2) */
    a2 = rd32(m, r->a[7]);
    r->a[7] += 4u;
    d0 = rd8(m, a0 + 6u);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)(uint8_t)d0;
    r->d[0] = d0;
    if ((int16_t)d0 >= 0) {
        int16_t w = (int16_t)(uint16_t)d0;

        if (w == 0)
            w = 1;
        w = (int16_t)(uint16_t)(w * 0x3C);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)w;
        r->d[0] = d0;
    }
    wr16(m, a2, (uint16_t)d0);
}

/* 0x00311E: copy the counted byte run into the DPRAM at A1+D1. */
static void s_311E(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    uint32_t d1 = (uint16_t)r->d[1];
    uint32_t d0 = rd8(m, a0);
    uint32_t a1 = r->a[1];

    a0 += 1u;                                      /* 0x003120 move.b (a0)+,d0 */
    for (;;) {
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1, rd8(m, a0));
        a0 += 1u;                                  /* 0x003124 move.b (a0)+,(a1,d1.w) */
        d1 = (uint16_t)(d1 + 1u);                  /* 0x003128 addq.w #$1,d1 */
        d1 &= 0x03FFu;                             /* 0x00312A andi.w #$3ff,d1 */
        if (!ea_dbra(&d0))                         /* 0x00312E dbra d0,$3124 */
            break;
    }
    r->d[0] = d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x003132 rts */
}

/* 0x002F3A: queue sound record arg0 (word on the stack) - the record byte
 * picks one of the handlers above through the word offset table at 0x2F84. */
static void s_2F3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2];
    uint32_t sv_a0 = r->a[0], sv_a1 = r->a[1], sv_a2 = r->a[2];
    uint32_t d0, d1, d2, a0;

    /* 0x002F3A movem.l d0-d2/a0-a2,-(a7) */
    r->a[7] = sp - 24u;
    wr32(m, sp - 24u, sv_d0);
    wr32(m, sp - 20u, sv_d1);
    wr32(m, sp - 16u, sv_d2);
    wr32(m, sp - 12u, sv_a0);
    wr32(m, sp - 8u, sv_a1);
    wr32(m, sp - 4u, sv_a2);

    /* 0x002F3E tst.b -$7eb0(a5) ; 0x002F42 bne $2f7e */
    if (rd8(m, a5 - 0x7EB0u) == 0u) {
        /* 0x002F44 move.w $1c(a7),d0 ; 0x002F48 bmi $2f7e */
        d0 = rd16(m, sp - 24u + 0x1Cu);
        if ((int16_t)d0 >= 0) {
            /* 0x002F4A move.w $8334.l,d2 ; 0x002F50 cmp.w d2,d0 ; bgt */
            d2 = rd16(m, 0x8334u);
            if ((int16_t)d0 <= (int16_t)d2) {
                /* 0x002F54 lea $c00000,a1 ; move.w $480(a1),d1 ;
                 * 0x002F5E lsr.w #$1,d1 */
                r->a[1] = 0x00C00000u;
                d1 = (uint16_t)(rd16(m, 0x00C00480u) >> 1);
                /* 0x002F60 movea.l -$7eb4(a5),a0 ;
                 * 0x002F64 movea.l (a0,d0.w*4),a0 */
                a0 = rd32(m, rd32(m, a5 - 0x7EB4u) +
                          (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u);
                /* 0x002F68 moveq #$0,d0 ; 0x002F6A move.b (a0)+,d0 */
                d0 = rd8(m, a0);
                a0 += 1u;
                r->a[0] = a0;
                /* 0x002F6C move.w $2f84(pc,d0.w),d0 — word offset table */
                d0 = rd16(m, 0x2F84u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 2u);
                r->d[0] = d0;
                r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
                /* 0x002F74 jsr $2f84(pc,d0.w) */
                switch ((uint16_t)d0) {
                case 0x000Au:                    /* 0x002F8E */
                    s_2F8E(m, r, a0);
                    break;
                case 0x00A0u:                    /* 0x003024 */
                    s_3024(m, r, a0);
                    break;
                case 0x00F6u:                    /* 0x00307A */
                    s_307A(m, r, a0);
                    break;
                case 0x019Au:                    /* 0x00311E */
                    s_311E(m, r, a0);
                    break;
                case 0x01B0u:                    /* 0x003134: bare rts */
                    break;
                default:
                    break;
                }
                /* 0x002F78 add.w d1,d1 ; 0x002F7A move.w d1,$480(a1) */
                d1 = (uint16_t)((uint16_t)r->d[1] * 2u);
                wr16(m, 0x00C00480u, d1);
                r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
            }
        }
    }

    /* 0x002F7E movem.l (a7)+,d0-d2/a0-a2 ; 0x002F82 rts */
    r->d[0] = sv_d0;
    r->d[1] = sv_d1;
    r->d[2] = sv_d2;
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[2] = sv_a2;
    r->a[7] = sp + 4u;
}

/* 0x0C772E: claim the next free word slot of the A5+0x1B6C ring (4 probes,
 * stride 0x10, mask 0x30 from A5+0x1CB0) and publish it at A5+0x1B5C[n].
 * A0 = the slot; D0 = 0 when the ring is full. */
static void s_C772E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a1 = r->a[1];
    uint32_t base = a5 + 0x1B6Cu;
    uint32_t d0, d1 = rd16(m, a5 + 0x1CB0u);

    /* 0x0C772E movem.l d0-d1/a1,-(a7) ; 0x0C7732 moveq #$3,d0 ;
     * 0x0C7734 lea $1b6c(a5),a0 */
    r->a[7] = sp - 12u;
    wr32(m, sp - 12u, sv_d0);
    wr32(m, sp - 8u, sv_d1);
    wr32(m, sp - 4u, sv_a1);
    d0 = 3u;
    r->a[0] = base;

    for (;;) {
        /* 0x0C773C addi.w #$10,d1 ; 0x0C7740 andi.w #$30,d1 ;
         * 0x0C7744 tst.w (a0,d1.w) ; 0x0C7748 beq $c7756 */
        d1 = (uint16_t)((uint16_t)(d1 + 0x10u) & 0x0030u);
        if (rd16(m, base + (uint32_t)(int32_t)(int16_t)(uint16_t)d1) == 0u)
            break;
        /* 0x0C774A dbra d0,$c773c */
        if (!ea_dbra(&d0))
            break;
    }

    if (rd16(m, base + (uint32_t)(int32_t)(int16_t)(uint16_t)d1) == 0u) {
        uint16_t n;

        wr16(m, a5 + 0x1CB0u, (uint16_t)d1);       /* 0x0C7756 */
        r->a[0] = base + (uint32_t)(int32_t)(int16_t)(uint16_t)d1;
        wr16(m, a5 + 0x1CB2u, (uint16_t)(rd16(m, a5 + 0x1CB2u) + 1u)); /* 0x0C775E */
        n = rd16(m, a5 + 0x1CB2u);
        wr32(m, a5 + 0x1B5Cu + (uint32_t)(int32_t)(int16_t)n * 4u, r->a[0]);
    } else {
        r->d[0] = 0u;                              /* 0x0C7752 moveq #$0,d0 */
    }

    /* 0x0C776E/0x0C0C7772 movem.l (a7)+,d0-d1/a1 ; rts */
    r->d[0] = (rd32(m, r->a[7]) & 0xFFFF0000u) | (r->d[0] & 0xFFFFu);
    r->d[1] = sv_d1;
    r->a[1] = sv_a1;
    r->a[7] = sp + 4u;
}

/* 0x0C7832: fill the ring slot at A0 from the four stacked words:
 * (0x10,sp) -> +0, (0x12,sp) -> +2, (0x14,sp) high word and (0x16,sp) high
 * word drive the +8 slope (their low words are stripped), +4 = 0x8000. */
static void s_C7832(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2];
    uint32_t a0 = r->a[0];
    uint32_t d0, d1, d2, fp;

    /* 0x0C7832 movem.l d0-d2,-(a7) */
    fp = sp - 12u;
    r->a[7] = fp;
    wr32(m, fp + 0u, sv_d0);
    wr32(m, fp + 4u, sv_d1);
    wr32(m, fp + 8u, sv_d2);

    /* 0x0C7836 move.w $10(a7),(a0) ; 0x0C783A moveq #$0,d0 ;
     * 0x0C783C move.w $12(a7),d0 ; 0x0C7840 move.w d0,$2(a0) */
    wr16(m, a0, rd16(m, fp + 0x10u));
    d0 = rd16(m, fp + 0x12u);
    wr16(m, a0 + 2u, (uint16_t)d0);
    /* 0x0C7844 move.l $14(a7),d1 ; 0x0C7848 clr.w d1 ;
     * 0x0C784A move.l $16(a7),d2 ; 0x0C784E clr.w d2 ;
     * 0x0C7850 sub.l d1,d2 ; 0x0C7852 divs.l d0,d2 ;
     * 0x0C7856 move.l d2,$8(a0) */
    d1 = rd32(m, fp + 0x14u) & 0xFFFF0000u;
    d2 = rd32(m, fp + 0x16u) & 0xFFFF0000u;
    d2 -= d1;
    if (d0 != 0u) {
        int32_t q = (int32_t)d2 / (int32_t)d0;

        if (!((int32_t)d2 == INT32_MIN && (int32_t)d0 == -1)) {
            d2 = (uint32_t)q;
            wr32(m, a0 + 8u, d2);
        }
    }
    /* 0x0C785A move.w #$8000,d1 ; 0x0C785E move.l d1,$4(a0) — the word move
     * keeps D1's high half (0x0020 from the clr.w above) */
    d1 = (d1 & 0xFFFF0000u) | 0x8000u;
    wr32(m, a0 + 4u, d1);

    /* 0x0C7862 movem.l (a7)+,d0-d2 ; 0x0C7866 rts */
    r->d[0] = sv_d0;
    r->d[1] = sv_d1;
    r->d[2] = sv_d2;
    r->a[7] = sp + 4u;
}

int Ea_0CC4E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a3, a4, d1, d2, d3, d4, d5, d6, d7;

    /* 0x0CC4E4 tst.w $1c34(a5) ; 0x0CC4E8 bne.b $cc4f4 ;
     * 0x0CC4EA cmpi.w #$1,$1c5a(a5) ; 0x0CC4F0 bgt.w $cc634 */
    if (rd16(m, a5 + 0x1C34u) == 0u && (int16_t)rd16(m, a5 + 0x1C5Au) > 1)
        goto done;
    /* 0x0CC4F4 tst.b $1c84(a5) ; 0x0CC4F8 bmi.b $cc528 */
    if ((rd8(m, a5 + 0x1C84u) & 0x80u) == 0u) {
        /* 0x0CC4FA bset.b #$7,$1c84(a5) */
        wr8(m, a5 + 0x1C84u, (uint8_t)(rd8(m, a5 + 0x1C84u) | 0x80u));
        /* 0x0CC500 move.w #$68,-(a7) ; 0x0CC504 jsr $2f3a.l ;
         * 0x0CC50A addq.l #$2,a7 */
        push_word(m, r, 0x0068u);
        push_long(m, r, 0x0CC50Au);
        s_2F3A(m, r);
        r->a[7] += 2u;
        /* 0x0CC50C bsr.w $c772e ; 0x0CC510 beq.b $cc528 */
        push_long(m, r, 0x0CC510u);
        s_C772E(m, r);
        if ((uint16_t)r->d[0] != 0u) {
            /* 0x0CC512..0x0CC522: 0x0C7832(a0, 0x68, 0x3c, 0x20, 0x78) */
            push_word(m, r, 0x0078u);
            push_word(m, r, 0x0020u);
            push_word(m, r, 0x003Cu);
            push_word(m, r, 0x0068u);
            push_long(m, r, 0x0CC526u);
            s_C7832(m, r);
            r->a[7] += 8u;                         /* 0x0CC526 addq.w #$8,a7 */
        }
    }

    /* 0x0CC528 lea.l $cc67e(pc),a3 */
    a3 = 0x000CC67Eu;
    /* 0x0CC52C move.w $1c2e(a5),d3 ; 0x0CC530 andi.w #$1,d3 */
    d3 = set_word(r->d[3], (uint16_t)(rd16(m, a5 + 0x1C2Eu) & 1u));
    /* 0x0CC534 moveq #$2,d1 */
    d1 = 2u;
    d4 = r->d[4];
    d7 = r->d[7];
    d2 = r->d[2];
    d5 = r->d[5];
    d6 = r->d[6];

    for (;;) {
        /* 0x0CC536 lea.l $cc642(pc),a4 */
        a4 = 0x000CC642u;
        /* 0x0CC53A move.w #$5e0,d7 ; 0x0CC53E sub.w $1c52(a5),d7 ;
         * 0x0CC542 sub.w $1bc6(a5),d7 */
        d7 = set_word(d7, 0x05E0u);
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 - rd16(m, a5 + 0x1C52u)));
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 - rd16(m, a5 + 0x1BC6u)));
        /* 0x0CC546 move.w #$220,d2 ; 0x0CC54A add.w (a3)+,d2 ;
         * 0x0CC54C sub.w $1c6e(a5),d2 ; 0x0CC550 sub.w $1bc4(a5),d2 */
        d2 = set_word(d2, 0x0220u);
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + rd16(m, a3)));
        a3 += 2u;
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - rd16(m, a5 + 0x1C6Eu)));
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - rd16(m, a5 + 0x1BC4u)));
        /* 0x0CC554 cmpi.w #$150,d2 ; 0x0CC558 bge.w $cc630 */
        if ((int16_t)d2 < 0x0150) {
            /* 0x0CC55C btst.b #$0,$1c2f(a5) ; 0x0CC562 beq.b $cc58e */
            if ((rd8(m, a5 + 0x1C2Fu) & 1u) != 0u) {
                /* 0x0CC564 tst.w $1cfe(a5) ; 0x0CC568 beq.b $cc58c */
                if (rd16(m, a5 + 0x1CFEu) != 0u) {
                    uint32_t a0 = rd32(m, a5 + 0x1D1Cu); /* 0x0CC56A */
                    uint32_t rec;

                    /* 0x0CC56E..0x0CC582 */
                    rec = rd32(m, a4);
                    a4 += 4u;
                    a0 -= 2u; wr16(m, a0, 0x0001u);
                    a0 -= 2u; wr16(m, a0, (uint16_t)d3);
                    a0 -= 2u; wr16(m, a0, 0x00B8u);
                    a0 -= 2u; wr16(m, a0, (uint16_t)d7);
                    a0 -= 2u; wr16(m, a0, (uint16_t)d2);
                    a0 -= 2u; wr16(m, a0, 0x0055u);
                    a0 -= 2u; wr16(m, a0, 0x0000u);
                    a0 -= 4u; wr32(m, a0, rec);
                    /* 0x0CC584 subq.w #$1,$1cfe(a5) ; 0x0CC588 move.l a0,$1d1c(a5) */
                    wr16(m, a5 + 0x1CFEu, (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u));
                    wr32(m, a5 + 0x1D1Cu, a0);
                    r->a[0] = a0;
                }
                /* 0x0CC58C bra.b $cc5c0 */
            } else {
                /* 0x0CC58E tst.w $1cfe(a5) ; 0x0CC592 beq.b $cc5b6 */
                if (rd16(m, a5 + 0x1CFEu) != 0u) {
                    uint32_t a0 = rd32(m, a5 + 0x1D1Cu); /* 0x0CC594 */
                    uint32_t rec;

                    /* 0x0CC598..0x0CC5AC */
                    a4 -= 4u;
                    rec = rd32(m, a4);
                    a0 -= 2u; wr16(m, a0, 0x0001u);
                    a0 -= 2u; wr16(m, a0, (uint16_t)d3);
                    a0 -= 2u; wr16(m, a0, 0x00B8u);
                    a0 -= 2u; wr16(m, a0, (uint16_t)d7);
                    a0 -= 2u; wr16(m, a0, (uint16_t)d2);
                    a0 -= 2u; wr16(m, a0, 0x0055u);
                    a0 -= 2u; wr16(m, a0, 0x0000u);
                    a0 -= 4u; wr32(m, a0, rec);
                    wr16(m, a5 + 0x1CFEu, (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u));
                    wr32(m, a5 + 0x1D1Cu, a0);
                    r->a[0] = a0;
                }
                /* 0x0CC5B6 addq.w #$8,a4 */
                a4 += 8u;
            }

            /* 0x0CC5C0 moveq #$d,d4 ; 0x0CC5C2 swap d7 ; 0x0CC5C4 clr.w d7 */
            d4 = 0x0Du;
            d7 = (d7 << 16) | (d7 >> 16);
            d7 &= 0xFFFF0000u;
            /* 0x0CC5C6 move.l $1c56(a5),d6 ; 0x0CC5CA asr.l #$1,d6 ;
             * 0x0CC5CC add.l $1c56(a5),d6 */
            d6 = rd32(m, a5 + 0x1C56u);
            d6 = (uint32_t)((int32_t)d6 >> 1);
            d6 += rd32(m, a5 + 0x1C56u);
            /* 0x0CC5D0 move.w $1c2e(a5),d5 ;
             * 0x0CC5D4 add.w $cc5ba(pc,d1.w*2),d5 ;
             * 0x0CC5D8 andi.w #$7,d5 */
            d5 = set_word(d5, rd16(m, a5 + 0x1C2Eu));
            d5 = set_word(d5, (uint16_t)((uint16_t)d5 +
                          rd16(m, 0xCC5BAu +
                               (uint32_t)(int32_t)(int16_t)(uint16_t)(d1 & 0xFFFFu) * 2u)));
            d5 = set_word(d5, (uint16_t)((uint16_t)d5 & 7u));
            /* 0x0CC5DC cmpi.w #$4,d5 ; 0x0CC5E0 blt.b $cc5e8 ;
             * 0x0CC5E2 eori.w #$7,d5 ; 0x0CC5E6 addq.w #$1,d5 ;
             * 0x0CC5E8 addq.w #$1,d5 */
            if ((int16_t)(uint16_t)d5 >= 4) {
                d5 = set_word(d5, (uint16_t)((uint16_t)d5 ^ 7u));
                d5 = set_word(d5, (uint16_t)((uint16_t)d5 + 1u));
            }
            d5 = set_word(d5, (uint16_t)((uint16_t)d5 + 1u));
            /* 0x0CC5EA swap d5 ; 0x0CC5EC clr.w d5 ; 0x0CC5EE lsr.l #$3,d5 */
            d5 = (d5 << 16) | (d5 >> 16);
            d5 &= 0xFFFF0000u;
            d5 >>= 3;
            /* 0x0CC5F0 subi.w #$10,d2 */
            d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 0x10u));

            for (;;) {
                uint16_t dw;

                /* 0x0CC5F4 add.l d5,d6 ; 0x0CC5F6 swap d7 ;
                 * 0x0CC5F8 cmp2.w $cc638(pc),d7 ; 0x0CC5FE bcs.b $cc636 */
                d6 += d5;
                d7 = (d7 << 16) | (d7 >> 16);
                if (cmp2_out(m, 0xCC63Au, (uint16_t)d7)) {
                    /* 0x0CC636 addq.w #$4,a4 ; 0x0CC638 bra.b $cc624 */
                    a4 += 4u;
                } else {
                    /* 0x0CC600 tst.w $1cfe(a5) ; 0x0CC604 beq.b $cc624 */
                    if (rd16(m, a5 + 0x1CFEu) != 0u) {
                        uint32_t a0 = rd32(m, a5 + 0x1D1Cu); /* 0x0CC606 */
                        uint32_t rec = rd32(m, a4);

                        a4 += 4u;
                        dw = (uint16_t)d7;
                        /* 0x0CC60A..0x0CC61A */
                        a0 -= 2u; wr16(m, a0, 0x0000u);
                        a0 -= 2u; wr16(m, a0, (uint16_t)d3);
                        a0 -= 2u; wr16(m, a0, 0x00BAu);
                        a0 -= 2u; wr16(m, a0, dw);
                        a0 -= 2u; wr16(m, a0, (uint16_t)d2);
                        a0 -= 2u; wr16(m, a0, 0x0000u);
                        a0 -= 2u; wr16(m, a0, 0x0000u);
                        a0 -= 4u; wr32(m, a0, rec);
                        /* 0x0CC61C subq.w #$1,$1cfe(a5) ;
                         * 0x0CC620 move.l a0,$1d1c(a5) */
                        wr16(m, a5 + 0x1CFEu,
                             (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u));
                        wr32(m, a5 + 0x1D1Cu, a0);
                        r->a[0] = a0;
                    }
                }
                /* 0x0CC624 swap d7 ; 0x0CC626 add.l d6,d7 ;
                 * 0x0CC628 eori.w #$1,d3 ; 0x0CC62C dbra d4,$cc5f4 */
                d7 = (d7 << 16) | (d7 >> 16);
                d7 += d6;
                d3 = set_word(d3, (uint16_t)((uint16_t)d3 ^ 1u));
                if (!ea_dbra(&d4))
                    break;
            }
        }
        /* 0x0CC630 dbra d1,$cc536 */
        if (!ea_dbra(&d1))
            break;
    }

    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[3] = a3;
    r->a[4] = a4;
    r->d[1] = d1;

done:
    r->a[7] += 4u;                                 /* 0x0CC634 rts */
    return 0;
}
