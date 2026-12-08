/* ROM 0x063AFC: flush the 16-entry sprite ring at A4-0x10.. backwards into the
 * F3 sprite list at A0. A0 is the list cursor (A1 = [A5+0x6204]+0x20 is the
 * low bound), A3 walks the ring records, A6 = A4+0x80 (ring low bound), D6 =
 * [A5-0x2968] (the camera X used to make the coordinates relative), D5 = 0xE0
 * (+0x200 per record for the flip bits).
 *
 *   0x063AFC..0x063B28 prologue; bail out at 0x063B70 when A4+0x3C < 0 or
 *            when A0 <= A1
 *   0x063B2C..0x063B6E the list header record: 0x000C, X from A4+0x36*256 +
 *            [A4+0x30] (a 16.16 position) - D6, Y from the 8.8 word at
 *            [A4+0x30]+5 + A4+0x38, a zero, and the 0x06365E[mode] pointer
 *   0x063B76..0x063C6C the 16 record loop (D7 = 0xF..0): two emitters
 *            (pattern word A3+6 != 0 uses the 0x35050 table), the 0x0258D8
 *            hit callback for odd D7 >= 5, and the 0xF0/0x150 clip test
 *   0x063C70 clr.w (a4) when all 16 records were skipped
 *   0x063C7A movem.l (a7)+,a6 ; rts
 */
#include "gl_auto.h"

int Gl_063AFC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0], a1, a2, a3, a6;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3], d4, d5, d6, d7;
    uint32_t p;
    uint16_t w;
    int i;

    a6 = r->a[6];                                   /* 0x063AFC move.l a6,-(a7) */
    r->a[7] = sp - 4u;
    wr32(m, r->a[7], a6);

    a1 = rd32(m, a5 + 0x6204u) + 0x20u;             /* 0x063AFE..0x063B02 */
    d5 = 0x000000E0u;                               /* 0x063B06 moveq #$0,d5 ; 0x063B08 move.b #$e0,d5 */
    d6 = rd32(m, a5 - 0x2968u);                     /* 0x063B0C move.l -$2968(a5),d6 */
    a3 = rd32(m, a4 + 0x0060u);                     /* 0x063B10 movea.l $60(a4),a3 */
    a6 = a4 + 0x0080u;                              /* 0x063B14 lea $80(a4),a6 */
    a2 = 0x00035050u;                               /* 0x063B18 lea $35050.l,a2 */
    d4 = (r->d[4] & 0xFFFF0000u) | rd16(m, a4 + 0x003Cu); /* 0x063B1E move.w $3c(a4),d4 */
    r->d[4] = d4;

    if ((d4 & 0x8000u) != 0u) {                     /* 0x063B22 bmi.b $63b70 */
        goto L_63B70;
    }
    wr16(m, a4 + 0x003Cu, (uint16_t)(rd16(m, a4 + 0x003Cu) - 1u)); /* 0x063B24 subq.w #1,$3c(a4) */
    if (a0 <= a1) {                                 /* 0x063B28 cmpa.l a1,a0 ; 0x063B2A bls.b */
        goto L_63B70;
    }

    /* 0x063B2C: head record */
    a0 -= 8u;                                       /* 0x063B2C subq.l #$8,a0 */
    wr16(m, a0, 0x000Cu);                           /* 0x063B2E move.w #$c,(a0) */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0036u); /* 0x063B32 move.w $36(a4),d0 */
    d0 = (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu);      /* 0x063B36 ext.l d0 */
    d0 <<= 8;                                       /* 0x063B38 asl.l #$8,d0 */
    d0 += rd32(m, rd32(m, a4 + 0x0030u));           /* 0x063B3A add.l ([$30,a4]),d0 */
    d0 -= d6;                                       /* 0x063B40 sub.l d6,d0 */
    d0 = (uint32_t)((int32_t)d0 >> 8);              /* 0x063B42 asr.l #$8,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) - 8u); /* 0x063B44 subq.w #$8,d0 */
    d0 = (d0 & 0xFFFF0000u) | (d0 & 0x00000FFFu);   /* 0x063B46 andi.w #$fff,d0 */
    a0 -= 2u;                                       /* 0x063B4A move.w d0,-(a0) */
    wr16(m, a0, (uint16_t)d0);
    r->d[0] = d0;

    p = rd32(m, a4 + 0x0030u);                      /* 0x063B4C move.w ([$30,a4],$5),d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, p + 5u);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) + rd16(m, a4 + 0x0038u)); /* 0x063B54 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) - 8u); /* 0x063B58 subq.w #$8,d0 */
    d0 = (d0 & 0xFFFF0000u) | (d0 & 0x00000FFFu);   /* 0x063B5A andi.w #$fff,d0 */
    a0 -= 2u;                                       /* 0x063B5E move.w d0,-(a0) */
    wr16(m, a0, (uint16_t)d0);
    a0 -= 2u;                                       /* 0x063B60 clr.w -(a0) */
    wr16(m, a0, 0u);
    d0 = 0x00000000u;                               /* 0x063B62 moveq #$0,d0 */
    d0 = (d0 & 0xFFFFFF00u)
       | rd8(m, 0x06363Eu + (uint32_t)(int32_t)(int16_t)(d4 & 0xFFFFu)); /* 0x063B64 move.b $6363e(pc,d4.w),d0 */
    w = rd16(m, rd32(m, 0x06365Eu + (d0 & 0x00FFu) * 4u)); /* 0x063B6A move.w ([$7365e,pc,d0.w*4]),-(a0) */
    a0 -= 2u;
    wr16(m, a0, w);

L_63B70:
    r->a[0] = a0;
    wr8(m, a4 + 0x0070u, 0u);                       /* 0x063B70 clr.b $70(a4) */
    d7 = 0x0000000Fu;                               /* 0x063B74 moveq #$f,d7 */

    for (;;) {
        if (a0 <= a1) {                             /* 0x063B76 cmpa.l a1,a0 ; 0x063B78 bls.w */
            goto L_63C5A;
        }
        if (rd16(m, a3 + 0x0006u) != 0u) {          /* 0x063B7C tst.w $6(a3) ; 0x063B80 beq */
            /* ---- pattern record ---- */
            a0 -= 8u;                               /* 0x063B82 subq.l #$8,a0 */
            if ((rd16(m, a3 + 0x0004u) & 0x8000u) != 0u) { /* 0x063B84 tst.w $4(a3) ; 0x063B88 bpl */
                d0 = 0x00000200u;                   /* 0x063B8A move.w #$200,d0 */
            } else {
                d0 = 0x00000000u;                   /* 0x063B90 moveq #$0,d0 */
            }
            d0 = (d0 & 0xFFFFFF00u) | (d5 & 0x000000FFu); /* 0x063B92 move.b d5,d0 */
            wr16(m, a0, (uint16_t)d0);              /* 0x063B94 move.w d0,(a0) */

            d0 = (d0 & 0xFFFF0000u) | rd16(m, a3); /* 0x063B96 move.w (a3),d0 */
            d0 = (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu); /* 0x063B98 ext.l d0 */
            d0 <<= 8;                               /* 0x063B9A asl.l #$8,d0 */
            d0 -= d6;                               /* 0x063B9C sub.l d6,d0 */
            d0 = (uint32_t)((int32_t)d0 >> 8);      /* 0x063B9E asr.l #$8,d0 */
            d2 = (d2 & 0xFFFF0000u) | (d0 & 0xFFFFu); /* 0x063BA0 move.w d0,d2 */
            d1 = 0x00000000u;                       /* 0x063BA2 moveq #$0,d1 */
            d1 = (d1 & 0xFFFFFF00u) | (uint32_t)rd8(m, a3 + 0x0006u); /* 0x063BA4 move.b $6(a3),d1 */
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFFu) << 6); /* 0x063BA8 lsl.w #$6,d1 */
            d0 = (d0 & 0xFFFF0000u)
               | (uint16_t)((d0 & 0xFFFFu) - rd16(m, a2 + (d1 & 0xFFFFu) + 2u)); /* 0x063BAA sub.w $2(a2,d1.w),d0 */
            d0 = (d0 & 0xFFFF0000u) | (d0 & 0x00000FFFu); /* 0x063BAE andi.w #$fff,d0 */
            a0 -= 2u;                               /* 0x063BB2 move.w d0,-(a0) */
            wr16(m, a0, (uint16_t)d0);

            d0 = (d0 & 0xFFFF0000u) | rd16(m, a3 + 0x0002u); /* 0x063BB4 move.w $2(a3),d0 */
            d3 = (d3 & 0xFFFF0000u) | (d0 & 0xFFFFu); /* 0x063BB8 move.w d0,d3 */
            d1 = 0x00000000u;                       /* 0x063BBA moveq #$0,d1 */
            d1 = (d1 & 0xFFFFFF00u) | (uint32_t)rd8(m, a3 + 0x0007u); /* 0x063BBC move.b $7(a3),d1 */
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFFu) << 6); /* 0x063BC0 lsl.w #$6,d1 */
            d0 = (d0 & 0xFFFF0000u)
               | (uint16_t)((d0 & 0xFFFFu) - rd16(m, a2 + (d1 & 0xFFFFu) + 2u)); /* 0x063BC2 sub.w $2(a2,d1.w),d0 */
            d0 = (d0 & 0xFFFF0000u) | (d0 & 0x00000FFFu); /* 0x063BC6 andi.w #$fff,d0 */
            a0 -= 2u;                               /* 0x063BCA move.w d0,-(a0) */
            wr16(m, a0, (uint16_t)d0);
            a0 -= 2u;                               /* 0x063BCC move.w $6(a3),-(a0) */
            wr16(m, a0, rd16(m, a3 + 0x0006u));
            d0 = (d0 & 0xFFFF0000u) | rd16(m, a3 + 0x0004u); /* 0x063BD0 move.w $4(a3),d0 */
            d0 = (d0 & 0xFFFF0000u) | (d0 & 0x00007FFFu); /* 0x063BD4 andi.w #$7fff,d0 */
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) + rd16(m, a4 + 0x0074u)); /* 0x063BD8 */
            a0 -= 2u;                               /* 0x063BDC move.w d0,-(a0) */
            wr16(m, a0, (uint16_t)d0);
        } else {
            /* ---- plain record ---- */
            a0 -= 8u;                               /* 0x063BE0 subq.l #$8,a0 */
            if ((rd16(m, a3 + 0x0004u) & 0x8000u) != 0u) { /* 0x063BE2 tst.w $4(a3) ; 0x063BE6 bpl */
                d0 = 0x00000200u;                   /* 0x063BE8 move.w #$200,d0 */
            } else {
                d0 = 0x00000000u;                   /* 0x063BEE moveq #$0,d0 */
            }
            d0 = (d0 & 0xFFFFFF00u) | (d5 & 0x000000FFu); /* 0x063BF0 move.b d5,d0 */
            wr16(m, a0, (uint16_t)d0);              /* 0x063BF2 move.w d0,(a0) */

            d0 = (d0 & 0xFFFF0000u) | rd16(m, a3); /* 0x063BF4 move.w (a3),d0 */
            d0 = (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu); /* 0x063BF6 ext.l d0 */
            d0 <<= 8;                               /* 0x063BF8 asl.l #$8,d0 */
            d0 -= d6;                               /* 0x063BFA sub.l d6,d0 */
            d0 = (uint32_t)((int32_t)d0 >> 8);      /* 0x063BFC asr.l #$8,d0 */
            d2 = (d2 & 0xFFFF0000u) | (d0 & 0xFFFFu); /* 0x063BFE move.w d0,d2 */
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) - 8u); /* 0x063C00 subq.w #$8,d0 */
            d0 = (d0 & 0xFFFF0000u) | (d0 & 0x00000FFFu); /* 0x063C02 andi.w #$fff,d0 */
            a0 -= 2u;                               /* 0x063C06 move.w d0,-(a0) */
            wr16(m, a0, (uint16_t)d0);
            d0 = (d0 & 0xFFFF0000u) | rd16(m, a3 + 0x0002u); /* 0x063C08 move.w $2(a3),d0 */
            d3 = (d3 & 0xFFFF0000u) | (d0 & 0xFFFFu); /* 0x063C0C move.w d0,d3 */
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) - 8u); /* 0x063C0E subq.w #$8,d0 */
            d0 = (d0 & 0xFFFF0000u) | (d0 & 0x00000FFFu); /* 0x063C10 andi.w #$fff,d0 */
            a0 -= 2u;                               /* 0x063C14 move.w d0,-(a0) */
            wr16(m, a0, (uint16_t)d0);
            a0 -= 2u;                               /* 0x063C16 clr.w -(a0) */
            wr16(m, a0, 0u);
            d0 = (d0 & 0xFFFF0000u) | rd16(m, a3 + 0x0004u); /* 0x063C18 move.w $4(a3),d0 */
            d0 = (d0 & 0xFFFF0000u) | (d0 & 0x00007FFFu); /* 0x063C1C andi.w #$7fff,d0 */
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) + rd16(m, a4 + 0x0074u)); /* 0x063C20 */
            a0 -= 2u;                               /* 0x063C24 move.w d0,-(a0) */
            wr16(m, a0, (uint16_t)d0);
        }

        /* 0x063C26 btst.b #$0,d7 ; 0x063C2A beq */
        if ((d7 & 1u) != 0u && (d7 & 0xFFFFu) >= 5u) { /* 0x063C2C cmpi.w #$5,d7 ; 0x063C30 bcs */
            d0 = (d0 & 0xFFFF0000u) | rd16(m, a3); /* 0x063C32 move.w (a3),d0 */
            d0 = (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu);  /* 0x063C34 ext.l d0 */
            d0 <<= 8;                               /* 0x063C36 asl.l #$8,d0 */
            d1 = (d1 & 0xFFFF0000u) | rd16(m, a3 + 0x0002u); /* 0x063C38 move.w $2(a3),d1 */
            d1 = (uint32_t)(int32_t)(int16_t)(d1 & 0xFFFFu);  /* 0x063C3C ext.l d1 */
            d1 <<= 8;                               /* 0x063C3E asl.l #$8,d1 */
            r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
            push_long(m, r, 0x00063C46u);           /* 0x063C40 jsr $258d8.l */
            if (Gl_0258D8(m, r) < 0) {
                return -1;
            }
            d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2]; d3 = r->d[3];
        }

        /* 0x063C46 addi.w #$78,d2 ; 0x063C4A cmpi.w #$f0,d2 ; 0x063C4E bhi */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) + 0x0078u);
        r->d[2] = d2;
        if ((d2 & 0xFFFFu) > 0x00F0u) {
            goto L_63C5A;
        }
        /* 0x063C50 addi.w #$a8,d3 ; 0x063C54 cmpi.w #$150,d3 ; 0x063C58 bls */
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((d3 & 0xFFFFu) + 0x00A8u);
        r->d[3] = d3;
        if ((d3 & 0xFFFFu) > 0x0150u) {
            goto L_63C5A;
        }
        goto L_63C5E;

    L_63C5A:
        wr8(m, a4 + 0x0070u, (uint8_t)(rd8(m, a4 + 0x0070u) + 1u)); /* 0x063C5A addq.b #$1,$70(a4) */

    L_63C5E:
        a3 -= 0x10u;                                /* 0x063C5E lea -$10(a3),a3 */
        if (a3 < a6) {                              /* 0x063C62 cmpa.l a6,a3 ; 0x063C64 bcc */
            a3 += 0x100u;                           /* 0x063C66 lea $100(a3),a3 */
        }
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)((d5 & 0xFFFFu) + 2u); /* 0x063C6A addq.w #$2,d5 */
        r->d[5] = d5;
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)((d7 & 0xFFFFu) - 1u); /* 0x063C6C dbra d7 */
        r->d[7] = d7;
        if ((d7 & 0xFFFFu) == 0xFFFFu) {
            break;
        }
        r->a[0] = a0;
    }

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[6] = a6;
    r->d[1] = d1;
    r->d[6] = d6;
    if (rd8(m, a4 + 0x0070u) == 0x10u) {            /* 0x063C70 cmpi.b #$10,$70(a4) ; 0x063C76 bne */
        wr16(m, a4, 0u);                            /* 0x063C78 clr.w (a4) */
    }
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    a6 = rd32(m, sp - 4u);                         /* 0x063C7A movea.l (a7)+,a6 */
    r->a[6] = a6;
    r->a[7] = sp + 4u;                              /* 0x063C7C rts */
    (void)i;
    return 0;
}
