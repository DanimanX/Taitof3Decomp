/* ROM 0x00D332: fighter state handler (A2 = fighter, A4 = its animation script): second part of the bounce: hop until the ground, then action 0x1B (0x3D for character 9 in its ending).
 * It yields in 0x0066DE every frame and ends by loading a new action through 0x00CD80 or by going back to the control routine A2+0x78. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x00CD80: load the script of action D0 and go to its handler (offset table 0x00CD98) */
static int next_action(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x5Eu, 0u);
    r->d[0] = set_word(r->d[0], r->d[0] - 1u);
    r->a[4] = rd32(m, rd32(m, r->a[2] + 0x28u) + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u);
    r->d[0] = set_word(r->d[0], rd16(m, 0x00CD98u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u));
    r->pc = 0x00CD98u + (uint32_t)(int32_t)(int16_t)r->d[0];
    if (r->pc == 0x00D558u) return Kk_00D558(m, r);
    return Kk_00D4D8(m, r);                                          /* D0 is only 0x1B (table: 0x00D558) or 0x3D (0x00D4D8) here */
}

int Kk_00D332(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x00D366u && r->pc != 0x00D368u) return 0;   /* rts to another caller of 0x0066DE */
    }
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00D366u: goto L_00D366;
    case 0x00D368u: goto L_00D368;          /* on the ground */
    default: break;
    }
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
    return next_action(m, r);                                     /* 0x00D380 bra.w $cd80 */
L_00D384:
    r->d[0] = set_word(r->d[0], 0x3Du);                              /* 0x00D384 move.w #$3d, d0 */
    return next_action(m, r);                                     /* 0x00D388 bra.w $cd80 */
}
