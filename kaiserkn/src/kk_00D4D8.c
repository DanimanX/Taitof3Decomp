/* ROM 0x00D4D8: fighter state handler (A2 = fighter, A4 = its animation script): lying K.O.: stop, shake the floor; character 6 beaten by an unhurt opponent starts effect 0x6A on its partner object. Then action 0x1B.
 * It yields in 0x0066DE every frame and ends by loading a new action through 0x00CD80 or by going back to the control routine A2+0x78. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_00D4D8(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x00D54Au) return 0;   /* rts to another caller of 0x0066DE */
    }
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00D51Eu: goto L_00D51E;
    case 0x00D54Au: goto L_00D54A;
    default: break;
    }
    wr8(m, r->a[5] + 0x139Au, 1u);                                   /* 0x00D4D8 move.b #$1, $139a(a5) */
    wr16(m, r->a[2] + 0x1Au, 0u);                                    /* 0x00D4DE clr.w $1a(a2) */
    wr16(m, r->a[5] + 0x6166u, 4u);                                  /* 0x00D4E2 move.w #$4, $6166(a5) */
    if (rd16(m, r->a[2] + 0x56u) != 6u) goto L_00D51E;               /* 0x00D4E8 cmpi.w #$6, $56(a2) ; 0x00D4EE bne.b $d51e */
    if (rd8(m, rd32(m, r->a[2] + 0x6Cu) + 0xE4u) == 0u) goto L_00D51E; /* 0x00D4F0 tst.b ([$6c, a2], $e4) ; 0x00D4F8 beq.b $d51e */
    if ((int16_t)rd16(m, rd32(m, r->a[2] + 0x6Cu) + 0x60u) < 0) goto L_00D51E; /* 0x00D4FA tst.w ([$6c, a2], $60) ; 0x00D502 bmi.b $d51e */
    r->a[3] = rd32(m, r->a[2] + 0x2Cu);                              /* 0x00D504 movea.l $2c(a2), a3 */
    wr32(m, r->a[3] + 0x2Cu, r->a[2]);                               /* 0x00D508 move.l a2, $2c(a3) */
    wr16(m, r->a[3] + 0x56u, 1u);                                    /* 0x00D50C move.w #$1, $56(a3) */
    push_long(m, r, r->a[3]);                                        /* 0x00D512 move.l a3, -(a7) */
    push_word(m, r, 0x6Au);                                          /* 0x00D514 move.w #$6a, -(a7) */
    CALL(Kk_000CC4, 0x000CC4u, 0x00D51Cu);                           /* 0x00D518 jsr $cc4.w */
    r->a[7] += 6u;                                                   /* 0x00D51C addq.l #$6, a7 */
L_00D51E:
    wr32(m, r->a[2] + 8u, 0u);                                       /* 0x00D51E clr.l $8(a2) */
    wr32(m, r->a[2] + 0x34u, 0u);                                    /* 0x00D522 clr.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                    /* 0x00D526 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                    /* 0x00D52A clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                    /* 0x00D52E clr.l $40(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                    /* 0x00D532 clr.w $62(a2) */
    wr16(m, r->a[2] + 0x1Eu, rd16(m, r->a[2] + 0x22u));              /* 0x00D536 move.w $22(a2), $1e(a2) */
    wr16(m, r->a[2] + 0xA8u, 0u);                                    /* 0x00D53C clr.w $a8(a2) */
L_00D540:
    if (rd16(m, r->a[2] + 0x5Eu) != 0u) goto L_00D54C;               /* 0x00D540 tst.w $5e(a2) ; 0x00D544 bne.b $d54c */
    CALL(Kk_0066DE, 0x0066DEu, 0x00D54Au);                           /* 0x00D546 jsr $66de.w */
L_00D54A:
    goto L_00D540;                                                   /* 0x00D54A bra.b $d540 */
L_00D54C:
    wr16(m, r->a[2] + 0x5Eu, 0u);                                    /* 0x00D54C clr.w $5e(a2) */
    r->d[0] = set_word(r->d[0], 0x1Bu);                              /* 0x00D550 move.w #$1b, d0 */
    r->pc = 0x00CD80u; return 0;                                     /* 0x00D554 bra.w $cd80 */
}
