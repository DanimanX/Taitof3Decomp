/* ROM 0x064F68: builds the object's sprite chain in the D0-pointed buffer:
 * the trailing anchor packet (with the 0x064B9E/0x064BBE scale table entry),
 * then up to 0x20 six-byte limb packets from the A3 list around $24(A4),
 * clipping each against the screen and picking the part tint from 0x0CD35E;
 * a limb hit calls 0x0258D8. */
#include "gl_auto.h"

int Gl_064F68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a1, a2, a3, a6;
    uint32_t d5, d6, d7, d4;
    uint32_t d3 = r->d[3];
    uint16_t w;

    push_long(m, r, r->a[6]);                                        /* 0x064F68 move.l a6, -(a7) */
    a1 = rd32(m, a5 + 0x6204u);                                      /* 0x064F6A movea.l $6204(a5), a1 */
    a1 += 0x20u;                                                     /* 0x064F6E lea.l $20(a1), a1 */
    a2 = 0x00035050u;                                                /* 0x064F72 lea.l $35050.l, a2 */
    d5 = 0x00000000u;                                                /* 0x064F78 moveq #$0, d5 */
    d5 = (d5 & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x3Au);           /* 0x064F7A move.b $3a(a4), d5 */
    d6 = set_word(r->d[6], rd16(m, a5 - 0x2967u));                   /* 0x064F7E move.w -$2967(a5), d6 */
    a3 = rd32(m, a4 + 0x24u);                                        /* 0x064F82 movea.l $24(a4), a3 */
    a6 = a4 + 0x80u;                                                 /* 0x064F86 lea.l $80(a4), a6 */
    d4 = set_word(r->d[4], rd16(m, a4 + 0x3Cu));                     /* 0x064F8A move.w $3c(a4), d4 */
    if ((int16_t)(uint16_t)d4 < 0) goto L64FE0;                      /* 0x064F8E bmi.b $64fe0 */
    wr16(m, a4 + 0x3Cu, (uint16_t)((uint16_t)d4 - 1u));              /* 0x064F90 subq.w #$1, $3c(a4) */
    if (a0 <= a1) goto L64FE0;                                       /* 0x064F94 cmpa.l a1, a0 ; 0x064F96 bls.b */
    a0 -= 8u;                                                        /* 0x064F98 subq.l #$8, a0 */
    wr16(m, a0, (uint16_t)d5);                                       /* 0x064F9A move.w d5, (a0) */
    d3 = 0u;
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x28u));                /* 0x064F9C move.w $28(a4), d0 */
    w = (uint16_t)((uint16_t)r->d[0] - (uint16_t)d6);                /* 0x064FA0 sub.w d6, d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)w;                         /* 0x064FA2 ext.l d0 */
    r->d[0] = r->d[0] << 8;                                          /* 0x064FA4 asl.l #$8, d0 */
    r->d[0] += rd32(m, a4 + 0x30u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]); /* 0x064FA6 add.l $30(a4), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);                     /* 0x064FAC asr.l #$8, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 8u)); /* 0x064FAE subq.w #$8, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0FFFu)); /* 0x064FB0 andi.w #$fff, d0 */
    a0 -= 2u;                                                        /* 0x064FB4 move.w d0, -(a0) */
    wr16(m, a0, (uint16_t)r->d[0]);
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x2Au));                /* 0x064FB6 move.w $2a(a4), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];         /* 0x064FBA ext.l d0 */
    r->d[0] = r->d[0] << 8;                                          /* 0x064FBC asl.l #$8, d0 */
    r->d[0] += rd32(m, a4 + 0x34u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]); /* 0x064FBE add.l $34(a4), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);                     /* 0x064FC6 asr.l #$8, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 8u)); /* 0x064FC8 subq.w #$8, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0FFFu)); /* 0x064FCA andi.w #$fff, d0 */
    a0 -= 2u;                                                        /* 0x064FCE move.w d0, -(a0) */
    wr16(m, a0, (uint16_t)r->d[0]);
    a0 -= 2u;                                                        /* 0x064FD0 clr.w -(a0) */
    wr16(m, a0, 0u);
    r->d[0] = 0x00000000u;                                           /* 0x064FD2 moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |
              (uint8_t)rd8(m, 0x00064B9Eu + (uint32_t)(int32_t)(int16_t)(uint16_t)d4); /* 0x064FD4 move.b $fbc8(a16,d4.w),d0 */
    a0 -= 2u;                                                        /* 0x064FDA move.w ([$74bbe,pc,d0.w*4]),-(a0) */
    wr16(m, a0, rd16(m, 0x00064BBEu +
                     (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 4u));

L64FE0:
    wr8(m, a4 + 0x3Eu, 0x00u);                                       /* 0x064FE0 clr.b $3e(a4) */
    d7 = 0x0000001Fu;                                                /* 0x064FE4 moveq #$1f, d7 */
    for (;;) {
        if (a0 <= a1) goto L65066;                                   /* 0x064FE6 cmpa.l a1, a0 ; 0x064FE8 bls.b */
        a0 -= 8u;                                                    /* 0x064FEA subq.l #$8, a0 */
        if ((rd8(m, a3 + 0x04u) & 0x80u) != 0u) {                    /* 0x064FEC tst.b $4(a3) ; 0x064FF0 bpl.b */
            wr16(m, a0, (uint16_t)(((uint16_t)d5) + 0x0200u));       /* 0x064FF2 move.w d5,d0 ; 0x064FF4 addi.w #$200 ; 0x064FF8 move.w d0,(a0) */
        } else {
            wr16(m, a0, (uint16_t)d5);                               /* 0x064FFC move.w d5, (a0) */
        }
        r->d[0] = set_word(r->d[0], rd16(m, a3));                    /* 0x064FFE move.w (a3), d0 */
        w = (uint16_t)((uint16_t)r->d[0] - (uint16_t)d6);            /* 0x065000 sub.w d6, d0 */
        r->d[0] = set_word(r->d[0], w);
        d3 = set_word(d3, w);                                        /* 0x065002 move.w d0, d3 */
        r->d[0] = set_word(r->d[0], (uint16_t)(w - 8u));             /* 0x065004 subq.w #$8, d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0FFFu)); /* 0x065006 andi.w #$fff, d0 */
        a0 -= 2u;                                                    /* 0x06500A move.w d0, -(a0) */
        wr16(m, a0, (uint16_t)r->d[0]);
        r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x02u));            /* 0x06500C move.w $2(a3), d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 8u)); /* 0x065010 subq.w #$8, d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0FFFu)); /* 0x065012 andi.w #$fff, d0 */
        a0 -= 2u;                                                    /* 0x065016 move.w d0, -(a0) */
        wr16(m, a0, (uint16_t)r->d[0]);
        a0 -= 2u;                                                    /* 0x065018 clr.w -(a0) */
        wr16(m, a0, 0u);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)rd8(m, a3 + 0x04u); /* 0x06501A move.b $4(a3), d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x007Fu)); /* 0x06501E andi.w #$7f, d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, 0x000CD35Eu))); /* 0x065022 add.w $cd35e.l, d0 */
        a0 -= 2u;                                                    /* 0x065028 move.w d0, -(a0) */
        wr16(m, a0, (uint16_t)r->d[0]);
        if (((uint16_t)d7 & 1u) != 0u && (uint16_t)d7 >= 0x000Bu) {   /* 0x06502A btst.b #0,d7 ; 0x065030 cmpi.w #$b,d7 ; bcs */
            r->d[0] = set_word(r->d[0], rd16(m, a3));                /* 0x065036 move.w (a3), d0 */
            r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];  /* 0x065038 ext.l d0 */
            r->d[0] = r->d[0] << 8;                                  /* 0x06503A asl.l #$8, d0 */
            r->d[1] = set_word(r->d[1], rd16(m, a3 + 0x02u));        /* 0x06503C move.w $2(a3), d1 */
            r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1];  /* 0x065040 ext.l d1 */
            r->d[1] = r->d[1] << 8;                                  /* 0x065042 asl.l #$8, d1 */
            d3 = set_word(d3, (uint16_t)d3);
            /* the ROM keeps these in registers across the call */
            r->d[3] = d3; r->d[4] = d4; r->d[5] = d5;
            r->d[6] = d6; r->d[7] = d7;
            r->a[0] = a0; r->a[1] = a1; r->a[2] = a2; r->a[3] = a3; r->a[6] = a6;
            push_long(m, r, 0x0006504Au);                            /* 0x065044 jsr $258d8.l */
            if (Gl_0258D8(m, r) < 0) return -1;
            /* the callee leaves its D0-D7/A0-A6 in place: re-sync the locals */
            d3 = r->d[3]; d4 = r->d[4]; d5 = r->d[5];
            d6 = r->d[6]; d7 = r->d[7];
            a0 = r->a[0]; a1 = r->a[1]; a3 = r->a[3]; a6 = r->a[6];
        }
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 0x78u));         /* 0x06504A addi.w #$78, d3 */
        if ((uint16_t)d3 > 0x00F0u) goto L65066;                     /* 0x06504E cmpi.w #$f0,d3 ; 0x065052 bhi.w */
        r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x02u));            /* 0x065056 move.w $2(a3), d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00A8u)); /* 0x06505A addi.w #$a8, d0 */
        if ((uint16_t)r->d[0] > 0x0150u) goto L65066;                /* 0x06505E cmpi.w #$150 ; 0x065062 bls.w $6506a */
    L6506A:
        a3 -= 6u;                                                    /* 0x06506A lea.l -$6(a3), a3 */
        if (a3 < a6) {                                               /* 0x06506E cmpa.l a6, a3 ; 0x065070 bcc.b */
            a3 += 0xC0u;                                             /* 0x065072 lea.l $c0(a3), a3 */
        }
        if (((uint16_t)d7 & 1u) == 0u) {                             /* 0x065076 btst.b #0,d7 ; 0x06507A bne.b */
            d5 = set_word(d5, (uint16_t)((uint16_t)d5 + 2u));        /* 0x06507C addq.w #$2, d5 */
        }
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u));            /* 0x06507E dbra d7 */
        if ((uint16_t)d7 != 0xFFFFu) continue;
        break;

    L65066:
        wr8(m, a4 + 0x3Eu, (uint8_t)(rd8(m, a4 + 0x3Eu) + 1u));     /* 0x065066 addq.b #$1, $3e(a4) */
        goto L6506A;
    }

    if (rd8(m, a4 + 0x3Eu) == 0x20u) {                               /* 0x065082 cmpi.b #$20 ; 0x065088 bne.b */
        wr16(m, a4, 0u);                                             /* 0x06508A clr.w (a4) */
    }
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[6] = rd32(m, r->a[7]);                                      /* 0x06508C movea.l (a7)+, a6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                   /* 0x06508E rts */
    return 0;
}
