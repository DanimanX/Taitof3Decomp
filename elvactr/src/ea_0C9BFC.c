/* ROM 0x0C9BFC: end-of-area / stage-transition update. While the camera at
 * A5+0x1BC4 is still right of -0x290 run the two state records at A5+0x1C56
 * (object A5-0x842, D7 = 0) and A5+0x1C5A (object A5+0x9A, D7 = -1) through
 * the 0x0C9C70 dispatcher (two entries: 0x0C9C7E and 0x0C9D2C); otherwise just
 * clear the two handlers. Then, when the "entered" flag at A5+0x1C70 and the
 * previous frame's A5+0x1C72 disagree, run object 0x21 through the opcode
 * dispatcher 0x003136 (entering the area) or 0x002F3A (leaving it), and latch
 * the flag. */
#include "ea_auto.h"

/* 0x003706: fold the byte at A5-0x7E19 towards 0x20 by the scale at
 * A5-0x7E1A, store the 7-bit result at A5-0x7E18. D0 is saved. */
static void s_3706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;

    d0 = set_word(0u, rd16(m, a5 - 0x7F2Au));      /* 0x00370A moveq #$0,d0 ; move.w -$7f2a(a5),d0 */
    if (rd16(m, a5 - 0x7E1Cu) != 0u) {             /* 0x003710 tst.w -$7e1c(a5) ; beq.b $3728 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 0x20u)); /* 0x003716 subi.w #$20,d0 */
        if ((int16_t)(uint16_t)d0 >= 0) {          /* 0x00371A bge.b $373c */
            d0 = set_word(d0, rd16(m, a5 - 0x7E1Au)); /* 0x00373C */
        } else {
            d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 *
                            (int32_t)(int16_t)rd16(m, a5 - 0x7E1Au)); /* 0x00371C muls.w */
            d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 8)); /* 0x003720 asr.w #$8,d0 */
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 +
                                         rd16(m, a5 - 0x7E1Au)));      /* 0x003722 */
        }
    } else {
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 0x20u)); /* 0x003728 subi.w #$20,d0 */
        if ((int16_t)(uint16_t)d0 <= 0) {          /* 0x00372C ble.b $373c */
            d0 = set_word(d0, rd16(m, a5 - 0x7E1Au)); /* 0x00373C */
        } else {
            d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 *
                            (int32_t)(int16_t)rd16(m, a5 - 0x7E1Au)); /* 0x00372E muls.w */
            d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 8)); /* 0x003732 asr.w #$8,d0 */
            d0 = set_word(d0, (uint16_t)(-(uint16_t)d0));              /* 0x003734 neg.w d0 */
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 +
                                         rd16(m, a5 - 0x7E1Au)));      /* 0x003736 */
        }
    }
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x007Fu)); /* 0x003740 andi.b #$7f,d0 */
    wr8(m, a5 - 0x7E18u, (uint8_t)d0);             /* 0x003744 move.b d0,-$7e18(a5) */
    /* 0x003748 movem.l (a7)+,d0 */
}

/* ---- opcode handlers of the 0x003136 dispatcher (table at 0x316E) -------- */

/* 0x003178: op 0 and 1 -- drop the sprite entry at A5-0x7EAC[byte] and emit
 * records 0x486 and 0x382 for it. */
static void s_3178(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0], a2;
    uint32_t d0 = 0u;
    uint8_t d2;

    d0 = set_word(d0, rd8(m, a0));                 /* 0x003178 moveq #$0,d0 ; 0x00317A move.b (a0),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x007Fu)); /* 0x00317C andi.b #$7f,d0 */
    a2 = a5 - 0x7EACu;                             /* 0x003180 lea.l -$7eac(a5),a2 */
    d2 = rd8(m, a2 + (uint32_t)(uint16_t)d0);      /* 0x003184 move.b (a2,d0.w),d2 */
    if (d2 == 0u)                                  /* 0x003188 beq.b $31ae */
        return;
    wr8(m, a2 + (uint32_t)(uint16_t)d0, 0x00u);    /* 0x00318A clr.b (a2,d0.w) */
    a2 = a5 - 0x7E2Cu;                             /* 0x00318E */
    wr16(m, a2, 0x0486u); a2 += 2u;                /* 0x003192 move.w #$486,(a2)+ */
    wr8(m, a2, d2); a2 += 1u;                      /* 0x003196 move.b d2,(a2)+ */
    wr8(m, a2, 0x00u); a2 += 1u;                   /* 0x003198 move.b #$0,(a2)+ */
    r->a[2] = a2;
    push_long(m, r, 0x0031A0u);                    /* 0x00319C bsr.w $2e8c */
    (void)Ea_002E8C(m, r);
    a2 = a5 - 0x7E2Cu;                             /* 0x0031A0 */
    wr16(m, a2, 0x0382u); a2 += 2u;                /* 0x0031A4 move.w #$382,(a2)+ */
    wr8(m, a2, d2); a2 += 1u;                      /* 0x0031A8 move.b d2,(a2)+ */
    r->a[2] = a2;
    push_long(m, r, 0x0031AEu);                    /* 0x0031AA bsr.w $2e8c */
    (void)Ea_002E8C(m, r);
    /* 0x0031AE rts */
}

/* 0x0031B0: op 2 -- fire the effect slot (byte(a0)-1)*8 + byte(a0+2). */
static void s_31b0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0], a2, a3;
    uint32_t d0 = 0u;
    uint8_t kind;

    d0 = set_word(d0, rd8(m, a0));                 /* 0x0031B0/0x0031B2 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u)); /* 0x0031B4 subi.w #$1,d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 3)); /* 0x0031B8 asl.w #$3,d0 */
    d0 = set_word(d0, (uint16_t)(((uint16_t)d0 & 0xFF00u) |
                 (uint8_t)((uint8_t)d0 + rd8(m, a0 + 2u)))); /* 0x0031BA add.b $2(a0),d0 */
    a3 = a5 - 0x6152u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 2u; /* 0x0031BE */
    if (rd16(m, a3) == 0u)                         /* 0x0031C4 tst.w (a3) ; beq.b $31ea */
        return;
    a2 = a5 - 0x6171u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0; /* 0x0031C8 */
    kind = rd8(m, a2);                             /* 0x0031CE move.b (a2),d0 */
    if (kind == 0u)                                /* 0x0031D0 beq.b $31ea */
        return;
    wr16(m, a3, 0u);                               /* 0x0031D2 clr.w (a3) */
    wr8(m, a2, 0x00u);                             /* 0x0031D4 clr.b (a2) */
    a2 = a5 - 0x7E2Cu;                             /* 0x0031D6 */
    wr16(m, a2, 0x058Fu); a2 += 2u;                /* 0x0031DA move.w #$58f,(a2)+ */
    wr8(m, a2, rd8(m, a0)); a2 += 1u;              /* 0x0031DE move.b (a0),(a2)+ */
    wr8(m, a2, rd8(m, a0 + 2u)); a2 += 1u;         /* 0x0031E0 */
    wr8(m, a2, kind); a2 += 1u;                    /* 0x0031E4 move.b d0,(a2)+ */
    r->a[2] = a2;
    push_long(m, r, 0x0031EAu);                    /* 0x0031E6 bsr.w $2e8c */
    (void)Ea_002E8C(m, r);
    /* 0x0031EA rts */
}

/* ---- opcode handlers of the 0x002F3A dispatcher (table at 0x2F84) -------- */

/* 0x002F8E: op 0 -- register the sprite (byte < 0x80) or its 7-bit alias and
 * emit records 0x381 and 0x486. */
static void s_2f8e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0], a2;
    uint32_t d0 = 0u;
    uint8_t b0 = rd8(m, a0), b1 = rd8(m, a0 + 1u);
    uint8_t d2;

    d0 = set_word(d0, b0);                         /* 0x002F8E/0x002F90 move.b (a0),d0 */
    if ((int8_t)d0 >= 0) {                         /* 0x002F92 bmi.b $2fd0 */
        a2 = a5 - 0x7EACu;                         /* 0x002F94 */
        wr8(m, a2 + (uint32_t)(uint16_t)d0, b0);   /* 0x002F98 move.b (a0),(a2,d0.w) */
        a2 = a5 - 0x7E2Cu;                         /* 0x002F9C */
        wr16(m, a2, 0x0381u); a2 += 2u;            /* 0x002FA0 move.w #$381,(a2)+ */
        wr8(m, a2, b0); a2 += 1u;                  /* 0x002FA4 move.b (a0),(a2)+ */
        r->a[2] = a2;
        push_long(m, r, 0x002FAAu);                /* 0x002FA6 bsr.w $2e8c */
        (void)Ea_002E8C(m, r);
        wr16(m, a5 - 0x7E1Cu, 0u);                 /* 0x002FAA clr.w -$7e1c(a5) */
        wr16(m, a5 - 0x7E1Au, 0u);                 /* 0x002FAE clr.w -$7e1a(a5) */
        wr8(m, a5 - 0x7E19u, b1);                  /* 0x002FB2 move.b $1(a0),-$7e19(a5) */
        push_long(m, r, 0x002FBCu);                /* 0x002FB8 bsr.w $3706 */
        s_3706(m, r);
        a2 = a5 - 0x7E2Cu;                         /* 0x002FBC */
        wr16(m, a2, 0x0486u); a2 += 2u;            /* 0x002FC0 move.w #$486,(a2)+ */
        wr8(m, a2, b0); a2 += 1u;                  /* 0x002FC4 move.b (a0),(a2)+ */
        wr8(m, a2, rd8(m, a5 - 0x7E18u)); a2 += 1u; /* 0x002FC6 move.b -$7e18(a5),(a2)+ */
        r->a[2] = a2;
        push_long(m, r, 0x002FCEu);                /* 0x002FCA bsr.w $2e8c */
        (void)Ea_002E8C(m, r);
        return;                                    /* 0x002FCE rts */
    }

    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x007Fu)); /* 0x002FD0 andi.b #$7f,d0 */
    a2 = a5 - 0x7EACu;                             /* 0x002FD4 */
    wr8(m, a2 + (uint32_t)(uint16_t)d0, b0);       /* 0x002FD8 move.b (a0),(a2,d0.w) */
    d2 = (uint8_t)d0;                              /* 0x002FDC move.b d0,d2 */
    a2 = a5 - 0x7E2Cu;                             /* 0x002FDE */
    wr16(m, a2, 0x0381u); a2 += 2u;                /* 0x002FE2 */
    wr8(m, a2, b0); a2 += 1u;                      /* 0x002FE6 */
    r->a[2] = a2;
    push_long(m, r, 0x002FECu);                    /* 0x002FE8 bsr.w $2e8c */
    (void)Ea_002E8C(m, r);
    wr16(m, a5 - 0x7E1Cu, 0u);                     /* 0x002FEC */
    wr16(m, a5 - 0x7E1Au, 0u);                     /* 0x002FF0 */
    wr8(m, a5 - 0x7E19u, b1);                      /* 0x002FF4 */
    push_long(m, r, 0x002FFEu);                    /* 0x002FFA bsr.w $3706 */
    s_3706(m, r);
    a2 = a5 - 0x7E2Cu;                             /* 0x002FFE */
    wr16(m, a2, 0x0486u); a2 += 2u;                /* 0x003002 */
    wr8(m, a2, b0); a2 += 1u;                      /* 0x003006 */
    wr8(m, a2, rd8(m, a5 - 0x7E18u)); a2 += 1u;    /* 0x003008 */
    r->a[2] = a2;
    push_long(m, r, 0x003010u);                    /* 0x00300C bsr.w $2e8c */
    (void)Ea_002E8C(m, r);
    a2 = a5 - 0x7E2Cu;                             /* 0x003010 */
    wr16(m, a2, 0x0486u); a2 += 2u;                /* 0x003014 */
    wr8(m, a2, d2); a2 += 1u;                      /* 0x003018 move.b d2,(a2)+ */
    wr8(m, a2, rd8(m, a5 - 0x7E18u)); a2 += 1u;    /* 0x00301A */
    r->a[2] = a2;
    push_long(m, r, 0x003022u);                    /* 0x00301E bsr.w $2e8c */
    (void)Ea_002E8C(m, r);
    /* 0x003022 rts */
}

/* 0x003024: op 1 -- same registration, plus the 0x488 record. */
static void s_3024(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0], a2;
    uint32_t d0 = 0u;
    uint8_t b0 = rd8(m, a0);

    d0 = set_word(d0, b0);                         /* 0x003024/0x003026 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x007Fu)); /* 0x003028 andi.w #$7f,d0 */
    a2 = a5 - 0x7EACu;                             /* 0x00302C */
    wr8(m, a2 + (uint32_t)(uint16_t)d0, b0);       /* 0x003030 move.b (a0),(a2,d0.w) */
    a2 = a5 - 0x7E2Cu;                             /* 0x003034 */
    wr16(m, a2, 0x0381u); a2 += 2u;                /* 0x003038 */
    wr8(m, a2, b0); a2 += 1u;                      /* 0x00303C */
    r->a[2] = a2;
    push_long(m, r, 0x003042u);                    /* 0x00303E bsr.w $2e8c */
    (void)Ea_002E8C(m, r);
    wr16(m, a5 - 0x7E1Cu, 0u);                     /* 0x003042 */
    wr16(m, a5 - 0x7E1Au, 0u);                     /* 0x003046 */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));         /* 0x00304A */
    push_long(m, r, 0x003054u);                    /* 0x003050 bsr.w $3706 */
    s_3706(m, r);
    a2 = a5 - 0x7E2Cu;                             /* 0x003054 */
    wr16(m, a2, 0x0486u); a2 += 2u;                /* 0x003058 */
    wr8(m, a2, b0); a2 += 1u;                      /* 0x00305C */
    wr8(m, a2, rd8(m, a5 - 0x7E18u)); a2 += 1u;    /* 0x00305E */
    r->a[2] = a2;
    push_long(m, r, 0x003066u);                    /* 0x003062 bsr.w $2e8c */
    (void)Ea_002E8C(m, r);
    a2 = a5 - 0x7E2Cu;                             /* 0x003066 */
    wr16(m, a2, 0x0488u); a2 += 2u;                /* 0x00306A move.w #$488,(a2)+ */
    wr8(m, a2, b0); a2 += 1u;                      /* 0x00306E */
    wr8(m, a2, rd8(m, a0 + 2u)); a2 += 1u;         /* 0x003070 move.b $2(a0),(a2)+ */
    r->a[2] = a2;
    push_long(m, r, 0x003078u);                    /* 0x003074 bsr.w $2e8c */
    (void)Ea_002E8C(m, r);
    /* 0x003078 rts */
}

/* 0x00307A: op 2 -- arm the effect slot (byte(a0)-1)*8 + byte(a0+2), emit
 * records 0x58F / 0x68D / 0x68E and store byte(a0+6) x 0x3C in the slot. */
static void s_307a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0], a2;
    uint32_t d0 = 0u;
    uint32_t p1, p2;   /* the two addresses the ROM leaves on the stack */
    uint8_t b0 = rd8(m, a0), b2 = rd8(m, a0 + 2u);
    uint8_t kind;

    d0 = set_word(d0, b0);                         /* 0x00307A/0x00307C */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u)); /* 0x00307E subi.w #$1,d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 3)); /* 0x003082 asl.w #$3,d0 */
    d0 = set_word(d0, (uint16_t)(((uint16_t)d0 & 0xFF00u) |
                 (uint8_t)((uint8_t)d0 + b2)));    /* 0x003084 add.b $2(a0),d0 */
    p1 = a5 - 0x6152u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 2u; /* 0x003088 pea.l */
    p2 = a5 - 0x6171u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0;      /* 0x00308E pea.l */

    if (rd16(m, p1) != 0u) {                       /* 0x003094 tst.w (p1) ; beq.b $30b8 */
        kind = rd8(m, p2);                         /* 0x00309C move.b (p2),d0 */
        if (kind != 0u) {                          /* 0x0030A2 beq.b $30b8 */
            a2 = a5 - 0x7E2Cu;                     /* 0x0030A4 */
            wr16(m, a2, 0x058Fu); a2 += 2u;        /* 0x0030A8 */
            wr8(m, a2, b0); a2 += 1u;              /* 0x0030AC */
            wr8(m, a2, b2); a2 += 1u;              /* 0x0030AE */
            wr8(m, a2, kind); a2 += 1u;            /* 0x0030B2 */
            r->a[2] = a2;
            push_long(m, r, 0x0030B8u);            /* 0x0030B4 bsr.w $2e8c */
            (void)Ea_002E8C(m, r);
        }
    }
    a2 = a5 - 0x7E2Cu;                             /* 0x0030B8 */
    wr16(m, a2, 0x068Du); a2 += 2u;                /* 0x0030BC move.w #$68d,(a2)+ */
    wr8(m, a2, b0); a2 += 1u;                      /* 0x0030C0 */
    wr8(m, a2, b2); a2 += 1u;                      /* 0x0030C2 */
    wr8(m, a2, rd8(m, a0 + 3u)); a2 += 1u;         /* 0x0030C6 move.b $3(a0),(a2)+ */
    wr8(m, a2, rd8(m, a0 + 4u)); a2 += 1u;         /* 0x0030CA move.b $4(a0),(a2)+ */
    r->a[2] = a2;
    push_long(m, r, 0x0030D2u);                    /* 0x0030CE bsr.w $2e8c */
    (void)Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E1Cu, 0xFFFFu);                /* 0x0030D2 move.w #$ffff,-$7e1c(a5) */
    wr16(m, a5 - 0x7E1Au, 0u);                     /* 0x0030D8 clr.w -$7e1a(a5) */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));         /* 0x0030DC */
    push_long(m, r, 0x0030E6u);                    /* 0x0030E2 bsr.w $3706 */
    s_3706(m, r);
    a2 = a5 - 0x7E2Cu;                             /* 0x0030E6 */
    wr16(m, a2, 0x068Eu); a2 += 2u;                /* 0x0030EA move.w #$68e,(a2)+ */
    wr8(m, a2, b0); a2 += 1u;                      /* 0x0030EE */
    wr8(m, a2, b2); a2 += 1u;                      /* 0x0030F0 */
    wr8(m, a2, rd8(m, a0 + 5u)); a2 += 1u;         /* 0x0030F4 move.b $5(a0),(a2)+ */
    wr8(m, a2, rd8(m, a5 - 0x7E18u)); a2 += 1u;    /* 0x0030F8 */
    r->a[2] = a2;
    push_long(m, r, 0x003100u);                    /* 0x0030FC bsr.w $2e8c */
    (void)Ea_002E8C(m, r);

    wr8(m, p2, rd8(m, a0 + 5u));                   /* 0x003100/0x003102 move.b $5(a0),(p2) */
    d0 = set_word(0u, (uint16_t)(int16_t)(int8_t)rd8(m, a0 + 6u)); /* 0x003108..0x00310E ext.w d0 */
    if ((int16_t)(uint16_t)d0 < 0) {               /* 0x003110 bmi.b $311a */
        /* store the negative word as is */
    } else if ((uint16_t)d0 != 0u) {               /* 0x003112 bne.b $3116 */
        d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 0x3C); /* 0x003116 muls.w #$3c,d0 */
    } else {
        d0 = 0x3Cu;                                /* 0x003114 moveq #$1,d0 ; 0x003116 muls.w */
    }
    wr16(m, p1, (uint16_t)d0);                     /* 0x00311A move.w d0,(p1) */
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    /* 0x00311C rts */
}

/* 0x00311E: op 3 -- copy byte-counted bytes from the object to the sprite
 * list at (A1,D1.w), wrapping D1 at 0x400. */
static void s_311e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0 = rd8(m, a0);                      /* 0x00311E/0x003120 move.b (a0)+,d0 */
    uint16_t d1 = (uint16_t)r->d[1];
    int i, n = (int)d0;                            /* dbra entered at 0x312e: body D0 times */

    a0 += 1u;
    for (i = 0; i < n; ++i) {
        wr8(m, r->a[1] + (uint32_t)d1, rd8(m, a0)); /* 0x003124 move.b (a0)+,(a1,d1.w) */
        a0 += 1u;
        d1 = (uint16_t)(d1 + 1u);                  /* 0x003128 addq.w #$1,d1 */
        d1 = (uint16_t)(d1 & 0x03FFu);             /* 0x00312A andi.w #$3ff,d1 */
    }
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    /* 0x003132 rts */
}

/* 0x003136: run object (20,SP) through the opcode table at 0x316E.
 * D0-D2/A0-A3 are saved, so only memory (and the sprite pointer) changes. */
static void s_3136(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t s = r->a[7];
    uint32_t e_d0 = r->d[0], e_d1 = r->d[1], e_d2 = r->d[2];
    uint32_t e_a0 = r->a[0], e_a1 = r->a[1], e_a2 = r->a[2], e_a3 = r->a[3];
    uint16_t d0, target;
    uint8_t op;

    d0 = rd16(m, s + 4u);                          /* 0x00313A move.w $20(a7),d0 */
    r->a[1] = 0x00C00000u;                         /* 0x00313E lea.l $c00000.l,a1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, 0x00C00480u) >> 1)); /* 0x003144/0x003148 */
    r->a[0] = rd32(m, a5 - 0x7EB4u);               /* 0x00314A */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x00314E */
    op = rd8(m, r->a[0]);                          /* 0x003152/0x003154 move.b (a0)+,d0 */
    r->a[0] += 1u;
    /* 0x003156 move.w $316e(pc,d0.w*2),d0 ; 0x00315E jsr $316e(pc,d0.w) */
    target = (uint16_t)(0x316Eu + rd16(m, 0x316Eu +
                        (uint32_t)(uint16_t)(uint16_t)op * 2u));
    switch (target) {
    case 0x3178u: s_3178(m, r); break;
    case 0x31B0u: s_31b0(m, r); break;
    default: break;                                /* 0x31EC: bare rts */
    }
    {
        uint16_t d1 = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]); /* 0x003162 */
        wr16(m, 0x00C00480u, d1);                  /* 0x003164 move.w d1,$480(a1) */
    }
    /* 0x003168 movem.l (a7)+,d0-d2/a0-a3 */
    r->d[0] = e_d0; r->d[1] = e_d1; r->d[2] = e_d2;
    r->a[0] = e_a0; r->a[1] = e_a1; r->a[2] = e_a2; r->a[3] = e_a3;
    r->a[7] = s + 4u;                              /* 0x00316C rts */
}

/* 0x002F3A: run object (1C,SP) through the opcode table at 0x2F84. Skipped
 * entirely while A5-0x7EB0 is set or the index is out of range. */
static void s_2f3a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t s = r->a[7];
    uint32_t e_d0 = r->d[0], e_d1 = r->d[1], e_d2 = r->d[2];
    uint32_t e_a0 = r->a[0], e_a1 = r->a[1], e_a2 = r->a[2];
    uint16_t d0, target;
    uint8_t op;

    if (rd8(m, a5 - 0x7EB0u) != 0u)                /* 0x002F3E tst.b -$7eb0(a5) ; bne.b $2f7e */
        goto out;
    d0 = rd16(m, s + 4u);                          /* 0x002F44 move.w $1c(a7),d0 */
    if ((int16_t)d0 < 0)                           /* 0x002F48 bmi.b $2f7e */
        goto out;
    if ((int16_t)d0 > (int16_t)rd16(m, 0x00008334u)) /* 0x002F4A cmp.w $8334.l,d0 ; bgt.b */
        goto out;
    r->a[1] = 0x00C00000u;                         /* 0x002F54 */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, 0x00C00480u) >> 1)); /* 0x002F5A */
    r->a[0] = rd32(m, a5 - 0x7EB4u);               /* 0x002F60 */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x002F64 */
    op = rd8(m, r->a[0]);                          /* 0x002F68/0x002F6A move.b (a0)+,d0 */
    r->a[0] += 1u;
    /* 0x002F6C move.w $2f84(pc,d0.w*2),d0 ; 0x002F74 jsr $2f84(pc,d0.w) */
    target = (uint16_t)(0x2F84u + rd16(m, 0x2F84u +
                        (uint32_t)(uint16_t)(uint16_t)op * 2u));
    switch (target) {
    case 0x2F8Eu: s_2f8e(m, r); break;
    case 0x3024u: s_3024(m, r); break;
    case 0x307Au: s_307a(m, r); break;
    case 0x311Eu: s_311e(m, r); break;
    default: break;                                /* 0x3134: bare rts */
    }
    {
        uint16_t d1 = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]); /* 0x002F78 */
        wr16(m, 0x00C00480u, d1);                  /* 0x002F7A */
    }
out:
    /* 0x002F7E movem.l (a7)+,d0-d2/a0-a2 */
    r->d[0] = e_d0; r->d[1] = e_d1; r->d[2] = e_d2;
    r->a[0] = e_a0; r->a[1] = e_a1; r->a[2] = e_a2;
    r->a[7] = s + 4u;                              /* 0x002F82 rts */
}

/* ---- the two 0x0C9C70 state handlers ------------------------------------ */

/* 0x0C9D8E: shared tail -- freeze the object's +0xCE and clear +0x848. */
static void s_c9d8e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];

    wr16(m, a3 + 0x00CEu, 0x8000u);                /* 0x0C9D8E move.w #$8000,$ce(a3) */
    wr16(m, a3 + 0x0848u, 0u);                     /* 0x0C9D94 clr.w $848(a3) */
    /* 0x0C9D98 rts */
}

/* 0x0C9D2C: state 1 -- count the record down and either finish it (+0xCE =
 * 0x8000) or drop it. D7 tells the two player halves apart for the 0x7F48 /
 * 0x7F47 / 0x7F44 / 0x7F43 flags. */
static void s_c9d2c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a3 = r->a[3], a4 = r->a[4];

    if ((int16_t)rd16(m, a3) < 0) {                /* 0x0C9D2C tst.w (a3) ; bpl.b $c9d46 */
        if ((uint16_t)r->d[7] == 0u) {             /* 0x0C9D30 tst.w d7 ; bne.b $c9d3e */
            wr8(m, a5 - 0x7F48u, 0xFFu);           /* 0x0C9D34 st.b -$7f48(a5) */
            wr8(m, a5 - 0x7F47u, 0x00u);           /* 0x0C9D38 sf.b -$7f47(a5) */
        } else {
            wr8(m, a5 - 0x7F44u, 0xFFu);           /* 0x0C9D3E st.b -$7f44(a5) */
            wr8(m, a5 - 0x7F43u, 0x00u);           /* 0x0C9D42 sf.b -$7f43(a5) */
        }
    }
    wr16(m, a4 + 0x0002u, (uint16_t)(rd16(m, a4 + 0x0002u) - 1u)); /* 0x0C9D46 subq.w #$1,$2(a4) */
    if ((int16_t)rd16(m, a4 + 0x0002u) < 0) {      /* 0x0C9D4A bmi.b $c9d8c */
        wr8(m, a4, 0xFFu);                         /* 0x0C9D8C st.b (a4) */
        s_c9d8e(m, r);
        return;
    }
    if ((int16_t)rd16(m, a4 + 0x0002u) >= (int16_t)0x0018) { /* 0x0C9D4C cmpi.w #$18,$2(a4) ; blt.b */
        wr16(m, a3 + 0x00A4u, (uint16_t)(rd16(m, a3 + 0x00A4u) - 1u)); /* 0x0C9D54 */
        wr16(m, a3 + 0x00A6u, 0u);                 /* 0x0C9D58 clr.w $a6(a3) */
    }
    wr32(m, a3 + 0x00A0u, rd32(m, a3 + 0x00A0u) - 0x00018000u); /* 0x0C9D5C subi.l #$18000,$a0(a3) */
    wr32(m, a3 + 0x00C2u, 0u);                     /* 0x0C9D64 */
    wr32(m, a3 + 0x00C6u, 0u);                     /* 0x0C9D68 */
    wr32(m, a3 + 0x0048u, 0u);                     /* 0x0C9D6C */
    wr32(m, a3 + 0x004Au, 0u);                     /* 0x0C9D70 */
    wr16(m, a3 + 0x0826u, 0u);                     /* 0x0C9D74 */
    wr32(m, a3 + 0x005Au, 0u);                     /* 0x0C9D78 */
    wr16(m, a3 + 0x00CEu, 0x8000u);                /* 0x0C9D7C */
    wr8(m, a3 + 0x0848u, 0xFFu);                   /* 0x0C9D82 st.b $848(a3) */
    wr8(m, a5 + 0x1C70u, 0xFFu);                   /* 0x0C9D86 st.b $1c70(a5) */
    /* 0x0C9D8A rts */
}

/* 0x0C9C7E: state 0 -- keep the object's +0xCE in step with the camera until
 * the player is close enough and holding the right key, then arm state 1. */
static void s_c9c7e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a3 = r->a[3], a4 = r->a[4];
    uint16_t d0, d1;

    if ((int16_t)rd16(m, a5 + 0x1BC4u) >= (int16_t)0xFFA0) /* 0x0C9C7E cmpi.w #$ffa0,$1bc4(a5) ; bge.w */
        return;                                    /* 0x0C9D2A rts */

    d0 = rd16(m, a3 + 0x00F4u);                    /* 0x0C9C88 move.w $f4(a3),d0 */
    if ((int16_t)d0 < (int16_t)rd16(m, a3 + 0x00ECu)) /* 0x0C9C8C cmp.w $ec(a3),d0 ; bge.b */
        d0 = rd16(m, a3 + 0x00ECu);                /* 0x0C9C92 */
    d0 = (uint16_t)(d0 + rd16(m, a3 + 0x00A4u));   /* 0x0C9C96 add.w $a4(a3),d0 */
    d0 = (uint16_t)(d0 - 0x007Au);                 /* 0x0C9C9A subi.w #$7a,d0 */
    if ((int16_t)d0 < 0)                           /* 0x0C9C9E bpl.b $c9ca2 */
        d0 = 0u;                                   /* 0x0C9CA0 moveq #$0,d0 */
    if ((int16_t)d0 > (int16_t)0x0070)             /* 0x0C9CA2 cmpi.w #$70,d0 ; ble.b */
        d0 = 0x0070u;                              /* 0x0C9CA8 move.w #$70,d0 */
    d1 = d0;                                       /* 0x0C9CAC move.w d0,d1 */
    d0 = (uint16_t)(d0 + d0);                      /* 0x0C9CAE add.w d0,d0 */
    d0 = (uint16_t)(d0 + d1);                      /* 0x0C9CB0 add.w d1,d0 */
    d0 = (uint16_t)((int16_t)d0 >> 1);             /* 0x0C9CB2 asr.w #$1,d0 */
    d0 = (uint16_t)(d0 + 0xFEEAu);                 /* 0x0C9CB4 addi.w #$feea,d0 */
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    wr16(m, a3 + 0x00CEu, d0);                     /* 0x0C9CB8 move.w d0,$ce(a3) */

    if ((int16_t)rd16(m, a5 + 0x1BACu) < (int16_t)0x01B0) /* 0x0C9CBC ; blt.b */
        return;
    if ((int16_t)rd16(m, a3 + 0x0086u) < 0)        /* 0x0C9CC4 tst.w $86(a3) ; bmi.b */
        return;
    if ((int16_t)rd16(m, a3 + 0x0002u) >= 0)       /* 0x0C9CCA tst.w $2(a3) ; bpl.b */
        return;
    if (rd32(m, a3) == 0x0001FF01u)                /* 0x0C9CD0 cmpi.l #$1ff01,(a3) ; beq.b */
        return;
    if ((int32_t)rd32(m, a3 + 0x009Cu) <= 0)       /* 0x0C9CD8 tst.l $9c(a3) ; ble.b */
        return;
    if ((int16_t)rd16(m, a3 + 0x0066u) <= (int16_t)0x007A) { /* 0x0C9CDE ; ble.w $c9d8c */
        wr8(m, a4, 0xFFu);                         /* 0x0C9D8C st.b (a4) */
        s_c9d8e(m, r);
        return;
    }
    d0 = rd16(m, a3 + 0x00EEu);                    /* 0x0C9CE8 */
    d0 = (uint16_t)(d0 + rd16(m, a3 + 0x00A0u));   /* 0x0C9CEC */
    d0 = (uint16_t)(d0 - 0xFF92u);                 /* 0x0C9CF0 subi.w #$ff92,d0 */
    r->d[0] = set_word(r->d[0], d0);
    if (d0 > 4u)                                   /* 0x0C9CF4 cmpi.w #$4,d0 ; bhi.b */
        return;
    if ((int32_t)rd32(m, a3 + 0x00AEu) <= 0)       /* 0x0C9CFA tst.l $ae(a3) ; ble.b */
        return;
    /* 0x0C9D00 move.l ([$ae,a3],$c),d0 : the pointer at A3+0xAE plus 0x0C */
    r->d[0] = rd32(m, rd32(m, a3 + 0x00AEu) + 0x000Cu);
    if ((r->d[0] & 0x00008000u) == 0u)             /* 0x0C9D08 andi.l #$8000,d0 ; beq.b */
        return;
    wr16(m, a4, 0x0001u);                          /* 0x0C9D10 move.w #$1,(a4) */
    wr16(m, a4 + 0x0002u, 0x0088u);                /* 0x0C9D14 move.w #$88,$2(a4) */
    wr16(m, a3 + 0x082Au, 0x00B4u);                /* 0x0C9D1A move.w #$b4,$82a(a3) */
    wr16(m, a3 + 0x0826u, 0u);                     /* 0x0C9D20 clr.w $826(a3) */
    wr32(m, a3 + 0x005Au, 0u);                     /* 0x0C9D24 clr.l $5a(a3) */
    s_c9d2c(m, r);                                 /* 0x0C9D28 bra.b $c9d2c */
}

/* 0x0C9C70: dispatch the state record at A4 through the two-entry pointer
 * table at 0x0C9C68; a negative state takes the 0x0C9D8E tail directly. */
static void s_c9c70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t s = r->a[7];
    uint16_t d0 = rd16(m, r->a[4]);                /* 0x0C9C70 move.w (a4),d0 */

    r->d[0] = set_word(r->d[0], d0);
    if ((int16_t)d0 < 0) {                         /* 0x0C9C72 bmi.w $c9d8e */
        s_c9d8e(m, r);
    } else {
        uint32_t target = rd32(m, 0x000C9C68u +
                               (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x0C9C76 */
        switch (target) {
        case 0x000C9C7Eu: s_c9c7e(m, r); break;
        case 0x000C9D2Cu: s_c9d2c(m, r); break;
        default: break;                            /* the table holds only these two */
        }
    }
    r->a[7] = s + 4u;                              /* 0x0C9C7C rts */
}

int Ea_0C9BFC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    if ((int16_t)rd16(m, a5 + 0x1BC4u) < (int16_t)0xFD70) { /* 0x0C9BFC cmpi.w #$fd70 ; blt.b */
        wr16(m, a5 - 0x0774u, 0x8000u);            /* 0x0C9C24 move.w #$8000,-$774(a5) */
        wr16(m, a5 + 0x0168u, 0x8000u);            /* 0x0C9C2A move.w #$8000,$168(a5) */
    } else {
        r->a[4] = a5 + 0x1C56u;                    /* 0x0C9C04 lea.l $1c56(a5),a4 */
        r->a[3] = a5 - 0x0842u;                    /* 0x0C9C08 lea.l -$842(a5),a3 */
        r->d[7] = 0u;                              /* 0x0C9C0C moveq #$0,d7 */
        push_long(m, r, 0x0C9C12u);                /* 0x0C9C0E bsr.w $c9c70 */
        s_c9c70(m, r);

        r->a[4] = a5 + 0x1C5Au;                    /* 0x0C9C12 lea.l $1c5a(a5),a4 */
        r->a[3] = a5 + 0x009Au;                    /* 0x0C9C16 lea.l $9a(a5),a3 */
        r->d[7] = 0xFFFFFFFFu;                     /* 0x0C9C1A moveq #$ff,d7 */
        push_long(m, r, 0x0C9C20u);                /* 0x0C9C1C bsr.w $c9c70 */
        s_c9c70(m, r);
    }

    if (rd16(m, a5 + 0x1C70u) == 0u) {             /* 0x0C9C30 tst.w $1c70(a5) ; bne.b $c9c4a */
        if (rd16(m, a5 + 0x1C72u) != 0u) {         /* 0x0C9C36 tst.w $1c72(a5) ; beq.b $c9c5c */
            push_word(m, r, 0x0021u);              /* 0x0C9C3C move.w #$21,-(a7) */
            push_long(m, r, 0x0C9C46u);            /* 0x0C9C40 jsr $3136.l */
            s_3136(m, r);
            r->a[7] += 2u;                         /* 0x0C9C46 addq.l #$2,a7 */
        }
    } else {
        if (rd16(m, a5 + 0x1C72u) == 0u) {         /* 0x0C9C4A tst.w $1c72(a5) ; bne.b $c9c5c */
            push_word(m, r, 0x0021u);              /* 0x0C9C50 move.w #$21,-(a7) */
            push_long(m, r, 0x0C9C5Au);            /* 0x0C9C54 jsr $2f3a.l */
            s_2f3a(m, r);
            r->a[7] += 2u;                         /* 0x0C9C5A addq.l #$2,a7 */
        }
    }

    wr16(m, a5 + 0x1C72u, rd16(m, a5 + 0x1C70u));  /* 0x0C9C5C */
    wr16(m, a5 + 0x1C70u, 0u);                     /* 0x0C9C62 clr.w $1c70(a5) */
    r->a[7] = sp + 4u;                             /* 0x0C9C66 rts */
    return 0;
}
