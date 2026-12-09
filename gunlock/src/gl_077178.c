/* ROM 0x077178: initialise and then run the enemy "strafe" block at A4: seed
 * the speed/target fields from the 0x77B14 script table, fetch the first record
 * with 0x0775FA, derive the approach speed with 0x077732, and every frame ease
 * x toward $7C(A4) and y toward $84(A4) (the shear A5-0x2950/0x2954 offsets are
 * applied when the $A4(A4) toggle bit is set), dispatch the behaviour byte
 * through 0x0772E6, and on the "dead" branch draw the two 0xC596E halves plus
 * the 0xC370E body sprite before 0x03058A hands the lock-on slot over.
 * The four pc-relative sub-routines (0x0775FA, 0x077732, 0x077770, 0x0772E6)
 * are separate functions.tsv entries not yet in gl_auto.h, so they are copied
 * here as static helpers (each is also validated by its own capture).
 */
#include "gl_auto.h"

static int sGl_0775FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a2, d0, d1;
    uint16_t w;
    uint8_t mode;

    /* 0x0775FA tst.b $62(a4) ; 0x0775FE bpl.w $776d0 */
    if ((int8_t)rd8(m, a4 + 0x62u) >= 0) {
        r->a[7] = sp + 4u;                             /* 0x0776D0 rts */
        return 0;
    }

    a2 = rd32(m, a4 + 0x98u);                          /* 0x077602 movea.l $98(a4),a2 */
    r->a[2] = a2;

    /* 0x077606 tst.b $42(a4) ; 0x07760A bmi.b $77612 */
    if ((int8_t)rd8(m, a4 + 0x42u) >= 0) {
        wr32(m, a4 + 0x7Cu, rd32(m, a2));              /* 0x07760C move.l (a2)+,$7c(a4) */
        a2 += 4u;
    } else {
        d0 = rd32(m, a2);                              /* 0x077612 move.l (a2)+,d0 */
        a2 += 4u;
        wr32(m, a4 + 0x7Cu, rd32(m, a4 + 0x7Cu) + d0); /* 0x077614 add.l d0,$7c(a4) */
    }

    wr32(m, a4 + 0x74u, rd32(m, a2));                  /* 0x077618 move.l (a2)+,$74(a4) */
    a2 += 4u;
    d0 = rd32(m, a2);                                  /* 0x07761C move.l (a2)+,d0 */
    a2 += 4u;
    wr32(m, a4 + 0x84u, rd32(m, a4 + 0x84u) + d0);     /* 0x07761E add.l d0,$84(a4) */

    w = rd16(m, a2);                                   /* 0x077622 move.w (a2)+,$a0(a4) */
    a2 += 2u;
    wr16(m, a4 + 0xA0u, w);
    if ((w & 0x8000u) != 0u) {                         /* 0x077626 bpl.b $77640 */
        /* 0x077628 move.w -$5cf0(a5),d0 (high word of d0 kept) ;
         * 0x07762C mulu.w #$400,d0 ; 0x077630 sub.l d0,$9c(a4) ;
         * 0x077634 asr.l #$1,d0 ; 0x077636 sub.l d0,$84(a4) ;
         * 0x07763A andi.w #$fff,$a0(a4) */
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)rd16(m, a5 - 0x5CF0u);
        d0 = (uint32_t)(uint16_t)d0 * 0x00000400u;
        wr32(m, a4 + 0x9Cu, rd32(m, a4 + 0x9Cu) - d0);
        d0 = (uint32_t)((int32_t)d0 >> 1);
        wr32(m, a4 + 0x84u, rd32(m, a4 + 0x84u) - d0);
        wr16(m, a4 + 0xA0u, (uint16_t)(rd16(m, a4 + 0xA0u) & 0x0FFFu));
    }

    /* 0x077640 move.l $84(a4),d0 ; 0x077644 sub.l $10(a4),d0 ; 0x077648 move.l d0,d1 ;
     * 0x07764A bpl.b $7764e ; 0x07764C neg.l d0 ; 0x07764E andi.l #$fffff800,d0 ;
     * 0x077654 move.l d0,$90(a4) ; 0x077658 asr.l #$1,d0 ; 0x07765A move.l d0,$94(a4) ;
     * 0x07765E asr.l #$4,d1 ; 0x077660 move.l d1,$78(a4) */
    d0 = rd32(m, a4 + 0x84u) - rd32(m, a4 + 0x10u);
    d1 = d0;
    if ((d0 & 0x80000000u) != 0u)
        d0 = 0u - d0;
    d0 &= 0xFFFFF800u;
    wr32(m, a4 + 0x90u, d0);
    d0 = (uint32_t)((int32_t)d0 >> 1);
    wr32(m, a4 + 0x94u, d0);
    d1 = (uint32_t)((int32_t)d1 >> 4);
    wr32(m, a4 + 0x78u, d1);
    r->d[1] = d1;

    /* 0x077664 cmpi.b #$5,$a0(a4) ; 0x07766A beq.b $77678 ;
     * 0x07766C cmpi.b #$6,$a0(a4) ; 0x077672 beq.b $7769c ;
     * 0x077674 bcs.b $776c6 ; 0x077676 bra.b $776c0 */
    mode = rd8(m, a4 + 0xA0u);
    if (mode == 5u) {
        /* 0x077678 tst.b -$34ef(a5) ; 0x07767C beq.b $776c0 */
        if (rd8(m, a5 - 0x34EFu) != 0u) {
            uint32_t idx = (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x5CF0u);
            /* 0x07767E move.w -$5cf0(a5),d1 ; 0x077682 move.b $6e(PC,D1.w),$62(a4) ;
             * 0x07768A move.w $76(PC,D1.w*2),$a8(a4) ; 0x077692 move.b $8e(PC,D1.w),$aa(a4) */
            r->d[1] = (r->d[1] & 0xFFFF0000u)
                    | (uint32_t)rd16(m, a5 - 0x5CF0u);
            wr8(m, a4 + 0x62u, rd8(m, 0x0776F2u + idx));
            wr16(m, a4 + 0xA8u, rd16(m, 0x077702u + idx * 2u));
            wr8(m, a4 + 0xAAu, rd8(m, 0x077722u + idx));
        } else {
            wr8(m, a4 + 0xA0u, 0u);                    /* 0x0776C0 move.b #$0,$a0(a4) */
        }
    } else if (mode == 6u) {
        /* 0x07769C tst.b -$34ef(a5) ; 0x0776A0 beq.b $776c0 */
        if (rd8(m, a5 - 0x34EFu) != 0u) {
            uint32_t idx = (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x5CF0u);
            /* 0x0776A2 move.w -$5cf0(a5),d1 ; 0x0776A6 move.b $3a(PC,D1.w),$62(a4) ;
             * 0x0776AE move.w $52(PC,D1.w*2),$a8(a4) ; 0x0776B6 move.b $6a(PC,D1.w),$aa(a4) */
            r->d[1] = (r->d[1] & 0xFFFF0000u)
                    | (uint32_t)rd16(m, a5 - 0x5CF0u);
            wr8(m, a4 + 0x62u, rd8(m, 0x0776E2u + idx));
            wr16(m, a4 + 0xA8u, rd16(m, 0x077702u + idx * 2u));
            wr8(m, a4 + 0xAAu, rd8(m, 0x077722u + idx));
        } else {
            wr8(m, a4 + 0xA0u, 0u);
        }
    } else if (mode < 5u) {
        /* 0x077674 bcs.b $776c6 : no table lookup */
    } else {
        wr8(m, a4 + 0xA0u, 0u);                        /* 0x077676 bra.b $776c0 */
    }

    /* 0x0776C6 move.l (a2)+,d0 ; 0x0776C8 add.l d0,$9c(a4) ;
     * 0x0776CC move.l a2,$98(a4) ; 0x0776D0 rts */
    d0 = rd32(m, a2);
    a2 += 4u;
    wr32(m, a4 + 0x9Cu, rd32(m, a4 + 0x9Cu) + d0);
    wr32(m, a4 + 0x98u, a2);
    r->a[2] = a2;
    r->d[0] = d0;

    r->a[7] = sp + 4u;
    return 0;
}

static int sGl_077732(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0, d1;

    /* 0x077732 move.l $7c(a4),d0 ; 0x077736 sub.l $8(a4),d0 ;
     * 0x07773A move.l d0,d1 ; 0x07773C bpl.b $77740 ; 0x07773E neg.l d0 */
    d0 = rd32(m, a4 + 0x7Cu) - rd32(m, a4 + 0x08u);
    d1 = d0;
    if ((d0 & 0x80000000u) != 0u)
        d0 = 0u - d0;

    d0 = (uint32_t)((int32_t)d0 >> 1);                  /* 0x077740 asr.l #$1,d0 */
    wr32(m, a4 + 0x88u, d0);                           /* 0x077742 move.l d0,$88(a4) */

    d1 = (uint32_t)((int32_t)d1 >> 5);                 /* 0x077746 asr.l #$5,d1 */
    if ((d1 & 0x80000000u) == 0u) {                    /* 0x077748/0x07774A bmi.b $7775c */
        if ((int32_t)d1 < 0x00000600)                  /* 0x07774C cmpi.l #$600,d1 ; 0x077752 blt */
            goto store;
        d1 = 0x00000600u;                              /* 0x077754 move.l #$600,d1 */
    } else {
        if ((int32_t)d1 > (int32_t)0xFFFFFA00u)        /* 0x07775C cmpi.l #$fffffa00 ; 0x077762 bgt */
            goto store;
        d1 = 0xFFFFFA00u;                              /* 0x077764 move.l #$fffffa00,d1 */
    }
store:
    wr32(m, a4 + 0x70u, d1);                           /* 0x07776A move.l d1,$70(a4) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] = sp + 4u;                                 /* 0x07776E rts */
    return 0;
}

static int sGl_077770(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0, d1;

    /* 0x077770 move.l $94(a4),d0 ; 0x077774 cmp.l $90(a4),d0 ; 0x077778 bcs.b $7779c */
    d0 = rd32(m, a4 + 0x94u);
    if (d0 < rd32(m, a4 + 0x90u)) {
        /* 0x07779C move.l $78(a4),d0 ; 0x0777A0 move.l $20(a4),d1 ;
         * 0x0777A4 sub.l d1,d0 ; 0x0777A6 asr.l #$4,d0 ; 0x0777A8 add.l d0,d1 */
        d0 = rd32(m, a4 + 0x78u);
        d1 = rd32(m, a4 + 0x20u);
        d0 = (uint32_t)((int32_t)(d0 - d1) >> 4);
        d1 += d0;
        wr32(m, a4 + 0x20u, d1);                       /* 0x0777AA move.l d1,$20(a4) */
        wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + d1); /* 0x0777AE add.l d1,$10(a4) */
        if ((rd32(m, a4 + 0x10u) & 0x80000000u) != 0u) {
            goto snap;                                 /* 0x0777B2 bpl.b $777d2 (not taken) */
        }
        goto window;
    }

    /* 0x07777A move.l $84(a4),d0 ; 0x07777E move.l $10(a4),d1 ;
     * 0x077782 sub.l d1,d0 ; 0x077784 asr.l #$5,d0 ; 0x077786 add.l d0,d1 */
    d0 = rd32(m, a4 + 0x84u);
    d1 = rd32(m, a4 + 0x10u);
    d0 = (uint32_t)((int32_t)(d0 - d1) >> 5);
    d1 += d0;
    wr32(m, a4 + 0x20u, d0);                           /* 0x077788 move.l d0,$20(a4) */
    wr32(m, a4 + 0x10u, d1);                           /* 0x07778C move.l d1,$10(a4) */
    if ((d1 & 0x80000000u) != 0u)
        goto snap;                                     /* 0x077790 bmi.b $777b4 */
    d0 = (uint32_t)((int32_t)d0 >> 5);                 /* 0x077792 asr.l #$5,d0 */
    if (d0 == 0u)
        goto snap;                                     /* 0x077794 beq.b $777b4 */
    d0 = ~d0;                                          /* 0x077796 not.l d0 */
    if (d0 == 0u)
        goto snap;                                     /* 0x077798 beq.b $777b4 */
    goto window;                                       /* 0x07779A bra.b $777d2 */

snap:
    /* 0x0777B4 move.l #$0,$20(a4) ; 0x0777BC move.l $84(a4),$10(a4) ; 0x0777C2 bpl.b $777cc */
    wr32(m, a4 + 0x20u, 0u);
    d0 = rd32(m, a4 + 0x84u);
    wr32(m, a4 + 0x10u, d0);
    if ((d0 & 0x80000000u) != 0u) {
        wr16(m, a4 + 0x46u, 0x001Au);                  /* 0x0777C4 move.w #$1a,$46(a4) */
    } else {
        wr16(m, a4 + 0x46u, 0x0024u);                  /* 0x0777CC move.w #$24,$46(a4) */
    }

window:
    /* 0x0777D2 move.l $84(a4),d0 ; 0x0777D6 sub.l $10(a4),d0 ; 0x0777DA bpl.b $777de ;
     * 0x0777DC neg.l d0 ; 0x0777DE andi.l #$fffff800,d0 ; 0x0777E4 move.l d0,$90(a4) */
    d0 = rd32(m, a4 + 0x84u) - rd32(m, a4 + 0x10u);
    if ((d0 & 0x80000000u) != 0u)
        d0 = 0u - d0;
    d0 &= 0xFFFFF800u;
    wr32(m, a4 + 0x90u, d0);

    /* 0x0777E8 jsr $28c52.l ; 0x0777EE move.l $10(a4),d2 ; 0x0777F2 jsr $28c36.l ;
     * 0x0777F8 addq.w #$2,d3 ; 0x0777FA move.w d3,$6c(a4) ; 0x0777FE rts */
    push_long(m, r, 0x000777EEu);
    Gl_028C52(m, r);
    r->d[2] = rd32(m, a4 + 0x10u);
    push_long(m, r, 0x000777F8u);
    Gl_028C36(m, r);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] + 2u);
    wr16(m, a4 + 0x6Cu, (uint16_t)r->d[3]);

    r->a[7] = sp + 4u;
    return 0;
}

static int sGl_0772E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, d2;
    uint32_t a0;
    uint8_t state;

    /* 0x0772E6 moveq #$0,d0 ; 0x0772E8 move.b $a0(a4),d0 ;
     * 0x0772EC movea.l $6(PC,D0.w*4),a0 ; 0x0772F2 jmp (a0) */
    state = rd8(m, a4 + 0xA0u);
    r->d[0] = state;
    a0 = rd32(m, 0x0772F4u + (uint32_t)state * 4u);
    r->a[0] = a0;

    switch (state) {
    case 0:
        /* 0x0775B8 rts */
        break;

    case 1:
        /* 0x0774A6 cmpi.w #$2,$64(a4) ; 0x0774AC bcc.w $775b8 */
        if ((uint16_t)rd16(m, a4 + 0x64u) >= 2u)
            break;
        wr32(m, a4 + 0x64u, rd32(m, a4 + 0x64u) + 0x00001800u); /* 0x0774B0 addi.l */
        if ((uint16_t)rd16(m, a4 + 0x64u) < 2u)                  /* 0x0774B8/0x0774BE bcs */
            break;
        wr32(m, a4 + 0x28u, 0x00002800u);                        /* 0x0774C2 move.l #$2800,$28(a4) */
        wr8(m, a4 + 0xA0u, 0u);                                  /* 0x0774CA bra.w $775b2 */
        break;

    case 2:
        /* 0x0774CE cmpi.w #$4,$64(a4) ; 0x0774D4 bcc.w $775b8 ;
         * 0x0774D8 addi.l #$1800,$64(a4) ; 0x0774E0 bra.w $775b8 */
        if ((uint16_t)rd16(m, a4 + 0x64u) >= 4u)
            break;
        wr32(m, a4 + 0x64u, rd32(m, a4 + 0x64u) + 0x00001800u);
        break;

    case 3:
        /* 0x0774E4 move.w $64(a4),d0 ; 0x0774E8 beq.w $775b8 ;
         * 0x0774EC subi.l #$2000,$64(a4) ; 0x0774F4 bpl.w $775b8 ;
         * 0x0774F8 move.l #$0,$64(a4) ; 0x077500 move.l #$1800,$28(a4) */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x64u);
        if ((uint16_t)rd16(m, a4 + 0x64u) == 0u)
            break;
        wr32(m, a4 + 0x64u, rd32(m, a4 + 0x64u) - 0x00002000u);
        if ((rd32(m, a4 + 0x64u) & 0x80000000u) == 0u)
            break;
        wr32(m, a4 + 0x64u, 0u);
        wr32(m, a4 + 0x28u, 0x00001800u);
        wr8(m, a4 + 0xA0u, 0u);                                  /* 0x077508 bra.w $775b2 */
        break;

    case 4:
        /* 0x07759C move.b -$34ef(a5),d0 ; 0x0775A0 beq.b $775b2 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)rd8(m, a5 - 0x34EFu);
        if (rd8(m, a5 - 0x34EFu) == 0u) {
            wr8(m, a4 + 0xA0u, 0u);
            break;
        }
        /* 0x0775A2 jsr $3a8ea.l ; 0x0775A8 move.l $8(a1),$7c(a4) ; 0x0775AE jsr $77732(pc) */
        return -1;   /* 0x03A8EA not in gl_auto.h (no capture reaches it yet, not counted) */

    case 5:
        /* 0x077544 move.l $10(a4),d0 ; 0x077548 bpl.b $775b8 ; 0x07754A jsr $3a8ea.l ... */
        r->d[0] = rd32(m, a4 + 0x10u);
        if ((rd32(m, a4 + 0x10u) & 0x80000000u) == 0u)
            break;
        return -1;   /* 0x03A8EA not in gl_auto.h (no capture reaches it yet, not counted) */

    case 6:
        /* 0x07750C move.l $10(a4),d0 ; 0x077510 bpl.w $775b8 ; 0x077514 jsr $3a8ea.l ... */
        r->d[0] = rd32(m, a4 + 0x10u);
        if ((rd32(m, a4 + 0x10u) & 0x80000000u) == 0u)
            break;
        return -1;   /* 0x03A8EA not in gl_auto.h (no capture reaches it yet, not counted) */

    default: /* state 7 : 0x077314 */
        /* 0x077314 subq.b #$1,$63(a4) ; 0x077318 bpl.w $775b8 */
        d0 = (uint32_t)(rd8(m, a4 + 0x63u) - 1u) & 0xFFu;
        wr8(m, a4 + 0x63u, (uint8_t)d0);
        if ((d0 & 0x80u) == 0u)
            break;
        /* 0x07731C subq.b #$1,$62(a4) ; 0x077320 beq.b $7739a */
        d0 = (uint32_t)(rd8(m, a4 + 0x62u) - 1u) & 0xFFu;
        wr8(m, a4 + 0x62u, (uint8_t)d0);
        if (d0 == 0u) {
            /* 0x07739A jsr $3a8ea.l : not in gl_auto.h (no capture reaches it yet, not counted) */
            return -1;
        }

        /* 0x077322 move.l $8(a4),d0 ; 0x077326 addi.l #$2000,d0 ; 0x07732C move.l $c(a4),d1 ;
         * 0x077330 move.l #$70000,d4 ; 0x077336 move.w $a8(a4),d4 ;
         * 0x07733A move.b $60(a4),d5 ; 0x07733E lea.l $8(a4),a0 ; 0x077342 jsr $3c886.l */
        r->d[0] = rd32(m, a4 + 0x08u) + 0x00002000u;
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[4] = 0x00070000u | (uint32_t)rd16(m, a4 + 0xA8u);
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x60u);
        r->a[0] = a4 + 0x08u;
        push_long(m, r, 0x00077348u);
        Gl_03C886(m, r);

        /* 0x077348 move.l $8(a4),d0 ; 0x07734C subi.l #$2000,d0 ; 0x077352 move.l $c(a4),d1 ;
         * 0x077356..0x077360 ; 0x077364 lea.l $8(a4),a0 ; 0x077368 jsr $3c886.l */
        r->d[0] = rd32(m, a4 + 0x08u) - 0x00002000u;
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[4] = 0x00070000u | (uint32_t)rd16(m, a4 + 0xA8u);
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x60u);
        r->a[0] = a4 + 0x08u;
        push_long(m, r, 0x0007736Eu);
        Gl_03C886(m, r);

        /* 0x07736E move.b $aa(a4),$63(a4) ; 0x077374 move.b $61(a4),d0 ; 0x077378 ext.w d0 ;
         * 0x07737A move.b $62(a4),d2 ; 0x07737E ext.w d2 ; 0x077380 muls.w d2,d0 ;
         * 0x077382 btst.b #$0,$62(a4) ; 0x077388 beq.b $77392 */
        wr8(m, a4 + 0x63u, rd8(m, a4 + 0xAAu));
        d0 = (uint32_t)(int32_t)(int16_t)(int8_t)rd8(m, a4 + 0x61u);
        d2 = (uint32_t)(int32_t)(int16_t)(int8_t)rd8(m, a4 + 0x62u);
        r->d[2] = d2;
        d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * (int32_t)(int16_t)(uint16_t)d2);
        r->d[0] = d0;
        if ((rd8(m, a4 + 0x62u) & 1u) != 0u) {
            /* 0x07738A sub.b d0,$60(a4) ; 0x07738E bra.w $775b8 */
            wr8(m, a4 + 0x60u, (uint8_t)(rd8(m, a4 + 0x60u) - (uint8_t)d0));
            break;
        }
        /* 0x077392 add.b d0,$60(a4) ; 0x077396 bra.w $775b8 */
        wr8(m, a4 + 0x60u, (uint8_t)(rd8(m, a4 + 0x60u) + (uint8_t)d0));
        break;

    }

    /* 0x0775B8 rts */
    r->a[7] = sp + 4u;
    return 0;
}

int Gl_077178(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, d1;
    uint16_t w;
    uint8_t b;

    /* ---- 0x077178 initialisation of the A4 block ----
     * 0x077178 move.w #$24,$46(a4) ; 0x07717E move.l #$1800,$28(a4) ;
     * 0x077186 move.l #$c00,$2c(a4) ; 0x07718E move.w #$6f,$36(a4) ;
     * 0x077194/0x077198/0x07719C clr.l $18/$1c/$20(a4) */
    wr16(m, a4 + 0x46u, 0x0024u);
    wr32(m, a4 + 0x28u, 0x00001800u);
    wr32(m, a4 + 0x2Cu, 0x00000C00u);
    wr16(m, a4 + 0x36u, 0x006Fu);
    wr32(m, a4 + 0x18u, 0u);
    wr32(m, a4 + 0x1Cu, 0u);
    wr32(m, a4 + 0x20u, 0u);

    /* 0x0771A0 move.b #$0,$a4(a4) ; 0x0771A6 btst.b #$0,$3(a4) ; 0x0771AC beq.b $771b2 ;
     * 0x0771AE not.b $a4(a4) */
    wr8(m, a4 + 0xA4u, 0u);
    if ((rd8(m, a4 + 0x03u) & 1u) != 0u)
        wr8(m, a4 + 0xA4u, 0xFFu);

    /* 0x0771B2 clr.l $64(a4) ; 0x0771B6 move.l #$ffff0008,$68(a4) ;
     * 0x0771BE move.l -$2964(a5),$9c(a4) */
    wr32(m, a4 + 0x64u, 0u);
    wr32(m, a4 + 0x68u, 0xFFFF0008u);
    wr32(m, a4 + 0x9Cu, rd32(m, a5 - 0x2964u));

    /* 0x0771C4 moveq #$0,d0 ; 0x0771C6 move.b $43(a4),d0 ;
     * 0x0771CA move.l $948(PC,D0.w*4),$98(a4) : script table at 0x77B14 */
    r->d[0] = (uint32_t)rd8(m, a4 + 0x43u);
    wr32(m, a4 + 0x98u, rd32(m, 0x077B14u + (uint32_t)rd8(m, a4 + 0x43u) * 4u));

    /* 0x0771D2 move.l $8(a4),$7c(a4) ; 0x0771D8 move.l $10(a4),$84(a4) ;
     * 0x0771DE clr.l $90(a4) ; 0x0771E6 move.l #$ffffffff,$60(a4) */
    wr32(m, a4 + 0x7Cu, rd32(m, a4 + 0x08u));
    wr32(m, a4 + 0x84u, rd32(m, a4 + 0x10u));
    wr32(m, a4 + 0x90u, 0u);
    wr32(m, a4 + 0x60u, 0xFFFFFFFFu);

    /* 0x0771EE jsr $775fa(pc) ; 0x0771F2 jsr $77732(pc) ; 0x0771F6 move.l $74(a4),$1c(a4) ;
     * 0x0771FC move.w #$ffff,$3a(a4) */
    push_long(m, r, 0x000771F2u);
    sGl_0775FA(m, r);
    push_long(m, r, 0x000771F6u);
    sGl_077732(m, r);
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x74u));
    wr16(m, a4 + 0x3Au, 0xFFFFu);

    /* 0x077202 jsr $28c52.l ; 0x077208 move.l $10(a4),d2 ; 0x07720C jsr $28c36.l ;
     * 0x077212 addq.w #$2,d3 ; 0x077214 move.w d3,$6c(a4) ;
     * 0x077218 move.l #$77220,$4(a4) */
    push_long(m, r, 0x00077208u);
    Gl_028C52(m, r);
    r->d[2] = rd32(m, a4 + 0x10u);
    push_long(m, r, 0x00077212u);
    Gl_028C36(m, r);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] + 2u);
    wr16(m, a4 + 0x6Cu, (uint16_t)r->d[3]);
    wr32(m, a4 + 0x04u, 0x00077220u);

    /* ---- 0x077220 frame body, state 2 ---- */
    /* 0x077220 move.l $9c(a4),d0 ; 0x077224 cmp.l -$2964(a5),d0 ; 0x077228 bcc.w $7723a */
    d0 = rd32(m, a4 + 0x9Cu);
    if (d0 < rd32(m, a5 - 0x2964u)) {
        push_long(m, r, 0x00077230u);                  /* 0x07722C jsr $775fa(pc) */
        sGl_0775FA(m, r);
        if ((r->d[0] & 0x80000000u) != 0u) {
            goto blk_77800;                            /* 0x077232 bmi.w $77800 */
        }
        push_long(m, r, 0x0007723Au);                  /* 0x077236 jsr $77732(pc) */
        sGl_077732(m, r);
    }

blk_7723A:
    /* 0x07723A move.l $7c(a4),d0 ; 0x07723E sub.l $8(a4),d0 ; 0x077242 move.l d0,d1 ;
     * 0x077244 bpl.b $77248 ; 0x077246 neg.l d0 ; 0x077248 cmp.l $88(a4),d0 ;
     * 0x07724C bcc.b $77286 */
    d0 = rd32(m, a4 + 0x7Cu) - rd32(m, a4 + 0x08u);
    d1 = d0;
    if ((d0 & 0x80000000u) != 0u)
        d0 = 0u - d0;
    if (d0 >= rd32(m, a4 + 0x88u))
        goto far_77286;

    /* 0x07724E move.l $18(a4),d0 ; 0x077252 bpl.w $77258 ; 0x077256 neg.l d0 ;
     * 0x077258 move.l d0,$70(a4) ; 0x07725C asr.l #$5,d1 */
    d0 = rd32(m, a4 + 0x18u);
    if ((d0 & 0x80000000u) != 0u)
        d0 = 0u - d0;
    wr32(m, a4 + 0x70u, d0);
    d1 = (uint32_t)((int32_t)d1 >> 5);

    if ((d1 & 0x80000000u) == 0u) {                    /* 0x07725E/0x077260 bmi.b $7726e */
        if ((int32_t)d1 < (int32_t)rd32(m, a4 + 0x70u))
            goto keep_7727C;                           /* 0x077262 cmp.l ; 0x077266 blt */
        d1 = rd32(m, a4 + 0x70u);                      /* 0x077268 */
    } else {
        d1 = 0u - d1;                                  /* 0x07726E neg.l d1 */
        if ((int32_t)d1 < (int32_t)rd32(m, a4 + 0x70u))
            goto neg_7727A;                            /* 0x077270 cmp.l ; 0x077274 blt */
        d1 = rd32(m, a4 + 0x70u);                      /* 0x077276 */
neg_7727A:
        d1 = 0u - d1;                                  /* 0x07727A neg.l d1 */
    }
keep_7727C:
    /* 0x07727C move.l d1,$18(a4) ; 0x077280 add.l d1,$8(a4) ; 0x077284 bra.b $7729c */
    wr32(m, a4 + 0x18u, d1);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d1);
    goto tail_7729C;

far_77286:
    /* 0x077286 move.l $70(a4),d0 ; 0x07728A move.l $18(a4),d1 ; 0x07728E sub.l d1,d0 ;
     * 0x077290 asr.l #$6,d0 ; 0x077292 add.l d0,d1 ; 0x077294 move.l d1,$18(a4) ;
     * 0x077298 add.l d1,$8(a4) */
    d0 = rd32(m, a4 + 0x70u) - rd32(m, a4 + 0x18u);
    d0 = (uint32_t)((int32_t)d0 >> 6);
    d1 = rd32(m, a4 + 0x18u) + d0;
    wr32(m, a4 + 0x18u, d1);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d1);

tail_7729C:
    /* 0x07729C move.l $74(a4),d0 ; 0x0772A0 move.l $1c(a4),d1 ; 0x0772A4 sub.l d1,d0 ;
     * 0x0772A6 asr.l #$4,d0 ; 0x0772A8 add.l d0,d1 ; 0x0772AA move.l d1,$1c(a4) ;
     * 0x0772AE add.l d1,$c(a4) */
    d0 = rd32(m, a4 + 0x74u) - rd32(m, a4 + 0x1Cu);
    d0 = (uint32_t)((int32_t)d0 >> 4);
    d1 = rd32(m, a4 + 0x1Cu) + d0;
    wr32(m, a4 + 0x1Cu, d1);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);

    /* 0x0772B2 bchg.b #$0,$a4(a4) ; 0x0772B8 beq.b $772d6 (Z was set, i.e. the bit was 0) */
    b = rd8(m, a4 + 0xA4u);
    wr8(m, a4 + 0xA4u, (uint8_t)(b ^ 1u));
    if ((b & 1u) == 0u)
        goto tail_772D6;

    /* 0x0772BA move.l -$2950(a5),d0 ; 0x0772BE beq.b $772cc ; 0x0772C0 asl.l #$1,d0 ;
     * 0x0772C2 sub.l d0,$84(a4) ; 0x0772C6 sub.l d0,$10(a4) ; 0x0772CA bra.b $772d2 */
    d0 = rd32(m, a5 - 0x2950u);
    if (d0 != 0u) {
        d0 = (uint32_t)((int32_t)d0 << 1);
        wr32(m, a4 + 0x84u, rd32(m, a4 + 0x84u) - d0);
        wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) - d0);
    } else {
        /* 0x0772CC move.l $90(a4),d0 ; 0x0772D0 beq.b $772d6 */
        if (rd32(m, a4 + 0x90u) == 0u)
            goto tail_772D6;
    }

    push_long(m, r, 0x000772D6u);                      /* 0x0772D2 jsr $77770(pc) */
    sGl_077770(m, r);

tail_772D6:
    push_long(m, r, 0x000772DAu);                      /* 0x0772D6 jsr $772e6(pc) */
    sGl_0772E6(m, r);

    /* 0x0772DA move.l $10(a4),d0 ; 0x0772DE bpl.w $778b4 ; 0x0772E2 bra.w $779a2 */
    d0 = rd32(m, a4 + 0x10u);
    if ((d0 & 0x80000000u) == 0u)
        goto blk_778B4;
    return -1;   /* 0x0779A2 starts with jsr $aaaaaaaa (Line-A style patched vector; no capture reaches it yet, not counted) */

blk_77800:
    /* 0x077800 move.l d0,$9c(a4) ; 0x077804 move.l #$77816,$4(a4) ;
     * 0x07780C move.w #$1a,$68(a4) ; 0x077812 jsr $77732(pc) */
    wr32(m, a4 + 0x9Cu, r->d[0]);
    wr32(m, a4 + 0x04u, 0x00077816u);
    wr16(m, a4 + 0x68u, 0x001Au);
    push_long(m, r, 0x00077816u);
    sGl_077732(m, r);
    goto blk_7723A;                                    /* 0x077816 == 0x07723A body */

blk_778B4:
    /* 0x0778B4 jsr $30798.l ; 0x0778BA move.w d1,d0 ; 0x0778BC beq.b $778d6 */
    push_long(m, r, 0x000778BAu);
    Gl_030798(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[1];
    if ((uint16_t)r->d[1] != 0u) {
        /* 0x0778BE andi.w #$3fff,d0 ; 0x0778C2 sub.w d0,$36(a4) ; 0x0778C6 bmi.w $77ae4 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] & 0x3FFFu);
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]);
        wr16(m, a4 + 0x36u, w);
        if ((w & 0x8000u) != 0u)
            return -1;   /* 0x077AE4 lies in the 0x0779A2 body (no capture reaches it yet, not counted) */
        /* 0x0778CA tst.w $3a(a4) ; 0x0778CE bpl.b $778d6 */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
            wr16(m, a4 + 0x3Au, 0x0001u);              /* 0x0778D0 move.w #$1,$3a(a4) */
    }

    /* 0x0778D6 lea.l $c596e.l,a0 ; 0x0778DC move.w $6c(a4),d3 ; 0x0778E0 move.w #$68,d5 ;
     * 0x0778E4 and.w $6a(a4),d5 */
    r->a[0] = 0x000C596Eu;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x6Cu);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x0068u;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x0068u & rd16(m, a4 + 0x6Au));

    /* 0x0778E8 movem.l $8(a4),d0-d2 ; 0x0778EE addi.l #$a00,d0 ;
     * 0x0778F4 addi.l #$fffff000,d1 ; 0x0778FA addi.l #$100,d2 ; 0x077900 jsr $29bd8.l */
    r->d[0] = rd32(m, a4 + 0x08u) + 0x00000A00u;
    r->d[1] = rd32(m, a4 + 0x0Cu) - 0x00001000u;
    r->d[2] = rd32(m, a4 + 0x10u) + 0x00000100u;
    push_long(m, r, 0x00077906u);
    Gl_029BD8(m, r);

    /* 0x077906 movem.l $8(a4),d0-d2 ; 0x07790C addi.l #$fffff600,d0 ;
     * 0x077912 addi.l #$fffff000,d1 ; 0x077918 addi.l #$100,d2 ; 0x07791E jsr $29bd8.l */
    r->d[0] = rd32(m, a4 + 0x08u) - 0x00000A00u;
    r->d[1] = rd32(m, a4 + 0x0Cu) - 0x00001000u;
    r->d[2] = rd32(m, a4 + 0x10u) + 0x00000100u;
    push_long(m, r, 0x00077924u);
    Gl_029BD8(m, r);

    /* 0x077924 addi.w #$20,$6a(a4) ; 0x07792A move.w $46(a4),d3 ;
     * 0x07792E move.w $3a(a4),d0 ; 0x077932 bmi.b $77940 */
    wr16(m, a4 + 0x6Au, (uint16_t)(rd16(m, a4 + 0x6Au) + 0x0020u));
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x3Au);
    if ((int16_t)(uint16_t)r->d[0] >= 0) {
        /* 0x077934 subq.w #$1,d0 ; 0x077936 move.w d0,$3a(a4) ; 0x07793A bmi.b $77940 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] - 1u);
        wr16(m, a4 + 0x3Au, (uint16_t)r->d[0]);
        if ((int16_t)(uint16_t)r->d[0] >= 0)
            r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x6Cu); /* 0x07793C */
    }

    /* 0x077940 lea.l $c370e.l,a0 ; 0x077946 movem.l $8(a4),d0-d2 ;
     * 0x07794C move.w $64(a4),d5 ; 0x077950 addq.w #$5,d5 ; 0x077952 jsr $29bd8.l */
    r->a[0] = 0x000C370Eu;
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x64u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[5] + 5u);
    push_long(m, r, 0x00077958u);
    Gl_029BD8(m, r);

    /* 0x077958 move.w d0,$24(a4) ; 0x07795C move.w d1,$26(a4) ; 0x077960 move.b d4,$44(a4) */
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);

    /* 0x077964 movem.l $8(a4),d0-d2 ; 0x07796A jsr $2c0de.l */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    push_long(m, r, 0x00077970u);
    Gl_02C0DE(m, r);

    /* 0x077970 move.l $9c(a4),d0 ; 0x077974 bpl.b $77996 */
    d0 = rd32(m, a4 + 0x9Cu);
    if ((d0 & 0x80000000u) != 0u) {
        /* 0x077976 move.w $24(a4),d0 ; 0x07797A move.w $26(a4),d1 ;
         * 0x07797E addi.w #$98,d0 ; 0x077982 cmpi.w #$130,d0 ; 0x077986 bhi.w $77b0a */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x0098u);
        if ((uint16_t)r->d[0] > 0x0130u)
            return -1;  /* 0x077B0A lies in the 0x0779A2 body (no capture reaches it yet, not counted) */
        /* 0x07798A addi.w #$b8,d1 ; 0x07798E cmpi.w #$170,d1 ; 0x077992 bhi.w $77b0a */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + 0x00B8u);
        if ((uint16_t)r->d[1] > 0x0170u)
            return -1;
    }

    /* 0x077996 move.w #$6,d2 ; 0x07799A jsr $3058a.l ; 0x0779A0 rts */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0006u;
    push_long(m, r, 0x000779A0u);
    Gl_03058A(m, r);

    r->a[7] = sp + 4u;
    return 0;
}
