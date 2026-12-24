/* ROM 0x00DD2C: fighter state handler (A2 = fighter, A4 = its animation script): thrown-away flights: 0x00DD2C, 0x00DD52 and 0x00DD70 set the speeds, 0x00DD88 is the flight shared with 0x00DCF0. Lands in action 0x1E.
 * It yields in 0x0066DE every frame and ends by loading a new action through 0x00CD80 or by going back to the control routine A2+0x78. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x00E678: voice of the last hit (table 0x00E6F4) when the energy A2+0x60 is negative */
static int sub_00E678(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)rd16(m, r->a[2] + 0x60u) >= 0) goto L_00E6C2;       /* 0x00E678 tst.w $60(a2) ; 0x00E67C bpl.b $e6c2 */
    r->a[0] = 0x00E6F4u;                                             /* 0x00E67E lea.l $e6f4(pc), a0 */
    r->pc = 0x00E6A0u; return Kk_00E6A0(m, r);                       /* 0x00E682 bra.b $e6a0 */
L_00E6C2:
    r->pc = rd32(m, r->a[7]);                                        /* 0x00E6C2 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_00DD2C(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x00DD52u && r->pc != 0x00DD70u && r->pc != 0x00DD88u && r->pc != 0x00DD9Cu &&
            r->pc != 0x00DE10u) return 0;   /* rts to another caller of 0x0066DE */
    }
    switch (r->pc) {
    case 0x00DD9Eu: goto L_00DD9E;                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00DD52u: goto L_00DD52;          /* other speeds, or shared part */
    case 0x00DD70u: goto L_00DD70;          /* other speeds, or shared part */
    case 0x00DD88u: goto L_00DD88;          /* other speeds, or shared part */
    case 0x00DD9Cu: goto L_00DD9C;
    case 0x00DE10u: goto L_00DE10;
    default: break;
    }
    wr32(m, r->a[2] + 8u, 0x10000u);                                 /* 0x00DD2C move.l #$10000, $8(a2) */
    wr32(m, r->a[2] + 0x34u, 0x20000u);                              /* 0x00DD34 move.l #$20000, $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                    /* 0x00DD3C clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0x28000u);                              /* 0x00DD40 move.l #$28000, $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0xFFFFC000u);                           /* 0x00DD48 move.l #$ffffc000, $40(a2) */
    goto L_00DD88;                                                   /* 0x00DD50 bra.b $dd88 */
L_00DD52:
    wr32(m, r->a[2] + 0x34u, 0x30000u);                              /* 0x00DD52 move.l #$30000, $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                    /* 0x00DD5A clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0x30000u);                              /* 0x00DD5E move.l #$30000, $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0xFFFFC000u);                           /* 0x00DD66 move.l #$ffffc000, $40(a2) */
    goto L_00DD88;                                                   /* 0x00DD6E bra.b $dd88 */
L_00DD70:
    wr32(m, r->a[2] + 0x34u, 0u);                                    /* 0x00DD70 clr.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                    /* 0x00DD74 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0x90000u);                              /* 0x00DD78 move.l #$90000, $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0xFFFFB000u);                           /* 0x00DD80 move.l #$ffffb000, $40(a2) */
L_00DD88:
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0x7Fu);              /* 0x00DD88 bclr.b #$7, $3(a2) */
    if (rd8(m, r->a[5] + 0x3C25u) == 0u) goto L_00DD9E;              /* 0x00DD8E tst.b $3c25(a5) ; 0x00DD92 beq.b $dd9e */
    push_word(m, r, 1u);                                             /* 0x00DD94 move.w #$1, -(a7) */
    push_long(m, r, 0x00DD9Cu);                                      /* 0x00DD98 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_00DD9C:
    r->a[7] += 2u;                                                   /* 0x00DD9C addq.l #$2, a7 */
L_00DD9E:
    if ((int16_t)rd16(m, r->a[2] + 0x60u) >= 0) goto L_00DDCE;       /* 0x00DD9E tst.w $60(a2) ; 0x00DDA2 bpl.b $ddce */
    if (rd8(m, r->a[5] + 0x139Au) != 0u) goto L_00DDC4;              /* 0x00DDA4 tst.b $139a(a5) ; 0x00DDA8 bne.b $ddc4 */
    wr16(m, r->a[2] + 0x64u, 0x1Eu);                                 /* 0x00DDAA move.w #$1e, $64(a2) */
    wr16(m, rd32(m, r->a[2] + 0x6Cu) + 0x64u, 0x1Eu);                /* 0x00DDB0 move.w #$1e, ([$6c, a2], $64) */
    r->a[0] = rd32(m, rd32(m, r->a[2] + 0x6Cu) + 0xAAu);             /* 0x00DDBA movea.l ([$6c, a2], $aa), a0 */
    wr16(m, r->a[0], 0u);                                            /* 0x00DDC2 clr.w (a0) */
L_00DDC4:
    wr8(m, r->a[5] + 0x139Au, 0xFFu);                                /* 0x00DDC4 st.b $139a(a5) */
    wr16(m, r->a[5] + 0x13A8u, 0x200u);                              /* 0x00DDC8 move.w #$200, $13a8(a5) */
L_00DDCE:
    wr32(m, r->a[2] + 0x7Cu, 0u);                                    /* 0x00DDCE clr.l $7c(a2) */
    wr32(m, r->a[2] + 0x80u, 0u);                                    /* 0x00DDD2 clr.l $80(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                    /* 0x00DDD6 clr.w $62(a2) */
    wr16(m, r->a[2] + 0x1Eu, rd16(m, r->a[2] + 0x20u));              /* 0x00DDDA move.w $20(a2), $1e(a2) */
    wr16(m, r->a[2] + 0xB6u, 0u);                                    /* 0x00DDE0 clr.w $b6(a2) */
    if ((rd8(m, r->a[2] + 0x84u) & 1u) != 0u) goto L_00DDF4;         /* 0x00DDE4 btst.b #$0, $84(a2) ; 0x00DDEA bne.b $ddf4 */
    wr32(m, r->a[2] + 0x34u, (uint32_t)-(int32_t)rd32(m, r->a[2] + 0x34u)); /* 0x00DDEC neg.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, (uint32_t)-(int32_t)rd32(m, r->a[2] + 0x38u)); /* 0x00DDF0 neg.l $38(a2) */
L_00DDF4:
    if ((int32_t)rd32(m, r->a[2] + 8u) <= 0) goto L_00DE12;          /* 0x00DDF4 tst.l $8(a2) ; 0x00DDF8 ble.b $de12 */
    if (rd8(m, r->a[5] + 0x139Au) == 0u) goto L_00DE0C;              /* 0x00DDFA tst.b $139a(a5) ; 0x00DDFE beq.b $de0c */
    if (rd16(m, r->a[2] + 0x62u) != 6u) goto L_00DE0C;               /* 0x00DE00 cmpi.w #$6, $62(a2) ; 0x00DE06 bne.b $de0c */
    CALL(sub_00E678, 0x00E678u, 0x00DE0Cu);                           /* 0x00DE08 jsr $e678(pc) */
L_00DE0C:
    CALL(Kk_0066DE, 0x0066DEu, 0x00DE10u);                           /* 0x00DE0C jsr $66de.w */
L_00DE10:
    goto L_00DDF4;                                                   /* 0x00DE10 bra.b $ddf4 */
L_00DE12:
    r->d[0] = set_word(r->d[0], 0x1Eu);                              /* 0x00DE12 move.w #$1e, d0 */
    r->pc = 0x00CD80u; return 0;                                     /* 0x00DE16 bra.w $cd80 */
}
