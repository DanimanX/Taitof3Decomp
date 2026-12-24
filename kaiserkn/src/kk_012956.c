/* ROM 0x012956: set attack animation word A2+0x5A to 0x34 and tail-jump to 0x005CA8 (air attack -> 0x005D1A, ground attack -> 0x005BE8). */
#include "kk_auto.h"

/* 0x096D0A: sound with the number at 4(SP); 0x096D1A does the work */
static int sound_arg(const f3mem_t *m, f3regs_t *r)
{
    if ((rd8(m, r->a[5] + 0x1398u) & 0x80u) == 0u && (rd8(m, r->a[5] + 0x3156u) & 0x40u) == 0u) {
        r->a[7] += 4u;                                                 /* 0x096D18 rts (not run in this copy, not counted here: validated in another file) */
        return 0;
    }
    return Kk_096D1A(m, r);
}

/* ROM 0x005B2A */
static int sKk_005B2A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    r->a[0] = 0x005B52u;                                               /* 0x005B2A lea.l $5b52(pc), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x56u));                  /* 0x005B2E move.w $56(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x005B32 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)((int32_t)(int16_t)r->d[0]))); /* 0x005B34 move.w (a0, d0.w), d0 */
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_005B50;                 /* 0x005B38 bmi.b $5b50 */
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 0x14u));                  /* 0x005B3A move.w $14(a2), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0006u)); /* 0x005B3E subq.w #$6, d1 */
    if ((uint16_t)r->d[1] == 0u) goto L_005B46;                        /* 0x005B40 beq.b $5b46 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00F0u)); /* 0x005B42 addi.w #$f0, d0 */
L_005B46:
    push_word(m, r, (uint16_t)r->d[0]);                                /* 0x005B46 move.w d0, -(a7) */
    push_long(m, r, 0x005B4Eu);                                        /* 0x005B48 jsr $96d0a.l */
    if (sound_arg(m, r) < 0) return -1;
    r->a[7] += 0x2u;                                                   /* 0x005B4E addq.l #$2, a7 */
L_005B50:
    r->pc = rd32(m, r->a[7]);                                          /* 0x005B50 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_012956(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x005CA8u: goto L_005CA8;
    case 0x012960u: goto L_012960;
    case 0x005B10u: goto L_005B10;
    case 0x005BEEu: goto L_005BEE;
    case 0x005D0Au: goto L_005D0A;
    default: goto L_012956;
    }
L_005A70:
    r->d[7] = 0x0u;                                                    /* 0x005A70..0x005A72 moveq #$0, d7 ; bra.b $5a76 */
    goto L_005A76;
L_005A76:
    wr16(m, a2 + 0x5Au, 0x0008u);                                      /* 0x005A76 move.w #$8, $5a(a2) */
    push_long(m, r, 0x005A80u);                                        /* 0x005A7C jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, 0x005A84u);                                        /* 0x005A80 jsr $5b2a(pc) */
    if (sKk_005B2A(m, r) < 0) return -1;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFDu));         /* 0x005A84 bclr.b #$1, $3(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x005A8A bclr.b #$2, $3(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0x7Fu));         /* 0x005A90 bclr.b #$7, $3(a2) */
    wr32(m, a2 + 0x08u, 0u);                                           /* 0x005A96 clr.l $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x005A9A clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x005A9E clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x005AA2 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x005AA6 clr.l $40(a2) */
    wr16(m, a2 + 0x96u, 0u);                                           /* 0x005AAA clr.w $96(a2) */
    wr16(m, a2 + 0x98u, 0u);                                           /* 0x005AAE clr.w $98(a2) */
    wr16(m, a2 + 0x9Cu, 0u);                                           /* 0x005AB2 clr.w $9c(a2) */
    wr16(m, a2 + 0xA0u, 0u);                                           /* 0x005AB6 clr.w $a0(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                           /* 0x005ABA clr.w $a2(a2) */
    wr16(m, a2 + 0xA4u, 0u);                                           /* 0x005ABE clr.w $a4(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x005AC2 clr.w $62(a2) */
    wr16(m, a2 + 0x58u, 0u);                                           /* 0x005AC6 clr.w $58(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x005ACA clr.w $5c(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x005ACE move.w $bc(a2), $1c(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x005AD4 move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0u);                                           /* 0x005ADA clr.w $a8(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x005ADE move.w #$a, $10(a2) */
L_005AE4:
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_005B06;                      /* 0x005AE4..0x005AE8 tst.w $5e(a2) ; beq.b $5b06 */
L_005AEA:
    if ((int16_t)rd16(m, a2 + 0x58u) <= 0x3) goto L_005AF6;            /* 0x005AEA..0x005AF0 cmpi.w #$3, $58(a2) ; ble.b $5af6 */
    push_long(m, r, 0x005AF6u);                                        /* 0x005AF2 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
L_005AF6:
    wr8(m, a2, (uint8_t)(rd8(m, a2) & 0x7Fu));                         /* 0x005AF6 bclr.b #$7, $0(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x005AFC clr.w $5e(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                     /* 0x005B00 movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                   /* 0x005B04 jmp (a0) */
    return 0;
L_005B06:
    wr8(m, a2 + 0x67u, (uint8_t)(rd8(m, a2 + 0x67u) | 0x0Fu));         /* 0x005B06 ori.b #$f, $67(a2) */
    push_long(m, r, 0x005B10u);                                        /* 0x005B0C jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_005B10:
    if ((int16_t)(uint16_t)r->d[7] < 0) goto L_005AE4;                 /* 0x005B10..0x005B12 tst.w d7 ; bmi.b $5ae4 */
    push_long(m, r, 0x005B18u);                                        /* 0x005B14 jsr $765c(pc) */
    if (Kk_00765C(m, r) < 0) return -1;
    if ((rd8(m, a2) & 0x08u) != 0u) goto L_005AEA;                     /* 0x005B18..0x005B1E btst.b #$3, $0(a2) ; bne.b $5aea */
    if ((rd8(m, a2 + 0x67u) & 0x02u) == 0u) goto L_005AEA;             /* 0x005B20..0x005B26 btst.b #$1, $67(a2) ; beq.b $5aea */
    goto L_005AE4;                                                     /* 0x005B28 bra.b $5ae4 */
L_005B6E:
    r->d[7] = 0x4u;                                                    /* 0x005B6E..0x005B70 moveq #$4, d7 ; bra.b $5b7c */
    goto L_005B7C;
L_005B7C:
    push_long(m, r, 0x005B80u);                                        /* 0x005B7C jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, 0x005B84u);                                        /* 0x005B80 jsr $76f0(pc) */
    if (Kk_0076F0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x005B84 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x005B88 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x005B8C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x005B90 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x005B94 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x005B98 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x005B9E clr.w $54(a2) */
L_005BA2:
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x005BA2 move.w $62(a2), d0 */
    if ((int16_t)(uint16_t)r->d[0] >= (int16_t)(uint16_t)r->d[7]) goto L_005BB6; /* 0x005BA6..0x005BA8 cmp.w d7, d0 ; bge.b $5bb6 */
    push_long(m, r, r->d[7]);                                          /* 0x005BAA movem.l d7, -(a7) */
    push_long(m, r, 0x005BB2u);                                        /* 0x005BAE jsr $6a32(pc) */
    if (Kk_006A32(m, r) < 0) return -1;
    r->d[7] = rd32(m, r->a[7]);                                        /* 0x005BB2 movem.l (a7)+, d7 */
    r->a[7] += 4u;
L_005BB6:
    if ((rd8(m, a2 + 0x01u) & 0x20u) != 0u) goto L_005BC4;             /* 0x005BB6..0x005BBC btst.b #$5, $1(a2) ; bne.b $5bc4 */
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_005BEA;                      /* 0x005BBE..0x005BC2 tst.w $5e(a2) ; beq.b $5bea */
L_005BC4:
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x005BC4 bclr.b #$5, $1(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x005BCA clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x005BCE clr.w $5e(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x005BD2 clr.w $9a(a2) */
    if ((rd8(m, a2) & 0x40u) == 0u) goto L_005BE4;                     /* 0x005BD6..0x005BDC btst.b #$6, $0(a2) ; beq.b $5be4 */
    wr16(m, a2 + 0x9Au, 0x0032u);                                      /* 0x005BDE move.w #$32, $9a(a2) */
L_005BE4:
    r->a[0] = rd32(m, a2 + 0x78u);                                     /* 0x005BE4 movea.l $78(a2), a0 */
    r->pc = r->a[0]; return 0;                                         /* 0x005BE8 jmp (a0) */
L_005BEA:
    push_long(m, r, 0x005BEEu);                                        /* 0x005BEA jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_005BEE:
    goto L_005BA2;                                                     /* 0x005BEE bra.b $5ba2 */
L_005CA8:
    if ((rd8(m, a2) & 0x80u) == 0u) goto L_005B6E;                     /* 0x005CA8..0x005CAE btst.b #$7, $0(a2) ; beq.w $5b6e */
    goto L_005CD6;                                                     /* 0x005CB2 bra.b $5cd6 */
L_005CD6:
    push_long(m, r, 0x005CDAu);                                        /* 0x005CD6 jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x005CDA bclr.b #$2, $3(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x005CE0 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x005CE4 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x005CEA..0x005CEE clr.w $54(a2) ; bra.b $5d06 */
    goto L_005D06;
L_005CF0:
    if ((rd8(m, a2 + 0x01u) & 0x20u) != 0u) goto L_005D0C;             /* 0x005CF0..0x005CF6 btst.b #$5, $1(a2) ; bne.b $5d0c */
    if ((int32_t)rd32(m, a2 + 0x08u) > 0) goto L_005D06;               /* 0x005CF8..0x005CFC tst.l $8(a2) ; bgt.b $5d06 */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x005CFE..0x005D02 clr.w $5c(a2) ; bra.w $5a70 */
    goto L_005A70;
L_005D06:
    push_long(m, r, 0x005D0Au);                                        /* 0x005D06 jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_005D0A:
    goto L_005CF0;                                                     /* 0x005D0A bra.b $5cf0 */
L_005D0C:
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x005D0C bclr.b #$5, $1(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x005D12 clr.w $5e(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                     /* 0x005D16 movea.l $78(a2), a0 */
    r->pc = r->a[0]; return 0;                                         /* 0x005D1A jmp (a0) */
L_012956:
    wr16(m, a2 + 0x5Au, 0x0034u);                                      /* 0x012956..0x01295C move.w #$34, $5a(a2) ; jmp $5ca8.w */
    goto L_005CA8;
L_012960:
    wr16(m, a2 + 0x5Au, 0x003Eu);                                      /* 0x012960..0x012966 move.w #$3e, $5a(a2) ; jmp $5ca8.w */
    goto L_005CA8;
}
