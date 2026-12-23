/* ROM 0x00E2EE: fighter state handler (A2 = fighter, A4 = its animation script): second half of 0x00E2C8 (flags = own x - opponent x): jump next to an opponent farther than 0x70 pixels, then play the script.
 * It yields in 0x0066DE every frame and ends by loading a new action through 0x00CD80 or by going back to the control routine A2+0x78. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_00E2EE(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x00E31Eu) return 0;   /* rts to another caller of 0x0066DE */
    }
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00E31Eu: goto L_00E31E;
    default: break;
    }
    if ((int16_t)(((r->sr & 8u) ? 0x8000u : 0u)) >= 0) goto L_00E2F2; /* 0x00E2EE bpl.b $e2f2 */
    r->d[0] = set_word(r->d[0], (uint16_t)-(int32_t)r->d[0]);        /* 0x00E2F0 neg.w d0 */
L_00E2F2:
    if ((int16_t)r->d[0] <= 0x70) goto L_00E314;                     /* 0x00E2F2 cmpi.w #$70, d0 ; 0x00E2F6 ble.b $e314 */
    wr16(m, r->a[2] + 4u, rd16(m, rd32(m, r->a[2] + 0x6Cu) + 4u));   /* 0x00E2F8 move.w ([$6c, a2], $4), $4(a2) */
    r->d[0] = set_word(r->d[0], 0x50u);                              /* 0x00E302 move.w #$50, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) != 0u) goto L_00E310;          /* 0x00E306 btst.b #$0, $c(a2) ; 0x00E30C bne.b $e310 */
    r->d[0] = set_word(r->d[0], (uint16_t)-(int32_t)r->d[0]);        /* 0x00E30E neg.w d0 */
L_00E310:
    wr16(m, r->a[2] + 4u, rd16(m, r->a[2] + 4u) + (uint16_t)r->d[0]); /* 0x00E310 add.w d0, $4(a2) */
L_00E314:
    if (rd16(m, r->a[2] + 0x5Eu) != 0u) goto L_00E320;               /* 0x00E314 tst.w $5e(a2) ; 0x00E318 bne.b $e320 */
    CALL(Kk_0066DE, 0x0066DEu, 0x00E31Eu);                           /* 0x00E31A jsr $66de.w */
L_00E31E:
    goto L_00E314;                                                   /* 0x00E31E bra.b $e314 */
L_00E320:
    wr16(m, r->a[2] + 0x5Eu, 0u);                                    /* 0x00E320 clr.w $5e(a2) */
    wr16(m, r->a[2] + 0xA6u, 0x14u);                                 /* 0x00E324 move.w #$14, $a6(a2) */
    r->a[0] = rd32(m, r->a[2] + 0x78u);                              /* 0x00E32A movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                 /* 0x00E32E jmp (a0) */
    return 0;
}
