/* ROM 0x02EB04: select the fighter AI's attack or approach, up to the scheduler handoff. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02EB04(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02EB5Cu: goto L_02EB5C;   /* entry: handler in the weight table 0x02E8E8 */
    case 0x02EB1Cu: goto L_02EB1C;
    case 0x02EB44u: goto L_02EB44;
    case 0x02EB58u: goto L_02EB58;
    case 0x02EB7Cu: goto L_02EB7C;
    case 0x02EB88u: goto L_02EB88;
    case 0x02EB8Eu: goto L_02EB8E;
    case 0x02EBAAu: goto L_02EBAA;
    case 0x02EBF8u: goto L_02EBF8;
    case 0x02EC06u: goto L_02EC06;
    case 0x02EC12u: goto L_02EC12;
    case 0x02EC2Eu: goto L_02EC2E;
    default: break;
    }
    if (rd16(m, r->a[3] + 0x1Au) != 0u) goto L_02EB5C;               /* 0x02EB04 tst.w $1a(a3) ; 0x02EB08 bne.b $2eb5c */
    if ((uint16_t)r->d[2] >= 0x98u) goto L_02EB1C;                   /* 0x02EB0A cmpi.w #$98, d2 ; 0x02EB0E bcc.b $2eb1c */
    r->d[0] = 0x1000096u;                                            /* 0x02EB10 move.l #$1000096, d0 */
    CALL(Kk_02AC20, 0x02AC20u, 0x02EB1Cu);                           /* 0x02EB16 jsr $2ac20.l */
L_02EB1C:
    wr8(m, r->a[2] + 0x67u, 0xFBu);                                  /* 0x02EB1C move.b #$fb, $67(a2) */
    r->d[0] = 0x22u;                                                 /* 0x02EB22 moveq #$22, d0 */
    if ((uint16_t)r->d[2] > 0xC8u) goto L_02EB2C;                    /* 0x02EB24 cmpi.w #$c8, d2 ; 0x02EB28 bhi.b $2eb2c */
    r->d[0] = 0x13u;                                                 /* 0x02EB2A moveq #$13, d0 */
L_02EB2C:
    r->d[0] |= 0x50000u;                                             /* 0x02EB2C ori.l #$50000, d0 */
    r->d[1] = 0x900030u;                                             /* 0x02EB32 move.l #$900030, d1 */
    r->d[4] = 0x740048u;                                             /* 0x02EB38 move.l #$740048, d4 */
    CALL(Kk_02AAB8, 0x02AAB8u, 0x02EB44u);                           /* 0x02EB3E jsr $2aab8.l */
L_02EB44:
    if (r->d[0] == 0u) { r->pc = 0x02E88Cu; return 0; }              /* 0x02EB44 beq.w $2e88c */
    if ((int32_t)r->d[6] < 0) { r->pc = 0x02E88Cu; return 0; }       /* 0x02EB48 tst.l d6 ; 0x02EB4A bmi.w $2e88c */
    r->d[0] = set_word(r->d[0], 0x1Du);                              /* 0x02EB4E move.w #$1d, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02EB58u);                           /* 0x02EB52 jsr $2a96a.l */
L_02EB58:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02EB58 bra.w $2e88c */
L_02EB5C:
    if ((uint16_t)r->d[2] > 0xC0u) goto L_02EB80;                    /* 0x02EB5C cmpi.w #$c0, d2 ; 0x02EB60 bhi.b $2eb80 */
    r->d[0] = 0x22u;                                                 /* 0x02EB62 moveq #$22, d0 */
    r->d[0] |= 0x60000u;                                             /* 0x02EB64 ori.l #$60000, d0 */
    r->d[1] = 0x900030u;                                             /* 0x02EB6A move.l #$900030, d1 */
    r->d[4] = 0x740048u;                                             /* 0x02EB70 move.l #$740048, d4 */
    CALL(Kk_02AAB8, 0x02AAB8u, 0x02EB7Cu);                           /* 0x02EB76 jsr $2aab8.l */
L_02EB7C:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02EB7C bra.w $2e88c */
L_02EB80:
    r->d[0] = 5u;                                                    /* 0x02EB80 moveq #$5, d0 */
    CALL(Kk_02AA22, 0x02AA22u, 0x02EB88u);                           /* 0x02EB82 jsr $2aa22.l */
L_02EB88:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02EB8Eu);                           /* 0x02EB88 jsr $2a8a2.l */
L_02EB8E:
    if ((int32_t)r->d[7] >= 0) { r->pc = 0x02E88Cu; return 0; }      /* 0x02EB8E tst.l d7 ; 0x02EB90 bpl.w $2e88c */
    if ((uint16_t)r->d[2] > 0x40u) goto L_02EBAE;                    /* 0x02EB94 cmpi.w #$40, d2 ; 0x02EB98 bhi.b $2ebae */
    if ((int16_t)r->d[3] >= 0x38) goto L_02EBAE;                     /* 0x02EB9A cmpi.w #$38, d3 ; 0x02EB9E bge.b $2ebae */
    r->d[0] = set_word(r->d[0], 0x13u);                              /* 0x02EBA0 move.w #$13, d0 */
    CALL(Kk_02A9E0, 0x02A9E0u, 0x02EBAAu);                           /* 0x02EBA4 jsr $2a9e0.l */
L_02EBAA:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02EBAA bra.w $2e88c */
L_02EBAE:
    if ((int32_t)rd32(m, r->a[2] + 0x3Cu) >= 0) goto L_02EB88;       /* 0x02EBAE tst.l $3c(a2) ; 0x02EBB2 bpl.b $2eb88 */
    CALL(Kk_001FFA, 0x001FFAu, 0x02EBB8u);                           /* 0x02EBB4 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));           /* 0x02EBB8 andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_02EB88;                      /* 0x02EBBC bne.b $2eb88 */
    CALL(Kk_02ACB4, 0x02ACB4u, 0x02EBC4u);                           /* 0x02EBBE jsr $2acb4.l */
    if ((int16_t)r->d[0] > 0x20) goto L_02EBCE;                      /* 0x02EBC4 cmpi.w #$20, d0 ; 0x02EBC8 bgt.b $2ebce */
    r->d[0] = 0u;                                                    /* 0x02EBCA moveq #$0, d0 */
    goto L_02EBDC;                                                   /* 0x02EBCC bra.b $2ebdc */
L_02EBCE:
    if ((uint16_t)r->d[2] <= 0xB0u) goto L_02EBFC;                   /* 0x02EBCE cmpi.w #$b0, d2 ; 0x02EBD2 bls.b $2ebfc */
    CALL(Kk_001FFA, 0x001FFAu, 0x02EBD8u);                           /* 0x02EBD4 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));           /* 0x02EBD8 andi.w #$1, d0 */
L_02EBDC:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x34u));        /* 0x02EBDC addi.w #$34, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02EBE0 swap d0 */
    r->d[0] = set_word(r->d[0], 0x13u);                              /* 0x02EBE2 move.w #$13, d0 */
    r->d[1] = 0x900030u;                                             /* 0x02EBE6 move.l #$900030, d1 */
    r->d[4] = 0x740048u;                                             /* 0x02EBEC move.l #$740048, d4 */
    CALL(Kk_02AAB8, 0x02AAB8u, 0x02EBF8u);                           /* 0x02EBF2 jsr $2aab8.l */
L_02EBF8:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02EBF8 bra.w $2e88c */
L_02EBFC:
    r->d[0] = set_word(r->d[0], 0x34u);                              /* 0x02EBFC move.w #$34, d0 */
    CALL(Kk_02AA22, 0x02AA22u, 0x02EC06u);                           /* 0x02EC00 jsr $2aa22.l */
L_02EC06:
    if ((int32_t)r->d[7] >= 0) { r->pc = 0x02E88Cu; return 0; }      /* 0x02EC06 tst.l d7 ; 0x02EC08 bpl.w $2e88c */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02EC12u);                           /* 0x02EC0C jsr $2a8a2.l */
L_02EC12:
    if ((int32_t)rd32(m, r->a[2] + 0x3Cu) >= 0) goto L_02EC06;       /* 0x02EC12 tst.l $3c(a2) ; 0x02EC16 bpl.b $2ec06 */
    if ((int16_t)rd16(m, r->a[2] + 8u) > 0x72) goto L_02EC06;        /* 0x02EC18 cmpi.w #$72, $8(a2) ; 0x02EC1E bgt.b $2ec06 */
    CALL(Kk_001FFA, 0x001FFAu, 0x02EC24u);                           /* 0x02EC20 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));           /* 0x02EC24 andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_02EC06;                      /* 0x02EC28 bne.b $2ec06 */
    CALL(Kk_02ECB8, 0x02ECB8u, 0x02EC2Eu);                           /* 0x02EC2A jsr $2ecb8(pc) */
L_02EC2E:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02EC2E bra.w $2e88c */
}
