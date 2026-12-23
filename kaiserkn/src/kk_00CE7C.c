/* ROM 0x00CE7C: fighter state handler (A2 = fighter, A4 = its animation script): last part of the hit reactions 0x00CE12 / 0x00CE36: stop, play the script, dust every 8 frames.
 * It yields in 0x0066DE every frame and ends by loading a new action through 0x00CD80 or by going back to the control routine A2+0x78. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_00CE7C(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x00CE96u) return 0;   /* rts to another caller of 0x0066DE */
    }
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00CE96u: goto L_00CE96;
    default: break;
    }
    wr32(m, r->a[2] + 0x38u, 0u);                                    /* 0x00CE7C clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                    /* 0x00CE80 clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                    /* 0x00CE84 clr.l $40(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                    /* 0x00CE88 clr.w $62(a2) */
L_00CE8C:
    if (rd16(m, r->a[2] + 0x5Eu) != 0u) goto L_00CEB2;               /* 0x00CE8C tst.w $5e(a2) ; 0x00CE90 bne.b $ceb2 */
    CALL(Kk_0066DE, 0x0066DEu, 0x00CE96u);                           /* 0x00CE92 jsr $66de.w */
L_00CE96:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x62u));           /* 0x00CE96 move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));           /* 0x00CE9A andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_00CE8C;                      /* 0x00CE9E bne.b $ce8c */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 4u));              /* 0x00CEA0 move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                        /* 0x00CEA4 move.l d0, -(a7) */
    push_word(m, r, 0x26u);                                          /* 0x00CEA6 move.w #$26, -(a7) */
    CALL(Kk_000CC4, 0x000CC4u, 0x00CEAEu);                           /* 0x00CEAA jsr $cc4.w */
    r->a[7] += 6u;                                                   /* 0x00CEAE addq.l #$6, a7 */
    goto L_00CE8C;                                                   /* 0x00CEB0 bra.b $ce8c */
L_00CEB2:
    wr16(m, r->a[2] + 0x5Eu, 0u);                                    /* 0x00CEB2 clr.w $5e(a2) */
    wr16(m, r->a[2] + 0xA6u, 0x14u);                                 /* 0x00CEB6 move.w #$14, $a6(a2) */
    CALL(Kk_007C74, 0x007C74u, 0x00CEC0u);                           /* 0x00CEBC jsr $7c74.w */
    r->a[0] = rd32(m, r->a[2] + 0x78u);                              /* 0x00CEC0 movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                 /* 0x00CEC4 jmp (a0) */
    return 0;
}
