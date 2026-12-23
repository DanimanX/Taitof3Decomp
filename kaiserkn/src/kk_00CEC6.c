/* ROM 0x00CEC6: fighter state handler (A2 = fighter, A4 = its animation script): jump back up from the ground (vy 7, gravity -0.375), dust (effect 0x26) at three places on landing, then action 0x1B.
 * ROM 0x00CF00: Ghidra's separate entry for the bit number of the btst at 0x00CEFE.
 * It yields in 0x0066DE every frame and ends by loading a new action through 0x00CD80 or by going back to the control routine A2+0x78. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_00CEC6(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x00CF24u) return 0;   /* rts to another caller of 0x0066DE */
    }
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00CF24u: goto L_00CF24;
    default: break;
    }
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0x7Fu);              /* 0x00CEC6 bclr.b #$7, $3(a2) */
    CALL(Kk_007C74, 0x007C74u, 0x00CED0u);                           /* 0x00CECC jsr $7c74.w */
    wr32(m, r->a[2] + 8u, 0x10000u);                                 /* 0x00CED0 move.l #$10000, $8(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                    /* 0x00CED8 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0x70000u);                              /* 0x00CEDC move.l #$70000, $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0xFFFFA000u);                           /* 0x00CEE4 move.l #$ffffa000, $40(a2) */
    wr32(m, r->a[2] + 0x7Cu, 0u);                                    /* 0x00CEEC clr.l $7c(a2) */
    wr32(m, r->a[2] + 0x80u, 0u);                                    /* 0x00CEF0 clr.l $80(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                    /* 0x00CEF4 clr.w $62(a2) */
    wr16(m, r->a[2] + 0x1Eu, rd16(m, r->a[2] + 0x20u));              /* 0x00CEF8 move.w $20(a2), $1e(a2) */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_00CF12;          /* 0x00CEFE btst.b #$0, $c(a2) ; 0x00CF04 beq.b $cf12 */
    wr32(m, r->a[2] + 0x34u, 0x18000u);                              /* 0x00CF06 move.l #$18000, $34(a2) */
    goto L_00CF1A;                                                   /* 0x00CF0E bra.w $cf1a */
L_00CF12:
    wr32(m, r->a[2] + 0x34u, 0xFFFE8000u);                           /* 0x00CF12 move.l #$fffe8000, $34(a2) */
L_00CF1A:
    if ((int32_t)rd32(m, r->a[2] + 8u) <= 0) goto L_00CF26;          /* 0x00CF1A tst.l $8(a2) ; 0x00CF1E ble.b $cf26 */
    CALL(Kk_0066DE, 0x0066DEu, 0x00CF24u);                           /* 0x00CF20 jsr $66de.w */
L_00CF24:
    goto L_00CF1A;                                                   /* 0x00CF24 bra.b $cf1a */
L_00CF26:
    CALL(Kk_00E690, 0x00E690u, 0x00CF2Au);                           /* 0x00CF26 jsr $e690(pc) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 4u));              /* 0x00CF2A move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                        /* 0x00CF2E move.l d0, -(a7) */
    push_word(m, r, 0x26u);                                          /* 0x00CF30 move.w #$26, -(a7) */
    CALL(Kk_000CC4, 0x000CC4u, 0x00CF38u);                           /* 0x00CF34 jsr $cc4.w */
    r->a[7] += 6u;                                                   /* 0x00CF38 addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x20u));        /* 0x00CF3A addi.w #$20, d0 */
    push_long(m, r, r->d[0]);                                        /* 0x00CF3E move.l d0, -(a7) */
    push_word(m, r, 0x26u);                                          /* 0x00CF40 move.w #$26, -(a7) */
    CALL(Kk_000CC4, 0x000CC4u, 0x00CF48u);                           /* 0x00CF44 jsr $cc4.w */
    r->a[7] += 6u;                                                   /* 0x00CF48 addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x40u));        /* 0x00CF4A subi.w #$40, d0 */
    push_long(m, r, r->d[0]);                                        /* 0x00CF4E move.l d0, -(a7) */
    push_word(m, r, 0x26u);                                          /* 0x00CF50 move.w #$26, -(a7) */
    CALL(Kk_000CC4, 0x000CC4u, 0x00CF58u);                           /* 0x00CF54 jsr $cc4.w */
    r->a[7] += 6u;                                                   /* 0x00CF58 addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], 0x1Bu);                              /* 0x00CF5A move.w #$1b, d0 */
    r->pc = 0x00CD80u; return 0;                                     /* 0x00CF5E bra.w $cd80 */
}
