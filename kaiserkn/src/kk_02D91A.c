/* ROM 0x02D91A: AI action/approach task body; branches to dispatcher 0x02D4D8 or yields via 0x02A8A2/0x02A902/0x02A9E0/0x02D8D0 -> 0x000A86. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)
/* jsr to a routine that always gives the frame back ($a86) before it returns: the C stops here too, and the task goes on
 * later at the label after the call (its address is an entry of the switch on r->pc) */
#define WAIT(fn, target, ret) do { push_long(m, r, ret); r->pc = (target); return fn(m, r); } while (0)

int Kk_02D91A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02D974u: goto L_02D974;
    case 0x02D97Cu: goto L_02D97C;
    case 0x02D984u: goto L_02D984;
    case 0x02D9A2u: goto L_02D9A2;
    case 0x02D9AEu: goto L_02D9AE;
    case 0x02D9C4u: goto L_02D9C4;
    case 0x02D9D6u: goto L_02D9D6;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02D920u);                           /* 0x02D91A jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x02D4D8u; return 0; }    /* 0x02D920 beq.w $2d4d8 */
    r->a[7] = rd32(m, r->a[2] + 0x120u);                             /* 0x02D924 movea.l $120(a2), a7 */
    if ((int32_t)r->d[7] < 0) goto L_02D988;                         /* 0x02D928 tst.l d7 ; 0x02D92A bmi.w $2d988 */
    if ((int16_t)r->d[2] < 0) { r->pc = 0x02D4D8u; return 0; }       /* 0x02D92E tst.w d2 ; 0x02D930 bmi.w $2d4d8 */
    if ((uint16_t)r->d[2] > 0x4Cu) { r->pc = 0x02D4D8u; return 0; }  /* 0x02D934 cmpi.w #$4c, d2 ; 0x02D938 bhi.w $2d4d8 */
    CALL(Kk_02ACB4, 0x02ACB4u, 0x02D942u);                           /* 0x02D93C jsr $2acb4.l */
    if ((int16_t)r->d[0] > 0xA0) goto L_02D94E;                      /* 0x02D942 cmpi.w #$a0, d0 ; 0x02D946 bgt.b $2d94e */
    if ((int16_t)r->d[0] >= 0) { r->pc = 0x02D4D8u; return 0; }      /* 0x02D948 tst.w d0 ; 0x02D94A bpl.w $2d4d8 */
L_02D94E:
    if ((int32_t)r->d[6] < 0) goto L_02D980;                         /* 0x02D94E tst.l d6 ; 0x02D950 bmi.b $2d980 */
    if ((r->d[6] & 0x4000000u) != 0u) goto L_02D980;                 /* 0x02D952 btst.b #$1a, d6 ; 0x02D956 bne.b $2d980 */
    r->d[0] = set_byte(r->d[0], 0xF7u);                              /* 0x02D958 move.b #$f7, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_02D968;          /* 0x02D95C btst.b #$0, $c(a2) ; 0x02D962 beq.b $2d968 */
    r->d[0] = set_byte(r->d[0], 0xFBu);                              /* 0x02D964 move.b #$fb, d0 */
L_02D968:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02D968 swap d0 */
    r->d[0] = set_word(r->d[0], 0x17u);                              /* 0x02D96A move.w #$17, d0 */
    WAIT(Kk_02A902, 0x02A902u, 0x02D974u);                           /* 0x02D96E jsr $2a902.l */
L_02D974:
    r->d[0] = 6u;                                                    /* 0x02D974 moveq #$6, d0 */
    WAIT(Kk_02AA3C, 0x02AA3Cu, 0x02D97Cu);                           /* 0x02D976 jsr $2aa3c.l */
L_02D97C:
    r->pc = 0x02D4D8u; return 0;                                     /* 0x02D97C bra.w $2d4d8 */
L_02D980:
    WAIT(Kk_02D8D0, 0x02D8D0u, 0x02D984u);                           /* 0x02D980 jsr $2d8d0(pc) */
L_02D984:
    r->pc = 0x02D4D8u; return 0;                                     /* 0x02D984 bra.w $2d4d8 */
L_02D988:
    CALL(Kk_001FFA, 0x001FFAu, 0x02D98Cu);                           /* 0x02D988 jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) goto L_02D9B2;                         /* 0x02D98C bmi.b $2d9b2 */
    if ((int16_t)rd16(m, r->a[2] + 8u) >= 0x4C) goto L_02D9A4;       /* 0x02D98E cmpi.w #$4c, $8(a2) ; 0x02D994 bge.b $2d9a4 */
    if ((int32_t)r->d[7] >= 0) { r->pc = 0x02D4D8u; return 0; }      /* 0x02D996 tst.l d7 ; 0x02D998 bpl.w $2d4d8 */
    WAIT(Kk_02A8A2, 0x02A8A2u, 0x02D9A2u);                           /* 0x02D99C jsr $2a8a2.l */
L_02D9A2:
    goto L_02D988;                                                   /* 0x02D9A2 bra.b $2d988 */
L_02D9A4:
    r->d[0] = set_word(r->d[0], 0x2Cu);                              /* 0x02D9A4 move.w #$2c, d0 */
    WAIT(Kk_02A9E0, 0x02A9E0u, 0x02D9AEu);                           /* 0x02D9A8 jsr $2a9e0.l */
L_02D9AE:
    r->pc = 0x02D4D8u; return 0;                                     /* 0x02D9AE bra.w $2d4d8 */
L_02D9B2:
    if ((int32_t)r->d[7] >= 0) { r->pc = 0x02D4D8u; return 0; }      /* 0x02D9B2 tst.l d7 ; 0x02D9B4 bpl.w $2d4d8 */
    if ((uint16_t)r->d[2] <= 0x50u) goto L_02D9C6;                   /* 0x02D9B8 cmpi.w #$50, d2 ; 0x02D9BC bls.b $2d9c6 */
L_02D9BE:
    WAIT(Kk_02A8A2, 0x02A8A2u, 0x02D9C4u);                           /* 0x02D9BE jsr $2a8a2.l */
L_02D9C4:
    goto L_02D9B2;                                                   /* 0x02D9C4 bra.b $2d9b2 */
L_02D9C6:
    if ((uint16_t)r->d[3] > 0x30u) goto L_02D9BE;                    /* 0x02D9C6 cmpi.w #$30, d3 ; 0x02D9CA bhi.b $2d9be */
    r->d[0] = set_word(r->d[0], 0x23u);                              /* 0x02D9CC move.w #$23, d0 */
    WAIT(Kk_02A9E0, 0x02A9E0u, 0x02D9D6u);                           /* 0x02D9D0 jsr $2a9e0.l */
L_02D9D6:
    r->pc = 0x02D4D8u; return 0;                                     /* 0x02D9D6 bra.w $2d4d8 */
}
