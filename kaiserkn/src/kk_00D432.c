/* ROM 0x00D432: fighter state handler (A2 = fighter, A4 = its animation script): as 0x00D38C with the crouched animations.
 * It yields in 0x0066DE every frame and ends by loading a new action through 0x00CD80 or by going back to the control routine A2+0x78. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_00D432(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x00D472u) return 0;   /* rts to another caller of 0x0066DE */
    }
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00D472u: goto L_00D472;
    case 0x00D46Cu: r->pc = r->a[0]; return 0;                       /* 0x00D46C jmp (a0): the handler in $78(a2) */
    case 0x00D4A2u: r->pc = r->a[0]; return 0;                       /* 0x00D4A2 jmp (a0): the same, after an AI command */
    default: break;
    }
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0x7Fu);              /* 0x00D432 bclr.b #$7, $3(a2) */
    wr32(m, r->a[2] + 8u, 0u);                                       /* 0x00D438 clr.l $8(a2) */
    wr32(m, r->a[2] + 0x34u, 0u);                                    /* 0x00D43C clr.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                    /* 0x00D440 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                    /* 0x00D444 clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                    /* 0x00D448 clr.l $40(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                    /* 0x00D44C clr.w $62(a2) */
    wr16(m, r->a[2] + 0x9Eu, 0u);                                    /* 0x00D450 clr.w $9e(a2) */
    wr16(m, r->a[2] + 0xB6u, 0u);                                    /* 0x00D454 clr.w $b6(a2) */
L_00D458:
    if (rd16(m, r->a[2] + 0x5Eu) == 0u) goto L_00D46E;               /* 0x00D458 tst.w $5e(a2) ; 0x00D45C beq.b $d46e */
L_00D45E:
    wr16(m, r->a[2] + 0x5Eu, 0u);                                    /* 0x00D45E clr.w $5e(a2) */
    wr16(m, r->a[2] + 0xA6u, 0x14u);                                 /* 0x00D462 move.w #$14, $a6(a2) */
    r->a[0] = rd32(m, r->a[2] + 0x78u);                              /* 0x00D468 movea.l $78(a2), a0 */
    r->pc = 0x00D46Cu;                                               /* exit before the jmp */
    return 0;
L_00D46E:
    CALL(Kk_0066DE, 0x0066DEu, 0x00D472u);                           /* 0x00D46E jsr $66de.w */
L_00D472:
    if (rd8(m, r->a[4] + 6u) == 0u) goto L_00D4A4;                   /* 0x00D472 tst.b $6(a4) ; 0x00D476 beq.b $d4a4 */
    if ((rd8(m, r->a[2] + 2u) & 0x80u) == 0u) goto L_00D488;         /* 0x00D478 btst.b #$7, $2(a2) ; 0x00D47E beq.b $d488 */
    CALL(Kk_02AE04, 0x02AE04u, 0x00D486u);                           /* 0x00D480 jsr $2ae04.l */
    if ((uint16_t)r->d[0] != 0u) goto L_00D45E;                      /* 0x00D486 bne.b $d45e */
L_00D488:
    CALL(Kk_006A32, 0x006A32u, 0x00D48Cu);                           /* 0x00D488 jsr $6a32.w */
    if ((rd8(m, r->a[2] + 1u) & 0x20u) == 0u) goto L_00D4A4;         /* 0x00D48C btst.b #$5, $1(a2) ; 0x00D492 beq.b $d4a4 */
    wr8(m, r->a[2] + 1u, rd8(m, r->a[2] + 1u) & 0xDFu);              /* 0x00D494 bclr.b #$5, $1(a2) */
    wr16(m, r->a[2] + 0xA6u, 0u);                                    /* 0x00D49A clr.w $a6(a2) */
    r->a[0] = rd32(m, r->a[2] + 0x78u);                              /* 0x00D49E movea.l $78(a2), a0 */
    r->pc = 0x00D4A2u;                                               /* exit before the jmp */
    return 0;
L_00D4A4:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x1Au));           /* 0x00D4A4 move.w $1a(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x00D4A8 subq.w #$1, d0 */
    if ((rd8(m, r->a[2] + 0x67u) & 2u) == 0u) goto L_00D4B4;         /* 0x00D4AA btst.b #$1, $67(a2) ; 0x00D4B0 beq.b $d4b4 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 4u));           /* 0x00D4B2 subq.w #$4, d0 */
L_00D4B4:
    r->a[4] = rd32(m, r->a[2] + 0x28u);                              /* 0x00D4B4 movea.l $28(a2), a4 */
    r->a[4] = rd32(m, r->a[4] + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u); /* 0x00D4B8 movea.l (a4, d0.w * 4), a4 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x62u));           /* 0x00D4BC move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));           /* 0x00D4C0 andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_00D458;                      /* 0x00D4C4 bne.b $d458 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 4u));              /* 0x00D4C6 move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                        /* 0x00D4CA move.l d0, -(a7) */
    push_word(m, r, 0x26u);                                          /* 0x00D4CC move.w #$26, -(a7) */
    CALL(Kk_000CC4, 0x000CC4u, 0x00D4D4u);                           /* 0x00D4D0 jsr $cc4.w */
    r->a[7] += 6u;                                                   /* 0x00D4D4 addq.l #$6, a7 */
    goto L_00D458;                                                   /* 0x00D4D6 bra.b $d458 */
}
