/* ROM 0x00D558: fighter state handler (A2 = fighter, A4 = its animation script): get up: voice, stop, play the script (commands are read from frame 0x1A) and go back to the control routine; action 0x1D when the round is lost.
 * It yields in 0x0066DE every frame and ends by loading a new action through 0x00CD80 or by going back to the control routine A2+0x78. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_00D558(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x00D5B0u) return 0;   /* rts to another caller of 0x0066DE */
    }
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00D5B0u: goto L_00D5B0;
    default: break;
    }
    CALL(Kk_00E690, 0x00E690u, 0x00D55Cu);                           /* 0x00D558 jsr $e690(pc) */
    if (rd8(m, r->a[5] + 0x139Au) == 0u) goto L_00D570;              /* 0x00D55C tst.b $139a(a5) ; 0x00D560 beq.b $d570 */
    if ((int16_t)rd16(m, r->a[2] + 0x60u) >= 0) goto L_00D570;       /* 0x00D562 tst.w $60(a2) ; 0x00D566 bpl.b $d570 */
    r->d[0] = set_word(r->d[0], 0x1Du);                              /* 0x00D568 move.w #$1d, d0 */
    r->pc = 0x00CD80u; return 0;                                     /* 0x00D56C bra.w $cd80 */
L_00D570:
    wr32(m, r->a[2] + 8u, 0u);                                       /* 0x00D570 clr.l $8(a2) */
    wr32(m, r->a[2] + 0x34u, 0u);                                    /* 0x00D574 clr.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                    /* 0x00D578 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                    /* 0x00D57C clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                    /* 0x00D580 clr.l $40(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                    /* 0x00D584 clr.w $62(a2) */
    wr16(m, r->a[2] + 0x1Cu, rd16(m, r->a[2] + 0xBCu));              /* 0x00D588 move.w $bc(a2), $1c(a2) */
    wr16(m, r->a[2] + 0x1Eu, rd16(m, r->a[2] + 0x22u));              /* 0x00D58E move.w $22(a2), $1e(a2) */
    wr16(m, r->a[2] + 0xA8u, 0u);                                    /* 0x00D594 clr.w $a8(a2) */
L_00D598:
    if (rd16(m, r->a[2] + 0x5Eu) != 0u) goto L_00D5BE;               /* 0x00D598 tst.w $5e(a2) ; 0x00D59C bne.b $d5be */
    if ((int16_t)rd16(m, r->a[2] + 0x62u) < 0x1C) goto L_00D5AC;     /* 0x00D59E cmpi.w #$1c, $62(a2) ; 0x00D5A4 blt.b $d5ac */
    wr8(m, r->a[2] + 1u, rd8(m, r->a[2] + 1u) & 0xFBu);              /* 0x00D5A6 bclr.b #$2, $1(a2) */
L_00D5AC:
    CALL(Kk_0066DE, 0x0066DEu, 0x00D5B0u);                           /* 0x00D5AC jsr $66de.w */
L_00D5B0:
    if ((int16_t)rd16(m, r->a[2] + 0x62u) < 0x1A) goto L_00D598;     /* 0x00D5B0 cmpi.w #$1a, $62(a2) ; 0x00D5B6 blt.b $d598 */
    CALL(Kk_006A32, 0x006A32u, 0x00D5BCu);                           /* 0x00D5B8 jsr $6a32.w */
    goto L_00D598;                                                   /* 0x00D5BC bra.b $d598 */
L_00D5BE:
    wr8(m, r->a[2] + 1u, rd8(m, r->a[2] + 1u) & 0xDFu);              /* 0x00D5BE bclr.b #$5, $1(a2) */
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0xDFu);              /* 0x00D5C4 bclr.b #$5, $3(a2) */
    wr16(m, r->a[2] + 0x5Eu, 0u);                                    /* 0x00D5CA clr.w $5e(a2) */
    if ((rd8(m, r->a[2] + 2u) & 0x10u) != 0u) goto L_00D5E2;         /* 0x00D5CE btst.b #$4, $2(a2) ; 0x00D5D4 bne.b $d5e2 */
    wr16(m, r->a[2] + 0xA6u, 0x14u);                                 /* 0x00D5D6 move.w #$14, $a6(a2) */
    r->a[0] = rd32(m, r->a[2] + 0x78u);                              /* 0x00D5DC movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                 /* 0x00D5E0 jmp (a0) */
    return 0;
L_00D5E2:
    wr16(m, r->a[2] + 0xA6u, 0u);                                    /* 0x00D5E2 clr.w $a6(a2) */
    wr16(m, r->a[2] + 0x58u, 0x2Bu);                                 /* 0x00D5E6 move.w #$2b, $58(a2) */
    r->a[0] = rd32(m, r->a[2] + 0x78u);                              /* 0x00D5EC movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                 /* 0x00D5F0 jmp (a0) */
    return 0;
}
