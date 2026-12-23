/* ROM 0x00FA4E: projectile special: action 0x4B-0x4D with strength D6; the script flag starts the projectile object (task 0x19) at A2+0x2C. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_00FA4E(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x00FA58u && r->pc != 0x00FA62u && r->pc != 0x00FA6Au && r->pc != 0x00FB1Cu) return 0;   /* rts to another caller of 0x0066DE */
    }
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00FA58u: goto L_00FA58;          /* other strengths */
    case 0x00FA62u: goto L_00FA62;          /* other strengths */
    case 0x00FA6Au: goto L_00FA6A;          /* other strengths */
    case 0x00FB1Cu: goto L_00FB1C;
    default: break;
    }
    r->d[6] = 2u;                                                    /* 0x00FA4E moveq #$2, d6 */
    wr16(m, r->a[2] + 0x5Au, 0x4Bu);                                 /* 0x00FA50 move.w #$4b, $5a(a2) */
    goto L_00FA6A;                                                   /* 0x00FA56 bra.b $fa6a */
L_00FA58:
    r->d[6] = 3u;                                                    /* 0x00FA58 moveq #$3, d6 */
    wr16(m, r->a[2] + 0x5Au, 0x4Cu);                                 /* 0x00FA5A move.w #$4c, $5a(a2) */
    goto L_00FA6A;                                                   /* 0x00FA60 bra.b $fa6a */
L_00FA62:
    r->d[6] = 4u;                                                    /* 0x00FA62 moveq #$4, d6 */
    wr16(m, r->a[2] + 0x5Au, 0x4Du);                                 /* 0x00FA64 move.w #$4d, $5a(a2) */
L_00FA6A:
    CALL(Kk_0066D0, 0x0066D0u, 0x00FA6Eu);                           /* 0x00FA6A jsr $66d0.w */
    wr32(m, r->a[2] + 0x34u, 0u);                                    /* 0x00FA6E clr.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                    /* 0x00FA72 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                    /* 0x00FA76 clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                    /* 0x00FA7A clr.l $40(a2) */
    wr16(m, r->a[2] + 0x5Cu, 1u);                                    /* 0x00FA7E move.w #$1, $5c(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                    /* 0x00FA84 clr.w $62(a2) */
    wr16(m, r->a[2] + 0x9Au, 0u);                                    /* 0x00FA88 clr.w $9a(a2) */
    wr16(m, r->a[2] + 0x10u, 0xBu);                                  /* 0x00FA8C move.w #$b, $10(a2) */
    CALL(Kk_0076F0, 0x0076F0u, 0x00FA96u);                           /* 0x00FA92 jsr $76f0.w */
L_00FA96:
    if (rd16(m, r->a[2] + 0x5Eu) != 0u) { r->pc = 0x00FB24u; return 0; } /* 0x00FA96 tst.w $5e(a2) ; 0x00FA9A bne.w $fb24 */
    if ((rd8(m, r->a[2] + 2u) & 8u) != 0u) goto L_00FAFA;            /* 0x00FA9E btst.b #$3, $2(a2) ; 0x00FAA4 bne.b $fafa */
    if (rd8(m, r->a[4] + 6u) == 0u) goto L_00FAFA;                   /* 0x00FAA6 tst.b $6(a4) ; 0x00FAAA beq.b $fafa */
    r->a[0] = rd32(m, r->a[2] + 0x2Cu);                              /* 0x00FAAC movea.l $2c(a2), a0 */
    wr32(m, r->a[0] + 0x2Cu, r->a[2]);                               /* 0x00FAB0 move.l a2, $2c(a0) */
    wr8(m, r->a[0] + 1u, 0x80u);                                     /* 0x00FAB4 move.b #$80, $1(a0) */
    if (rd16(m, r->a[2] + 0x14u) == 6u) goto L_00FAC8;               /* 0x00FABA cmpi.w #$6, $14(a2) ; 0x00FAC0 beq.b $fac8 */
    wr8(m, r->a[0] + 1u, rd8(m, r->a[0] + 1u) | 0x40u);              /* 0x00FAC2 bset.b #$6, $1(a0) */
L_00FAC8:
    wr16(m, r->a[0] + 4u, rd16(m, r->a[2] + 4u));                    /* 0x00FAC8 move.w $4(a2), $4(a0) */
    wr16(m, r->a[0] + 0xCu, rd16(m, r->a[2] + 0xCu));                /* 0x00FACE move.w $c(a2), $c(a0) */
    wr16(m, r->a[0] + 0x12u, rd16(m, r->a[2] + 0x12u));              /* 0x00FAD4 move.w $12(a2), $12(a0) */
    wr16(m, r->a[0] + 0x56u, (uint16_t)r->d[6]);                     /* 0x00FADA move.w d6, $56(a0) */
    wr16(m, r->a[0] + 0x14u, 0x19u);                                 /* 0x00FADE move.w #$19, $14(a0) */
    wr16(m, r->a[0] + 0x1Au, 0u);                                    /* 0x00FAE4 clr.w $1a(a0) */
    push_long(m, r, r->a[0]);                                        /* 0x00FAE8 move.l a0, -(a7) */
    push_word(m, r, 0x19u);                                          /* 0x00FAEA move.w #$19, -(a7) */
    CALL(Kk_000C3E, 0x000C3Eu, 0x00FAF2u);                           /* 0x00FAEE jsr $c3e.w */
    r->a[7] += 6u;                                                   /* 0x00FAF2 addq.l #$6, a7 */
    wr8(m, r->a[2] + 2u, rd8(m, r->a[2] + 2u) | 0x08u);              /* 0x00FAF4 bset.b #$3, $2(a2) */
L_00FAFA:
    if (rd16(m, r->a[2] + 0x62u) != 0x15u) goto L_00FB14;            /* 0x00FAFA cmpi.w #$15, $62(a2) ; 0x00FB00 bne.b $fb14 */
    push_long(m, r, r->d[0]);                                        /* 0x00FB02 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x80u);                              /* 0x00FB06 move.w #$80, d0 */
    CALL(Kk_007C16, 0x007C16u, 0x00FB10u);                           /* 0x00FB0A jsr $7c16.l */
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x00FB10 movem.l (a7)+, d0 */
    r->a[7] += 4u;
L_00FB14:
    push_long(m, r, r->d[6]);                                        /* 0x00FB14 movem.l d6, -(a7) */
    CALL(Kk_0066DE, 0x0066DEu, 0x00FB1Cu);                           /* 0x00FB18 jsr $66de.w */
L_00FB1C:
    r->d[6] = rd32(m, r->a[7]);                                      /* 0x00FB1C movem.l (a7)+, d6 */
    r->a[7] += 4u;
    goto L_00FA96;                                                   /* 0x00FB20 bra.w $fa96 */
}
