/* ROM 0x0CAE28: per-frame "level done" detector. 0x0CAE3E runs the corridor
 * logic, 0x0CAFB2 latches the lift-arrival flag into the two actor records
 * (when the lift is not already latched and the stage counter at A5+0x1C02
 * has reached 5), 0x0CB03C drives the floor indicator, 0x0CB012 paints the
 * arrow row once A5+0x1BAC reaches 0x480, and 0x0CB176 finishes. */
#include "ea_auto.h"

/* 0x0CAFD2: at A0 lies an actor record. Latch the "arrived" byte when the
 * record's word +2 has its sign bit set, its long +0x9C is positive, its
 * word +0x66 is 0xFD28, its pointer long +0xAE is positive and the DWORD at
 * ([$ae,a0],$c) - the pointer fetched from A0+0xAE plus 0x000C - has bit 17
 * set: set byte +0x84A, the frame byte A5+0x34FA, the done byte A5+0x1C54
 * and copy the record word +4 to A5+0x1C9E. */
static void s_CAFD2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];

    /* 0x0CAFD2 tst.w 2(a0) ; 0x0CAFD6 bpl.b $cb010 */
    if ((int16_t)rd16(m, a0 + 2u) < 0 &&
        /* 0x0CAFD8 tst.l $9c(a0) ; 0x0CAFDC ble.b $cb010 */
        (int32_t)rd32(m, a0 + 0x9Cu) > 0 &&
        /* 0x0CAFDE cmpi.w #$fd28,$66(a0) ; 0x0CAFE4 bne.w $cb010 */
        rd16(m, a0 + 0x66u) == 0xFD28u &&
        /* 0x0CAFE8 tst.l $ae(a0) ; 0x0CAFEC ble.b $cb010 */
        (int32_t)rd32(m, a0 + 0xAEu) > 0) {
        /* 0x0CAFEE move.l ([$ae,a0],$c),d0 ; 0x0CAFF6 andi.l #$20000,d0 ;
         * 0x0CAFFC beq.b $cb010 */
        d0 = rd32(m, rd32(m, a0 + 0xAEu) + 0x0Cu) & 0x20000u;
        if (d0 != 0u) {
            wr8(m, a0 + 0x84Au, 0xFFu);            /* 0x0CAFFE st.b $84a(a0) */
            wr8(m, a5 + 0x34FAu, 0xFFu);           /* 0x0CB002 st.b $34fa(a5) */
            wr8(m, a5 + 0x1C54u, 0xFFu);           /* 0x0CB006 st.b $1c54(a5) */
            wr16(m, a5 + 0x1C9Eu, rd16(m, a0 + 4u)); /* 0x0CB00A */
        }
    }
    r->d[0] = d0;
    r->a[7] += 4u;                                 /* 0x0CB010 rts */
}

/* 0x0CAFB2: while the done byte A5+0x1C54 is clear and the stage counter at
 * A5+0x1C02 is >= 5, apply the latch check to A5-0x842 and to A5+0x9A. */
static void s_CAFB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0CAFB2 tst.w $1c54(a5) ; 0x0CAFB6 bne.b $cafd0 */
    if (rd16(m, a5 + 0x1C54u) != 0u)
        goto done;
    /* 0x0CAFB8 cmpi.w #$5,$1c02(a5) ; 0x0CAFBE blt.b $cafd0 */
    if ((int16_t)rd16(m, a5 + 0x1C02u) < 5)
        goto done;

    r->a[0] = a5 - 0x842u;                         /* 0x0CAFC0 lea.l -$842(a5),a0 */
    push_long(m, r, 0x0CAFC8u);                    /* 0x0CAFC4 bsr.w $cafd2 */
    s_CAFD2(m, r);

    r->a[0] = a5 + 0x9Au;                          /* 0x0CAFC8 lea.l $9a(a5),a0 */
    push_long(m, r, 0x0CAFD0u);                    /* 0x0CAFCC bsr.w $cafd2 */
    s_CAFD2(m, r);

done:
    r->a[7] += 4u;                                 /* 0x0CAFD0 rts */
}

/* 0x0C9302: fill 0xE8 words with D0.w starting at A0, or at A0+0x30 when the
 * A5-0x7EC2 flip word is clear. A0 ends past the last word, D1.w ends 0xFFFF. */
static void s_C9302(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0];
    uint32_t d1 = 0x00E7u;

    /* 0x0C9302 move.w #$e7,d1 ; 0x0C9306 tst.w -$7ec2(a5) ;
     * 0x0C930A bne.b $c9310 ; 0x0C930C lea.l $30(a0),a0 */
    if (rd16(m, r->a[5] - 0x7EC2u) == 0u)
        a0 += 0x30u;
    for (;;) {
        wr16(m, a0, (uint16_t)d0);                 /* 0x0C9310 move.w d0,(a0)+ */
        a0 += 2u;
        d1 = (d1 - 1u) & 0xFFFFu;                  /* 0x0C9312 dbra d1,$c9310 */
        if (d1 == 0xFFFFu)
            break;
    }
    r->a[0] = a0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[7] += 4u;                                 /* 0x0C9316 rts */
}

/* 0x0CB012: once A5+0x1BAC reaches 0x480, set A5+0x1C52 and paint the arrow
 * row 0x3008 from 0x62B200. */
static void s_CB012(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0CB012 tst.w $1c52(a5) ; 0x0CB016 bne.b $cb032 */
    if (rd16(m, a5 + 0x1C52u) != 0u)
        goto done;
    /* 0x0CB018 cmpi.w #$480,$1bac(a5) ; 0x0CB01E blt.b $cb032 */
    if ((int16_t)rd16(m, a5 + 0x1BACu) < 0x480)
        goto done;

    wr8(m, a5 + 0x1C52u, 0xFFu);                   /* 0x0CB020 st.b $1c52(a5) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x3008u;   /* 0x0CB024 move.w #$3008,d0 */
    r->a[0] = 0x0062B200u;                         /* 0x0CB028 lea.l $62b200.l,a0 */
    push_long(m, r, 0x0CB032u);                    /* 0x0CB02E bsr.w $c9302 */
    s_C9302(m, r);

done:
    r->a[7] += 4u;                                 /* 0x0CB032 rts */
}

int Ea_0CAE28(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0CAE2Cu);                    /* 0x0CAE28 bsr.w $cae3e */
    Ea_0CAE3E(m, r);

    push_long(m, r, 0x0CAE30u);                    /* 0x0CAE2C bsr.w $cafb2 */
    s_CAFB2(m, r);

    push_long(m, r, 0x0CAE34u);                    /* 0x0CAE30 bsr.w $cb03c */
    Ea_0CB03C(m, r);

    push_long(m, r, 0x0CAE38u);                    /* 0x0CAE34 bsr.w $cb012 */
    s_CB012(m, r);

    push_long(m, r, 0x0CAE3Cu);                    /* 0x0CAE38 bsr.w $cb176 */
    Ea_0CB176(m, r);

    r->a[7] += 4u;                                 /* 0x0CAE3C rts */
    return 0;
}
