/* ROM 0x00DF7C: also translated in this file (lines with its addresses) */
/* ROM 0x00DF64, 0x00DF82: fighter state handler (A2 = fighter, A4 = its animation script): straight-up knock (vy 4), then action 0x1B.
 * ROM 0x00DF82: Ghidra's separate entry for a displacement word.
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

/* 0x00E672: voice from the table at 0x00E6DC */
static int sub_00E672(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00E6DCu;                                             /* 0x00E672 lea.l $e6dc(pc), a0 */
    r->pc = 0x00E6A0u; return Kk_00E6A0(m, r);                       /* 0x00E676 bra.b $e6a0 */
}

int Kk_00DF64(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x00DF98u && r->pc != 0x00E016u) return 0;   /* rts to another caller of 0x0066DE */
    }
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00DF98u: goto L_00DF98;
    case 0x00E016u: goto L_00E016;
    default: break;
    }
    wr32(m, r->a[2] + 8u, 0x10000u);                                 /* 0x00DF64 move.l #$10000, $8(a2) */
    wr32(m, r->a[2] + 0x34u, 0u);                                    /* 0x00DF6C clr.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                    /* 0x00DF70 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0x40000u);                              /* 0x00DF74 move.l #$40000, $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0xFFFFC000u);                           /* 0x00DF7C move.l #$ffffc000, $40(a2) */
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0x7Fu);              /* 0x00DF84 bclr.b #$7, $3(a2) */
    if (rd8(m, r->a[5] + 0x3C25u) == 0u) goto L_00DF9A;              /* 0x00DF8A tst.b $3c25(a5) ; 0x00DF8E beq.b $df9a */
    push_word(m, r, 1u);                                             /* 0x00DF90 move.w #$1, -(a7) */
    push_long(m, r, 0x00DF98u);                                      /* 0x00DF94 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_00DF98:
    r->a[7] += 2u;                                                   /* 0x00DF98 addq.l #$2, a7 */
L_00DF9A:
    if ((int16_t)rd16(m, r->a[2] + 0x60u) >= 0) goto L_00DFCC;       /* 0x00DF9A tst.w $60(a2) ; 0x00DF9E bpl.b $dfcc */
    if (rd8(m, r->a[5] + 0x139Au) != 0u) goto L_00DFC0;              /* 0x00DFA0 tst.b $139a(a5) ; 0x00DFA4 bne.b $dfc0 */
    wr16(m, r->a[2] + 0x64u, 0x1Eu);                                 /* 0x00DFA6 move.w #$1e, $64(a2) */
    wr16(m, rd32(m, r->a[2] + 0x6Cu) + 0x64u, 0x1Eu);                /* 0x00DFAC move.w #$1e, ([$6c, a2], $64) */
    r->a[0] = rd32(m, rd32(m, r->a[2] + 0x6Cu) + 0xAAu);             /* 0x00DFB6 movea.l ([$6c, a2], $aa), a0 */
    wr16(m, r->a[0], 0u);                                            /* 0x00DFBE clr.w (a0) */
L_00DFC0:
    wr8(m, r->a[5] + 0x139Au, 0xFFu);                                /* 0x00DFC0 st.b $139a(a5) */
    wr16(m, r->a[5] + 0x13A8u, 0x200u);                              /* 0x00DFC4 move.w #$200, $13a8(a5) */
    goto L_00DFD6;                                                   /* 0x00DFCA bra.b $dfd6 */
L_00DFCC:
    if (rd16(m, r->a[2] + 0x64u) == 0u) goto L_00DFD6;               /* 0x00DFCC tst.w $64(a2) ; 0x00DFD0 beq.b $dfd6 */
    CALL(sub_00E672, 0x00E672u, 0x00DFD6u);                           /* 0x00DFD2 jsr $e672(pc) */
L_00DFD6:
    wr32(m, r->a[2] + 0x7Cu, 0u);                                    /* 0x00DFD6 clr.l $7c(a2) */
    wr32(m, r->a[2] + 0x80u, 0u);                                    /* 0x00DFDA clr.l $80(a2) */
    wr16(m, r->a[2] + 0x1Eu, 0u);                                    /* 0x00DFDE clr.w $1e(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                    /* 0x00DFE2 clr.w $62(a2) */
    wr16(m, r->a[2] + 0xB6u, 0u);                                    /* 0x00DFE6 clr.w $b6(a2) */
    if ((rd8(m, r->a[2] + 0x84u) & 1u) != 0u) goto L_00DFFA;         /* 0x00DFEA btst.b #$0, $84(a2) ; 0x00DFF0 bne.b $dffa */
    wr32(m, r->a[2] + 0x34u, (uint32_t)-(int32_t)rd32(m, r->a[2] + 0x34u)); /* 0x00DFF2 neg.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, (uint32_t)-(int32_t)rd32(m, r->a[2] + 0x38u)); /* 0x00DFF6 neg.l $38(a2) */
L_00DFFA:
    if (rd32(m, r->a[2] + 8u) == 0u) goto L_00E018;                  /* 0x00DFFA tst.l $8(a2) ; 0x00DFFE beq.b $e018 */
    if (rd8(m, r->a[5] + 0x139Au) == 0u) goto L_00E012;              /* 0x00E000 tst.b $139a(a5) ; 0x00E004 beq.b $e012 */
    if (rd16(m, r->a[2] + 0x62u) != 6u) goto L_00E012;               /* 0x00E006 cmpi.w #$6, $62(a2) ; 0x00E00C bne.b $e012 */
    CALL(sub_00E678, 0x00E678u, 0x00E012u);                           /* 0x00E00E jsr $e678(pc) */
L_00E012:
    CALL(Kk_0066DE, 0x0066DEu, 0x00E016u);                           /* 0x00E012 jsr $66de.w */
L_00E016:
    goto L_00DFFA;                                                   /* 0x00E016 bra.b $dffa */
L_00E018:
    r->d[0] = set_word(r->d[0], 0x1Bu);                              /* 0x00E018 move.w #$1b, d0 */
    r->pc = 0x00CD80u; return 0;                                     /* 0x00E01C bra.w $cd80 */
}
