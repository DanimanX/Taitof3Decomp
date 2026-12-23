/* ROM 0x02F844, 0x02F918, 0x02F948: CPU fighter at close range: more handlers of the table at 0x02F550. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02F844(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02F85Cu: goto L_02F85C;
    case 0x02F898u: goto L_02F898;
    case 0x02F8ACu: goto L_02F8AC;
    case 0x02F8C8u: goto L_02F8C8;
    case 0x02F8D6u: goto L_02F8D6;
    case 0x02F8EAu: goto L_02F8EA;
    case 0x02F914u: goto L_02F914;
    case 0x02F918u: goto L_02F918;          /* entered by a branch from another fragment */
    case 0x02F928u: goto L_02F928;
    case 0x02F944u: goto L_02F944;
    case 0x02F948u: goto L_02F948;          /* entered by a branch from another fragment */
    default: break;
    }
    CALL(Kk_001FFA, 0x001FFAu, 0x02F848u);                           /* 0x02F844 jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) goto L_02F8DA;                         /* 0x02F848 bmi.w $2f8da */
L_02F84C:
    CALL(Kk_02A770, 0x02A770u, 0x02F852u);                           /* 0x02F84C jsr $2a770.l */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02F852 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02F85Cu);                           /* 0x02F856 jsr $2a8a2.l */
L_02F85C:
    if ((int32_t)r->d[6] >= 0) { r->pc = 0x02E88Cu; return 0; }      /* 0x02F85C tst.l d6 ; 0x02F85E bpl.w $2e88c */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) goto L_02F948;               /* 0x02F862 cmpi.w #$6, $5c(a3) ; 0x02F868 beq.w $2f948 */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) { r->pc = 0x02FCE2u; return 0; } /* 0x02F86C cmpi.w #$b, $5c(a3) ; 0x02F872 beq.w $2fce2 */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) >= 0) goto L_02F84C;       /* 0x02F876 tst.l $3c(a3) ; 0x02F87A bpl.b $2f84c */
    if ((int16_t)r->d[3] > 0x5C) goto L_02F84C;                      /* 0x02F87C cmpi.w #$5c, d3 ; 0x02F880 bgt.b $2f84c */
    if ((uint16_t)r->d[2] > 0xA0u) goto L_02F84C;                    /* 0x02F882 cmpi.w #$a0, d2 ; 0x02F886 bhi.b $2f84c */
    if ((uint16_t)r->d[2] > 0x60u) goto L_02F89C;                    /* 0x02F888 cmpi.w #$60, d2 ; 0x02F88C bhi.b $2f89c */
    r->d[0] = set_word(r->d[0], 0x19u);                              /* 0x02F88E move.w #$19, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02F898u);                           /* 0x02F892 jsr $2a96a.l */
L_02F898:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02F898 bra.w $2e88c */
L_02F89C:
    CALL(Kk_02A770, 0x02A770u, 0x02F8A2u);                           /* 0x02F89C jsr $2a770.l */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02F8A2 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02F8ACu);                           /* 0x02F8A6 jsr $2a8a2.l */
L_02F8AC:
    if ((int32_t)r->d[6] >= 0) { r->pc = 0x02E88Cu; return 0; }      /* 0x02F8AC tst.l d6 ; 0x02F8AE bpl.w $2e88c */
    if ((int16_t)r->d[3] > 0x48) goto L_02F89C;                      /* 0x02F8B2 cmpi.w #$48, d3 ; 0x02F8B6 bgt.b $2f89c */
    if ((uint16_t)r->d[2] <= 0x80u) goto L_02F8CC;                   /* 0x02F8B8 cmpi.w #$80, d2 ; 0x02F8BC bls.b $2f8cc */
    r->d[0] = set_word(r->d[0], 0x18u);                              /* 0x02F8BE move.w #$18, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02F8C8u);                           /* 0x02F8C2 jsr $2a96a.l */
L_02F8C8:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02F8C8 bra.w $2e88c */
L_02F8CC:
    r->d[0] = set_word(r->d[0], 0x17u);                              /* 0x02F8CC move.w #$17, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02F8D6u);                           /* 0x02F8D0 jsr $2a96a.l */
L_02F8D6:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02F8D6 bra.w $2e88c */
L_02F8DA:
    CALL(Kk_02A770, 0x02A770u, 0x02F8E0u);                           /* 0x02F8DA jsr $2a770.l */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02F8E0 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02F8EAu);                           /* 0x02F8E4 jsr $2a8a2.l */
L_02F8EA:
    if ((int32_t)r->d[6] >= 0) { r->pc = 0x02E88Cu; return 0; }      /* 0x02F8EA tst.l d6 ; 0x02F8EC bpl.w $2e88c */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) goto L_02F948;               /* 0x02F8F0 cmpi.w #$6, $5c(a3) ; 0x02F8F6 beq.w $2f948 */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) { r->pc = 0x02FCE2u; return 0; } /* 0x02F8FA cmpi.w #$b, $5c(a3) ; 0x02F900 beq.w $2fce2 */
    if ((uint16_t)r->d[2] > 0x90u) goto L_02F8DA;                    /* 0x02F904 cmpi.w #$90, d2 ; 0x02F908 bhi.b $2f8da */
    r->d[0] = set_word(r->d[0], 0x1Au);                              /* 0x02F90A move.w #$1a, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02F914u);                           /* 0x02F90E jsr $2a96a.l */
L_02F914:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02F914 bra.w $2e88c */
L_02F918:
    CALL(Kk_02A770, 0x02A770u, 0x02F91Eu);                           /* 0x02F918 jsr $2a770.l */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02F91E clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02F928u);                           /* 0x02F922 jsr $2a8a2.l */
L_02F928:
    if ((int32_t)r->d[6] >= 0) { r->pc = 0x02E88Cu; return 0; }      /* 0x02F928 tst.l d6 ; 0x02F92A bpl.w $2e88c */
    if ((int16_t)r->d[3] <= 0x50) goto L_02F918;                     /* 0x02F92E cmpi.w #$50, d3 ; 0x02F932 ble.b $2f918 */
    if ((uint16_t)r->d[2] > 0x74u) goto L_02F918;                    /* 0x02F934 cmpi.w #$74, d2 ; 0x02F938 bhi.b $2f918 */
    r->d[0] = set_word(r->d[0], 0x3Au);                              /* 0x02F93A move.w #$3a, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02F944u);                           /* 0x02F93E jsr $2a96a.l */
L_02F944:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02F944 bra.w $2e88c */
L_02F948:
    CALL(Kk_001FFA, 0x001FFAu, 0x02F94Cu);                           /* 0x02F948 jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) { r->pc = 0x02F6BCu; return 0; }       /* 0x02F94C bmi.w $2f6bc */
    goto L_02F918;                                                   /* 0x02F950 bra.b $2f918 */
}
