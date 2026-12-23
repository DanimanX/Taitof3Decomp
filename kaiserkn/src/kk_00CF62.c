/* ROM 0x00CF62: fighter state handler (A2 = fighter, A4 = its animation script): knocked into the air by a normal hit (vy 6, vx 2.5); it can be recovered with an air command on the way, lands on its feet.
 * It yields in 0x0066DE every frame and ends by loading a new action through 0x00CD80 or by going back to the control routine A2+0x78. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x096D0A: play sound: nothing while the sound is off (gate), else 0x096D1A */
static int sub_096D0A(const f3mem_t *m, f3regs_t *r)
{
    if ((int8_t)rd8(m, r->a[5] + 0x1398u) < 0) { r->pc = 0x096D1Au; return Kk_096D1A(m, r); } /* 0x096D0A tst.b $1398(a5) ; 0x096D0E bmi.b $96d1a */
    if ((rd8(m, r->a[5] + 0x3156u) & 0x40u) != 0u) { r->pc = 0x096D1Au; return Kk_096D1A(m, r); } /* 0x096D10 btst.b #$6, $3156(a5) ; 0x096D16 bne.b $96d1a */
    r->pc = rd32(m, r->a[7]);                                        /* 0x096D18 rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x005B2A: landing sound of the character (table 0x005B52) */
static int sub_005B2A(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x005B52u;                                             /* 0x005B2A lea.l $5b52(pc), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x56u));           /* 0x005B2E move.w $56(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x005B32 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x005B34 move.w (a0, d0.w), d0 */
    if ((int16_t)r->d[0] < 0) goto L_005B50;                         /* 0x005B38 bmi.b $5b50 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 0x14u));           /* 0x005B3A move.w $14(a2), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 6u));           /* 0x005B3E subq.w #$6, d1 */
    if ((uint16_t)r->d[1] == 0u) goto L_005B46;                      /* 0x005B40 beq.b $5b46 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0xF0u));        /* 0x005B42 addi.w #$f0, d0 */
L_005B46:
    push_word(m, r, (uint16_t)r->d[0]);                              /* 0x005B46 move.w d0, -(a7) */
    CALL(sub_096D0A, 0x096D0Au, 0x005B4Eu);                           /* 0x005B48 jsr $96d0a.l */
    r->a[7] += 2u;                                                   /* 0x005B4E addq.l #$2, a7 */
L_005B50:
    r->pc = rd32(m, r->a[7]);                                        /* 0x005B50 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_00CF62(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x00CF84u && r->pc != 0x00D05Au) return 0;   /* rts to another caller of 0x0066DE */
    }
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00CF84u: goto L_00CF84;
    case 0x00D05Au: goto L_00D05A;
    default: break;
    }
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x60u));           /* 0x00CF62 move.w $60(a2), d0 */
    if ((int16_t)r->d[0] >= 0) goto L_00CF76;                        /* 0x00CF66 bpl.b $cf76 */
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) | 0x40u);              /* 0x00CF68 bset.b #$6, $3(a2) */
    r->d[0] = set_word(r->d[0], 0x12u);                              /* 0x00CF6E move.w #$12, d0 */
    r->pc = 0x00CD80u; return 0;                                     /* 0x00CF72 bra.w $cd80 */
L_00CF76:
    if (rd8(m, r->a[5] + 0x3C25u) == 0u) goto L_00CF86;              /* 0x00CF76 tst.b $3c25(a5) ; 0x00CF7A beq.b $cf86 */
    push_word(m, r, 1u);                                             /* 0x00CF7C move.w #$1, -(a7) */
    push_long(m, r, 0x00CF84u);                                      /* 0x00CF80 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_00CF84:
    r->a[7] += 2u;                                                   /* 0x00CF84 addq.l #$2, a7 */
L_00CF86:
    if ((rd8(m, r->a[2] + 3u) & 0x80u) == 0u) goto L_00CF96;         /* 0x00CF86 btst.b #$7, $3(a2) ; 0x00CF8C beq.b $cf96 */
    r->d[0] = set_word(r->d[0], 0x10u);                              /* 0x00CF8E move.w #$10, d0 */
    r->pc = 0x00CD80u; return 0;                                     /* 0x00CF92 bra.w $cd80 */
L_00CF96:
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) | 0x80u);              /* 0x00CF96 bset.b #$7, $3(a2) */
    if (rd16(m, r->a[2] + 0x64u) == 0u) goto L_00CFA6;               /* 0x00CF9C tst.w $64(a2) ; 0x00CFA0 beq.b $cfa6 */
    CALL(Kk_00E684, 0x00E684u, 0x00CFA6u);                           /* 0x00CFA2 jsr $e684(pc) */
L_00CFA6:
    if ((rd8(m, r->a[2] + 1u) & 0x10u) == 0u) goto L_00CFB4;         /* 0x00CFA6 btst.b #$4, $1(a2) ; 0x00CFAC beq.b $cfb4 */
    wr16(m, r->a[5] + 0x13A8u, 0x28u);                               /* 0x00CFAE move.w #$28, $13a8(a5) */
L_00CFB4:
    wr32(m, r->a[2] + 0x38u, 0u);                                    /* 0x00CFB4 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0x60000u);                              /* 0x00CFB8 move.l #$60000, $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0xFFFFC000u);                           /* 0x00CFC0 move.l #$ffffc000, $40(a2) */
    wr32(m, r->a[2] + 0x7Cu, 0u);                                    /* 0x00CFC8 clr.l $7c(a2) */
    wr32(m, r->a[2] + 0x80u, 0u);                                    /* 0x00CFCC clr.l $80(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                    /* 0x00CFD0 clr.w $62(a2) */
    wr16(m, r->a[2] + 0x1Eu, 0u);                                    /* 0x00CFD4 clr.w $1e(a2) */
    if ((int32_t)rd32(m, r->a[2] + 8u) >= 0x10000) goto L_00CFEA;    /* 0x00CFD8 cmpi.l #$10000, $8(a2) ; 0x00CFE0 bge.b $cfea */
    wr32(m, r->a[2] + 8u, 0x10000u);                                 /* 0x00CFE2 move.l #$10000, $8(a2) */
L_00CFEA:
    if ((rd8(m, r->a[2] + 0x84u) & 1u) == 0u) goto L_00CFFC;         /* 0x00CFEA btst.b #$0, $84(a2) ; 0x00CFF0 beq.b $cffc */
    wr32(m, r->a[2] + 0x34u, 0x28000u);                              /* 0x00CFF2 move.l #$28000, $34(a2) */
    goto L_00D004;                                                   /* 0x00CFFA bra.b $d004 */
L_00CFFC:
    wr32(m, r->a[2] + 0x34u, 0xFFFD8000u);                           /* 0x00CFFC move.l #$fffd8000, $34(a2) */
L_00D004:
    if ((int32_t)rd32(m, r->a[2] + 8u) <= 0) goto L_00D05C;          /* 0x00D004 tst.l $8(a2) ; 0x00D008 ble.b $d05c */
    if (rd8(m, r->a[4] + 6u) != 0u) goto L_00D048;                   /* 0x00D00A tst.b $6(a4) ; 0x00D00E bne.b $d048 */
    CALL(Kk_007C74, 0x007C74u, 0x00D014u);                           /* 0x00D010 jsr $7c74.w */
    wr8(m, r->a[2] + 1u, rd8(m, r->a[2] + 1u) & 0xFBu);              /* 0x00D014 bclr.b #$2, $1(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x58u));           /* 0x00D01A move.w $58(a2), d0 */
    if ((int16_t)r->d[0] < 0x11) goto L_00D048;                      /* 0x00D01E cmpi.w #$11, d0 ; 0x00D022 blt.b $d048 */
    if ((int16_t)r->d[0] <= 0x15) goto L_00D096;                     /* 0x00D024 cmpi.w #$15, d0 ; 0x00D028 ble.b $d096 */
    if ((int16_t)r->d[0] < 0x20) goto L_00D048;                      /* 0x00D02A cmpi.w #$20, d0 ; 0x00D02E blt.b $d048 */
    if ((int16_t)r->d[0] <= 0x24) goto L_00D096;                     /* 0x00D030 cmpi.w #$24, d0 ; 0x00D034 ble.b $d096 */
    if ((uint16_t)r->d[0] == 0x2Cu) goto L_00D096;                   /* 0x00D036 cmpi.w #$2c, d0 ; 0x00D03A beq.b $d096 */
    CALL(Kk_0074EE, 0x0074EEu, 0x00D040u);                           /* 0x00D03C jsr $74ee.w */
    if ((rd8(m, r->a[2] + 1u) & 0x20u) != 0u) goto L_00D096;         /* 0x00D040 btst.b #$5, $1(a2) ; 0x00D046 bne.b $d096 */
L_00D048:
    if ((int16_t)rd16(m, r->a[2] + 8u) > 2) goto L_00D056;           /* 0x00D048 cmpi.w #$2, $8(a2) ; 0x00D04E bgt.b $d056 */
    wr8(m, r->a[2] + 1u, rd8(m, r->a[2] + 1u) & 0xFBu);              /* 0x00D050 bclr.b #$2, $1(a2) */
L_00D056:
    CALL(Kk_0066DE, 0x0066DEu, 0x00D05Au);                           /* 0x00D056 jsr $66de.w */
L_00D05A:
    goto L_00D004;                                                   /* 0x00D05A bra.b $d004 */
L_00D05C:
    CALL(sub_005B2A, 0x005B2Au, 0x00D060u);                           /* 0x00D05C jsr $5b2a.w */
    wr8(m, r->a[2], rd8(m, r->a[2]) & 0x7Fu);                        /* 0x00D060 bclr.b #$7, $0(a2) */
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0x7Fu);              /* 0x00D066 bclr.b #$7, $3(a2) */
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0xDFu);              /* 0x00D06C bclr.b #$5, $3(a2) */
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0xFBu);              /* 0x00D072 bclr.b #$2, $3(a2) */
    wr32(m, r->a[2] + 8u, 0u);                                       /* 0x00D078 clr.l $8(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                    /* 0x00D07C clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                    /* 0x00D080 clr.l $40(a2) */
    wr16(m, r->a[2] + 0x1Cu, rd16(m, r->a[2] + 0xBCu));              /* 0x00D084 move.w $bc(a2), $1c(a2) */
    wr16(m, r->a[2] + 0x1Eu, rd16(m, r->a[2] + 0x20u));              /* 0x00D08A move.w $20(a2), $1e(a2) */
    wr16(m, r->a[2] + 0xA6u, 0x14u);                                 /* 0x00D090 move.w #$14, $a6(a2) */
L_00D096:
    wr8(m, r->a[2] + 1u, rd8(m, r->a[2] + 1u) & 0xDFu);              /* 0x00D096 bclr.b #$5, $1(a2) */
    r->a[0] = rd32(m, r->a[2] + 0x78u);                              /* 0x00D09C movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                 /* 0x00D0A0 jmp (a0) */
    return 0;
}
