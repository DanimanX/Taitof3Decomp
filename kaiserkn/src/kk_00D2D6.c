/* ROM 0x00E696: also translated in this file (lines with its addresses) */
/* ROM 0x00D2D6: fighter state handler (A2 = fighter, A4 = its animation script): first bounce on the ground: shake, voice, dust at three places, then a small hop unless bit 7 of A2+3 is set.
 * It yields in 0x0066DE every frame and ends by loading a new action through 0x00CD80 or by going back to the control routine A2+0x78. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x00E696: voice (table 0x00E73C) while there is energy left */
static int sub_00E696(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)rd16(m, r->a[2] + 0x60u) < 0) goto L_00E6C2;        /* 0x00E696 tst.w $60(a2) ; 0x00E69A bmi.b $e6c2 */
    r->a[0] = 0x00E73Cu;                                             /* 0x00E69C lea.l $e73c(pc), a0 */
    r->pc = 0x00E6A0u; return Kk_00E6A0(m, r);
L_00E6C2:
    r->pc = rd32(m, r->a[7]);                                        /* 0x00E6C2 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_00D2D6(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x00D366u) return 0;   /* rts to another caller of 0x0066DE */
    }
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00D366u: goto L_00D366;
    default: break;
    }
    if (rd8(m, r->a[5] + 0x139Au) == 0u) goto L_00D2E2;              /* 0x00D2D6 tst.b $139a(a5) ; 0x00D2DA beq.b $d2e2 */
    wr16(m, r->a[5] + 0x6166u, 4u);                                  /* 0x00D2DC move.w #$4, $6166(a5) */
L_00D2E2:
    CALL(Kk_00E690, 0x00E690u, 0x00D2E6u);                           /* 0x00D2E2 jsr $e690(pc) */
    CALL(sub_00E696, 0x00E696u, 0x00D2EAu);                           /* 0x00D2E6 jsr $e696(pc) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 4u));              /* 0x00D2EA move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                        /* 0x00D2EE move.l d0, -(a7) */
    push_word(m, r, 0x26u);                                          /* 0x00D2F0 move.w #$26, -(a7) */
    CALL(Kk_000CC4, 0x000CC4u, 0x00D2F8u);                           /* 0x00D2F4 jsr $cc4.w */
    r->a[7] += 6u;                                                   /* 0x00D2F8 addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x20u));        /* 0x00D2FA addi.w #$20, d0 */
    push_long(m, r, r->d[0]);                                        /* 0x00D2FE move.l d0, -(a7) */
    push_word(m, r, 0x26u);                                          /* 0x00D300 move.w #$26, -(a7) */
    CALL(Kk_000CC4, 0x000CC4u, 0x00D308u);                           /* 0x00D304 jsr $cc4.w */
    r->a[7] += 6u;                                                   /* 0x00D308 addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x40u));        /* 0x00D30A subi.w #$40, d0 */
    push_long(m, r, r->d[0]);                                        /* 0x00D30E move.l d0, -(a7) */
    push_word(m, r, 0x26u);                                          /* 0x00D310 move.w #$26, -(a7) */
    CALL(Kk_000CC4, 0x000CC4u, 0x00D318u);                           /* 0x00D314 jsr $cc4.w */
    r->a[7] += 6u;                                                   /* 0x00D318 addq.l #$6, a7 */
    if ((rd8(m, r->a[2] + 3u) & 0x80u) != 0u) goto L_00D368;         /* 0x00D31A btst.b #$7, $3(a2) ; 0x00D320 bne.b $d368 */
    wr32(m, r->a[2] + 8u, 0x10000u);                                 /* 0x00D322 move.l #$10000, $8(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0x30000u);                              /* 0x00D32A move.l #$30000, $3c(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                    /* 0x00D332 clr.w $62(a2) */
    wr16(m, r->a[2] + 0x1Eu, rd16(m, r->a[2] + 0x22u));              /* 0x00D336 move.w $22(a2), $1e(a2) */
    wr16(m, r->a[2] + 0xA8u, 0u);                                    /* 0x00D33C clr.w $a8(a2) */
    if ((rd8(m, r->a[2] + 0x84u) & 1u) == 0u) goto L_00D352;         /* 0x00D340 btst.b #$0, $84(a2) ; 0x00D346 beq.b $d352 */
    wr32(m, r->a[2] + 0x34u, 0x20000u);                              /* 0x00D348 move.l #$20000, $34(a2) */
    goto L_00D362;                                                   /* 0x00D350 bra.b $d362 */
L_00D352:
    wr32(m, r->a[2] + 0x34u, 0xFFFE0000u);                           /* 0x00D352 move.l #$fffe0000, $34(a2) */
    goto L_00D362;                                                   /* 0x00D35A bra.b $d362 */
L_00D35C:
    if ((int32_t)rd32(m, r->a[2] + 8u) <= 0) goto L_00D368;          /* 0x00D35C tst.l $8(a2) ; 0x00D360 ble.b $d368 */
L_00D362:
    CALL(Kk_0066DE, 0x0066DEu, 0x00D366u);                           /* 0x00D362 jsr $66de.w */
L_00D366:
    goto L_00D35C;                                                   /* 0x00D366 bra.b $d35c */
L_00D368:
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0x7Fu);              /* 0x00D368 bclr.b #$7, $3(a2) */
    if (rd16(m, r->a[2] + 0x56u) != 9u) goto L_00D37C;               /* 0x00D36E cmpi.w #$9, $56(a2) ; 0x00D374 bne.b $d37c */
    if (rd8(m, r->a[5] + 0x3C26u) != 0u) goto L_00D384;              /* 0x00D376 tst.b $3c26(a5) ; 0x00D37A bne.b $d384 */
L_00D37C:
    r->d[0] = set_word(r->d[0], 0x1Bu);                              /* 0x00D37C move.w #$1b, d0 */
    r->pc = 0x00CD80u; return 0;                                     /* 0x00D380 bra.w $cd80 */
L_00D384:
    r->d[0] = set_word(r->d[0], 0x3Du);                              /* 0x00D384 move.w #$3d, d0 */
    r->pc = 0x00CD80u; return 0;                                     /* 0x00D388 bra.w $cd80 */
}
