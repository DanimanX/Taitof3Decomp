/* ROM 0x00CE36: fighter state handler (A2 = fighter, A4 = its animation script): crouched hit: voice, sometimes a spark (effect 0x3F) on the hardest one, then slide back with dust every 8 frames until the script ends.
 * It yields in 0x0066DE every frame and ends by loading a new action through 0x00CD80 or by going back to the control routine A2+0x78. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x00E672: voice from the table at 0x00E6DC */
static int sub_00E672(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00E6DCu;                                             /* 0x00E672 lea.l $e6dc(pc), a0 */
    r->pc = 0x00E6A0u; return Kk_00E6A0(m, r);                       /* 0x00E676 bra.b $e6a0 */
}

int Kk_00CE36(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x00CE58u && r->pc != 0x00CE96u) return 0;   /* rts to another caller of 0x0066DE */
    }
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00CE58u: goto L_00CE58;          /* from 0x00CE12 */
    case 0x00CE96u: goto L_00CE96;
    default: break;
    }
    CALL(sub_00E672, 0x00E672u, 0x00CE3Au);                           /* 0x00CE36 jsr $e672(pc) */
    if (rd16(m, r->a[2] + 0x1Au) != 4u) goto L_00CE58;               /* 0x00CE3A cmpi.w #$4, $1a(a2) ; 0x00CE40 bne.b $ce58 */
    CALL(Kk_001FFA, 0x001FFAu, 0x00CE46u);                           /* 0x00CE42 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));           /* 0x00CE46 andi.w #$1, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_00CE58;                      /* 0x00CE4A beq.b $ce58 */
    push_long(m, r, r->a[2]);                                        /* 0x00CE4C move.l a2, -(a7) */
    push_word(m, r, 0x3Fu);                                          /* 0x00CE4E move.w #$3f, -(a7) */
    CALL(Kk_000CC4, 0x000CC4u, 0x00CE56u);                           /* 0x00CE52 jsr $cc4.w */
    r->a[7] += 6u;                                                   /* 0x00CE56 addq.l #$6, a7 */
L_00CE58:
    if ((int16_t)rd16(m, r->a[5] + 0x13A8u) > 0x28) goto L_00CE6E;   /* 0x00CE58 cmpi.w #$28, $13a8(a5) ; 0x00CE5E bgt.b $ce6e */
    if ((rd8(m, r->a[2] + 1u) & 0x10u) == 0u) goto L_00CE6E;         /* 0x00CE60 btst.b #$4, $1(a2) ; 0x00CE66 beq.b $ce6e */
    wr16(m, r->a[5] + 0x13A8u, 0x28u);                               /* 0x00CE68 move.w #$28, $13a8(a5) */
L_00CE6E:
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0x7Fu);              /* 0x00CE6E bclr.b #$7, $3(a2) */
    wr32(m, r->a[2] + 8u, 0u);                                       /* 0x00CE74 clr.l $8(a2) */
    wr32(m, r->a[2] + 0x34u, 0u);                                    /* 0x00CE78 clr.l $34(a2) */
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
